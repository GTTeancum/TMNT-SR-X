// The arcade level logic: when, where and how many enemies come in, as the arcade games' own code does it
// (TMNT: 0x47A34, the spawn list; 0x6A46, the rank), written for the shared engine's scene. The soldiers are Shredder's
// Revenge's; everything else on the list is the arcade's own (actors.c, hazards.c, bosses.c).
#include "arcade.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "actors.h"
#include "autoscroll.h"
#include "bossrush.h"
#include "camera.h"
#include "physics.h"
#include "data.h"
#include "enemy.h"
#include "fx.h"
#include "pal.h"
#include "player.h"
#ifdef ARCADE_TEST
unsigned long DbgPrint(const char* format, ...);
#define printf DbgPrint // (xemu's serial log)
#endif

// arcade/Stage_NN.arc, written by xbox/arcade/build_campaign.py (little-endian)
#define ARC_MAGIC   0x43524154u // "TARC"
#define ARC_VERSION 5
typedef struct {
	uint32_t magic;
	uint16_t version, poolCount, spawnCount, nextStage;
	uint16_t scrollStart, scrollEnd; // the screen's right edge in the level, as the area starts and at its end
	int16_t  floorBase;              // the level's y of the arcade's depth 0 (its depths count upward)
	uint8_t  area, lastKind;         // the arcade's area (ARC_TIME more for Turtles in Time's); who comes once everyone's beaten (0: no one)
	uint16_t keyCount, stepCount;    // the objects' animations and their steps
	int16_t  scrollRate;             // the screen moves by itself: so many pixels a frame (0: with the players)
	int16_t  exitKind;               // what plays out once the area's clear, before it ends (0: nothing)
	uint16_t cycleCount;             // the picture's colors that change
	uint16_t crowd;                  // with so many in, the screen waits (0: never): crowdNow
	int16_t  passing;                // the far layer goes by on its own: so many pixels a frame (0: it doesn't)
	uint16_t passingWidth;           // ...and its picture's width: there are two of it, one after the other
	uint16_t endless;                // the screen that moves by itself never stops: its boss beaten is the end
	uint16_t most;                   // (The Manhattan Project's) so many come in at once, for one player; its waves hold the screen
	uint8_t  soldierPools[128];      // each arcade kind's pool of soldiers (ARC_NO_POOL: none)
} ArcHeader;                         // then the pools' names (ARC_NAME each), the animations (a key and a step each),
#define ARC_TIME 0x40
#define ARC_LAST 0x80                // (The Manhattan Project's)
#define ARC_NAME 48                  // their steps, the spawns, then the colors: each an
                                     // ArcColor (its mark in the picture, how many steps) and its steps (frames, color)
typedef struct {
	uint16_t scroll;
	int16_t depth, height;
	uint8_t flags, kind, param, offset; // (offset: how far off the screen it comes in, 0x53A5E)
} ArcSpawn;
typedef struct { uint8_t rgb[3], count; } ArcColor;
typedef struct { uint8_t frames, rgb[3]; } ArcColorStep;
_Static_assert(sizeof(ArcHeader) == 168, "ArcHeader layout");
_Static_assert(sizeof(ArcSpawn) == 10, "ArcSpawn layout");
_Static_assert(sizeof(ArcStep) == 14, "ArcStep layout");

enum { SPAWN_RANK = 0x0F, SPAWN_GROUP = 0x30, SPAWN_FROM_LEFT = 0x40, SPAWN_WAITS = 0x80 /* the screen does, for the wave it's of */ };
#define ARC_NO_POOL      0xFF
#define ARC_MAX_POOLS    16
#define ARC_GROUPS       4
#define ARC_GROUP_MAX    12
#define ARC_LEFT         32    // where the arcade's screen starts in its levels: some have nothing drawn before it
#define ARC_BODY         8     // how far a soldier's body reaches up and down the floor
#define ARC_LEAD         64    // how far past the leading player the arcade's screen reaches (it scrolls from there)
#define ARC_MAX_RANK     7
#define ARC_FRAME_RATE   60
#define ARC_MARGIN       16    // how far off the screen what comes in is placed (0x53A5E)
#define ARC_FAR_LEAD     64    // how far before the view the far layer that goes by begins
#define ARC_ASIDE        40    // how far off it The Manhattan Project's own enemies come in
#define ARC_LOOSE        12    // the soldiers that come out of something, not off the list
#define ARC_RUN_STUCK    60    // frames against a wall before a run in is given up
#define ARC_AWAY         180   // frames a soldier may be off a held screen
#define ARC_REACH        32    // how near a held screen's edge the players come
#define ARC_GIVE_UP      600   // frames with no one left before the count of enemies is no longer believed
#define ARC_MAX_COLORS   32
#define ARC_BOSS_LEAD    320   // how far before the screen's right edge the players start for a boss
#define ARC_RANK_FRAMES  8192  // the rank goes up by one each time this many frames pass
static const uint8_t kGroupSlots[ARC_GROUPS] = { 12, 8, 8, 8 }; // (0x47BDE)

int gArcadeCampaign;

