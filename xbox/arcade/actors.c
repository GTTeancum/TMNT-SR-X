// The arcade's objects: their list, their animations, who hits whom, and the engine bodies that show them.
#include "actors.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "camera.h"
#include "fx.h"
#include "projectile.h"
#include "tintedflash.h"

ArcWorld gWorld;

#define PUPPETS     36
#define BOSS_KINDS  8
#define BACK_LAYER  "BG/Background 05"
static struct {
	Arc             all[ARC_OBJECTS];
	uint32_t        serial, seed;
	const uint32_t* keys;   // pairs: key, first step (sorted)
	int             keyCount;
	const ArcStep*  steps;
	Enemy*          puppets[PUPPETS];
	int             puppetCount;
	Enemy*          bossPuppets[BOSS_KINDS];
	uint16_t        bossKinds[BOSS_KINDS];
	ObjectVT        objVT;
	CharacterVT     charVT;
	AttackStats     attacks[4]; // light, knocking down; the same with fire
	AttackStats     hole;
	bool            ready;
} gActors;

int arcRandom(int n)
{
	gActors.seed = gActors.seed * 1103515245u + 12345u;
	return n > 0 ? (int)((gActors.seed >> 16) % (uint32_t)n) : 0;
}

// ---- Players and places

// Where the arcade's screen, 320 wide, is in this one: its middle, but flush with it at the level's ends
static int viewLeft(void)
{
	enum { NEAR_END = 160 };
	Rect z = sceneScreenZone(gWorld.scene);
	int spare = z.w - 320, after = gWorld.scrollEnd - z.w - z.x;
	if (gWorld.scrollEnd < z.w + 2 * NEAR_END || (z.x >= NEAR_END && after >= NEAR_END))
		return z.x + spare / 2;
	if (z.x < NEAR_END)
		return z.x + (z.x > 0 ? spare * z.x / (2 * NEAR_END) : 0);
	return z.x + spare - (after > 0 ? spare * after / (2 * NEAR_END) : 0);
}
int  screenX(const Arc* o) { return (o->x >> 8) - viewLeft() + (gWorld.sequel ? 0x100 : 0x60); }
bool onStage(const Arc* o) { int x = screenX(o); return x >= 0x70 && x < 0x190; }
bool playerIn(const Player* p) { return p && p->c.obj.active && !charIsDead(&p->c) && !p->isKOAtRest; }
bool playerDown(const Player* p) { return charIsDead(&p->c) || p->c.cvt->isInStateKnockdown(&p->c); }
int  playerX(const Player* p) { return (int)p->c.obj.pos.x; }
int  playerY(const Player* p) { return gWorld.floorBase - (int)p->c.obj.pos.y; }
int  playerZ(const Player* p) { return (int)p->c.obj.pos.z; }

Player* nearestPlayer(const Arc* o)
{
	Player* best = NULL;
	int most = 0;
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		Player* p = gWorld.scene->players[i];
		if (!playerIn(p))
			continue;
		int d = abs(playerX(p) - (o->x >> 8)) + abs(playerY(p) - (o->y >> 8));
		if (!best || d < most) {
			best = p;
			most = d;
		}
	}
	return best ? best : gWorld.scene->players[0];
}

// 11dfa: any of those standing
Player* randomPlayer(void)
{
	Player* up[SCENE_MAX_PLAYERS];
	int n = 0;
	for (int i = 0; i < gWorld.scene->playerCount; i++)
		if (playerIn(gWorld.scene->players[i]) && !playerDown(gWorld.scene->players[i]))
			up[n++] = gWorld.scene->players[i];
	return n ? up[arcRandom(n)] : NULL;
}

void distTo(Arc* o, const Player* p)
{
	int dx = playerX(p) - (o->x >> 8), dy = playerY(p) - (o->y >> 8);
	o->distX = abs(dx);
	o->distY = abs(dy);
	o->dir = (int)floorf(atan2f((float)-dy, (float)dx) * (128 / 3.14159265f) + 0.5f) & 0xFF;
}

void aim(Arc* o, const Player* p, int speed)
{
	float dx = (float)(playerX(p) - (o->x >> 8)), dy = (float)(playerY(p) - (o->y >> 8)), d = hypotf(dx, dy);
	o->vx = d > 0 ? (int)((float)speed * dx / d) : 0;
	o->vy = d > 0 ? (int)((float)speed * dy / d) : 0;
}

