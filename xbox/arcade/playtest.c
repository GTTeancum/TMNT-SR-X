// The test build (build_windows.py --playtest): it presses its own way through the menus to a bonus campaign, then walks
// and fights. With --local-coop too, stand-ins hold the other pads. Never in the game itself.
#ifdef ARCADE_TEST
#include <3ds.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arcade.h"
#include "enemy.h"
#include "player.h"
#include "save.h"
#include "testinput.h"
#undef hidKeysDown
#undef hidKeysHeld
#undef fopen // (the disc's own root, not the game data's)
unsigned long DbgPrint(const char* format, ...); // (the kernel's: xemu's serial log)
#define printf DbgPrint

#define ATTACK KEY_Y

typedef struct { const char* screen; int frame; u32 keys; } Step;
static const Step kSteps[] = {
	{ "title", 120, KEY_A },
	{ "mainmenu", 90, KEY_DOWN }, { "mainmenu", 120, KEY_A }, // Arcade
	{ "mainmenu", 150, KEY_A },                               // its tutorial, the first time
	{ "mainmenu", 300, KEY_DOWN }, // TMNT Arcade (or one more down: below)
	{ "mainmenu", 420, KEY_A },    // (long enough to be seen)
	{ "mainmenu", 540, KEY_A },    // Normal
};
#define SECOND_CAMPAIGN 360 // (the menu's frame for one more down, to Turtles in Time)
// (Boss Rush has no tutorial: its steps)
static const Step kRushSteps[] = {
	{ "title", 120, KEY_A },
	{ "mainmenu", 90, KEY_DOWN }, { "mainmenu", 110, KEY_DOWN }, { "mainmenu", 200, KEY_A },
	{ "mainmenu", 420, KEY_A }, { "mainmenu", 540, KEY_A },
};
static const char* gScreen = "";
static int gFrame;
static bool gPlaying;
typedef struct {
	u32   held, down;
	int   lane;   // (of five: another after each blow taken with nobody in, or a barrier would stop it for good)
	int   planks; // (once)
	float lastX;
	int   still, around; // (frames left of going round what's in the way)
	Vec3  before;        // (a standoff: everyone in it is told)
} Bot;
static Bot gBots[SCENE_MAX_PLAYERS]; // (by who plays, not by who's in)

// The disc's start.txt: "START=<stage> <campaign> <players> <hero> <colors>", with 0 for the campaign's first stage.
// campaign: 1 TMNT Arcade, 2 Turtles in Time, 3 The Manhattan Project; Boss Rush: 4 Shredder's Revenge, 5 to 7 those three.
// 0 players: one, who can be beaten. hero: so many down from the first; colors: so many sets back from his usual
static struct { int stage, campaign, players, hero, colors; } gStart = { -1, 1, 1, 0, 0 };
static void readStart(void)
{
	if (gStart.stage >= 0)
		return;
	char text[24] = "";
	FILE* f = fopen("D:\\start.txt", "r");
	if (f) {
		fread(text, 1, sizeof(text) - 1, f);
		fclose(f);
	}
	gStart.stage = 0;
	if (strncmp(text, "START=", 6))
		return;
	char* at = text + 6;
	gStart.stage = (int)strtol(at, &at, 10);
	gStart.campaign = (int)strtol(at, &at, 10);
	gStart.players = (int)strtol(at, &at, 10);
	gStart.hero = (int)strtol(at, &at, 10);
	gStart.colors = (int)strtol(at, &at, 10);
}

void testScreen(const char* name)
{
	gPlaying = false;
	if (strcmp(name, gScreen)) {
		printf("playtest: %s\n", name);
		gScreen = name;
		gFrame = 0;
		saveGet()->hasSeenHowToPlayArcade = 1; // (else a new save's first game is the How To Play)
	} else {
		gFrame++;
	}
}