static struct {
	void*            blob;
	const ArcHeader* head;
	const ArcSpawn*  spawns;
	int              pools[ARC_MAX_POOLS];
	float            runX[ARC_GROUPS][ARC_GROUP_MAX];  // where each was while running in, and for how many frames
	uint8_t          runStill[ARC_GROUPS][ARC_GROUP_MAX];
	SceneObject*     slots[ARC_GROUPS][ARC_GROUP_MAX]; // the enemies in, by the arcade's object groups
	SceneObject*     loose[ARC_LOOSE];
	uint8_t          away[ARC_GROUPS][ARC_GROUP_MAX], looseAway[ARC_LOOSE]; // how long each has waited off the screen
	Scene*           scene;
	int              next, nextObject, scroll; // (the list is gone through twice: the soldiers, the objects)
	int              frames, alone;
	int              part;         // (of a pixel the screen has moved by itself, in 256ths)
	float            time;
	size_t           size;
	struct {
		const ArcColorStep* steps;
		uint8_t*            entry; // in the stage's palette
		int                 count, step, left;
	} colors[ARC_MAX_COLORS];
	int              colorCount;
	TstgSprite*      far[2];         // the far layer that goes by on its own, and how far it has gone
	int              gone;
	const uint8_t*   palettes;     // (the stage's)
	int              paletteCount;
	bool             waiting, ended, lastCame, exitCame, cleared, gaveUp, held, watching, bossIn;
} gArc;

static int gHero;
int arcadeHero(void) { return gHero; }

static void findHero(const Scene* s) // 2c538
{
	static const char* const kTurtles[4] = { "Leo", "Mic", "Don", "Rap" };
	const Player* best = NULL;
	for (int i = 0; i < s->playerCount; i++)
		if (!best || s->players[i]->score > best->score)
			best = s->players[i];
	gHero = 0;
	for (int k = 0; best && best->chr && k < 4; k++)
		if (!strncmp(best->chr->name, kTurtles[k], 3))
			gHero = k;
}

int arcadeFirstStage(int campaign)
{
#ifdef ARCADE_TEST
	extern int arcadeTestStage(void);
	int from = arcadeTestStage();
	if (from && campaign == (from >= ARCADE_THIRD_STAGE ? ARCADE_MANHATTAN : from >= ARCADE_TIME_STAGE ? ARCADE_TURTLES_IN_TIME : ARCADE_TMNT))
		return arcadeTestStage();
#endif
	return campaign == ARCADE_MANHATTAN ? ARCADE_THIRD_STAGE : campaign == ARCADE_TURTLES_IN_TIME ? ARCADE_TIME_STAGE : ARCADE_TMNT_STAGE;
}

static void listPath(char* out, size_t size, int stage) { snprintf(out, size, "arcade/Stage_%02d.arc", stage); }

static void* readHeader(int stage, size_t* size)
{
	char path[40];
	listPath(path, sizeof(path), stage);
	uint8_t* blob = dataReadFile(path, size);
	const ArcHeader* h = (const ArcHeader*)blob;
	if (blob && (*size < sizeof(*h) || h->magic != ARC_MAGIC || h->version != ARC_VERSION || h->poolCount > ARC_MAX_POOLS ||
	             *size < sizeof(*h) + (size_t)h->poolCount * ARC_NAME + (size_t)h->keyCount * 8 +
	                         (size_t)h->stepCount * sizeof(ArcStep) + (size_t)h->spawnCount * sizeof(ArcSpawn))) {
		printf("%s: damaged\n", path);
		free(blob);
		blob = NULL;
	}
	return blob;
}

bool arcadeInstalled(int campaign)
{
	size_t size;
	void* blob = readHeader(arcadeFirstStage(campaign), &size);
	free(blob);
	return blob != NULL;
}

int arcadeNextStage(int stage)
{
	size_t size;
	ArcHeader* h = readHeader(stage, &size);
	int next = h ? h->nextStage : 0;
	free(h);
	return next;
}

// ---- Boss Rush: where a stage's boss is in its list

static const ArcSpawn* spawnsOf(const ArcHeader* h)
{
	return (const ArcSpawn*)((const uint8_t*)(h + 1) + h->poolCount * ARC_NAME + h->keyCount * 8 + h->stepCount * sizeof(ArcStep));
}

static int kindsOf(const ArcHeader* h) { return h->area >= ARC_LAST ? ARC_THIRD : h->area >= ARC_TIME ? ARC_SEQUEL : 0; }

static bool isBossKind(int kind)
{
	if (kind >= ARC_THIRD)
		return arcThirdBoss(kind);
	switch (kind) {
	case 0x0F: case 0x10: case 0x11: case 0x1D: case 0x1E: case 0x5C: case 0x65: case 0x68:
	case ARC_SEQUEL + 0x13: case ARC_SEQUEL + 0x15: case ARC_SEQUEL + 0x16: case ARC_SEQUEL + 0x17: case ARC_SEQUEL + 0x1B:
	case ARC_SEQUEL + 0x1C: case ARC_SEQUEL + 0x1D: case ARC_SEQUEL + 0x74: case ARC_SEQUEL + 0x77: case ARC_SEQUEL + 0x82:
		return true;
	default:
		return false;
	}
}

// The first of them in the list, or its end for one who comes once it's over (-1: no boss)
static int bossRecord(const ArcHeader* h)
{
	const ArcSpawn* r = spawnsOf(h);
	for (int i = 0; i < h->spawnCount; i++)
		if (isBossKind(r[i].kind + kindsOf(h)))
			return i;
	return h->lastKind ? h->spawnCount : -1;
}

// One who waits for the list's end and the screen's: the soldiers before him left out
static bool bossWaits(const ArcHeader* h, int record)
{
	return record == h->spawnCount || (kindsOf(h) == ARC_SEQUEL && (spawnsOf(h)[record].kind == 0x82 || spawnsOf(h)[record].kind == 0x74));
}