void sound(const char* name) { scenePlaySound(gWorld.scene, name); }
void shake(float amount) { sceneCameraShake(gWorld.scene, 0, amount, 0.25f); }

// ---- The list

Arc* arcNew(int kind, int param, int x, int y, int z)
{
	for (int i = 0; i < ARC_OBJECTS; i++) {
		Arc* o = &gActors.all[i];
		if (o->flags)
			continue;
		memset(o, 0, sizeof(*o));
		*o = (Arc){ .flags = AF_USED, .kind = (uint16_t)kind, .param = (uint8_t)param, .x = x, .y = y, .z = z, .depthW = 4,
			        .step = -1, .first = -1, .serial = ++gActors.serial, .fresh = true };
		return o;
	}
	return NULL;
}

Arc* arcChild(const Arc* o, int kind, int param, int dx, int dy, int dz)
{
	Arc* c = arcNew(kind, param, o->x + (isRight(o) ? -dx : dx) * 256, o->y + dy * 256, o->z + dz * 256);
	if (c) {
		right(c, isRight(o));
		c->parent = (Arc*)o;
		c->parentSerial = o->serial;
	}
	return c;
}

Arc* arcFind(int kind)
{
	for (int i = 0; i < ARC_OBJECTS; i++)
		if (gActors.all[i].flags && gActors.all[i].kind == kind)
			return &gActors.all[i];
	return NULL;
}

Arc* arcParent(const Arc* o) { return o->parent && o->parent->flags && o->parent->serial == o->parentSerial ? o->parent : NULL; }

static void letGo(Arc* o)
{
	if (!o->puppet)
		return;
	o->puppet->c.visible = false;
	charSetBodyEnabled(&o->puppet->c, gWorld.scene, false);
	o->puppet->c.obj.active = false;
	sceneInvalidate(gWorld.scene, &o->puppet->c.obj);
	o->puppet = NULL;
}

void arcDelete(Arc* o)
{
	letGo(o);
	o->flags = 0;
}

// (as Enemy.RewardPlayerKO has it)
void arcBeaten(Arc* o, int score)
{
	if (o->beaten)
		return;
	o->beaten = true;
	if (o->hitBy)
		o->hitBy->enemiesDefeated++;
	if (o->boss) {
		for (int i = 0; score && i < gWorld.scene->playerCount; i++)
			playerIncrementScore(gWorld.scene->players[i], score);
	} else if (o->hitBy) {
		playerIncrementScore(o->hitBy, score);
	}
}

void leave(Arc* o)
{
	if (gWorld.enemies > 0)
		gWorld.enemies--;
	arcDelete(o);
}

void deleteIfGone(Arc* o)
{
	if (o->flags & AF_GONE)
		arcDelete(o);
}

bool arcSoldier(int kind, int x, int y, int z)
{
	return arcSpawnSoldier(gWorld.scene, kind, (float)x / 256, (float)gWorld.floorBase - (float)y / 256, (float)z / 256, false) != NULL;
}

bool arcDropSoldier(int kind, int x, int y, int z)
{
	return arcSpawnSoldier(gWorld.scene, kind, (float)x / 256, (float)gWorld.floorBase - (float)y / 256, (float)z / 256, true) != NULL;
}

void arcBecomeSoldier(Arc* o, int kind)
{
	arcSoldier(kind, o->x, o->y, o->z);
	arcDelete(o);
}

// ---- Animations

void arcAnim(Arc* o, uint32_t key)
{
	int lo = 0, hi = gActors.keyCount;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (gActors.keys[2 * mid] < key)
			lo = mid + 1;
		else
			hi = mid;
	}
	o->anim = key;
	if (lo >= gActors.keyCount || gActors.keys[2 * lo] != key) {
		printf("arcade: no animation %lx for kind %02x\n", (unsigned long)key, o->kind);
		o->step = o->first = -1;
		o->animT = 1; // (one frame of nothing: what waits for its end goes on)
		return;
	}
	o->first = o->step = (int16_t)gActors.keys[2 * lo + 1];
	int time = gActors.steps[o->step].time; // (0: one still figure)
	o->animT = (uint8_t)(time ? time + o->animSpeed : 0);
}