u32 testKeysDown(void)
{
	if (gPlaying)
		return gBots[0].down;
	u32 keys = hidKeysDown();
	static int calls;
	if (!*gScreen) // (the logos and the opening video: skipped)
		return ++calls % 60 ? keys : keys | KEY_A;
	readStart();
	const bool rush = gStart.campaign >= 4;
	const Step* steps = rush ? kRushSteps : kSteps;
	for (size_t i = 0; i < (rush ? sizeof(kRushSteps) : sizeof(kSteps)) / sizeof(Step); i++)
		if (!strcmp(steps[i].screen, gScreen) && steps[i].frame == gFrame)
			keys |= steps[i].keys;
	if (!strcmp(gScreen, "mainmenu") && ((gFrame == SECOND_CAMPAIGN && gStart.campaign % 4 >= 2) || (gFrame == SECOND_CAMPAIGN - 15 && gStart.campaign % 4 == 3) ||
	                                     (gFrame == SECOND_CAMPAIGN - 30 && rush && gStart.campaign > 4)))
		keys |= KEY_DOWN;
	if (!strcmp(gScreen, "charselect")) { // (hero, colors, then on once everyone's ready)
		int hero = 150 + 20 * gStart.hero, colors = hero + 30 + 60 * gStart.colors;
		if (gFrame >= 150 && gFrame < hero && gFrame % 20 == 10)
			keys |= KEY_DOWN;
		if (gFrame > hero && gFrame < colors && (gFrame - hero) % 60 == 30) // (each long enough to be seen)
			keys |= KEY_LEFT;
		if (gFrame == hero || (gFrame > colors && gFrame % 60 == 30))
			keys |= KEY_A;
	}
	return keys;
}

u32 testKeysHeld(void) { return gPlaying ? gBots[0].held : hidKeysHeld() | testKeysDown(); }

#ifdef TMNX_LOCAL_COOP
#undef tmnxPadRead
// The other seats' pads: each joins, takes the next free hero (a press more for each one taken) and his colors; then they play
TmnxPadSample testPadRead(unsigned seat)
{
	readStart();
	if (seat >= (unsigned)gStart.players)
		return tmnxPadRead(seat);
	TmnxPadSample pad = tmnxPadRead(seat);
	pad.attached = true;
	if (!seat)
		return pad;
	pad.held = pad.down = 0;
	int frame = gFrame - 150 - (int)seat * 20;
	if (gPlaying) {
		pad.held = gBots[seat].held;
		pad.down = gBots[seat].down;
	} else if (!strcmp(gScreen, "charselect") && frame >= 0 && frame < 420 && frame % 60 == 0) {
		pad.held = pad.down = KEY_A;
	}
	return pad;
}
#endif

// The stage to start at (0: the campaign's first)
int arcadeTestStage(void)
{
	readStart();
	return gStart.stage;
}

// The level's over: its score seen, then A
void arcadeTestEnd(void)
{
	static int frame;
	memset(gBots, 0, sizeof(gBots));
	gBots[0].held = gBots[0].down = ++frame % 1200 ? 0 : KEY_A;
}

// Toward the nearest enemy and at it; with none in, on to the right
// Which way a slanting floor goes on, sideways of here: 1 down, -1 up, 0 neither or both
static int slants(const Scene* s, Vec3 at, bool right)
{
	enum { STEP = 28, WALL = 1000 };
	float x = at.x + (right ? STEP : -STEP);
	uint16_t flags;
	bool up = physicsHeightAt(s->map, x, at.y - STEP, &flags) < WALL, down = physicsHeightAt(s->map, x, at.y + STEP, &flags) < WALL;
	return down - up;
}

static void botPlay(Bot* b, const Scene* s, Player* p, SceneObject* const* enemies, int count, int frame)
{
	Vec3 at = p->c.obj.pos;
	static const float kLanes[5] = { 0, 148, 246, 170, 208 }; // (the edges first: the road's barriers leave those open)
	b->held = b->down = 0;
	if (p->c.hp < p->c.maxHP && !count && s->stageNumber != 29) // (not down the shaft)
		b->lane = (b->lane + 1) % 5;
	if (b != &gBots[3] && gStart.players) // (to see every area; the fourth can be beaten, to see that too)
		p->c.hp = p->c.maxHP;
	const SceneObject* near = NULL;
	for (int i = 0; i < count; i++)
		if (!near || fabsf(enemies[i]->pos.x - at.x) < fabsf(near->pos.x - at.x))
			near = enemies[i];
	float dx = near ? near->pos.x - at.x : 100, dy = near ? near->pos.y - at.y : b->lane ? kLanes[b->lane] - at.y : 0, dz = near ? near->pos.z - at.z : 0;
	if (fabsf(dx) > 40)
		b->held |= dx > 0 ? KEY_DRIGHT : KEY_DLEFT;
	if (fabsf(dy) > 6)
		b->held |= dy > 0 ? KEY_DDOWN : KEY_DUP;
	if (s->stageNumber == 42 && !near && b->planks < 150 && at.x > 762 && at.x < 786 && fabsf(at.y - 212) > 4) // (onto the planks over the hole)
		b->held = at.y > 212 ? KEY_DUP : KEY_DDOWN, b->planks++;
	b->still = fabsf(at.x - b->lastX) > 0.2f || (near && fabsf(dx) < 60 && fabsf(dy) < 12) ? 0 : b->still + 1;
	b->lastX = at.x;
	if (b->still > 6)
		b->around = 40;
	if (b->around > 0) { // (against a wall: along it, where the floor goes on)
		b->around--;
		int way = b->still < 90 && s->map ? slants(s, at, dx > 0) : 0;
		b->held = (b->held & ~(u32)(KEY_DUP | KEY_DDOWN)) | ((way ? way < 0 : b->still / 90 % 2) ? KEY_DUP : KEY_DDOWN);
		if (near && fabsf(dx) > 8)
			b->held |= dx > 0 ? KEY_DRIGHT : KEY_DLEFT;
	}
	if (s->stageNumber == 29 && !near && at.x > 1600 && at.x < 4300) // (the shaft runs down to the right all the way)
		b->held = KEY_DRIGHT | KEY_DDOWN;
	if (near && fabsf(dz) > 24 && fabsf(dx) < 60 && frame % 60 == 0) // (up there)
		b->held |= KEY_B, b->down |= KEY_B;
	if (near && fabsf(dx) < 60 && fabsf(dy) < 12 && frame % 12 == 0) // (a sword's reach)
		b->held |= ATTACK, b->down |= ATTACK;
}