static int bossScroll(const ArcHeader* h, int record)
{
	int at = bossWaits(h, record) ? h->scrollEnd : spawnsOf(h)[record].scroll;
	return at > h->scrollStart ? at : h->scrollStart;
}

bool arcadeHasBoss(int stage)
{
	size_t size;
	ArcHeader* h = readHeader(stage, &size);
	bool has = h && bossRecord(h) >= 0;
	free(h);
	return has;
}

bool arcadeBossPlace(int stage, float* x, float* y)
{
	size_t size;
	ArcHeader* h = readHeader(stage, &size);
	int k = h ? bossRecord(h) : -1;
	bool placed = k >= 0 && !h->scrollRate; // (a screen that moves by itself is where it is)
	if (placed) {
		*x = (float)(bossScroll(h, k) - ARC_BOSS_LEAD);
		if (*x < ARC_LEFT + 64)
			*x = ARC_LEFT + 64;
		*y = (float)(h->floorBase - (k < h->spawnCount ? spawnsOf(h)[k].depth : 64));
	}
	free(h);
	return placed;
}

// The stage's next boss after the one just beaten (Boss Rush: level 3 of The Manhattan Project has two); false: he was the last
static bool nextBoss(void)
{
	for (int i = gArc.nextObject; i < gArc.head->spawnCount; i++)
		if (isBossKind(gArc.spawns[i].kind + kindsOf(gArc.head))) {
			gArc.nextObject = i;
			gArc.next = gArc.head->spawnCount;
			if (gArc.scroll < gArc.spawns[i].scroll) // (there and then)
				gArc.scroll = gArc.spawns[i].scroll;
			return true;
		}
	return false;
}

// On to the boss: nothing before him comes in
static void skipToBoss(void)
{
	int k = bossRecord(gArc.head);
	if (k < 0)
		return;
	gArc.nextObject = k;
	gArc.next = bossWaits(gArc.head, k) ? gArc.head->spawnCount : k;
	gArc.scroll = bossScroll(gArc.head, k);
}

void arcadeLinkPlayers(Scene* s)
{
	for (int i = 0; i < s->playerCount; i++) {
		bool linked = false;
		for (int k = 0; k < s->linkCount[MSG_LEVEL_COMPLETE]; k++)
			linked |= s->links[MSG_LEVEL_COMPLETE][k] == &s->players[i]->c.obj;
		if (!linked)
			playerLinkMessages(s->players[i]);
	}
}

void arcadeStop(void)
{
	actorsStop();
	free(gArc.blob);
	memset(&gArc, 0, sizeof(gArc));
}

void arcadeStart(Scene* s, int stage)
{
	arcadeStop();
	for (int i = 0; i < s->playerCount; i++) // (the last level's end held them, and they came into this one before it was let go;
		s->players[i]->currentCutscene = NULL; // one playing alone isn't told of anything yet, so no message)
	if (!ARCADE_STAGE(stage))
		return;
	size_t size;
	uint8_t* blob = readHeader(stage, &size);
	if (!blob)
		return;
	gArc.blob = blob;
	gArc.size = size;
	gArc.head = (const ArcHeader*)blob;
	const char* names = (const char*)(blob + sizeof(ArcHeader));
	const uint32_t* keys = (const uint32_t*)(names + gArc.head->poolCount * ARC_NAME);
	const ArcStep* steps = (const ArcStep*)(keys + 2 * gArc.head->keyCount);
	gArc.spawns = (const ArcSpawn*)(steps + gArc.head->stepCount);
	for (int i = 0; i < gArc.head->poolCount; i++) {
		gArc.pools[i] = scenePoolIndex(s, names + i * ARC_NAME);
		if (gArc.pools[i] < 0)
			printf("arcade: no pool %s\n", names + i * ARC_NAME);
	}
	gArc.scene = s;
	gArc.scroll = gArc.head->scrollStart;
	if (gBossRush)
		skipToBoss();
	arcadeLinkPlayers(s);
	actorsStart(s, gArc.head->area, gArc.head->floorBase, keys, gArc.head->keyCount, steps);
	gWorld.sequel = kindsOf(gArc.head) == ARC_SEQUEL;
	gWorld.third = kindsOf(gArc.head) == ARC_THIRD;
	for (int i = 0; i < 6 && gArc.head->area < 2; i++) // (the fire lane, and the smoke in the second)
		if (i < 3 || gArc.head->area == 1)
			arcNew(0xF0, i, 0, 0, 0);
	if (gArc.head->area == 1)
		arcNew(0xF3, 0, (224 - ARC_LAYER_DX) * 256, 0x6000, 0); // (April: 0x1e38a)
	printf("arcade: stage %d, %d spawns\n", stage, gArc.head->spawnCount);
}