static void tickAnim(Arc* o)
{
	if (o->step < 0) {
		o->animT = 0;
		return;
	}
	if (!o->animT || --o->animT)
		return;
	const ArcStep* next = &gActors.steps[o->step + 1];
	if (!next->time) {
		if (next->next < 0)
			return; // (the end: its last step stays on show)
		o->step = next->next;
	} else {
		o->step++;
	}
	o->animT = (uint8_t)(gActors.steps[o->step].time + o->animSpeed);
}

// ---- Moving

void moveFlat(Arc* o) { o->x += o->vx; o->y += o->vy; }
void moveAll(Arc* o) { moveFlat(o); o->z += o->vz; }

bool landed(Arc* o)
{
	if (o->z > o->floor * 256 || (o->vz > 0 && o->z >= o->floor * 256))
		return false;
	o->z = o->floor * 256;
	return true;
}

void startKnock(Arc* o, int vx, int vz)
{
	o->vx = isRight(o) ? -vx : vx;
	o->vy = 0;
	o->vz = vz;
}

void slowDown(Arc* o, int dx, int dz, int minZ)
{
	if (o->vx > 0)
		o->vx = o->vx > dx ? o->vx - dx : 0;
	else if (o->vx < 0)
		o->vx = -o->vx > dx ? o->vx + dx : 0;
	o->vz = o->vz + dz < minZ ? minZ : o->vz + dz;
}

void explodeAt(const Arc* o, int dx, int dz)
{
	Arc* e = arcNew(0x32, 0, o->x + dx, o->y - (o->depthW + 2) * 256, o->z + dz);
	if (e)
		sound("Object_Explosion_01");
}

// ---- Hits

void setHurt(Arc* o, int react, int life, int stun, int dmgA, int dmgB, int depthW)
{
	o->react = (uint8_t)react;
	o->life = life;
	o->stun = stun;
	o->dmgA = dmgA;
	o->dmgB = dmgB;
	o->depthW = depthW;
	o->damage.valid = false;
}

void startAttack(Arc* o, int react, int dmgA, int dmgB)
{
	right(o, o->dir < 0x40 || o->dir >= 0xC0);
	o->react = (uint8_t)react;
	o->dmgA = dmgA;
	o->dmgB = dmgB;
	o->damage.valid = false; // (a new one: whoever it hit before can be hit again)
}

static void findPuppet(Arc* o);
static void makeAttacks(void)
{
	for (int i = 0; i < 4; i++) {
		AttackStats* a = &gActors.attacks[i];
		memset(a, 0, sizeof(*a));
		a->cls = ATTACK_CLASS_ENEMY;
		a->hurtDuration = 0.37f;
		a->freezeDuration = 0.1f;
		a->pushbackImpulse = (Impulse){ .speed = 100, .deceleration = 600 };
		a->damageType = i & 2 ? DAMAGE_BURN : DAMAGE_NORMAL;
		a->canBeBlocked = !(i & 2);
		a->hitDirectionType = HIT_DIR_RELATIVE_TO_PIVOT;
		a->knockdownGroundBounceFactor = 1;
		if ((a->isKnockdown = i & 1)) {
			a->knockdownHorizontalImpulse = (Impulse){ .speed = 200 };
			a->knockdownVerticalImpulse = (Impulse){ .speed = 200 };
		}
	}
}

bool arcSwallow(Arc* o, Player* p)
{
	AttackStats* a = &gActors.hole;
	*a = (AttackStats){ .cls = ATTACK_CLASS_ENEMY, .damageType = DAMAGE_HOLE, .damage = 2, .hitDirectionType = HIT_DIR_RELATIVE_TO_PIVOT };
	if (!o->puppet)
		findPuppet(o);
	if (!o->puppet)
		return false;
	Vec3 at = { (float)(o->x >> 8), (float)(gWorld.floorBase - (o->y >> 8)), 0 };
	DamageInfo d = damageInfoGenerate(a, &o->puppet->c.obj);
	if (!charApplyAttackDirect(&p->c, gWorld.scene, at, &d, -1))
		return false;
	for (int way = p->c.obj.flipped ? 64 : -64, i = 0; i < 2; i++, way = -way) { // (behind him, or on the other side)
		BodyBox b = p->c.box;
		if (sceneRectCollidesWithPlayfield(gWorld.scene, (Rect){ b.x + (int)at.x + way, b.y + (int)at.y, b.w, b.h }, 0x0083))
			continue;
		playerSetClimbOutPosition(p, (Vec3){ at.x + (float)way, at.y, 0 });
		break;
	}
	p->climbOutRepositionDelay = 0.1f;
	return true;
}

