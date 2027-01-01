// Boss Rush: see bossrush.h. Shredder's Revenge's bosses each come in a camera block of their own (a room can have one
// too), the last of its blocks with a boss among its waves: every other block is taken out. The arcade campaigns' come
// off their enemy lists (arcade.c).
#include "bossrush.h"

#include <math.h>
#include <string.h>

#include "arcade.h"
#include "autoscroll.h"
#include "camblock.h"
#include "enemy.h"
#include "physics.h"
#include "player.h"

#define LAST_STAGE  16  // Shredder's Revenge's own
#define BLOCK_START 200 // how far into the boss's block they start: far enough for the camera to have reached it
#define WALL        1000
#define MAX_BLOCKS  64
#define MAX_ROOMS   4

bool gBossRush;

static struct {
	int       room;                   // the first with a boss
	bool      placed[MAX_ROOMS];      // whether the players start at the boss's
	Scene*    scrolling;              // the one whose blocks come in a sequence, and those before the boss's
	CamBlock* before[SEQUENCER_MAX_BLOCKS];
	int       beforeCount;
	Scene*    scenes;
} gRush;

int bossRushNext(int stage)
{
	if (!ARCADE_STAGE(stage))
		return stage < LAST_STAGE ? stage + 1 : 0;
	do
		stage = arcadeNextStage(stage);
	while (stage && !arcadeHasBoss(stage));
	return stage;
}

int bossRushFirst(void)
{
#ifdef ARCADE_TEST
	extern int arcadeTestStage(void);
	if (arcadeTestStage())
		return arcadeTestStage();
#endif
	int first = gArcadeCampaign ? arcadeFirstStage(gArcadeCampaign) : 1;
	return !gArcadeCampaign || arcadeHasBoss(first) ? first : bossRushNext(first);
}

// A block's wave objects, one after another (NULL past the last)
static SceneObject* waveObject(const Scene* s, const CamBlock* b, int* wave, int* at)
{
	for (; *wave < b->data->waveCount; ++*wave, *at = 0) {
		int group = b->waves[*wave].group;
		if (group < 0 || group >= b->groups->groupCount)
			continue;
		const LvlGroup* g = &b->groups->groups[group];
		while (*at < g->memberCount) {
			SceneObject* o = sceneLevelObject(s, b->groups->members[g->firstMember + (*at)++]);
			if (o)
				return o;
		}
	}
	return NULL;
}

static bool hasBoss(const Scene* s, const CamBlock* b)
{
	int wave = 0, at = 0;
	for (SceneObject* o; (o = waveObject(s, b, &wave, &at));)
		if (o->kind == OBJ_ENEMY && enemyIsBoss((const Enemy*)o))
			return true;
	return false;
}

static bool hasObject(const Scene* s, const CamBlock* b, const SceneObject* what)
{
	int wave = 0, at = 0;
	for (SceneObject* o; (o = waveObject(s, b, &wave, &at));)
		if (o == what)
			return true;
	return false;
}

// The floor nearest to a depth, neither wall nor pit
static Vec3 floorNear(const Scene* s, float x, float y)
{
	for (int d = 0; s->map && d < 400; d += 4)
		for (int way = 1; way >= -1; way -= 2) {
			uint16_t flags;
			float at = y + (float)(way * d), h = physicsHeightAt(s->map, x, at, &flags);
			if (h >= 0 && h < WALL && physicsHeightAt(s->map, x, at - 8, &flags) == h && physicsHeightAt(s->map, x, at + 8, &flags) == h)
				return (Vec3){ x, at, h };
		}
	return (Vec3){ x, y, 0 };
}

static void placePlayers(Scene* s, int room, float x, float y)
{
	static const float kOffsets[SCENE_MAX_PLAYERS][2] = { { 0, 0 }, { -40, -16 }, { -40, 16 }, { -80, 0 } };
	s->spawnPointCount = 0;
	Vec3 first = floorNear(s, x, y);
	for (int i = 0; i < SCENE_MAX_PLAYERS; i++)
		sceneAddSpawnPoint(s, i, floorNear(s, x + kOffsets[i][0], first.y + kOffsets[i][1]));
	gRush.placed[room] = true;
}