void arcadeColors(Stage* st)
{
	if (!gArc.blob)
		return;
	for (uint32_t i = 0, k = 0; gArc.head->passing && i < st->hdr->spriteCount && k < 2; i++)
		if (st->images[st->sprites[i].image].w == gArc.head->passingWidth)
			gArc.far[k++] = (TstgSprite*)&st->sprites[i];
	if (!st->palettes)
		return;
	gArc.palettes = st->palettes;
	gArc.paletteCount = st->hdr->paletteGroups;
	const uint8_t *at = (const uint8_t*)(gArc.spawns + gArc.head->spawnCount), *end = (const uint8_t*)gArc.blob + gArc.size;
	for (int i = 0; i < gArc.head->cycleCount; i++) {
		const ArcColor* c = (const ArcColor*)at;
		const ArcColorStep* steps = (const ArcColorStep*)(at + sizeof(*c));
		if (end - at < (int)sizeof(*c) || !c->count || end - (const uint8_t*)steps < c->count * (int)sizeof(*steps)) {
			printf("arcade: damaged colors\n");
			return;
		}
		for (int k = 0; k < gArc.paletteCount * 256; k++) { // (in each palette that has it: the picture's own copy)
			uint8_t* entry = (uint8_t*)st->palettes + 4 * k;
			if (k % 256 && !memcmp(entry, c->rgb, 3) && gArc.colorCount < ARC_MAX_COLORS) {
				gArc.colors[gArc.colorCount].steps = steps;
				gArc.colors[gArc.colorCount].entry = entry;
				gArc.colors[gArc.colorCount].step = -1;
				gArc.colors[gArc.colorCount++].count = c->count;
			}
		}
		at = (const uint8_t*)(steps + c->count);
	}
	printf("arcade: %d of %d changing colors in the picture\n", gArc.colorCount, gArc.head->cycleCount);
}

// 0x9908
static void tickColors(void)
{
	bool changed = false;
	for (int i = 0; i < gArc.colorCount; i++) {
		if (--gArc.colors[i].left > 0)
			continue;
		gArc.colors[i].step = (gArc.colors[i].step + 1) % gArc.colors[i].count;
		const ArcColorStep* now = &gArc.colors[i].steps[gArc.colors[i].step];
		gArc.colors[i].left = now->frames;
		memcpy(gArc.colors[i].entry, now->rgb, 3);
		changed = true;
	}
	for (int i = 0; i < gArc.paletteCount && changed; i++)
		palForget(gArc.palettes + i * 1024); // (what's drawing knows a palette by where it is)
}

// 0x6A46: the difficulty setting, one for each player in and one for each stretch of time
static int rankNow(const Scene* s)
{
	int rank = s->difficulty + s->playerCount + (int)(gArc.time * ARC_FRAME_RATE / ARC_RANK_FRAMES);
	return rank > ARC_MAX_RANK ? ARC_MAX_RANK : rank;
}

static bool slotFree(const SceneObject* o) { return !o || o->disposed; }

static float onFloor(const Scene* s, float x, float y);

// In the fight at once, where it stands
static void fightNow(Enemy* e, Scene* s)
{
	e->strategy = STRAT_CHARGE_IMMEDIATE_FROM_SPAWN;
	enemyInitState(e, s);
	charSetBodyEnabled(&e->c, s, true);
	charSetVisible(&e->c, true);
	e->c.shadowVisible = !e->hasShadowOff;
	e->c.displacementEnabled = true;
}

// One that runs in against a wall would for good (a street that slants leaves no straight way in): it's put on the
// screen's floor instead
static void freeStuckRun(Scene* s, Enemy* e, float* x, uint8_t* still)
{
	SceneObject* o = &e->c.obj;
	*still = e->c.state == ENEMY_RUN_IN && fabsf(o->pos.x - *x) < 0.2f ? *still + 1 : 0;
	*x = o->pos.x;
	if (*still < ARC_RUN_STUCK)
		return;
	*still = 0;
	Rect z = sceneScreenZone(s);
	o->pos.x = fminf(fmaxf(o->pos.x, (float)z.x + 32), (float)(z.x + z.w) - 32);
	o->pos.y = onFloor(s, o->pos.x, fminf(fmaxf(o->pos.y, (float)z.y + 64), (float)(z.y + z.h) - 16));
	o->pos.z = 0;
	e->hasSeekDestination = false;
	fightNow(e, s);
}

// Before anything spawns: the slots of enemies gone back to their pool freed (the same object may come in again, in
// another slot), and those just placed sent in, wherever the screen has moved to since (left to themselves they wait
// for the camera to see the spot, which it may already have passed)
static void tickSlots(Scene* s)
{
	for (int g = 0; g < ARC_GROUPS; g++)
		for (int i = 0; i < kGroupSlots[g]; i++) {
			SceneObject** slot = &gArc.slots[g][i];
			if (slotFree(*slot))
				*slot = NULL;
			else if (((Enemy*)*slot)->spawnState == SPAWN_WAITING_TO_SPAWN)
				enemyForceSpawn((Enemy*)*slot, s);
			else
				freeStuckRun(s, (Enemy*)*slot, &gArc.runX[g][i], &gArc.runStill[g][i]);
		}
	for (int i = 0; i < ARC_LOOSE; i++)
		if (slotFree(gArc.loose[i]))
			gArc.loose[i] = NULL;
}

// 0x47BAC: a free slot of the record's group
static SceneObject** freeSlot(int group)
{
	for (int i = 0; i < kGroupSlots[group]; i++)
		if (slotFree(gArc.slots[group][i]))
			return &gArc.slots[group][i];
	return NULL;
}

int arcSoldiersIn(void)
{
	int n = 0;
	for (int g = 0; g < ARC_GROUPS; g++)
		for (int i = 0; i < kGroupSlots[g]; i++)
			n += !slotFree(gArc.slots[g][i]);
	for (int i = 0; i < ARC_LOOSE; i++)
		n += !slotFree(gArc.loose[i]);
	return n;
}

// Floor under all of someone standing there: on the very edge, half in the wall, he'd never move
static bool standsAt(const Scene* s, float x, float y)
{
	uint16_t flags;
	return physicsHeightAt(s->map, x, y - ARC_BODY, &flags) < 1000 && physicsHeightAt(s->map, x, y, &flags) < 1000 &&
	       physicsHeightAt(s->map, x, y + ARC_BODY, &flags) < 1000;
}

