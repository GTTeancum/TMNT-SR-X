// Host check of the arcade campaign: each area played through by one to four players against a stand-in scene. The
// soldiers are beaten a while after they come in; the arcade's own objects and bosses run their own code, and are hit
// whenever a player stands by them. Usage: arcade-test <TMN3DS data> <stage> [frames between traces]
#include "arcade.c"

#include "projectile.h"
#include "tintedflash.h"

#define POOLS  40
#define BODIES 40
static const char* gRoot;
static Enemy gBodies[POOLS][BODIES];
static int gAge[POOLS][BODIES];
static char gNames[POOLS][ARC_NAME];
static Player gPlayers[4];
static int gSpawned, gBad, gHits, gHurts, gSounds, gCloned;
static float gCameraX;
static ObjectVT gObjVT;
static CharacterVT gCharVT;
static AnimSet gSet;
static TanmHeader gHeader = { .animCount = 0x7FFF };
static TanmAnim gAnims[0x7FFF];
static TanmFrame gFrame = { .duration = 0.1f };

void* dataReadFile(const char* rel, size_t* size)
{
	char path[512];
	snprintf(path, sizeof(path), "%s/%s", gRoot, rel);
	FILE* f = fopen(path, "rb");
	if (!f)
		return NULL;
	void* p = malloc(1 << 17);
	*size = fread(p, 1, 1 << 17, f);
	fclose(f);
	return p;
}

int scenePoolIndex(const Scene* s, const char* path)
{
	(void)s;
	for (int i = 0; i < POOLS; i++)
		if (!gNames[i][0] || !strcmp(gNames[i], path)) {
			snprintf(gNames[i], ARC_NAME, "%s", path);
			return i;
		}
	return -1;
}
static bool arcadeOwn(int pool) { return !strcmp(gNames[pool], "Arcade\\Actor") || !strncmp(gNames[pool], "Arcade\\Boss", 11); }
static int poolSize(int pool)
{
	const char* n = gNames[pool];
	return !strcmp(n, "Arcade\\Actor") ? 36 : !strcmp(n, "Arcade\\Boss0f") ? 3 : !strcmp(n, "Arcade\\Boss141") ? 8 : arcadeOwn(pool) ? 1 : BODIES;
}
static StageCamera gCamera;
static bool gHeld;
bool gBossRush;
void cameraSetBlock(StageCamera* c, const int zone[4], float a, float b) { (void)c; (void)zone; (void)a; (void)b; gHeld = true; }
float cameraFlatRatio(const StageCamera* c, float x, float y) { (void)c; (void)x; (void)y; return 0; }
void cameraClearBlock(StageCamera* c) { (void)c; gHeld = false; }
AutoScroll* sceneAutoScroll(const Scene* s) { (void)s; return NULL; }
Rect sceneScreenZone(const Scene* s) { (void)s; return (Rect){ (int)gCameraX, 0, 480, 270 }; }
SceneObject* sceneSpawnPooled(Scene* s, int pool, Vec3 pos)
{
	(void)s;
	for (int i = 0; pool >= 0 && i < poolSize(pool); i++) {
		Enemy* e = &gBodies[pool][i];
		if (!e->c.obj.disposed)
			continue;
		memset(e, 0, sizeof(*e));
		e->c.obj.kind = OBJ_ENEMY;
		e->c.obj.pos = pos;
		e->c.obj.vt = &gObjVT;
		e->c.cvt = &gCharVT;
		e->c.anim.set = &gSet;
		e->spawnState = SPAWN_WAITING_TO_SPAWN;
		gAge[pool][i] = 0;
		if (!arcadeOwn(pool))
			gSpawned++;
		return &e->c.obj;
	}
	return NULL;
}
void enemyForceSpawn(Enemy* e, Scene* s) { (void)s; e->spawnState = SPAWN_COMBAT; }
void enemyInitState(Enemy* e, Scene* s) { (void)s; e->spawnState = SPAWN_COMBAT; gCloned++; }
void enemyDespawn(Enemy* e, Scene* s) { (void)s; e->c.obj.disposed = true; }
int16_t physicsHeightAt(const CollisionMap* m, float x, float y, uint16_t* flags) { (void)m; (void)x; (void)y; *flags = 0; return 0; }