static void setupRoom(Scene* s, int room)
{
	CamBlock* blocks[MAX_BLOCKS];
	int count = 0;
	Sequencer* q = NULL;
	for (int i = 0; i < s->objectCount; i++) {
		if (s->objects[i]->kind == OBJ_SEQUENCER)
			q = (Sequencer*)s->objects[i];
		else if (s->objects[i]->kind == OBJ_CAMBLOCK && count < MAX_BLOCKS)
			blocks[count++] = (CamBlock*)s->objects[i];
	}
	CamBlock* boss = NULL;
	for (int i = 0; q && i < q->blockCount; i++)
		if (hasBoss(s, q->blocks[i]))
			boss = q->blocks[i];
	for (int i = 0; !q && i < count; i++)
		if (hasBoss(s, blocks[i]) && (!boss || blocks[i]->data->pathPosRatio > boss->data->pathPosRatio))
			boss = blocks[i];
	if (boss && gRush.room < 0)
		gRush.room = room;
	for (int i = 0; i < count; i++)
		if (blocks[i] != boss) { // (none of its waves ever in)
			blocks[i]->debugDisabled = true;
			blocks[i]->obj.startActive = false;
		}
	if (count < 2 && boss)
		return; // (nothing but him in there: as it is, his way in and theirs)
	for (int i = 0; i < s->objectCount; i++) // (the ways in to where the level starts)
		if (s->objects[i]->kind == OBJ_CUTSCENE && s->objects[i]->startActive && !(boss && hasObject(s, boss, s->objects[i])))
			s->objects[i]->startActive = false;
	if (!boss)
		return;
	if (q) { // (where they start is where he comes)
		gRush.scrolling = s;
		gRush.beforeCount = 0;
		while (q->blocks[gRush.beforeCount] != boss)
			gRush.before[gRush.beforeCount] = q->blocks[gRush.beforeCount], gRush.beforeCount++;
		boss->obj.initialPos = boss->obj.pos = q->blocks[0]->obj.initialPos;
		q->blocks[0] = boss;
		q->blockCount = 1;
	} else {
		const Rect z = boss->data->zone;
		placePlayers(s, room, boss->obj.pos.x + (float)(z.x + BLOCK_START), boss->obj.pos.y + (float)(z.y + z.h - 60));
	}
}

void bossRushSetup(Scene* scenes, int rooms)
{
	memset(&gRush, 0, sizeof(gRush));
	if (!gBossRush || !scenes[0].stageNumber) // (the How To Play's)
		return;
	gRush.scenes = scenes;
	float x, y;
	if (ARCADE_STAGE(scenes[0].stageNumber)) {
		if (arcadeBossPlace(scenes[0].stageNumber, &x, &y))
			placePlayers(&scenes[0], 0, x, y);
		return;
	}
	gRush.room = -1;
	for (int r = 0; r < rooms && r < MAX_ROOMS; r++)
		setupRoom(&scenes[r], r);
	if (gRush.room < 0)
		gRush.room = 0;
}

void bossRushSpawn(Scene* s, struct Player* p)
{
	if (!gBossRush || s != gRush.scenes)
		return;
	if (gRush.placed[0])
		playerSpawn(p, s->spawnPoints[0].x, s->spawnPoints[0].y, s->spawnPoints[0].z, false);
	if (!ARCADE_STAGE(s->stageNumber)) { // (the scene's own spawner tells the level of who comes in: its vehicles)
		arcadeLinkPlayers(s);
		sceneBroadcast(s, NULL, MSG_PLAYER_SPAWNED, p);
	}
}

void bossRushStart(StageRooms* st, Scene* s)
{
	if (!gBossRush)
		return;
	bossRushEnter(s);
	if (gRush.room <= 0)
		return;
	static const uint8_t kBlack[4] = { 0, 0, 0, 255 };
	sceneFaderStart(s, 0, kBlack);
	s->switchingScene = true;
	st->nextRoom = gRush.room;
	st->nextEntrance = NULL;
	st->nextWaitingForFadeOut = false;
	st->nextDelayTimer = 0;
}

void bossRushEnter(Scene* s)
{
	if (!gBossRush || s != gRush.scrolling)
		return;
	for (int i = 0; i < gRush.beforeCount; i++) {
		int wave = 0, at = 0;
		for (SceneObject* o; (o = waveObject(s, gRush.before[i], &wave, &at));)
			if (o->kind == OBJ_ARRANGEMENT)
				arrangementApply((Arrangement*)o, s);
	}
	memset(&s->foregroundOverlay, 0, sizeof(s->foregroundOverlay)); // (not their flashes)
	AutoScroll* a = sceneAutoScroll(s);
	if (a && gRush.beforeCount)
		a->speed = a->maxSpeed;
	gRush.scrolling = NULL; // (once)
}