enum { PLAYER_HALF_W = 12, PLAYER_H = 50, PLAYER_DEPTH = 4, FIRE_AGAIN = 60 };

static void hitPlayers(Arc* o)
{
	if ((o->flags & (AF_ATTACKS | AF_SHOWN)) != (AF_ATTACKS | AF_SHOWN) || o->step < 0 || !o->puppet)
		return;
	const ArcStep* a = &gActors.steps[o->step];
	if (!a->attackH)
		return;
	int x = (o->x >> 8) + (isRight(o) ? -a->attackX : a->attackX), z = (o->z >> 8) + a->attackZ;
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		Player* p = gWorld.scene->players[i];
		if (!playerIn(p) || abs(playerY(p) - (o->y >> 8)) > a->attackDepth + PLAYER_DEPTH ||
		    abs(playerX(p) - x) > a->attackW + PLAYER_HALF_W || playerZ(p) > z + a->attackH || playerZ(p) + PLAYER_H < z)
			continue;
		int strength = o->dmgA >= 10 ? 6 : o->dmgB > 1 ? 2 : 1;
		if (!o->damage.valid) {
			bool down = (o->react & 7) == REACT_KNOCKDOWN || o->dmgB >= 3;
			AttackStats* stats = &gActors.attacks[(down ? 1 : 0) | (o->fire ? 2 : 0)];
			stats->damage = strength;
			o->damage = damageInfoGenerate(stats, &o->puppet->c.obj);
		}
		o->damage.damage = strength;
		if (charApplyAttackDirect(&p->c, gWorld.scene, o->puppet->c.obj.pos, &o->damage, -1))
			on(o, AF_HAS_HIT);
	}
}

static Arc* arcOf(const Character* c)
{
	for (int i = 0; i < ARC_OBJECTS; i++)
		if (gActors.all[i].flags && gActors.all[i].puppet && &gActors.all[i].puppet->c == c)
			return &gActors.all[i];
	return NULL;
}

// A player's blow: what the arcade takes off for one, and its reaction to it next frame
static bool puppetHurt(Character* c, Scene* s, const DamageInfo* d)
{
	(void)s;
	Arc* o = arcOf(c);
	if (!o || !(o->flags & AF_HURTABLE) || !d || !d->valid)
		return false;
	int amount = (int)d->damage;
	bool strong = amount > 1 || d->isKnockdown;
	// (0x472E6, with the turtles' own strengths, 0x1D592: 2 off the standing half for a blow, 7 for a strong one, and
	// 3 off the life once that's out)
	o->stun -= strong ? 7 : 2;
#ifdef ARCADE_TEST
	if (o->boss) // (its player's no good: every blow takes a boss down, to see all of the fight)
		o->stun = 0;
#endif
	if (o->stun <= 0) {
		o->stun = 0;
		o->life = o->life > 3 ? o->life - 3 : 0;
	}
	float from = d->owner ? d->owner->pos.x : c->obj.pos.x;
	o->gotReact = (uint8_t)((strong ? REACT_KNOCKDOWN : 0) | (from < c->obj.pos.x ? 0x80 : 0)); // (0x80: pushed right)
	o->st = 4;
	o->sub = 0;
	extern void playerIncreaseCombo(Player* p, bool increaseNP);
	const SceneObject* by = d->owner;
	if (by && by->kind == OBJ_PROJECTILE)
		by = ((const Projectile*)by)->owner;
	o->hitBy = by && by->kind == OBJ_PLAYER ? (Player*)by : NULL;
	if (o->hitBy)
		playerIncreaseCombo((Player*)by, !(d->attack && d->attack->cls == ATTACK_CLASS_PLAYER && d->attack->isUsingNinjaPower));
	return true;
}