// ---- What the objects ask of the engine
const FlashAnim gFlashHurt;
const AudioHooks* gAudioHooks;
void scenePlaySound(Scene* s, const char* name) { (void)s; gSounds++; if (!name[0]) gBad++; }
void sceneCameraShake(Scene* s, float x, float y, float t) { (void)s; (void)x; (void)y; (void)t; }
void sceneInvalidate(Scene* s, SceneObject* o) { (void)s; (void)o; }
void sceneBroadcast(Scene* s, SceneObject* from, int message, const void* param)
{
	(void)from;
	(void)param;
	for (int i = 0; i < s->playerCount && message == MSG_CUTSCENE_LOCK; i++)
		s->players[i]->c.state = PLAYER_STATE_CUTSCENE;
}
void charSetBodyEnabled(Character* c, Scene* s, bool on) { (void)s; c->bodyEnabled = on; }
void charSetVisible(Character* c, bool on) { c->visible = on; }
void charSetVehicleType(Character* c, uint8_t type) { c->vehicleType = type; }
void palForget(const uint8_t* palette) { (void)palette; }
void charSetFlipped(Character* c, bool on) { c->obj.flipped = on; }
void charSyncBodyPosition(Character* c) { (void)c; }
void charPreTick(Character* c, Scene* s) { (void)c; (void)s; }
void charUpdateVisibility(Character* c, Scene* s) { (void)c; (void)s; }
void charStartNormalHit(Character* c, Scene* s, bool a) { (void)c; (void)s; (void)a; }
void charStopNormalHit(Character* c, bool a) { (void)c; (void)a; }
void charStartTintedFlash(Character* c, const FlashAnim* f, uint8_t type) { (void)c; (void)f; (void)type; }
void flashTick(TintedFlash* f, float dt) { (void)f; (void)dt; }
void playerCutscenePlayAnimation(Player* p, const char* anim) { (void)p; (void)anim; }
void playerIncreaseCombo(Player* p, bool np) { (void)p; (void)np; }
void playerIncrementScore(Player* p, int value) { p->score += value; }
void playerLinkMessages(Player* p) { (void)p; }
void playerSetClimbOutPosition(Player* p, Vec3 v) { p->climbOutPos = v; }
void playerAddStatusEffect(Player* p, int type, bool timed, float duration) { (void)p; (void)type; (void)timed; (void)duration; }
bool sceneRectCollidesWithPlayfield(const Scene* s, Rect r, uint16_t mask) { (void)s; (void)r; (void)mask; return false; }
DamageInfo damageInfoGenerate(const AttackStats* a, SceneObject* owner) { return (DamageInfo){ .valid = true, .attack = a, .owner = owner }; }
bool charApplyAttackDirect(Character* c, Scene* s, Vec3 from, const DamageInfo* d, int n)
{
	(void)n;
	if (c->invulnerabilityTimer > 0) // (just hit: down, and left alone)
		return false;
	c->invulnerabilityTimer = 90;
	c->obj.pos.x += from.x < c->obj.pos.x ? 60 : -60;
	(void)s;
	gHurts++;
	return d->valid;
}
int animFind(const AnimSet* set, const char* name) { (void)set; return (int)strlen(name); }
void animatorSetAnim(Animator* a, int anim) { a->anim = anim; }
void animatorTick(Animator* a, float dt) { (void)a; (void)dt; }
static bool standing(const Character* c) { (void)c; return false; }

// An object in two slots
static int twice(void)
{
	int n = 0;
	SceneObject** all = &gArc.slots[0][0];
	for (int i = 0; i < ARC_GROUPS * ARC_GROUP_MAX; i++)
		for (int j = 0; j < i; j++)
			n += !slotFree(all[i]) && all[i] == all[j];
	return n;
}