// The nearest depth to y where he can: the arcade's own list puts some behind walls, for its own way in
static float onFloor(const Scene* s, float x, float y)
{
	for (int d = 0; s->map && d < 400; d += 4) {
		if (standsAt(s, x, y + (float)d))
			return y + (float)d;
		if (standsAt(s, x, y - (float)d))
			return y - (float)d;
	}
	return y;
}

// The nearest depth to y where nothing's in the way of his run in, from past the edge to well inside it
static float clearRun(const Scene* s, float x, float y, bool left)
{
	for (int d = 0; s->map && d < 400; d += 4)
		for (int way = 1; way >= -1; way -= 2) {
			int at = -64;
			while (at <= 96 && standsAt(s, x + (float)(left ? at : -at), y + (float)(way * d)))
				at += 8;
			if (at > 96)
				return y + (float)(way * d);
		}
	return onFloor(s, x, onFloor(s, x + (left ? -64 : 64), y));
}

static int soldierPool(int kind)
{
	int i = gArc.head->soldierPools[kind & 0x7F];
	return i < gArc.head->poolCount ? gArc.pools[i] : -1;
}

// (its pool's are set up to run in: again, to fall)
static void dropIn(Enemy* e, Scene* s)
{
	e->strategy = STRAT_FALL_IN_PLACE;
	enemyInitState(e, s);
	charSetBodyEnabled(&e->c, s, true);
	charSetVisible(&e->c, true);
}

// A soldier out of something: there and then, in the fight at once
SceneObject* arcSpawnSoldier(Scene* s, int kind, float x, float y, float z, bool falls)
{
	int at = 0;
	while (at < ARC_LOOSE && !slotFree(gArc.loose[at]))
		at++;
	SceneObject* o = at < ARC_LOOSE ? sceneSpawnPooled(s, soldierPool(kind), (Vec3){ x, onFloor(s, x, y), z }) : NULL;
	if (!o)
		return NULL;
	Enemy* e = (Enemy*)o;
	const Player* p = s->playerCount ? s->players[0] : NULL;
	charSetFlipped(&e->c, p && p->c.obj.pos.x < x);
	if (falls)
		dropIn(e, s);
	else
		fightNow(e, s);
	return gArc.loose[at] = o;
}

// The enemy at its depth, just inside the edge it comes from: its run-in starts it beyond
static SceneObject* spawn(Scene* s, const ArcSpawn* r)
{
	bool left = r->flags & SPAWN_FROM_LEFT;
	Rect z = sceneScreenZone(s);
	Vec3 at = { left ? (float)z.x + 1 : (float)(z.x + z.w) - 2, (float)(gArc.head->floorBase - r->depth), 0 };
	bool above = gWorld.sequel && r->height; // (393fc: it drops from there, off a fire escape)
	if (above) {
		float depth = at.y;
		at.x = (float)(r->scroll + r->offset);
		at.y = onFloor(s, at.x, depth);
		at.z = (float)r->height + at.y - depth;
	} else {
		at.y = clearRun(s, at.x, at.y, left);
	}
	SceneObject* o = sceneSpawnPooled(s, soldierPool(r->kind), at);
	if (o && above)
		dropIn((Enemy*)o, s);
	if (o)
		o->flipped = !left;
	return o;
}

static int  kindOf(const ArcSpawn* r) { return r->kind + (gWorld.third ? ARC_THIRD : gWorld.sequel ? ARC_SEQUEL : 0); }
static bool isObject(const ArcSpawn* r) { return arcKnown(kindOf(r)); }
// The Manhattan Project's enemies with ways of their own: objects, but they come in waves as the soldiers do
static bool isFighter(const ArcSpawn* r) { return gWorld.third && r->kind < 0x80 && isObject(r); }
static bool roomForMore(void) { return !gArc.head->most || arcSoldiersIn() + actorsFighting() < gArc.head->most + gWorld.players - 1; }

// The sequel's 32B26: how many can be in before the screen waits for them
static int crowdNow(void) { return (gArc.head->crowd >> 3 * (gWorld.rank < 4 ? gWorld.rank : 4) & 7) + 1; }

// The skateboards' road (1fcae): 512 pixels of it 21 times, the way onto the bridge, 512 of that 21 times, the way off it,
// and the first again to the end. Its layer lays down 256 at a time; this names the next
static void roadAhead(Scene* s)
{
	enum { PIECE = 256, ONTO = 42, ON = 43, OFF = 85 };
	static const char* const kPieces[] = { "Road0", "Road1", "Road2", "Road3", "Road4", "Road5" };
	AutoScroll* road = sceneAutoScroll(s);
	for (int i = 0; road && !gWorld.sequel && i < road->layerCount; i++) {
		ScrollLayer* l = &road->layers[i];
		if (!l->set || !l->info || strncmp(l->info->animation, "Road", 4))
			continue;
		int next = (int)(l->lastSpawnPos[0] + l->repeatLength[0]) / PIECE;
		l->animation = kPieces[next < ONTO ? next & 1 : next < ON ? 2 : next < OFF ? 3 + ((next - ON) & 1) : next == OFF ? 5 : next & 1];
	}
}

static bool waveOn(void);