static void puppetResult(Character* c, Scene* s, const AttackResult* r, bool local)
{
	(void)local;
	if (r->result == RESULT_UNAFFECTED)
		return;
	charStartNormalHit(c, s, true);
	charStopNormalHit(c, true);
	Arc* o = arcOf(c);
	if (o)
		o->flash = 1;
}

// ---- Puppets

static bool never(const Character* c) { (void)c; return false; }
static bool pass(Character* c, SceneObject* other) { (void)c; (void)other; return false; }
static void noState(Character* c, Scene* s, uint8_t state, int step, float dt) { (void)c; (void)s; (void)state; (void)step; (void)dt; }

static void puppetPreTick(SceneObject* o, Scene* s) { charPreTick((Character*)o, s); }

static void place(Enemy* e, const Arc* o)
{
	Character* c = &e->c;
	c->obj.pos = (Vec3){ (float)o->x / 256, (float)gWorld.floorBase - (float)o->y / 256, (float)o->z / 256 };
	c->speed = c->accel = c->maxSpeed = (Vec3){ 0, 0, 0 };
	charSyncBodyPosition(c);
	c->obj.pos = (Vec3){ (float)o->x / 256, (float)gWorld.floorBase - (float)o->y / 256, (float)o->z / 256 };
}

static void puppetTick(SceneObject* so, Scene* s, float dt)
{
	(void)s;
	Character* c = (Character*)so;
	Arc* o = arcOf(c);
	flashTick(&c->flash, dt);
	c->shadowAnimTime += dt;
	for (int i = 0; i < c->hitCount; i++)
		if (c->hits[i].multi && c->hits[i].multiHitTimer > 0)
			c->hits[i].multiHitTimer -= dt;
	if (o && o->ownSet)
		animatorTick(&c->anim, dt);
}

static void puppetPostTick(SceneObject* so, Scene* s, float dt)
{
	(void)s;
	(void)dt;
	Arc* o = arcOf((Character*)so);
	if (o)
		place((Enemy*)so, o); // (wherever the engine's own movement left it)
}

static void puppetVisibility(SceneObject* o, Scene* s) { charUpdateVisibility((Character*)o, s); }

static Enemy* takePuppet(Scene* s, int pool)
{
	SceneObject* so = pool >= 0 ? sceneSpawnPooled(s, pool, (Vec3){ -1000, -1000, 0 }) : NULL;
	if (!so)
		return NULL;
	Enemy* e = (Enemy*)so;
	if (!gActors.ready) {
		gActors.objVT = *so->vt;
		gActors.objVT.preTick = puppetPreTick;
		gActors.objVT.tick = puppetTick;
		gActors.objVT.postTick = puppetPostTick;
		gActors.objVT.updateVisibility = puppetVisibility;
		gActors.objVT.message = NULL;
		gActors.objVT.loseFocus = gActors.objVT.regainFocus = NULL;
		gActors.charVT = *e->c.cvt;
		gActors.charVT.runState = noState;
		gActors.charVT.processAttackResult = puppetResult;
		gActors.charVT.hurt = puppetHurt;
		gActors.charVT.onCollision = pass;
		gActors.charVT.canCurrentlyBeGrabbed = never;
		gActors.charVT.canBeFrozen = never;
		gActors.charVT.canWallSplat = never;
		gActors.charVT.isInStateKO = never;
		gActors.charVT.isInStateKnockdown = never;
		gActors.charVT.isInStateHurt = never;
		gActors.charVT.canCurrentlyDoDamage = never;
		gActors.charVT.isArmoredExtra = NULL;
		gActors.charVT.ignoresAttacker = NULL;
		gActors.charVT.blocksAttack = NULL;
		gActors.charVT.adjustPosition = NULL;
		gActors.charVT.hpChanged = NULL;
		gActors.charVT.visibilityZone = NULL;
		gActors.ready = true;
	}
	so->vt = &gActors.objVT;
	so->keepFromPoolRemoval = true;
	e->c.cvt = &gActors.charVT;
	e->c.obj.active = false;
	e->c.visible = false;
	charSetBodyEnabled(&e->c, s, false);
	return e;
}