int main(int argc, char** argv)
{
	if (argc < 3)
		return 2;
	setvbuf(stdout, NULL, _IONBF, 0);
	gRoot = argv[1];
	int stage = atoi(argv[2]), trace = argc > 3 ? atoi(argv[3]) : 0, failed = 0;
	gBossRush = stage < 0; // (-22: stage 22, its boss only)
	stage = abs(stage);
	static Scene s;
	gSet.hdr = &gHeader;
	gSet.anims = gAnims;
	gSet.frames = &gFrame;
	for (int i = 0; i < 0x7FFF; i++)
		gAnims[i].frameCount = 1;
	gCharVT.isInStateKnockdown = gCharVT.canCurrentlyDoDamage = standing;
	float bossX = 0, bossY = 0;
	if (gBossRush && !arcadeHasBoss(stage)) {
		printf("no player(s): no boss\n");
		return 0;
	}
	bool placed = gBossRush && arcadeBossPlace(stage, &bossX, &bossY);
	for (int players = 1; players <= 4; players++) {
		memset(&s, 0, sizeof(s));
		memset(gPlayers, 0, sizeof(gPlayers));
		memset(gNames, 0, sizeof(gNames));
		for (int p = 0; p < POOLS; p++)
			for (int i = 0; i < BODIES; i++)
				gBodies[p][i].c.obj.disposed = true;
		gSpawned = gBad = gHits = gHurts = gCloned = 0;
		gCameraX = 0;
		s.difficulty = 1;
		s.camera = &gCamera;
		gHeld = false;
		s.playerCount = players;
		for (int i = 0; i < players; i++) {
			s.players[i] = &gPlayers[i];
			gPlayers[i].c.obj.kind = OBJ_PLAYER;
			gPlayers[i].c.obj.active = true;
			gPlayers[i].c.obj.pos = placed ? (Vec3){ bossX + 8.0f * i, bossY, 0 } : (Vec3){ 120 + 8.0f * i, 200, 0 };
			gPlayers[i].c.hp = gPlayers[i].c.maxHP = 100;
			gPlayers[i].c.cvt = &gCharVT;
			gPlayers[i].currentCutscene = arcadeCutsceneLock(&s); // (as the engine brings one in: before the level starts)
		}
		arcadeStart(&s, stage);
		if (!gArc.blob)
			return 1;
		for (int i = 0; i < players; i++)
			gBad += gPlayers[i].currentCutscene != NULL; // (still held by the last level's end)
		int frames = 0, end = gArc.head->scrollRate ? 480 : gArc.head->scrollEnd, most = 0;
		if (placed)
			gCameraX = fminf(fmaxf(bossX - 240, 0), (float)(end - 480));
		for (; frames < 60 * 900 && !s.levelCompletionRequested; frames++) {
			for (int p = 0; p < POOLS; p++)
				for (int i = 0; i < BODIES && gNames[p][0] && !arcadeOwn(p); i++)
					if (!gBodies[p][i].c.obj.disposed && gBodies[p][i].spawnState == SPAWN_COMBAT && ++gAge[p][i] > 240)
						gBodies[p][i].c.obj.disposed = true;
			SceneObject* targets[64];
			int n = actorsTargets(targets, 64), in = arcSoldiersIn();
			most = in > most ? in : most;
			for (int i = 0; i < players && !gWorld.watching; i++) { // (each to the nearest thing to hit, else on)
				Vec3* at = &gPlayers[i].c.obj.pos;
				gPlayers[i].c.invulnerabilityTimer -= 1;
				SceneObject* near = NULL;
				for (int k = 0; k < n; k++)
					if (targets[k]->pos.x > gCameraX && targets[k]->pos.x < gCameraX + 480 &&
					    (!near || fabsf(targets[k]->pos.x - at->x) < fabsf(near->pos.x - at->x)))
						near = targets[k];
				if (!near && actorsBosses() && gPlayers[i].c.invulnerabilityTimer > 0 && at->x > (float)end - 160) { // (in the last corner with a boss who can't be hit: out of it)
					at->x -= 1.5f;
				} else if (near) {
					float dx = near->pos.x - at->x, dy = near->pos.y - at->y;
					at->x += fabsf(dx) > 46 ? dx > 0 ? 1.5f : -1.5f : 0;
					at->y += fabsf(dy) > 2 ? dy > 0 ? 1.5f : -1.5f : 0;
					if (fabsf(dx) < 52 && fabsf(dy) < 10 && frames % 20 == i * 5) {
						DamageInfo d = { .valid = true, .damage = frames % 80 < 20 ? 3 : 1, .owner = &gPlayers[i].c.obj };
						Character* c = &((Enemy*)near)->c;
						gHits += c->cvt->hurt(c, &s, &d);
					}
				} else if (in < 6) {
					at->x += 1.5f;
					float lane = (float)gArc.head->floorBase - 64;
					at->y += at->y < lane - 2 ? 1.5f : at->y > lane + 2 ? -1.5f : 0;
				}
				at->x = fminf(fmaxf(at->x, gCameraX + 16), fminf(gCameraX + 464, (float)end - 24));
			}
			if (!gHeld)
				gCameraX = fminf(fmaxf(gPlayers[0].c.obj.pos.x - 240, gCameraX), (float)(end - 480));
			gCamera.x = gCameraX;
			arcadeTick(&s, 1 / 60.0f);
			gCameraX = gCamera.x; // (the platform down the shaft takes it along)
			gBad += twice();
			if (trace && frames % trace == 0) {
				printf("  %d s: x %d, scroll %d, next %d/%d of %d, soldiers %d, counted %d, bosses %d:", frames / 60, (int)gPlayers[0].c.obj.pos.x,
				       gArc.scroll, gArc.next, gArc.nextObject, gArc.head->spawnCount, in, gWorld.enemies, actorsBosses());
				extern void actorsList(void);
				actorsList();
			}
		}
		bool ok = s.levelCompletionRequested && !gBad && !gArc.gaveUp;
		printf("%d player(s): %d soldiers (%d out of something), %d at most; %d blows struck, %d taken; clear after %d s: %s%s\n", players, gSpawned,
		       gCloned, most, gHits, gHurts, frames / 60, ok ? "ok" : "FAILED", gArc.gaveUp ? " (someone lost)" : "");
		failed += !ok;
	}
	arcadeStop();
	return failed != 0;
}