// The screen moving by itself. The sequel's slows to a stop at its end (46E44, 32BF8)
static void rollOn(Scene* s)
{
	roadAhead(s);
	static const struct { uint8_t left; uint16_t rate; } kSlowing[] = { { 192, 0x380 }, { 160, 0x300 }, { 128, 0x280 }, { 96, 0x200 },
		                                                                { 64, 0x180 }, { 32, 0x100 }, { 16, 0x80 }, { 0, 0 } };
	int left = gArc.head->scrollEnd - gArc.scroll, rate = gArc.head->scrollRate * 256;
	for (size_t i = 0; gWorld.sequel && !gArc.head->endless && i < sizeof(kSlowing) / sizeof(kSlowing[0]); i++)
		if (left <= kSlowing[i].left)
			rate = kSlowing[i].rate;
	gWorld.rate = rate;
	gArc.part += !gWorld.third ? rate : waveOn() ? 0 : 0x180; // (its list waits for each wave; the sea doesn't)
	gArc.scroll += gArc.part >> 8;
	gArc.part &= 0xFF;
	AutoScroll* road = sceneAutoScroll(s);
	if (road)
		road->speed.x = road->maxSpeed.x = (float)rate * ARC_FRAME_RATE / 256;
}

static void holdScreen(Scene* s, bool hold)
{
	if (gArc.held == hold)
		return;
	gArc.held = hold;
	StageCamera* c = s->camera;
	int zone[4] = { (int)c->x, (int)c->y, CAMERA_FRAME_W, CAMERA_FRAME_H };
	if (hold && gWorld.third && c->pathLength > 0) { // (its slopes: held sideways only, it still goes up and down with the players)
		float way = CAMERA_FRAME_W / c->pathLength;
		zone[1] -= CAMERA_FRAME_H;
		zone[3] += 2 * CAMERA_FRAME_H;
		cameraSetBlock(c, zone, fmaxf(0, c->pathRatio - way), fminf(1, c->pathRatio + way));
	} else if (hold)
		cameraSetBlock(c, zone, c->pathRatio, c->pathRatio);
	else
		cameraClearBlock(c);
}

// 0x47A34: at most one record a frame, once the screen has reached it and a slot is free
static void nextSpawn(Scene* s)
{
	while (gArc.next < gArc.head->spawnCount && isObject(&gArc.spawns[gArc.next]))
		gArc.next++;
	if (gArc.next >= gArc.head->spawnCount)
		return;
	const ArcSpawn* r = &gArc.spawns[gArc.next];
	if (gArc.scroll < r->scroll)
		return;
	// (35B9C: where the screen can't wait for them, those who are too many never come)
	bool tooMany = gArc.head->scrollRate && gArc.head->crowd && !(r->flags & SPAWN_GROUP) && arcSoldiersIn() + gWorld.enemies >= crowdNow();
	if ((r->flags & SPAWN_RANK) <= gWorld.rank && soldierPool(r->kind) >= 0 && !tooMany) {
		if (!roomForMore())
			return;
		gArc.waiting |= (r->flags & SPAWN_WAITS) != 0;
		SceneObject** slot = freeSlot((r->flags & SPAWN_GROUP) >> 4);
		if (!slot)
			return;
		SceneObject* o = spawn(s, r);
		if (!o) // (the pool's all in: as for a full group)
			return;
		*slot = o;
	}
	gArc.next++;
}

// The arcade's own objects: each where the arcade has it. Shredder's Revenge shows more of the level than the arcade's
// screen, so they're placed as its own edge gets there, not as the arcade's would
static void nextObjects(Scene* s)
{
	Rect z = sceneScreenZone(s);
	int edge = gWorld.riding ? z.x + z.w / 2 + 160 : gArc.head->scrollRate ? gArc.scroll : z.x + z.w > gArc.scroll ? z.x + z.w : gArc.scroll;
	for (; gArc.nextObject < gArc.head->spawnCount; gArc.nextObject++) {
		const ArcSpawn* r = &gArc.spawns[gArc.nextObject];
		bool fighter = isFighter(r);
		if ((fighter ? gArc.scroll : edge) < r->scroll)
			return;
		if (!isObject(r) || (r->flags & SPAWN_RANK) > gWorld.rank)
			continue;
		if (gArc.head->scrollRate && actorsOf(0x43) + actorsOf(0x69) >= kGroupSlots[(r->flags & SPAWN_GROUP) >> 4])
			return; // (the road's enemies are all objects: a group's worth at a time, as for the soldiers)
		bool left = r->flags & SPAWN_FROM_LEFT;
		int x = left ? z.x - r->offset : gArc.head->scrollRate ? z.x + z.w + r->offset : r->scroll + r->offset - (gWorld.sequel ? 0 : ARC_LAYER_DX);
		if (fighter && !roomForMore())
			return;
		if (gWorld.third) // (what's in the scenery is where its picture is; who comes from the side, just off it)
			x = !fighter || r->height ? r->height : left ? z.x - ARC_ASIDE : z.x + z.w + ARC_ASIDE;
		if (fighter)
			gArc.waiting |= (r->flags & SPAWN_WAITS) != 0;
		Arc* o = arcNew(kindOf(r), r->param, x * 256, r->depth * 256, gWorld.third ? 0 : r->height * 256);
		if (!o)
			return; // (full: when there's room)
	}
}

// The Manhattan Project's waves: the screen stays until the one that's on is beaten, all of it
static bool waveOn(void)
{
	bool due = gArc.next < gArc.head->spawnCount && gArc.spawns[gArc.next].scroll <= gArc.scroll;
	due |= gArc.nextObject < gArc.head->spawnCount && gArc.spawns[gArc.nextObject].scroll <= gArc.scroll && isFighter(&gArc.spawns[gArc.nextObject]);
	if (!due && !arcSoldiersIn() && gWorld.enemies <= 0)
		gArc.waiting = false;
	return gArc.waiting || gWorld.enemies > 0;
}