static const char* layerOf(const Arc* o) { return o->front ? "Foreground" : o->back ? BACK_LAYER : NULL; }

// A body of Shredder's Revenge's free for it, if it has a look there now
static Enemy* bossPuppet(const Arc* o)
{
	int kind = o->kind >= ARC_THIRD ? arcThirdBody(o->kind) : o->kind;
	for (int i = 0; i < BOSS_KINDS && arcBossSprite(o); i++)
		if (gActors.bossPuppets[i] && gActors.bossKinds[i] == kind && !arcOf(&gActors.bossPuppets[i]->c))
			return gActors.bossPuppets[i];
	return NULL;
}

static void findPuppet(Arc* o)
{
	Enemy* e = bossPuppet(o); // (without one, it looks as it did)
	o->ownSet = e != NULL;
	for (int i = 0; i < gActors.puppetCount && !e; i++)
		if (!arcOf(&gActors.puppets[i]->c))
			e = gActors.puppets[i];
	if (!e)
		return;
	o->puppet = e;
	Character* c = &e->c;
	c->obj.active = true;
	c->hitCount = 0;
	c->canBeHurt = true;
	c->collisionType = COL_ENEMY;
	c->collisionMask = 0;
	c->displacementEnabled = false;
	c->canStepHop = false;
	c->renderLayer = layerOf(o);
	charSetBodyEnabled(c, gWorld.scene, true);
	sceneInvalidate(gWorld.scene, &c->obj);
}

// What the object looks like now, on its body
static void show(Arc* o)
{
	bool shown = o->flags & AF_SHOWN && o->step >= 0;
	if (o->puppet && o->ownSet && !arcBossSprite(o))
		letGo(o);
	else if (o->puppet && !o->ownSet && o->kind >= ARC_THIRD && bossPuppet(o)) // (one that came as a picture of its own)
		letGo(o);
	if (!o->puppet && (shown || o->flags & (AF_HURTABLE | AF_ATTACKS)))
		findPuppet(o);
	if (!o->puppet)
		return;
	Character* c = &o->puppet->c;
	c->visible = shown;
	c->scale = o->zoom ? (float)o->zoom / ZOOM_FULL : 1;
	if (c->renderLayer != layerOf(o)) {
		c->renderLayer = layerOf(o);
		sceneInvalidate(gWorld.scene, &c->obj);
	}
	c->hp = c->maxHP = 9999;
	c->canBeHurt = o->flags & AF_HURTABLE;
	c->shadowVisible = o->coll & AC_SHADOW || o->boss;
	place(o->puppet, o);
	if (o->step < 0)
		return;
	if (o->ownSet) {
		const char* name = arcBossSprite(o);
		c->obj.flipped = !isRight(o); // (Shredder's Revenge's face right as drawn, the arcade's left)
		if (name && (name != o->srAnim || (o->anim != o->srFor && !o->srHold))) {
			bool again = name == o->srAnim;
			int a = animFind(c->anim.set, name);
			if (a >= 0 && !(again && c->anim.set->anims[a].flags & TANM_ANIM_CYCLE_ON_LAST_FRAME)) {
				animatorSetAnim(&c->anim, a);
				c->anim.playSpeed = 1;
				// one that ends: over in the arcade's time, so the blow lands when it looks like it
				int frames = 0, i = o->first;
				while (gActors.steps[i].time)
					frames += gActors.steps[i++].time;
				if (gActors.steps[i].next < 0 && frames > 0) {
					const TanmAnim* an = &c->anim.set->anims[a];
					float own = 0;
					for (uint32_t f = 0; f < an->frameCount; f++)
						own += c->anim.set->frames[an->firstFrame + f].duration;
					if (own > 0)
						c->anim.playSpeed = fminf(fmaxf(own * 60 / (float)frames, 0.5f), 4);
				}
			}
		}
		o->srAnim = name;
		o->srFor = o->anim;
	} else {
		int frame = gActors.steps[o->step].frame;
		if (c->anim.anim != frame && frame >= 0 && frame < c->anim.set->hdr->animCount)
			animatorSetAnim(&c->anim, frame);
		c->obj.flipped = isRight(o);
	}
	if (o->flash) {
		charStartTintedFlash(c, &gFlashHurt, FLASH_PLAY_ONCE);
		o->flash = 0;
	}
}