void arcadeTestPlay(const Scene* s, SceneObject* const* enemies, int count, int next, int scroll)
{
	static int frame;
	static int guarded; // (Chrome Dome's fists, Super Shredder's clones: what this player can't get past)
	bool low = false;
	gPlaying = true;
	for (int i = 0; i < count; i++) { // (soldiers one blow each, or an area takes too long to see)
		Character* c = &((Enemy*)enemies[i])->c;
		if (enemyIsBoss((Enemy*)enemies[i])) { // (Shredder's Revenge's own: a short fight)
			c->hp = c->hp > 3 ? 3 : c->hp;
			if (c->hp > 0 && guarded > 60 * 60)
				enemyKill((Enemy*)enemies[i], (Scene*)s);
			low |= c->hp > 0;
		} else if (!c->obj.keepFromPoolRemoval && c->hp > 1)
			c->hp = 1;
	}
	guarded = low && guarded <= 60 * 60 ? guarded + 1 : 0;
	Bot* first = NULL;
	Vec3 at = { 0, 0, 0 };
	for (int i = 0; i < s->playerCount; i++) {
		Bot* b = &gBots[0];
#ifdef TMNX_LOCAL_COOP
		for (unsigned id = 1; id < s->localPlayerCount; id++)
			if (s->localPlayers[id] == s->players[i])
				b = &gBots[id];
#endif
		botPlay(b, s, s->players[i], enemies, count, frame);
		if (!first)
			first = b, at = s->players[i]->c.obj.pos;
	}
	bool stuck = first && frame % 300 == 0 && fabsf(first->before.x - at.x) + fabsf(first->before.y - at.y) < 8;
	if (first && frame % 300 == 0)
		first->before = at;
	if (frame % 300 == 0)
		for (int i = 0; i < count && (count <= 4 || stuck); i++) {
			const Enemy* e = (const Enemy*)enemies[i];
			if (e->c.obj.keepFromPoolRemoval)
				continue; // (one of the arcade's own)
			printf("  %s %d,%d,%d state %d hp %d target %d dest %d %d,%d ring %d pending %d\n", e->c.obj.name, (int)e->c.obj.pos.x, (int)e->c.obj.pos.y,
			       (int)e->c.obj.pos.z, e->c.state, (int)e->c.hp, e->target != NULL, e->hasSeekDestination, (int)e->seekDestination[0],
			       (int)e->seekDestination[1], e->slot != NULL, e->spawnState);
		}
	if (frame % 300 == 0 && count <= 4 && ARCADE_STAGE(s->stageNumber)) {
		extern void actorsList(void);
		actorsList();
	}
	if (frame % 300 == 0)
		printf("playtest: player %d,%d; %d enemies in; spawn %d; scroll %d; %d KB free\n", (int)at.x, (int)at.y, count, next, scroll,
		       (int)(linearSpaceFree() / 1024));
	for (int i = 0; i < s->playerCount && gStart.players != 1 && frame % 300 == 0; i++) {
		const Player* p = s->players[i];
		printf("  player %d of %d: %s %d,%d hp %d lives %d\n", i + 1, s->playerCount, p->pf ? p->pf->internalName : "", (int)p->c.obj.pos.x, (int)p->c.obj.pos.y,
		       (int)p->c.hp, p->lifeCount);
	}
	frame++;
}
#endif