static bool everyoneGone(void)
{
	if (gArc.next < gArc.head->spawnCount || gArc.nextObject < gArc.head->spawnCount || gArc.scroll < gArc.head->scrollEnd ||
	    arcSoldiersIn())
		return false;
	if (actorsBosses())
		return false;
	if (gWorld.enemies <= 0 || gArc.cleared)
		return true;
	SceneObject* left[ARC_OBJECTS];
	Rect z = sceneScreenZone(gArc.scene);
	for (int i = actorsTargets(left, ARC_OBJECTS); i-- > 0;)
		if (left[i]->pos.x >= (float)z.x && left[i]->pos.x < (float)(z.x + z.w))
			gArc.alone = 0; // (there's one to be hit)
	if (++gArc.alone <= ARC_GIVE_UP)
		return false;
	gArc.gaveUp = true;
	return true; // (one that left without being counted out)
}

// A soldier beyond where the players can go while the screen's held would hold it for good: in he comes, beside whom
// he's after. Whatever he's doing there: a spear soldier starts one charge after another
static void fetch(Scene* s, SceneObject* o, uint8_t* away)
{
	Enemy* e = (Enemy*)o;
	Rect z = sceneScreenZone(s);
	float left = (float)(z.x + ARC_REACH), right = (float)(z.x + z.w - ARC_REACH);
	bool lost = gArc.held && !charIsDead(&e->c) && e->c.state != ENEMY_RUN_IN && e->target && (o->pos.x < left || o->pos.x > right);
	*away = lost ? *away + 1 : 0;
	if (*away < ARC_AWAY)
		return;
	*away = 0;
#ifdef ARCADE_TEST
	printf("arcade: %s fetched from %d,%d; the screen from %d\n", o->name, (int)o->pos.x, (int)o->pos.y, z.x);
#endif
	const Vec3* to = &e->target->c.obj.pos;
	o->pos.x = fminf(fmaxf(to->x, left + 16), right - 16);
	o->pos.y = onFloor(s, o->pos.x, to->y);
	o->pos.z = 0;
	e->hasSeekDestination = false;
	fightNow(e, s);
	sceneInvalidate(s, o);
}

static void fetchLost(Scene* s)
{
	for (int g = 0; g < ARC_GROUPS; g++)
		for (int i = 0; i < kGroupSlots[g]; i++)
			if (!slotFree(gArc.slots[g][i]))
				fetch(s, gArc.slots[g][i], &gArc.away[g][i]);
	for (int i = 0; i < ARC_LOOSE; i++)
		if (!slotFree(gArc.loose[i]))
			fetch(s, gArc.loose[i], &gArc.looseAway[i]);
}

// 6131D: the last boss beaten, the soldiers with him go too
static void clearSoldiers(Scene* s)
{
	for (int g = 0; g < ARC_GROUPS; g++)
		for (int i = 0; i < kGroupSlots[g]; i++)
			if (!slotFree(gArc.slots[g][i]))
				enemyDespawn((Enemy*)gArc.slots[g][i], s);
	for (int i = 0; i < ARC_LOOSE; i++)
		if (!slotFree(gArc.loose[i]))
			enemyDespawn((Enemy*)gArc.loose[i], s);
	actorsClear();
}

SceneObject* arcadeCutsceneLock(const Scene* s)
{
	return gArc.blob && s == gArc.scene && gWorld.watching && s->playerCount ? &s->players[0]->c.obj : NULL;
}

void arcadeHoldView(float* x, float* y)
{
	if (!gArc.blob)
		return;
	if (!gArc.head->scrollRate && *x < ARC_LEFT)
		*x = ARC_LEFT;
	if (gArc.head->area < 2)
		*y = 16;
	else if (gArc.head->area == 4 || gWorld.sequel) // (its picture has nothing over the arcade's own screen)
		*y = 32;
	for (int k = 0; k < 2 && gArc.far[k]; k++) // (from well before this view's edge)
		gArc.far[k]->x = roundf(*x) - ARC_FAR_LEAD - (float)gArc.gone + (float)(k * gArc.head->passingWidth);
}

bool arcadeHoldsGo(const Scene* s)
{
	return gArc.blob && s == gArc.scene &&
	       (gArc.held || gWorld.riding || gArc.scroll >= gArc.head->scrollEnd || arcSoldiersIn() || actorsBosses() || gWorld.enemies > 0);
}

#ifdef ARCADE_TEST
// Boss Rush through Shredder's Revenge's own stages: the same players who press their own buttons
static void testOwnStage(const Scene* s)
{
	extern void arcadeTestPlay(const Scene* s, SceneObject* const* enemies, int count, int next, int scroll);
	SceneObject* in[32];
	int count = 0;
	for (int i = 0; i < s->objectCount && count < 32; i++)
		if (s->objects[i]->kind == OBJ_ENEMY && s->objects[i]->active && !charIsDead(&((Enemy*)s->objects[i])->c))
			in[count++] = s->objects[i];
	arcadeTestPlay(s, in, count, 0, (int)s->camera->x);
}
#endif