// ---- A frame

static ArcThink thinkOf(int kind)
{
	if (kind >= ARC_THIRD)
		return arcThirdThink(kind);
	if (kind >= ARC_SEQUEL)
		return arcTimeThink(kind);
	ArcThink think = arcHazardThink(kind);
	return think ? think : arcBossThink(kind);
}

bool arcOnFloor(int x, int y)
{
	uint16_t flags;
	const CollisionMap* map = gWorld.scene->map;
	return !map || physicsHeightAt(map, (float)(x >> 8), (float)(gWorld.floorBase - (y >> 8)), &flags) < 1000;
}

static void tick(Arc* o)
{
	Rect zone = sceneScreenZone(gWorld.scene);
	int x = o->x >> 8;
	o->coll &= ~(AC_LEFT | AC_RIGHT);
	if (x <= zone.x + 32)
		o->coll |= AC_LEFT;
	if (x >= zone.x + zone.w - 32)
		o->coll |= AC_RIGHT;
	if (o->kind == 0x11B || o->kind == 0x11C) { // (the ship's rails end their charges as the screen's edges do)
		if (!arcOnFloor(o->x - 0x800, o->y))
			o->coll |= AC_LEFT;
		if (!arcOnFloor(o->x + 0x800, o->y))
			o->coll |= AC_RIGHT;
	}
	if (!o->fresh && (x < zone.x - 64 || x > zone.x + zone.w + 96))
		on(o, AF_GONE);
	else if (x >= zone.x && x <= zone.x + zone.w) {
		off(o, AF_GONE);
		o->fresh = false; // (it's been seen: from now on, out of sight is gone)
	}
	if (o->fresh && x < zone.x - 64)
		on(o, AF_GONE);
	ArcThink think = thinkOf(o->kind);
	if (!think) {
		arcDelete(o);
		return;
	}
	uint16_t kind = o->kind;
	uint32_t serial = o->serial;
	int16_t step = o->step;
	uint32_t anim = o->anim;
	int fromX = o->x, fromY = o->y;
	think(o);
	if (!o->flags || o->serial != serial || o->kind != kind)
		return;
	if (o->step == step && o->anim == anim)
		tickAnim(o);
	bool walled = (o->kind == 0x116 || o->kind == 0x11B || o->kind == 0x11C || o->kind == 0x177 || o->kind == 0x11D || o->kind >= ARC_THIRD) && o->boss && o->st > 1; // (his leaps are at the player: into neither the walls nor the next street)
	if (((o->boss && o->st == 2) || walled) && o->kind != 0x5C && o->kind != 0x65) { // (a boss walks about on the screen, not off it)
		int low = (zone.x + 24) * 256, high = (zone.x + zone.w - 24) * 256;
		o->x = o->x < low ? low : o->x > high ? high : o->x;
	}
	if (walled && !arcOnFloor(o->x, o->y)) { // (along the wall, if he can)
		if (arcOnFloor(o->x, fromY)) {
			o->y = fromY;
		} else {
			o->x = fromX;
			if (!arcOnFloor(fromX, o->y))
				o->y = fromY;
		}
	}
	hitPlayers(o);
}

void actorsTick(Scene* s)
{
	gWorld.scene = s;
	gWorld.frame++;
	gWorld.players = 0;
	for (int i = 0; i < s->playerCount; i++)
		gWorld.players += playerIn(s->players[i]);
	for (int i = 0; i < ARC_OBJECTS; i++)
		if (gActors.all[i].flags)
			tick(&gActors.all[i]);
	for (int i = 0; i < ARC_OBJECTS; i++)
		if (gActors.all[i].flags)
			show(&gActors.all[i]);
}

bool arcKnown(int kind) { return thinkOf(kind) != NULL; }

int actorsBosses(void)
{
	int n = 0;
	for (int i = 0; i < ARC_OBJECTS; i++) {
		const Arc* o = &gActors.all[i];
		n += o->flags && o->boss && !((o->kind == 0x1D || o->kind == 0x1E) && o->st == 6 && o->sub == 5) &&
		     !(o->kind == 0x0F && o->st == 5 && o->sub == 4); // (Granitor, Tragg and Shredder lie where they fell)
	}
	return n;
}