void arcadeTick(Scene* s, float dt)
{
#ifdef ARCADE_TEST
	if (!gArc.blob && gBossRush && s->playerCount && !s->frozeThisFrame) {
		extern void arcadeTestEnd(void);
		if (s->levelCompleted)
			arcadeTestEnd();
		else
			testOwnStage(s);
	}
#endif
	if (!gArc.blob || s != gArc.scene)
		return;
	tickColors();
	if (s->frozeThisFrame || !s->playerCount)
		return;
	for (int i = 0; i < s->playerCount; i++) {
		Vec3* at = &s->players[i]->c.obj.pos;
		if (at->z < 0 && !charIsDead(&s->players[i]->c)) // (these floors have no holes: who's pushed into a wall doesn't sink.
			                                         // Beaten on a hover board he falls out of sight, and only then comes back)
			at->z = 0;
		if (!gArc.head->scrollRate && at->x < ARC_LEFT + 16)
			at->x = ARC_LEFT + 16;
		if (gArc.head->scrollRate) // (whoever comes in, whenever: the level's own spawner only hears of some)
			charSetVehicleType(&s->players[i]->c, gWorld.sequel || gWorld.third ? VEHICLE_HOVER_CHEAPSKATE_PLAYER : VEHICLE_CHEAPSKATE_PLAYER);
	}
	if (gArc.ended) {
#ifdef ARCADE_TEST
		extern void arcadeTestEnd(void);
		arcadeTestEnd();
#endif
		return;
	}
	gArc.time += dt;
	gArc.frames++;
	if (gArc.head->passing)
		gArc.gone = (gArc.gone + gArc.head->passing) % gArc.head->passingWidth;
	gWorld.rank = rankNow(s);
	if (gArc.head->most && !gArc.head->scrollRate)
		holdScreen(s, waveOn());
	else if (gArc.head->crowd && !gArc.head->scrollRate)
		holdScreen(s, gArc.scroll < gArc.head->scrollEnd && arcSoldiersIn() + gWorld.enemies >= crowdNow());
	else if (!gArc.head->scrollRate)
		holdScreen(s, gWorld.hold);
	if (gArc.head->scrollRate)
		rollOn(s);
	else if (gWorld.third && gArc.head->endless) // (a lift: it's the screen that waits here, and the list goes on by itself)
		gArc.scroll += !waveOn();
	else
		for (int i = 0; i < s->playerCount && !gArc.held; i++) {
			int reach = (int)s->players[i]->c.obj.pos.x + ARC_LEAD;
			if (reach > gArc.scroll)
				gArc.scroll = reach;
		}
	if (gArc.scroll > gArc.head->scrollEnd)
		gArc.scroll = gArc.head->scrollEnd;
	Rect z = sceneScreenZone(s);
	gWorld.scrollEnd = gArc.head->scrollRate ? 0 : gArc.head->scrollEnd;
	gWorld.scroll = gArc.head->scrollRate ? z.x + z.w : gArc.scroll;
	gWorld.listDone = gArc.next >= gArc.head->spawnCount && gArc.nextObject >= gArc.head->spawnCount;
	tickSlots(s);
	if (gWorld.third)
		fetchLost(s);
	nextSpawn(s);
	nextObjects(s);
	actorsTick(s);
	if (gWorld.watching && !gArc.watching) { // (the players look for a lock only when told of one)
		gArc.watching = true;
		sceneBroadcast(s, NULL, MSG_CUTSCENE_LOCK, NULL);
	}
	if (gBossRush && gWorld.third && !gWorld.allClear) {
		if (gWorld.bosses > 0)
			gArc.bossIn = true;
		else if (gArc.bossIn && !(gArc.bossIn = false) && !nextBoss())
			gWorld.allClear = true;
	}
	if (gWorld.allClear && !gArc.cleared) {
		gArc.cleared = true;
		gArc.next = gArc.nextObject = gArc.head->spawnCount;
		if (gWorld.sequel)
			gArc.scroll = gArc.head->scrollEnd;
		clearSoldiers(s);
	}
#ifdef ARCADE_TEST
	extern void arcadeTestPlay(const Scene* s, SceneObject* const* enemies, int count, int next, int scroll);
	SceneObject* in[36 + ARC_LOOSE + 64];
	int count = 0;
	for (int g = 0; g < ARC_GROUPS; g++)
		for (int i = 0; i < kGroupSlots[g]; i++)
			if (!slotFree(gArc.slots[g][i]))
				in[count++] = gArc.slots[g][i];
	for (int i = 0; i < ARC_LOOSE; i++)
		if (!slotFree(gArc.loose[i]))
			in[count++] = gArc.loose[i];
	count += actorsTargets(in + count, 64);
	arcadeTestPlay(s, in, count, gArc.next, gArc.scroll);
#endif
	if (gArc.head->lastKind && !gArc.lastCame) { // (what brings the room's boss, at the end of it: 0x30402)
		if (gArc.next >= gArc.head->spawnCount && gArc.scroll >= gArc.head->scrollEnd)
			gArc.lastCame = arcNew(gArc.head->lastKind, 0, 0, 0, 0) != NULL;
		return;
	}
	if (gArc.exitCame) {
		if (actorsOf(gArc.head->exitKind))
			return;
	} else {
		if (!everyoneGone())
			return;
		gArc.exitCame = true;
		if (gArc.head->exitKind && arcNew(gArc.head->exitKind, 0, 0, 0, 0))
			return;
	}
	gArc.ended = true;
	findHero(s);
	if (!gArc.head->nextStage) // (the campaign's over: the score, and the players' poses)
		sceneBroadcast(s, NULL, MSG_LEVEL_COMPLETE, NULL);
	for (int i = 0; i < s->playerCount && gWorld.watching; i++) // (they've left: no poses)
		s->players[i]->shouldCelebrate = s->players[i]->shouldCelebrateWithVO = false;
	s->levelCompletionRequested = true;
	printf("arcade: area %d clear\n", gArc.head->area);
}