int actorsOf(int kind)
{
	int n = 0;
	for (int i = 0; i < ARC_OBJECTS; i++)
		n += gActors.all[i].flags && gActors.all[i].kind == kind;
	return n;
}

int actorsFighting(void)
{
	int n = 0;
	for (int i = 0; i < ARC_OBJECTS; i++)
		n += gActors.all[i].flags && gActors.all[i].kind >= ARC_THIRD && gActors.all[i].kind < ARC_THIRD + 0x80;
	return n;
}

void actorsClear(void)
{
	for (int i = 0; i < ARC_OBJECTS; i++)
		if (gActors.all[i].flags && gActors.all[i].kind >= ARC_THIRD && gActors.all[i].kind < ARC_THIRD + 0x80)
			leave(&gActors.all[i]);
}

int actorsTargets(SceneObject** out, int max)
{
	int n = 0;
	for (int i = 0; i < ARC_OBJECTS && n < max; i++) {
		Arc* o = &gActors.all[i];
		if (o->flags & AF_HURTABLE && o->puppet && !(o->flags & AF_GONE) && o->kind != 0x5B) // (the sign only spins)
			out[n++] = &o->puppet->c.obj;
	}
	return n;
}

void actorsStart(Scene* s, int area, int floorBase, const uint32_t* keys, int keyCount, const ArcStep* steps)
{
	memset(&gActors, 0, sizeof(gActors));
	memset(&gWorld, 0, sizeof(gWorld));
	gWorld.scene = s;
	gWorld.area = area;
	gWorld.floorBase = floorBase;
	gWorld.grabTimer = 0x168;
	gActors.seed = 0x1989;
	gActors.keys = keys;
	gActors.keyCount = keyCount;
	gActors.steps = steps;
	makeAttacks();
	int pool = scenePoolIndex(s, "Arcade\\Actor");
	for (int i = 0; i < PUPPETS; i++) {
		Enemy* e = takePuppet(s, pool);
		if (!e)
			break;
		gActors.puppets[gActors.puppetCount++] = e;
	}
	int n = 0;
	for (int kind = 0; kind < ARC_KINDS && n < BOSS_KINDS; kind++) {
		char name[24];
		snprintf(name, sizeof(name), "Arcade\\Boss%02x", kind);
		int p = (kind < ARC_SEQUEL ? arcBossThink(kind) != NULL : kind < ARC_THIRD ? arcTimeBoss(kind) : arcThirdBody(kind) == kind) ? scenePoolIndex(s, name) : -1;
		Enemy* e;
		while (p >= 0 && n < BOSS_KINDS && (e = takePuppet(s, p))) {
			gActors.bossKinds[n] = (uint16_t)kind;
			gActors.bossPuppets[n++] = e;
		}
	}
}

void actorsStop(void)
{
	memset(&gActors, 0, sizeof(gActors));
	memset(&gWorld, 0, sizeof(gWorld));
}

#if defined(ARCADE_LIST) || defined(ARCADE_TEST)
#ifndef ARCADE_LIST
unsigned long DbgPrint(const char* format, ...);
#define printf DbgPrint
#endif
void actorsList(void)
{
	for (int i = 0; i < ARC_OBJECTS; i++) {
		const Arc* o = &gActors.all[i];
		if (o->flags && o->kind >= ARC_THIRD && o->kind < ARC_THIRD + 0x90 && o->puppet)
			printf("  body %02x: own %d %s%s anim %x sr %s at %d,%d,%d\n", o->kind, o->ownSet, o->puppet->c.visible ? "seen " : "", o->puppet->c.obj.visibleOnScreen ? "on screen" : "",
			       (unsigned)o->anim, o->srAnim ? o->srAnim : "-", (int)o->puppet->c.obj.pos.x, (int)o->puppet->c.obj.pos.y, (int)o->puppet->c.obj.pos.z);
		if (o->flags)
			printf(" %02x(%d,%d,%d st %d.%d mv %x hp %d.%d)", o->kind, o->x >> 8, o->y >> 8, o->z >> 8, o->st, o->sub, o->move, o->life, o->stun);
	}
	printf("\n");
}
#endif
