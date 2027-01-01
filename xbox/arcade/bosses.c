// The arcade's bosses and what they fire, each as the arcade's own code runs it: how it moves, when it strikes, what a
// blow does to it. Most show Shredder's Revenge's own sprites (arcBossSprite), timed by the arcade's steps.
#include "actors.h"

#include <stdlib.h>

#define FRAME(mask) (gWorld.frame & (mask))
#define TABLE(t, i) ((t)[(i) & 7])
enum { ROAMING = 2, STRIKING = 3, BLOWN = 4, REACTING = 5 };

static bool count(int* t) { return --*t <= 0; }
static bool over(int* t) { return --*t < 0; }
static int  rank(void) { return gWorld.rank & 7; }
static void look(Arc* o, uint32_t anim) { if (o->anim != anim) arcAnim(o, anim); }

static void aimAt(Arc* o, int x, int y, int speed)
{
	int dx = x - (o->x >> 8), dy = y - (o->y >> 8), far = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	int near = abs(dx) + abs(dy) - far, d = far + near * 3 / 8; // (its length, near enough)
	o->vx = d ? speed * dx / d : 0;
	o->vy = d ? speed * dy / d : 0;
}

static void face(Arc* o) // 4f9a0
{
	distTo(o, o->target);
	right(o, playerX(o->target) > (o->x >> 8));
}
static bool above(const Arc* o) { return o->dir & 0x80; } // its target is deeper in than it is

static void retarget(Arc* o)
{
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x10;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	distTo(o, o->target);
}

static void roam(Arc* o)
{
	off(o, AF_ATTACKS);
	on(o, AF_HURTABLE);
	o->st = ROAMING;
	o->sub = 0;
	o->timer = 0;
}
static void strike(Arc* o, int move)
{
	o->move = move;
	o->st = STRIKING;
	o->sub = 0;
	off(o, AF_HAS_HIT);
}

static void begin(Arc* o, uint32_t anim)
{
	o->boss = true;
	on(o, AF_SHOWN);
	arcAnim(o, anim);
}

static bool atEdgeAhead(const Arc* o) { return o->coll & (isRight(o) ? AC_RIGHT : AC_LEFT); }
static bool fromBehind(const Arc* o) { return isRight(o) == ((o->gotReact & 0x80) != 0); }

// Thrown back, down and still: true once it lies there with its animation over
static bool fall(Arc* o, uint32_t flying, uint32_t down)
{
	switch (o->sub) {
	case 0:
		off(o, AF_ATTACKS | AF_HURTABLE);
		face(o);
		startKnock(o, 0x400, 0x200);
		arcAnim(o, flying);
		o->sub = 1;
		return false;
	case 1:
		moveAll(o);
		slowDown(o, 0x10, -0x40, -0x400);
		if (landed(o)) {
			o->sub = 2;
			o->vz = 0;
			sound("Boss_Land");
			arcAnim(o, down);
		}
		return false;
	case 2:
		if (o->vx) {
			moveFlat(o);
			slowDown(o, 0x10, 0, 0);
		}
		return animDone(o);
	default:
		return false;
	}
}

// ...for good: true on the frame it lands. It blinks out after
static void beaten(Arc* o, uint32_t flying, uint32_t down)
{
	if (o->sub <= 2) {
		bool wasUp = o->sub == 1;
		bool done = fall(o, flying, down);
		if (wasUp && o->sub == 2) {
			if (--gWorld.bosses <= 0) {
				gWorld.allClear = true;
				if (gAudioHooks && gAudioHooks->stopMusic)
					gAudioHooks->stopMusic(1);
			}
		}
		if (done) {
			o->sub = 3;
			o->v4a = 0x78;
		}
		return;
	}
	if (o->v4a & 0x10)
		on(o, AF_SHOWN);
	else if (FRAME(1))
		off(o, AF_SHOWN);
	else
		on(o, AF_SHOWN);
	if (count(&o->v4a))
		leave(o);
}

static Arc* shoot(Arc* o, int kind, int param, int dx, int dy, int dz) { return arcChild(o, kind, param, dx, dy, dz); }

// ---- Rocksteady

//@ 11 > 5f
static const uint8_t kGuard[8] = { 4, 4, 4, 3, 2, 2, 2, 2 }; // blows he takes standing before one can floor him

static void rockCharge(Arc* o) // 4fc10's end
{
	if (atEdgeAhead(o)) {
		gWorld.grab = false;
		roam(o);
		return;
	}
	o->vy = o->distY < 3 ? 0 : above(o) ? 0x200 : -0x200;
	moveFlat(o);
}

static void rocksteadyMove(Arc* o)
{
	switch (o->move) {
	case 0xBC: // the change of phase
	case 0xB8:
		if (!o->sub) {
			face(o);
			o->timer = 0xFF;
			o->sub = 1;
			arcAnim(o, o->move == 0xBC ? A(0x5a0d2) : A(0x5a08a));
		} else if (animDone(o)) {
			o->timer = 0;
		}
		break;
	case 0xC0: // a pose
		if (!o->sub) {
			face(o);
			o->timer = 0x40;
			o->sub = 1;
			arcAnim(o, A(0x59cc4));
		} else {
			o->timer--;
		}
		break;
	case 0xC4:
	case 0xC8:
		if (!o->sub) {
			face(o);
			o->timer = o->move == 0xC4 ? 0xFF : 0x88;
			o->sub = 1;
			arcAnim(o, o->move == 0xC4 ? A(0x59cfc) : A(0x59d58));
		} else if (o->move == 0xC8) {
			o->timer--;
		} else if (animDone(o)) {
			o->timer = 0;
		}
		break;
	case 0xCC: // straight at his target
		if (!o->sub) {
			o->timer = 0xB4;
			o->v40 = 1;
			o->sub = 1;
			arcAnim(o, A(0x596ba));
		}
		o->timer--;
		if (count(&o->v40)) {
			o->v40 = 8;
			face(o);
			aim(o, o->target, 0x160);
		}
		moveFlat(o);
		break;
	case 0xD0: // keeps off, and lines up
		if (!o->sub) {
			o->timer = 0xF0;
			o->sub = 1;
			arcAnim(o, A(0x5979c));
		}
		o->timer--;
		face(o);
		if (o->distX < 0x50) {
			o->vy = 0;
			o->vx = isRight(o) ? -0x200 : 0x200;
		} else if (o->distY < 3) {
			break;
		} else {
			o->vx = 0;
			o->vy = above(o) ? 0x200 : -0x200;
		}
		moveFlat(o);
		break;
	case 0xD4: // beside his target
		if (!o->sub) {
			o->timer = 0x80;
			o->v31 = 1;
			o->sub = 1;
			arcAnim(o, A(0x59618));
		}
		o->timer--;
		if (count(&o->v31)) {
			o->v31 = 8;
			face(o);
			aimAt(o, playerX(o->target) + (isRight(o) ? -0x20 : 0x20), playerY(o->target), 0x180);
			o->vx /= 2;
		}
		moveFlat(o);
		break;
	case 0xE8: { // sprays his gun, one way after another
		static const uint8_t kWays[6] = { 0x00, 0x80, 0x01, 0x02, 0x81, 0x82 };
		if (!o->sub) {
			o->sub = 1;
			o->v2f = 0;
			o->timer = 7;
			o->v40 = o->v41 = 1;
			break;
		}
		if (!count(&o->v40))
			break;
		if (count(&o->v41)) {
			if (count(&o->timer))
				break;
			o->v41 = 3;
			int way = kWays[o->v2f++ % 6];
			right(o, way & 0x80);
			o->v4a = way & 3;
			arcAnim(o, (way & 3) == 0 ? A(0x5a11a) : (way & 3) == 1 ? A(0x5a134) : A(0x5a14e));
		}
		o->v40 = 8;
		sound("Rocksteady_GunShoot");
		if (o->v4a)
			shoot(o, 0x5F, 1, -0x23, 0, 0x54);
		else
			shoot(o, 0x5F, 0, -0x36, 0, 0x23);
		break;
	}
	case 0x8C: // punches
	case 0x90: // kicks
		if (!o->sub) {
			arcAnim(o, o->move == 0x8C ? A(0x59faa) : A(0x59fd2));
			startAttack(o, o->move == 0x8C ? 7 : 0, 2, 3);
			on(o, AF_ATTACKS);
			if (o->move == 0x8C && gWorld.players >= 2)
				off(o, AF_HURTABLE);
			o->sub = 1;
		} else if (animDone(o)) {
			roam(o);
		}
		break;
	case 0x88: // charges across the screen
		switch (o->sub) {
		case 0:
			arcAnim(o, A(0x5983e));
			startAttack(o, 7, 1, 3);
			off(o, AF_HURTABLE | AF_HAS_HIT);
			o->timer = 0x1E;
			o->sub = 1;
			break;
		case 1:
			if (count(&o->timer)) {
				on(o, AF_ATTACKS);
				o->vx = isRight(o) ? 0x380 : -0x380;
				o->vy = 0;
				o->sub = 2;
			}
			break;
		default:
			rockCharge(o);
		}
		break;
	case 0x94: // four shots
		if (!o->sub) {
			right(o, playerX(o->target) > (o->x >> 8));
			o->v40 = 4;
			o->v41 = 4;
			o->v4a = playerZ(o->target) >= 0x40;
			o->sub = 1;
			arcAnim(o, o->v4a ? A(0x5a134) : A(0x5a11a));
		} else if (count(&o->v40)) {
			sound("Rocksteady_GunShoot");
			if (o->v4a)
				shoot(o, 0x5F, 1, -0x23, 0, 0x54);
			else
				shoot(o, 0x5F, 0, -0x36, 0, 0x23);
			o->v40 = 8;
			if (count(&o->v41))
				roam(o);
		}
		break;
	case 0x98: // he and Bebop charge each other
		switch (o->sub) {
		case 0:
			look(o, o->phase ? A(0x59618) : A(0x596ba));
			goto sides;
		case 1:
			moveFlat(o);
			if (atEdgeAhead(o)) {
				right(o, !isRight(o));
				gWorld.grabReady |= (uint8_t)o->v44;
				o->sub = 2;
			}
			break;
		case 2:
			if (gWorld.grabReady < 0xC0)
				break;
			arcAnim(o, A(0x5983e));
			startAttack(o, 7, 1, 3);
			off(o, AF_HURTABLE | AF_HAS_HIT);
			o->timer = 0x1E;
			o->sub = 3;
			break;
		case 3:
			if (count(&o->timer)) {
				on(o, AF_ATTACKS);
				o->vy = 0;
				o->vx = isRight(o) ? 0x380 : -0x380;
				o->sub = 4;
			}
			break;
		case 4:
			if (atEdgeAhead(o)) {
				gWorld.grab = false;
				break;
			}
			o->vy = o->distY < 3 ? 0 : above(o) ? 0x200 : -0x200;
			moveFlat(o);
			break;
		default: // (they've run into each other)
			if (animDone(o)) {
				o->move = 0x98;
				o->st = REACTING;
				o->sub = 0;
			}
			return;
		}
		if (!gWorld.grab)
			roam(o);
		break;
	sides:
		if (screenX(o) < 0x100 ? !(gWorld.grabSides & 0x40) : (gWorld.grabSides & 0x80) != 0) {
			gWorld.grabSides |= 0x40;
			o->v44 = 0x40;
			right(o, false);
			o->vx = -0x200;
		} else {
			gWorld.grabSides |= 0x80;
			o->v44 = 0x80;
			right(o, true);
			o->vx = 0x200;
		}
		o->vy = 0;
		o->sub = 1;
		break;
	}
}

static void rocksteady(Arc* o) // 4f1ba
{
	static const uint16_t kHealth[2][8] = { { 0x0c0a, 0x0c0a, 0x0c0a, 0x0f0c, 0x120c, 0x150e, 0x1510, 0x1812 },
		                                    { 0x0c0a, 0x0c0a, 0x0c0a, 0x0f0c, 0x120c, 0x150e, 0x1510, 0x1812 } };
	static const int16_t kPhase[2][8] = { { 0x3c0, 0x438, 0x4b0, 0x528, 0x5a0, 0x618, 0x690, 0x708 },
		                                  { 0x348, 0x348, 0x30c, 0x2d0, 0x294, 0x258, 0x21c, 0x1e0 } };
	static const uint8_t kNear[2][4] = { { 0x0a, 0x0f, 0x14, 0x19 }, { 0x04, 0x05, 0x08, 0x09 } };
	static const uint8_t kFar[2][4] = { { 0x3c, 0x46, 0x50, 0x5a }, { 0x23, 0x2d, 0x3c, 0x46 } };
	static const uint8_t kRoam[2][2][4] = { { { 0x33, 0x30, 0x31, 0x32 }, { 0x3c, 0x0a, 0x0a, 0x0a } },
		                                    { { 0x34, 0x34, 0x35, 0x3a }, { 0x19, 0x14, 0x2d, 0x0a } } };
	int health = kHealth[o->param != 0][rank()];
	switch (o->st) {
	case 0:
		o->target = nearestPlayer(o);
		o->t23 = 0x10;
		o->v46 = 0x12c;
		o->v48 = o->v49 = 0x10;
		o->v47 = kGuard[rank()];
		gWorld.enemies++;
		gWorld.bosses++;
		setHurt(o, 0, health >> 8, health & 0xFF, 0, 0, 4);
		begin(o, o->param ? A(0x59cfc) : A(0x59cba));
		o->coll |= AC_SHADOW;
		o->v40 = 10;
		o->st = 1;
		o->sub = o->param ? 4 : 0;
		if (!o->param)
			off(o, AF_SHOWN); // (inside the drill: Shredder's Revenge's is too big for its door)
		break;
	case 1: // his entrance
		switch (o->sub) {
		case 0:
			if (!count(&o->v40))
				break;
			o->v40 = 0x32;
			o->sub = 1;
			arcAnim(o, A(0x59cb0));
			break;
		case 1:
			if (!count(&o->v40))
				break;
			o->y = 0x6c00;
			o->v40 = 0x78;
			o->sub = 2;
			on(o, AF_SHOWN);
			sound("Object_WallBreak");
			shake(4);
			arcAnim(o, A(0x59d58));
			break;
		case 2:
			if (!count(&o->v40))
				break;
			o->v40 = 0x10;
			o->sub = 3;
			arcAnim(o, A(0x596ba));
			break;
		case 4: // (with Bebop: once both can be seen)
			if (!gWorld.pairIn && ++o->v30 < 1200)
				break;
			o->v40 = 0x20;
			o->sub = 3;
			arcAnim(o, A(0x596ba));
			break;
		default:
			o->y -= 0x100;
			if (count(&o->v40))
				roam(o);
		}
		break;
	case ROAMING: {
		retarget(o);
		if (gWorld.grab && gWorld.grabTarget) {
			o->target = gWorld.grabTarget;
			strike(o, 0x98);
			break;
		}
		if (count(&o->v46)) {
			o->phase ^= 1;
			o->move = o->phase ? 0xB8 : 0xBC;
			o->sub = 0;
			o->timer = 0;
			o->v46 = kPhase[o->phase][rank()];
			o->v48 = kNear[o->phase][0];
			o->v49 = kFar[o->phase][0];
			rocksteadyMove(o);
			break;
		}
		if (!playerDown(o->target) && o->distY <= 8) {
			if (o->distX <= 0x32) {
				if (count(&o->v48)) {
					o->v48 = kNear[o->phase][arcRandom(4)];
					strike(o, o->phase ? 0x90 : 0x8C);
					break;
				}
			} else if (count(&o->v49)) {
				if (!o->phase && o->v2d == 0x88) { // (never two charges running)
					o->v2d = 0;
					o->v49 = kFar[0][arcRandom(4)];
				} else {
					o->v49 = kFar[o->phase][arcRandom(4)];
					o->v2d = o->phase ? 0x94 : 0x88;
					strike(o, o->v2d);
					break;
				}
			}
		}
		if (o->timer <= 0) {
			int r = arcRandom(100), i = 3;
			while (i > 0 && (r -= kRoam[o->phase][1][i]) >= 0)
				i--;
			o->move = kRoam[o->phase][0][i] * 4;
			o->sub = 0;
		}
		rocksteadyMove(o);
		break;
	}
	case STRIKING:
		distTo(o, o->target);
		rocksteadyMove(o);
		break;
	case BLOWN:
		o->v47--;
		sound("Slash_ShellImpact");
		gWorld.grab = false;
		off(o, AF_ATTACKS);
		if (o->life <= 0)
			arcBeaten(o, BOSS_SCORE);
		o->move = o->life <= 0 ? 0x9C : o->stun <= 0 ? 0x98 : fromBehind(o) ? 0xA0 : 0xA4;
		o->st = REACTING;
		o->sub = 0;
		break;
	default:
		switch (o->move) {
		case 0x9C:
			beaten(o, o->phase ? A(0x59994) : A(0x59968), o->phase ? A(0x599b4) : A(0x59988));
			break;
		case 0x98:
			if (o->sub <= 2) {
				if (fall(o, o->phase ? A(0x599d6) : A(0x599c0), o->phase ? A(0x599e0) : A(0x599ca))) {
					o->v4a = 0x1E;
					o->sub = 3;
				}
			} else if (o->sub == 3) {
				if (count(&o->v4a)) {
					o->stun = health & 0xFF;
					arcAnim(o, o->phase ? A(0x59a02) : A(0x599ec));
					o->sub = 4;
				}
			} else if (animDone(o)) {
				o->v47 = kGuard[rank()];
				if (!o->phase)
					o->v46 = 1;
				roam(o);
			}
			break;
		default: // struck, standing
			if (!o->sub) {
				arcAnim(o, o->phase ? A(0x59952) : A(0x5993c));
				o->sub = 1;
			} else if (animDone(o)) {
				bool guarded = o->v47 <= 0;
				roam(o);
				if (guarded) { // (enough: the next thing he does can't be stopped)
					off(o, AF_HURTABLE);
					o->v48 = 1;
					o->v47 = kGuard[rank()];
				}
			}
		}
	}
}

//@ 5f
static void bullet(Arc* o) // 4bfbe
{
	switch (o->st) {
	case 0:
		setHurt(o, isRight(o) ? 0x80 : 0, 0, 0, 1, 1, 2);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = o->param ? 0x43D : 0x600;
		if (!isRight(o))
			o->vx = -o->vx;
		o->vz = o->param ? -0x43D : 0;
		arcAnim(o, o->param ? A(0x5a1a4) : A(0x5a168));
		o->st = 1;
		break;
	case 1:
		if (o->z < 0 || o->flags & AF_GONE) {
			arcDelete(o);
		} else if (o->flags & AF_HAS_HIT) {
			off(o, AF_ATTACKS);
			arcAnim(o, o->param ? A(0x5a1b6) : A(0x5a17a));
			o->st = 2;
		} else {
			moveAll(o);
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- Bebop

//@ 10 > 64
static void bebopMove(Arc* o)
{
	switch (o->move) {
	case 0xD8: // up to his target
		if (!o->sub) {
			o->timer = 0xF0;
			o->v46 = 1;
			o->sub = 1;
			arcAnim(o, A(0x5a430));
		}
		o->timer--;
		if (count(&o->v46)) {
			face(o);
			aimAt(o, playerX(o->target) + (isRight(o) ? -0x50 : 0x50), playerY(o->target), 0x200);
			o->vx /= o->distX <= 0x50 ? 4 : 2;
			if (o->distY <= 2)
				o->vy /= 2;
			o->v46 = 4;
		}
		moveFlat(o);
		break;
	case 0xDC:
	case 0xE0:
		if (!o->sub) {
			o->timer = 0xF0;
			o->v46 = 1;
			o->sub = 1;
			arcAnim(o, A(0x5a430));
		}
		o->timer--;
		if (count(&o->v46)) {
			face(o);
			if (o->distY <= 4) {
				o->vy = 0;
				o->vx = o->move == 0xDC ? 0 : o->distX < 0x50 ? 0x80 : 0x100;
				if (o->move == 0xDC && o->distX >= 0x10)
					o->vx = 0x100;
				if (!isRight(o))
					o->vx = -o->vx;
			} else if (o->move == 0xDC) {
				aimAt(o, playerX(o->target) + (isRight(o) ? -0x30 : 0x30), playerY(o->target), 0x180);
			} else {
				o->vx = 0;
				o->vy = above(o) ? 0x100 : -0x100;
			}
			o->v46 = 4;
		}
		moveFlat(o);
		break;
	case 0xE4: // taunts
		if (!o->sub) {
			int r = arcRandom(4);
			face(o);
			o->timer = 0x78;
			o->sub = 1;
			arcAnim(o, r == 1 ? A(0x5a56c) : r == 2 ? A(0x5a5ae) : A(0x5a5e6));
		} else {
			o->timer--;
		}
		break;
	case 0x7C: // punches
		if (!o->sub) {
			o->animSpeed = (uint8_t)o->v4a;
			startAttack(o, 7, 2, 3);
			on(o, AF_ATTACKS);
			if (gWorld.players >= 2)
				off(o, AF_HURTABLE);
			o->sub = 1;
			arcAnim(o, A(0x5a9be));
			break;
		}
		if (o->animSpeed == 1 && o->distX >= 0x28)
			o->x += isRight(o) ? 0x80 : -0x80;
		if (animDone(o)) {
			o->animSpeed = 0;
			o->v4a = 3;
			roam(o);
		}
		break;
	case 0x80: // fires three
		if (!o->sub) {
			right(o, playerX(o->target) > (o->x >> 8));
			o->v40 = 0x14;
			o->v41 = 3;
			o->sub = 1;
			arcAnim(o, A(0x5a77e));
		} else if (count(&o->v40)) {
			sound("Bebop_Gunshoot1");
			shoot(o, 0x64, 0, -0x36, 0, 7);
			o->v40 = 12;
			if (count(&o->v41))
				roam(o);
		}
		break;
	case 0x78: // charges
		switch (o->sub) {
		case 0:
			arcAnim(o, A(0x5a930));
			startAttack(o, 7, 1, 3);
			off(o, AF_HURTABLE | AF_HAS_HIT);
			o->timer = 0x1E;
			o->sub = 1;
			break;
		case 1:
			if (count(&o->timer)) {
				on(o, AF_ATTACKS);
				o->vy = 0;
				o->vx = isRight(o) ? 0x380 : -0x380;
				o->sub = 2;
			}
			break;
		default:
			rockCharge(o);
		}
		break;
	case 0x84: { // he and Rocksteady charge each other
		Arc* other = arcParent(o); // (Rocksteady, found as it starts)
		switch (o->sub) {
		case 0: {
			arcAnim(o, A(0x5a430));
			bool left = screenX(o) < 0x100 ? !(gWorld.grabSides & 0x40) : (gWorld.grabSides & 0x80) != 0;
			o->v44 = left ? 0x40 : 0x80;
			gWorld.grabSides |= (uint8_t)o->v44;
			right(o, !left);
			o->vx = left ? -0x200 : 0x200;
			o->vy = 0;
			o->sub = 1;
			break;
		}
		case 1:
			moveFlat(o);
			if (atEdgeAhead(o)) {
				right(o, !isRight(o));
				gWorld.grabReady |= (uint8_t)o->v44;
				o->sub = 2;
			}
			break;
		case 2:
			if (gWorld.grabReady < 0xC0)
				break;
			arcAnim(o, A(0x5a930));
			startAttack(o, 7, 1, 3);
			off(o, AF_HURTABLE | AF_HAS_HIT);
			o->timer = 0x1E;
			o->sub = 3;
			break;
		case 3:
			if (count(&o->timer)) {
				on(o, AF_ATTACKS);
				o->vy = 0;
				o->vx = isRight(o) ? 0x380 : -0x380;
				o->sub = 4;
			}
			break;
		case 4:
			if (atEdgeAhead(o)) {
				gWorld.grab = false;
				gWorld.grabTimer = 0x168;
				break;
			}
			o->vy = o->distY < 3 ? 0 : above(o) ? 0x200 : -0x200;
			moveFlat(o);
			if (other && other->st == STRIKING && other->move == 0x98 && other->sub == 4 && abs(other->x - o->x) < 0x3800 &&
			    abs(other->y - o->y) < 0x500 && (other->x > o->x) == isRight(o)) { // (they missed: into each other)
				off(o, AF_ATTACKS);
				off(other, AF_ATTACKS);
				o->sub = other->sub = 5;
				other->y = o->y + 0x200;
				other->x = o->x + (isRight(o) ? 0x4000 : -0x4000);
				arcAnim(o, A(0x5ad12));
				arcAnim(other, A(0x5ad06));
				sound("Boss_Land");
				shake(4);
				return;
			}
			break;
		default:
			if (animDone(o)) {
				gWorld.grab = false;
				gWorld.grabTimer = 0x708;
				o->move = 0xB4;
				o->st = REACTING;
				o->sub = 0;
			}
			return;
		}
		if (!gWorld.grab)
			roam(o);
		break;
	}
	}
}



static void bebop(Arc* o) // 501ae
{
	static const uint16_t kHealth[2][8] = { { 0x0c0a, 0x0c0a, 0x0f0a, 0x120c, 0x150c, 0x180c, 0x180e, 0x1b10 },
		                                    { 0x0c0a, 0x0c0a, 0x0c0a, 0x0f0c, 0x120c, 0x150c, 0x1510, 0x1812 } };
	static const int16_t kTry[4][4] = { { 6, 0xC0, 0x80, 0x28 }, { 6, 0x2C, 0x7C, 0x28 }, { 0x10, 0x80, 0x78, 0x1E }, { 6, 0xC0, 0x80, 0x28 } };
	static const uint8_t kRoam[4][2] = { { 0x28, 0xD8 }, { 0x23, 0xDC }, { 0x0A, 0xE0 }, { 0x0F, 0xE4 } };
	int health = kHealth[o->param != 0][rank()];
	switch (o->st) {
	case 0:
		o->target = nearestPlayer(o);
		o->t23 = 0x10;
		o->v4a = 3;
		gWorld.enemies++;
		gWorld.bosses++;
		setHurt(o, 0, health >> 8, health & 0xFF, 0, 0, 4);
		o->coll |= AC_SHADOW;
		begin(o, o->param ? A(0x5a5ae) : A(0x5a5e6));
		if (!o->param)
			o->floor = 0x28;
		o->st = 1;
		o->sub = o->param ? 6 : 0;
		break;
	case 1: // his entrance: onto the van's roof, then off it
		switch (o->sub) {
		case 0:
			if (gWorld.scroll < 0x8C0)
				break;
			o->v46 = 0x5A;
			o->sub = 1;
			break;
		case 1:
			if (count(&o->v46)) {
				o->vx = o->vy = o->vz = 0;
				o->sub = 2;
			}
			break;
		case 2:
			o->z += o->vz;
			o->vz -= 0x60;
			if (landed(o)) {
				sound("Boss_Land");
				shake(4);
				o->sub = 3;
				arcAnim(o, A(0x5a61e));
			}
			break;
		case 3:
			if (!animDone(o))
				break;
			o->vz = 0x600;
			o->vx = 0x100;
			o->vy = -0x100;
			o->floor = 0;
			o->sub = 4;
			break;
		case 4:
			moveAll(o);
			o->vz -= 0x60;
			if (landed(o)) {
				sound("Boss_Land");
				o->sub = 5;
				arcAnim(o, A(0x5a648));
			}
			break;
		case 5:
			if (animDone(o))
				roam(o);
			break;
		case 6:
			if (!gWorld.pairIn && ++o->v30 < 1200)
				break;
			o->v40 = 0x20;
			o->sub = 7;
			arcAnim(o, A(0x5a430));
			break;
		default:
			o->y -= 0x100;
			if (count(&o->v40))
				roam(o);
		}
		break;
	case ROAMING: {
		retarget(o);
		Arc* other = arcFind(0x11);
		if (o->param && other && other->st == ROAMING && !gWorld.grab && other->life > 0 && count(&gWorld.grabTimer)) {
			gWorld.grab = true;
			gWorld.grabTimer = 0x1E;
			gWorld.grabTarget = o->target;
			gWorld.grabReady = gWorld.grabSides = 0;
			o->parent = other;
			o->parentSerial = other->serial;
			strike(o, 0x84);
			break;
		}
		if (!playerDown(o->target) && onStage(o)) {
			if (o->distX < 0x28) {
				if (o->distY < 5) {
					strike(o, 0x7C);
					break;
				}
			} else {
				const int16_t* t = kTry[o->phase & 3];
				if (arcRandom(100) < t[3] && o->distY <= t[0] && o->distX <= t[1]) {
					strike(o, t[2]);
					break;
				}
			}
		}
		if (o->timer <= 0) {
			int r = arcRandom(100), i = 0;
			while (i < 4 && (r -= kRoam[i][0]) >= 0)
				i++;
			o->phase = i & 3;
			o->move = kRoam[o->phase][1];
			o->sub = 0;
		}
		bebopMove(o);
		break;
	}
	case STRIKING:
		distTo(o, o->target);
		bebopMove(o);
		break;
	case BLOWN:
		sound("Slash_ShellImpact");
		gWorld.grab = false;
		off(o, AF_ATTACKS);
		o->animSpeed = 0;
		if (o->life <= 0)
			arcBeaten(o, BOSS_SCORE);
		o->move = o->life <= 0 ? 0xB8 : o->stun <= 0 ? 0xB4 : fromBehind(o) ? 0xB0 : 0xAC;
		o->st = REACTING;
		o->sub = 0;
		break;
	default:
		switch (o->move) {
		case 0xB8:
			beaten(o, A(0x5ab9a), A(0x5abba));
			break;
		case 0xB4:
			if (o->sub <= 2) {
				if (fall(o, A(0x5ab58), A(0x5ab6e))) {
					o->v46 = 0x14;
					o->sub = 3;
				}
			} else if (o->sub == 3) {
				if (count(&o->v46)) {
					o->stun = health & 0xFF;
					arcAnim(o, A(0x5ab7a));
					o->sub = 4;
				}
			} else if (animDone(o)) {
				roam(o);
			}
			break;
		default: // struck, and punches straight back
			if (!o->sub) {
				o->timer = 0x30;
				o->sub = 1;
				arcAnim(o, o->move == 0xB0 ? A(0x5aaf6) : A(0x5ab38));
			} else if (o->move == 0xB0 ? count(&o->timer) : animDone(o)) {
				o->phase = 1;
				o->v4a = 1;
				strike(o, 0x7C);
			}
		}
	}
}

//@ 64
static void bebopBolt(Arc* o) // 4c0a6
{
	if (!o->st) {
		setHurt(o, isRight(o) ? 0x80 : 0, 0, 0, 4, 1, 4);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = isRight(o) ? 0x400 : -0x400;
		o->st = 1;
		arcAnim(o, A(0x5a7ca));
	}
	if (o->flags & AF_GONE)
		arcDelete(o);
	else
		moveFlat(o);
}

// ---- Those of rock: Granitor and Tragg

static const int16_t kRound[16][2] = { { 0x200, 0 }, { 0x1da, 0xc4 }, { 0x16a, 0x16a }, { 0xc4, 0x1da }, { 0, 0x200 }, { -0xc4, 0x1da },
	{ -0x16a, 0x16a }, { -0x1da, 0xc4 }, { -0x200, 0 }, { -0x1da, -0xc4 }, { -0x16a, -0x16a }, { -0xc4, -0x1da }, { 0, -0x200 },
	{ 0xc4, -0x1da }, { 0x16a, -0x16a }, { 0x1da, -0xc4 } };

// 11e6a: one of sixteen ways, toward its target
static void sixteenth(Arc* o, bool deep, int num, int den)
{
	if (!o->target)
		o->target = nearestPlayer(o);
	distTo(o, o->target);
	int way = (16 - ((o->dir + 8) >> 4)) & 15; // (dir counts toward the viewer, these away from it)
	o->vx = kRound[way][0] * num / den;
	o->vy = kRound[way][1] * num / den;
	if (deep) {
		o->vx /= 2;
		o->vy = o->vy * 3 / 2;
	}
	right(o, o->vx >= 0);
}

static bool wander(Arc* o)
{
	Player* p = randomPlayer();
	if (p)
		o->target = p;
	return p != NULL;
}

static int depthBase(void) { return gWorld.area == 8 ? -2560 * 256 : 0; } // (the Technodrome's last room is down the shaft)

static void keepIn(Arc* o, int low, int high)
{
	int base = depthBase();
	if (o->y < base + low)
		o->y = base + low;
	if (o->y > base + high)
		o->y = base + high;
}

// Whoever's before it, no deeper than `depth` and between `from` and `to` away
static bool someoneAhead(const Arc* o, int depth, int from, int to)
{
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		const Player* p = gWorld.scene->players[i];
		int dx = playerX(p) - (o->x >> 8);
		if (playerIn(p) && !playerDown(p) && abs(playerY(p) - (o->y >> 8)) < depth && (dx >= 0) == isRight(o) && abs(dx) >= from && abs(dx) < to)
			return true;
	}
	return false;
}

// ...or within reach on either side: 1 to its right, -1 to its left
static int someoneBy(const Arc* o, int depth, int reach)
{
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		const Player* p = gWorld.scene->players[i];
		int dx = playerX(p) - (o->x >> 8);
		if (playerIn(p) && !playerDown(p) && abs(playerY(p) - (o->y >> 8)) < depth && abs(dx) < reach)
			return dx < 0 ? -1 : 1;
	}
	return 0;
}

static const uint8_t kStroll[8] = { 0x18, 0x20, 0x28, 0x30, 0x38, 0x40, 0x60, 0x80 };

//@ 1e 1d > 34 41 48 49 4c 4d
static uint32_t rockAnim(const Arc* o, int which) // its animations stand in the same order
{
	return o->kind == 0x1E ? PT(0x14da0, which, 11) : PT(0x153d8, which, 12);
}

static void rockPick(Arc* o, int after) // 11c0e: its next step, by the one it has done
{
	static const uint8_t kNext[7][4] = { { 10, 0, 6, 0 }, { 4, 10, 4, 0 }, { 6, 6, 4, 0 }, { 8, 0, 3, 5 }, { 10, 0, 6, 0 }, { 12, 0, 4, 0 }, { 10, 0, 6, 0 } };
	int r = arcRandom(16), i = 3;
	while (i >= 0 && (r -= kNext[after][i]) >= 0)
		i--;
	if (i < 0)
		i = 2;
	if (i == 0 && !wander(o))
		i = 3;
	o->st = 1;
	o->sub = (uint8_t)i;
	o->v2f = 0;
	switch (i) {
	case 0:
		o->v31 = kStroll[arcRandom(8)];
		arcAnim(o, rockAnim(o, 2));
		break;
	case 1:
		o->v31 = kStroll[arcRandom(8)];
		break;
	case 2:
		o->v31 = kStroll[arcRandom(4)];
		arcAnim(o, rockAnim(o, 3));
		break;
	default:
		if (o->kind == 0x1E) { // (a jump that shakes the floor)
			off(o, AF_HURTABLE);
			o->v31 = 0x28;
			o->vz = 0x400;
			o->coll |= AC_SHADOW;
			arcAnim(o, rockAnim(o, 1));
		} else {
			arcAnim(o, rockAnim(o, 3));
		}
	}
}

static void rockStrike(Arc* o, int side)
{
	static const uint8_t kGranitor[24] = { 0x14, 0x14, 0x14, 0x14, 0x14, 0x24, 0x24, 0x28, 0x14, 0x14, 0x24, 0x28, 0x14, 0x14, 0x24, 0x28, 0x14, 0x14, 0x14, 0x28 };
	static const uint8_t kTragg[24] = { 0x14, 0x14, 0x14, 0x14, 0x2c, 0x20, 0x24, 0x28, 0x2c, 0x14, 0x24, 0x28, 0x14, 0x14, 0x20, 0x28, 0x14, 0x14, 0x14, 0x28 };
	int i = gWorld.players * 4 + o->v26;
	right(o, side > 0);
	o->react = side > 0 ? 0x80 : 0;
	o->dmgA = 2;
	o->dmgB = 3;
	o->damage.valid = false;
	o->st = 3;
	arcAnim(o, rockAnim(o, (o->kind == 0x1E ? kGranitor : kTragg)[i] / 4));
	if (++o->v26 > 3)
		o->v26 = 3;
}

static void rockDying(Arc* o)
{
	static const int8_t kBursts[10][2] = { { 0, 0x10 }, { -0x28, 0x40 }, { 0x28, 0x40 }, { -0x50, 4 }, { 0x50, 0 }, { 0, 0 }, { -0x50, 0x38 }, { 0x50, 0x38 }, { -0x28, 0 }, { 0x28, 0 } };
	switch (o->sub) {
	case 0:
		o->v30 = 0x64;
		o->sub = 1;
		break;
	case 1:
		if (count(&o->v30))
			o->sub = 2;
		break;
	case 2:
		explodeAt(o, kBursts[o->v2f][0] * 256, kBursts[o->v2f][1] * 256);
		o->v30 = 12;
		o->sub = 3;
		break;
	case 3:
		if (!count(&o->v30))
			break;
		o->sub = 2;
		if (++o->v2f == 10) {
			o->sub = 4;
			o->v30 = 0x96;
		}
		break;
	case 4: // what's above comes down around it
		if (over(&o->v30)) {
			gWorld.enemies--;
			gWorld.allClear = true;
			o->sub = 5;
			break;
		}
		for (int i = 0; i < 4; i++) {
			static const uint8_t kAt[4] = { 0x78, 0x70, 0x60, 0x58 };
			static const int8_t kWhere[4][2] = { { -0x18, 12 }, { 10, 0x14 }, { -0x10, 0x18 }, { 0x10, 12 } };
			if (o->v30 == kAt[i])
				arcNew(0x41, i, o->x + kWhere[i][0] * 256, o->y + kWhere[i][1] * 256, 0x8000);
		}
		break;
	}
}

static void rockBoss(Arc* o) // 11532 (Granitor), 1217c (Tragg)
{
	bool granitor = o->kind == 0x1E;
	if (o->st == 1 || o->st == 2 || o->st == 3) // (safe for a moment after a blow)
		if (o->v2a_safe > 0 && count(&o->v2a_safe))
			on(o, AF_HURTABLE);
	switch (o->st) {
	case 0: // its entrance
		switch (o->sub) {
		case 0:
			setHurt(o, 0, 10, 1, 2, 3, 10);
			o->v24 = 40 + (granitor ? 2 : 1) * gWorld.players;
			begin(o, rockAnim(o, 0));
			gWorld.enemies++;
			if (!granitor)
				off(o, AF_SHOWN);
			o->sub = 1;
			break;
		case 1:
			if (gWorld.scroll < (granitor ? 0x6E0 : 0xD10) || !onStage(o))
				break;
			o->v30 = 0x50;
			o->sub = 2;
			break;
		case 2:
			if (!count(&o->v30))
				break;
			o->v30 = 0x28;
			o->sub = 3;
			if (granitor) {
				arcAnim(o, rockAnim(o, 1));
				o->vz = -0x800;
				o->vy = 0x200;
			}
			break;
		default:
			if (granitor && o->z > 0) {
				moveAll(o);
				keepIn(o, 0x1000, 0x7800);
				if (o->z <= 0) {
					o->z = 0;
					sound("Boss_Land");
					shake(8);
				}
				break;
			}
			if (!over(&o->v30))
				break;
			on(o, AF_SHOWN | AF_HURTABLE | AF_ATTACKS);
			o->coll |= AC_SHADOW;
			if (!granitor) { // (out through the door, which flies off; the way back is shut behind the players)
				arcNew(0x48, 0, o->x, o->y - 0x1000, o->z + 0x400);
				Arc* f = arcChild(o, 0x4C, 0, 0, 0x8A, 0);
				if (f)
					arcChild(o, 0x4D, 0, 0, 0x8A, 0);
			}
			rockPick(o, 0);
		}
		break;
	case 1: { // about the room
		if (o->sub < 3) {
			int side = someoneBy(o, 12, 0x3C), chance;
			if (side) {
				if (granitor) {
					static const uint8_t kChance[40] = { 0x20, 0x10, 0x20, 0x10, 0x20, 0x10, 0x20, 0x10, 0x24, 0x10, 0x18, 0x0c, 8, 8, 8, 8, 0x30, 0x18,
						0x28, 0x14, 0x18, 0x10, 8, 8, 0x34, 0x1c, 0x30, 0x14, 0x28, 0x10, 0x20, 0x0c, 0x38, 0x20, 0x34, 0x18, 0x30, 0x18, 0x28, 0x10 };
					chance = kChance[o->v26 * 2 + ((side > 0) != isRight(o)) + gWorld.players * 4];
				} else {
					static const uint8_t kChance[2][20] = { { 0, 0, 0, 0, 0x10, 0x10, 8, 8, 0x1e, 0x1e, 0x10, 8, 0x28, 0x28, 0x20, 0x10, 0x30, 0x30, 0x20, 0x10 },
						                                    { 0, 0, 0, 0, 0x24, 0x18, 0x10, 8, 0x30, 0x28, 0x20, 8, 0x34, 0x30, 0x2c, 0x10, 0x38, 0x34, 0x30, 0x10 } };
					chance = kChance[o->v24 < 0x14][o->v26 + gWorld.players * 4];
				}
				if (arcRandom(0x40) < chance) {
					rockStrike(o, side);
					break;
				}
			}
		}
		if (o->sub <= 1) {
			if (!FRAME(15))
				sixteenth(o, !granitor, 1, 2); // (the arcade moves it every other pair of frames)
			moveFlat(o);
			if (granitor)
				keepIn(o, 0x1000, 0x7800);
			else
				keepIn(o, 0x1000, 0x8000);
		} else if (o->sub == 3) {
			if (granitor) {
				o->z += o->vz;
				if (o->z <= 0 && o->vz < 0) {
					o->z = o->vz = 0;
					o->coll &= ~AC_SHADOW;
					sound("Boss_Land");
					shake(6);
					o->sub = 4;
				} else {
					o->v31--;
					o->vz -= 0x80;
				}
				break;
			}
			if (!animDone(o))
				break;
			o->v31 = 0;
		} else if (o->sub == 4 && o->v31 > 0) {
			shake(2);
		}
		if (!over(&o->v31))
			break;
		on(o, AF_HURTABLE);
		int done = o->sub + 1 > 4 ? 4 : o->sub + 1;
		if (granitor ? someoneAhead(o, 11, 0, 0x8C) : !gWorld.discOut && someoneAhead(o, 11, 0x46, 0x400) && arcRandom(16) < 4) {
			o->st = 2;
			o->distX = 0;
			o->v30 = 0x20 + 0x10 * arcRandom(4);
			o->v31 = 0x20;
			arcAnim(o, rockAnim(o, 4));
			if (!granitor && arcChild(o, 0x49, 0, -0x40, 0, 0x38))
				gWorld.discOut = true;
		} else {
			rockPick(o, done);
		}
		break;
	}
	case 2: // fires
		if (!granitor) {
			if (animDone(o))
				rockPick(o, 5);
			break;
		}
		if (o->sub) { // (lowers its arm)
			if (animDone(o))
				rockPick(o, 5);
			break;
		}
		if (over(&o->v30) || (o->v31-- <= 0 && o->v41)) {
			o->sub = 1;
			o->v41 = 0;
			arcAnim(o, rockAnim(o, 4));
		} else if (!(o->v30 & 3)) {
			arcChild(o, 0x34, 0, -0x48, 0, 0x30);
		}
		break;
	case 3:
		if (animDone(o))
			rockPick(o, 5);
		break;
	case BLOWN:
		sound("Slash_ShellImpact");
		off(o, AF_HURTABLE);
		o->life = 10;
		o->stun = 1;
		if (--o->v24 > 0) {
			o->v26 = 0;
			o->v30 = 0x1C;
			o->z = 0;
			o->st = REACTING;
			arcAnim(o, rockAnim(o, 6));
		} else {
			arcBeaten(o, BOSS_SCORE);
			arcAnim(o, rockAnim(o, 7));
			off(o, AF_ATTACKS);
			o->z = 0;
			o->st = 6;
			o->sub = 0;
			o->v2f = 0;
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
		}
		break;
	case REACTING:
		if (count(&o->v30)) {
			o->v2a_safe = 8;
			rockPick(o, 6);
		}
		break;
	default:
		rockDying(o);
	}
}

//@ 34
static void rockFlame(Arc* o) // 12014: Granitor's
{
	if (!o->st) {
		setHurt(o, 3 | (isRight(o) ? 0x80 : 0), 0, 0, 3, 1, 8);
		o->fire = true;
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = isRight(o) ? 0x400 : -0x400;
		sound("Object_SteamPipe");
		o->st = 1;
		arcAnim(o, P(0x14fbe));
		return;
	}
	if (animDone(o) || o->flags & AF_GONE) {
		arcDelete(o);
		return;
	}
	o->x += o->vx;
	Arc* by = arcParent(o);
	if (o->flags & AF_HAS_HIT && by)
		by->v41 = 1; // (it has someone: no need to go on for long)
}

//@ 41
static void rubble(Arc* o) // 12110
{
	if (!o->st) {
		on(o, AF_SHOWN);
		o->vz = -0x600;
		o->st = 1;
		arcAnim(o, COL(PT(0x151aa, o->param & 3, 4), 8));
	} else if (o->st == 1) {
		o->z += o->vz;
		if (o->z <= 0) {
			o->z = 0;
			o->st = 2;
			sound("Object_WallBreak");
		}
	}
}

//@ 48
static void flungDoor(Arc* o) // 126a0
{
	if (!o->st) {
		setHurt(o, 7, 0, 0, 5, 3, 12);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = -0x800;
		sound("Object_WallBreak");
		shake(6);
		o->st = 1;
		arcAnim(o, P(0x156da));
	}
	moveFlat(o);
	deleteIfGone(o);
}

//@ 49
static void shell(Arc* o) // 1277e: Tragg's: it can be knocked out of the air
{
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (isRight(o) ? 0x80 : 0), 1, 1, 3, 3, 9);
		on(o, AF_SHOWN | AF_ATTACKS | AF_HURTABLE);
		o->coll |= AC_SHADOW;
		o->vx = isRight(o) ? 0x300 : -0x300;
		sound("Groundchuck_RocketHornShoot");
		o->st = 1;
		arcAnim(o, P(0x15692));
		return;
	case 1:
		if (!(o->flags & (AF_GONE | AF_HAS_HIT)) && screenX(o) >= 0x60 && screenX(o) < 0x1A0) {
			o->x += o->vx;
			return;
		}
		sound("Object_Explosion_03");
		off(o, AF_HURTABLE);
		o->damage.valid = false;
		o->st = 2;
		arcAnim(o, P(0x15258));
		return;
	case BLOWN:
		sound("Object_Explosion_01");
		off(o, AF_HURTABLE | AF_ATTACKS);
		o->st = 2;
		arcAnim(o, P(0x14c3a));
		return;
	default:
		if (o->z > 0)
			o->z = o->z > 0x400 ? o->z - 0x400 : 0;
		if (animDone(o)) {
			gWorld.discOut = false;
			arcDelete(o);
		}
	}
}

//@ 4c 4d
static void field(Arc* o) // 128d8, 129a6: the current over the way they came in
{
	Arc* by = arcParent(o);
	switch (o->st) {
	case 0:
		setHurt(o, 2, 0, 0, 2, 0x10, 0);
		o->distY = 0x3D;
		arcAnim(o, P(0x1574e));
		o->st = 1;
		break;
	case 1:
		if (o->distY > 1 && !FRAME(15))
			o->distY -= 4;
		if (!by || by->st == 6)
			o->st = 2;
		break;
	default:
		if (!FRAME(7) && ++o->distY >= 0x28) {
			arcDelete(o);
			return;
		}
	}
	if (over(&o->v30)) {
		o->v30 = o->distY;
		on(o, AF_SHOWN);
	} else {
		off(o, AF_SHOWN);
	}
	if (o->kind == 0x4D && o->st == 1 && o->distY <= 1 && !FRAME(15)) {
		o->damage.valid = false;
		on(o, AF_SHOWN | AF_ATTACKS);
	} else {
		off(o, AF_ATTACKS);
	}
}

// ---- Those that hover: Baxter, and the Foot's flyers with him

// Round and round its target, one way and the other by turns, closing on its depth (13724, 13fc8)
static void hover(Arc* o, int lowX, int highX, int lowY, int highY, bool wide)
{
	if (!FRAME(wide ? 63 : 127) || !o->target)
		wander(o);
	if (!o->target)
		return;
	bool beyond = (o->x >> 8) >= playerX(o->target);
	int turn = beyond ? 12 : 4;
	o->v46 = (o->v46 + ((beyond ^ !o->v2d) ? -o->v44 : o->v44)) & 0xFFF;
	if (o->v46 >> 8 == turn)
		o->v2d ^= 1;
	int way = o->v46 >> 8;
	o->x += kRound[way][0];
	o->y += wide ? kRound[way][1] * 3 / 2 : kRound[way][1];
	o->y += playerY(o->target) > (o->y >> 8) ? 0x100 : -0x100;
	if (o->x < lowX)
		o->x = lowX;
	if (o->x > highX)
		o->x = highX;
	if (o->y < lowY)
		o->y = lowY;
	if (o->y > highY)
		o->y = highY;
	right(o, (o->x >> 8) < playerX(o->target));
}

static int bob(int i) // 141b4, 138b4: up and down, over 64 frames
{
	static const uint8_t kBob[16] = { 0, 1, 2, 4, 6, 8, 11, 14, 16, 18, 20, 22, 23, 23, 24, 24 };
	i = i >> 1 & 31;
	return kBob[i < 16 ? i : 31 - i] * 256;
}

//@ 5c > 5e
static int baxterHeight(const Arc* o) // (higher over the far half, where the pipes are: 14176)
{
	int step = ((o->y >> 8) - 0x30) / 4;
	step = step < 0 ? 0 : step > 14 ? 14 : step;
	return (0x2C + 2 * step) * 256;
}

static int baxterWait(void)
{
	static const uint8_t kWait[8] = { 0x60, 0x40, 0x20, 0x18, 0x14, 0x10, 0x0E, 0x0C };
	int t = kWait[arcRandom(8)] - gWorld.scene->difficulty * 8;
	return t > 0 ? t : 1;
}

static void baxter(Arc* o) // 13c16: he drops Mousers, and won't stay for ever
{
	static const uint8_t kMost[5] = { 6, 7, 8, 9, 9 };
	const int lowX = 0x3C000, highX = 0x47000;
	switch (o->st) {
	case 0:
		switch (o->sub) {
		case 0:
			setHurt(o, 7, 16, 1, 0, 0, 12);
			begin(o, P(0x15c70));
			o->coll |= AC_SHADOW;
			gWorld.enemies++;
			o->sub = 1;
			break;
		case 1: // (once he's the only one left)
			if (gWorld.enemies + arcSoldiersIn() > 1 || !gWorld.listDone)
				break;
			o->v30 = 0x64;
			o->sub = 2;
			break;
		case 2:
			if (!count(&o->v30))
				break;
			sound("Object_FlyingSkate_Roll");
			o->vx = -0x300;
			o->vy = 0;
			o->vz = 0x100;
			o->sub = 3;
			break;
		default:
			moveAll(o);
			if (o->z > 0x4000)
				o->z = 0x4000;
			if (o->x >= highX)
				break;
			on(o, AF_HURTABLE);
			o->v46 = 0x800;
			o->v2d = 1;
			o->v44 = 0x20;
			o->v24 = 0xE10;
			wander(o);
			o->v30 = baxterWait();
			o->st = 1;
		}
		break;
	case 1:
		if (!o->v24) { // (time's up: away)
			hover(o, lowX, highX, 0x1800, 0x7800, true);
			o->z += 0x100;
			if (o->z >= 0xE000)
				leave(o);
			break;
		}
		o->v24--;
		o->z = baxterHeight(o) + bob(o->v2f++);
		hover(o, lowX, highX, 0x1800, 0x7800, true);
		if (!over(&o->v30))
			break;
		o->v30 = baxterWait();
		if (gWorld.enemies + arcSoldiersIn() > kMost[gWorld.players > 4 ? 4 : gWorld.players] || (o->y >= 0x3800 && o->y < 0x6800))
			break;
		if (arcNew(0x5E, 0, o->x, o->y + 0x280, o->z - 0x800)) {
			gWorld.enemies++;
			arcAnim(o, P(0x15c74));
			o->st = 2;
		}
		break;
	case 2:
		o->z = baxterHeight(o) + bob(o->v2f++);
		hover(o, lowX, highX, 0x1800, 0x7800, true);
		if (animDone(o)) {
			o->st = 1;
			arcAnim(o, P(0x15c70));
			o->v30 = baxterWait();
		}
		break;
	case BLOWN:
		off(o, AF_HURTABLE);
		sound("Buzzer_Explosion");
		if (o->life > 0) {
			o->stun = 1;
			o->v30 = 0x1E;
			o->st = REACTING;
			arcAnim(o, P(0x15c78));
		} else {
			o->st = 6;
			o->sub = 0;
			o->v2f = 0;
			arcBeaten(o, BOSS_SCORE);
			arcAnim(o, P(0x15c7c));
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
		}
		break;
	case REACTING:
		o->z = baxterHeight(o) + (FRAME(2) ? 0x500 : FRAME(4) ? 0x200 : 0x800);
		if (count(&o->v30)) {
			on(o, AF_HURTABLE);
			o->st = 1;
			arcAnim(o, P(0x15c70));
		}
		break;
	default: {
		static const int8_t kBursts[4][2] = { { 0, 0 }, { -0x20, -0x40 }, { 0x20, -0x40 }, { 0, -0x20 } };
		if (o->sub == 0) {
			explodeAt(o, kBursts[o->v2f][0] * 256, kBursts[o->v2f][1] * 256);
			o->v30 = 12;
			o->sub = 1;
		} else if (o->sub == 1) {
			if (count(&o->v30)) {
				gWorld.allClear = true;
				o->sub = ++o->v2f == 4 ? 2 : 0;
			}
		} else if (animDone(o)) {
			leave(o);
		}
	}
	}
}

//@ 5e
static void droppedMouser(Arc* o) // 142c2
{
	if (!o->st) {
		setHurt(o, 0, 16, 1, 0, 0, 6);
		on(o, AF_SHOWN);
		o->coll |= AC_SHADOW;
		o->st = 1;
		arcAnim(o, P(0x15d4a));
		return;
	}
	o->z -= 0x400;
	int ground = o->y >= 0x4800 ? 0x1800 : 0; // (the ledge along the far wall)
	if (o->z > ground)
		return;
	gWorld.enemies--;
	o->z = 0;
	arcBecomeSoldier(o, 0x4E);
}

//@ 54 > 55 57
static int flyerWait(void)
{
	static const uint8_t kWait[4] = { 0x60, 0x48, 0x28, 0x20 };
	int t = kWait[arcRandom(4)] - gWorld.scene->difficulty * 8;
	return t > 0 ? t : 1;
}

static void flyerLook(Arc* o)
{
	static const uint8_t kLook[16] = { 1, 1, 2, 2, 2, 2, 2, 1, 1, 1, 0, 0, 0, 0, 0, 1 };
	o->phase = kLook[o->v46 >> 8 & 15];
	look(o, PT(0x1584e, o->phase * 4 + (FRAME(12) >> 2), 12));
}

static void flyer(Arc* o) // 133e2: a soldier on a flying machine
{
	const int low = gWorld.scroll - 0x140, high = gWorld.scroll - 0x10;
	switch (o->st) {
	case 0:
		if (!o->sub) {
			setHurt(o, 7, 2, 1, 0, 0, 10);
			gWorld.enemies++;
			begin(o, P(0x1587e));
			o->boss = false;
			o->v46 = (9 + (o->param & 7)) << 8 & 0xFFF;
			o->v44 = 0x10 * (1 + (o->param & 3));
			o->v2d = o->param < 3;
			o->v2f = o->param * 4;
			o->coll |= AC_SHADOW;
			o->v30 = 0x12;
			o->sub = 1;
			break;
		}
		o->z += 0x100;
		if (o->z < 0x2C00 && !over(&o->v30))
			break;
		on(o, AF_HURTABLE);
		wander(o);
		o->v30 = flyerWait();
		o->v24 = 0x708;
		o->st = 1;
		break;
	case 1:
		hover(o, low * 256, high * 256, 0x1000, 0x7C00, false);
		flyerLook(o);
		if (o->v24 <= 0) {
			o->z += 0x100;
			if (o->z >= 0xE000)
				leave(o);
			break;
		}
		o->v24--;
		o->z = 0x2C00 + bob(o->v2f++);
		if (over(&o->v30)) {
			o->v30 = 0;
			o->v31 = 4;
			o->st = 2;
		}
		break;
	case 2:
		o->z = 0x2C00 + bob(o->v2f++);
		hover(o, low * 256, high * 256, 0x1000, 0x7C00, false);
		if (!over(&o->v30))
			break;
		if (over(&o->v31)) {
			o->v30 = flyerWait();
			o->st = 1;
			break;
		}
		{
			static const int8_t kFrom[3][2] = { { -6, -0x1A }, { -0x18, -0x0B }, { -0x10, -0x0E } };
			arcChild(o, 0x55, o->phase, kFrom[o->phase][0], 0, kFrom[o->phase][1]);
		}
		o->v30 = 7;
		break;
	case BLOWN:
		off(o, AF_HURTABLE);
		sound("Buzzer_Explosion");
		if (o->life > 0) {
			o->stun = 1;
			o->v30 = 0x1E;
			o->st = REACTING;
		} else {
			o->st = 6;
			arcBeaten(o, SOLDIER_SCORE);
			arcAnim(o, P(0x15882));
			arcNew(0x57, 0, o->x, o->y - 0x1600, o->z);
		}
		break;
	case REACTING:
		if (count(&o->v30)) {
			on(o, AF_HURTABLE);
			o->st = 1;
		}
		break;
	default:
		if (animDone(o))
			leave(o);
	}
}

//@ 55
static void flyerShot(Arc* o) // 13a78
{
	static const int16_t kGo[3][2] = { { -0x200, -0x200 }, { -0x400, 0 }, { -0x200, 0x200 } };
	int l = o->param % 3;
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (isRight(o) ? 0x80 : 0), 0, 0, 2, 3, 4);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = isRight(o) ? -kGo[l][0] : kGo[l][0];
		o->vy = kGo[l][1];
		o->vz = -0x400;
		sound("Buzzer_Shoot");
		o->st = 1;
		arcAnim(o, PT(0x15938, l * 2, 6));
		break;
	case 1:
		if (animDone(o)) {
			arcAnim(o, PT(0x15938, l * 2 + 1, 6));
			o->st = 2;
		}
		break;
	case 2:
		moveAll(o);
		if (o->flags & AF_HAS_HIT || o->z < 0) {
			bool hit = o->flags & AF_HAS_HIT;
			off(o, AF_ATTACKS);
			if (!hit) {
				o->z = 0;
				on(o, AF_ATTACKS);
			}
			arcAnim(o, hit ? P(0x14aa6) : P(0x15950));
			o->st = 3;
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- Krang

//@ 65 > 66 67
static void krangPick(Arc* o, int after) // e4ca
{
	static const uint8_t kNext[8][4] = { { 16, 0, 0, 0 }, { 5, 11, 0, 0 }, { 6, 4, 6, 0 }, { 8, 0, 3, 5 }, { 12, 0, 0, 4 }, { 14, 0, 0, 2 }, { 16, 0, 0, 0 }, { 16, 0, 0, 0 } };
	int r = arcRandom(16), i = 3;
	while (i >= 0 && (r -= kNext[after][i]) >= 0)
		i--;
	if (i < 0)
		i = 2;
	if (i == 0 && !wander(o))
		i = 3;
	o->st = 1;
	o->sub = (uint8_t)i;
	o->v2f = 0;
	o->v31 = kStroll[arcRandom(8)];
	if (i == 0) {
		arcAnim(o, P(0xeca4));
	} else if (i == 3) {
		sound("VO\\Krang\\Invincible_Laugh");
		arcAnim(o, P(0xecb4));
	}
}

static void krangFeet(Arc* o, int from)
{
	o->v2f = from;
	o->st = 3;
	o->sub = 0;
	arcAnim(o, o->v24 >= 0x1E ? P(0xecac) : P(0xecd4));
}

static void krang(Arc* o) // df5e
{
	if (o->st >= 1 && o->st <= 3 && o->v2a_safe > 0 && count(&o->v2a_safe))
		on(o, AF_HURTABLE);
	switch (o->st) {
	case 0:
		switch (o->sub) {
		case 0:
			setHurt(o, 0, 10, 1, 3, 3, 9);
			o->v24 = 0x34 + 2 * gWorld.players;
			begin(o, P(0xec9c));
			off(o, AF_SHOWN);
			gWorld.enemies++;
			o->sub = 1;
			break;
		case 1: { // (once he's been beamed in)
			const Arc* beam = arcFind(0x68);
			if (beam && beam->st == 2 && ++o->v48 >= 70) // (Shredder's Revenge's is wider than the way he comes by: not before it's open)
				on(o, AF_SHOWN);
			if (beam)
				break;
			on(o, AF_SHOWN);
			o->sub = 2;
			sound("Cutscene_Stage15_KrangLand");
			arcAnim(o, P(0xeca0));
			break;
		}
		default:
			if (!animDone(o))
				break;
			on(o, AF_HURTABLE | AF_ATTACKS);
			o->coll |= AC_SHADOW;
			krangPick(o, 0);
		}
		break;
	case 1: {
		int side = o->sub != 3 ? someoneBy(o, 11, 0x3A) : 0;
		if (side && arcRandom(16) >= 7) {
			o->dmgA = 3;
			o->dmgB = 3;
			o->damage.valid = false;
			if (arcRandom(2)) {
				krangFeet(o, 2);
			} else { // his fist
				right(o, side > 0);
				o->react = side > 0 ? 0x80 : 0;
				o->st = 2;
				o->sub = 0;
				arcAnim(o, P(0xeca8));
			}
			break;
		}
		if (o->sub < 3) {
			if (!FRAME(15))
				sixteenth(o, false, o->sub == 2 ? 3 : 2, 4);
			moveFlat(o);
			keepIn(o, 0x1000, 0x8000);
			if (!over(&o->v31))
				break;
		} else if (!animDone(o)) {
			break;
		}
		if (!someoneAhead(o, 11, 0x3E, 0x400)) {
			krangPick(o, o->sub + 1);
			break;
		}
		switch (arcRandom(8)) {
		case 0: case 3: case 6:
			krangFeet(o, 1);
			break;
		case 1: case 4:
			krangFeet(o, 0);
			break;
		case 2: case 5: // his ray
			o->st = 2;
			o->sub = 1;
			arcAnim(o, P(0xecb0));
			break;
		default:
			krangPick(o, 7);
			o->sub = 3;
			arcAnim(o, P(0xecb4));
		}
		break;
	}
	case 2:
		if (o->sub == 2) {
			if (gWorld.krangBeam)
				break;
			on(o, AF_HURTABLE);
			krangPick(o, 6);
		} else if (animDone(o)) {
			if (!o->sub) {
				krangPick(o, 6);
				break;
			}
			off(o, AF_HURTABLE);
			o->sub = 2;
			arcAnim(o, P(0xecd0));
			if (arcChild(o, 0x66, 0, -0x45, -2, 0x32))
				gWorld.krangBeam = 1;
		}
		break;
	case 3: // out of his shoulders, five at a time
		if (o->sub == 0) {
			if (!animDone(o))
				break;
			off(o, AF_HURTABLE);
			for (int i = 4; i >= 0; i--) {
				Arc* a = arcChild(o, 0x67, o->v2f, -0x16, -2, o->v2f ? 0x5E : 0x66);
				if (!a)
					break;
				a->v30 = 2 * i;
				a->v31 = i == 0;
				gWorld.krangArms++;
			}
			sound("MetalHead_MissileShoot");
			o->sub = 1;
		} else if (o->sub == 1) {
			if (gWorld.krangArms > 0)
				break;
			o->v30 = 0x14;
			on(o, AF_HURTABLE);
			o->sub = 2;
		} else if (over(&o->v30)) {
			krangPick(o, 7);
		}
		break;
	case BLOWN:
		sound("Slash_ShellImpact");
		off(o, AF_HURTABLE);
		o->life = 10;
		o->stun = 1;
		if (--o->v24 > 0) {
			o->st = REACTING;
			arcAnim(o, P(0xecb8));
		} else {
			off(o, AF_ATTACKS);
			o->st = 6;
			o->sub = 0;
			o->v2f = 0;
			arcBeaten(o, BOSS_SCORE);
			arcAnim(o, P(0xeccc));
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
			sound("VO\\Krang\\KO");
		}
		break;
	case REACTING:
		if (animDone(o)) {
			o->v2a_safe = 12;
			krangPick(o, 6);
		}
		break;
	case 6: {
		static const int8_t kBursts[10][2] = { { 0, 0x10 }, { -0x28, 0x40 }, { 0x28, 0x40 }, { -0x50, 4 }, { 0x50, 0 }, { 0, 0 }, { -0x50, 0x38 }, { 0x50, 0x38 }, { -0x28, 0 }, { 0x28, 0 } };
		switch (o->sub) {
		case 0:
			o->v30 = 0x8C;
			o->sub = 1;
			break;
		case 1:
			if (count(&o->v30)) {
				o->sub = 2;
				arcAnim(o, P(0xecbc));
			}
			break;
		case 2:
			explodeAt(o, kBursts[o->v2f][0] * 256, kBursts[o->v2f][1] * 256);
			o->v30 = 14;
			o->sub = 3;
			break;
		default: // (his head comes out, and hovers while the body goes up)
			if (animDone(o))
				o->z = 0x4000 + bob(gWorld.frame) * 4 / 3;
			if (!count(&o->v30))
				break;
			o->sub = 2;
			if (++o->v2f == 10) {
				o->st = 7;
				o->sub = 0;
			}
		}
		break;
	}
	default:
		switch (o->sub) {
		case 0:
			arcAnim(o, P(0xecc0));
			sound("VO\\Krang\\Invincible_Laugh");
			o->sub = 1;
			break;
		case 1:
			o->z = 0x4000 + bob(gWorld.frame) * 4 / 3;
			if (animDone(o)) {
				arcAnim(o, P(0xecc4));
				o->vz = 0x280;
				o->sub = 2;
			}
			break;
		case 2:
			o->z -= o->vz;
			o->vz -= 0x20;
			if (o->vz < 0) {
				sound("Object_Explosion_01");
				arcAnim(o, P(0xecc8));
				o->vz = 0x500;
				o->sub = 3;
			}
			break;
		default:
			o->z += o->vz;
			if (o->z >= 0xF000)
				leave(o);
		}
	}
}

//@ 66
static void krangRay(Arc* o) // eb80
{
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (isRight(o) ? 0x80 : 0), 0, 0, 4, 3, 8);
		on(o, AF_SHOWN);
		o->vx = isRight(o) ? 0x680 : -0x680;
		o->st = 1;
		arcAnim(o, P(0xf674));
		break;
	case 1:
		if (animDone(o)) {
			on(o, AF_ATTACKS);
			sound("Krang_LaserBeam");
			o->st = 2;
			arcAnim(o, P(0xf678));
		}
		break;
	default:
		o->x += o->vx;
		if (o->flags & AF_GONE || abs(screenX(o) - 0x100) > 0xE0) {
			gWorld.krangBeam = 0;
			arcDelete(o);
		}
	}
}

//@ 67
static void krangMissile(Arc* o) // e9c6
{
	static const int16_t kGo[3][2] = { { -0x7F2, -0x441 }, { -0x65D, -0x65D }, { -0x441, -0x7F2 } };
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (isRight(o) ? 0x80 : 0), 0, 0, 3, 3, 8);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->vx = isRight(o) ? -kGo[o->param % 3][0] : kGo[o->param % 3][0];
		o->vz = kGo[o->param % 3][1];
		o->st = 1;
		arcAnim(o, PT(0xf760, o->param % 3, 3));
		break;
	case 1:
		if (over(&o->v30)) {
			gWorld.krangArms--;
			o->st = 2;
		}
		break;
	case 2:
		moveAll(o);
		if (o->z >= 0)
			break;
		if (!o->v31) {
			arcDelete(o);
			break;
		}
		o->z = 0;
		o->st = 3;
		arcAnim(o, P(0xf76c));
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 68
static void transporter(Arc* o) // e956
{
	switch (o->st) {
	case 0:
		on(o, AF_SHOWN);
		o->st = 1;
		arcAnim(o, COL(P(0x15e02), 8));
		break;
	case 1:
		if (animDone(o)) {
			sound("Object_WarpPortalElectric_01");
			o->st = 2;
			arcAnim(o, COL(P(0x15e06), 8));
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- Shredder: he and his doubles

//@ 0f > 6c 6d
#define HELMET(o, with, without) ((o)->life & 0x80 ? (with) : (without))

static void shredderLook(Arc* o)
{
	if (above(o))
		look(o, HELMET(o, A(0x5b07e), A(0x5b0c0)));
	else
		look(o, HELMET(o, A(0x5b22a), A(0x5b26c)));
	right(o, playerX(o->target) > (o->x >> 8));
}

static int shredderHealth(int row)
{
	static const uint16_t kHealth[4][8] = { { 0xff70, 0xff70, 0xff70, 0xff80, 0xff90, 0xffa0, 0xffb0, 0xffc0 },
		                                    { 0x010a, 0x010a, 0x010a, 0x010c, 0x010c, 0x010e, 0x010e, 0x0110 },
		                                    { 0xff10, 0xff10, 0xff10, 0xff12, 0xff14, 0xff16, 0xff18, 0xff1a },
		                                    { 0x0108, 0x0108, 0x0108, 0x010a, 0x010a, 0x010c, 0x010c, 0x010e } };
	return kHealth[row][rank()];
}
static void setHealth(Arc* o, int health) { o->life = health >> 8; o->stun = health & 0xFF; }

static void shredderMove(Arc* o)
{
	switch (o->move) {
	case 0xEC: // his entrance: once Krang's gone
		switch (o->sub) {
		case 0:
			if (gWorld.enemies > 1 || gWorld.frame < 60)
				break;
			on(o, AF_SHOWN);
			sound("Shredder_Electric");
			o->sub = 1;
			arcAnim(o, A(0x5ad40));
			break;
		case 1:
			if (!animDone(o))
				break;
			o->vx = 0;
			o->vy = -0x100;
			o->v48 = 0x20;
			o->coll |= AC_SHADOW;
			if (gAudioHooks && gAudioHooks->playMusic)
				gAudioHooks->playMusic("BOSS_Shrdr_Loop", "", true, false, 1);
			o->sub = 2;
			arcAnim(o, A(0x5b07e));
			break;
		default:
			moveFlat(o);
			if (count(&o->v48)) {
				setHealth(o, shredderHealth(0));
				roam(o);
			}
		}
		break;
	case 0xF0: // splits in two
		if (!o->sub) {
			off(o, AF_HURTABLE);
			arcAnim(o, HELMET(o, A(0x5b032), A(0x5b03c)));
			o->vy = 0;
			o->vx = 0x100;
			o->v48 = 0x20;
			o->timer = 1;
			o->sub = 1;
			Arc* c = arcChild(o, 0x0F, 0x80, 0, 0, 0);
			if (c)
				c->life = o->life;
			sound("SuperShredder_TeleportOut");
			break;
		}
		o->flags ^= AF_SHOWN;
		moveFlat(o);
		if (count(&o->v48))
			roam(o), on(o, AF_SHOWN);
		break;
	case 0x1A8: // (a double, coming out of him)
		if (!o->sub) {
			arcAnim(o, HELMET(o, A(0x5b032), A(0x5b03c)));
			o->vy = 0;
			o->vx = -0x100;
			o->v48 = 0x20;
			o->sub = 1;
			break;
		}
		o->flags ^= AF_SHOWN;
		moveFlat(o);
		if (count(&o->v48)) {
			setHealth(o, shredderHealth(o->life & 0x80 ? 2 : 3));
			on(o, AF_SHOWN);
			roam(o);
		}
		break;
	case 0xF4: // round to his target's side, in line, then in
		switch (o->sub) {
		case 0:
			o->timer = 0xF0;
			shredderLook(o);
			o->sub = 1;
			break;
		case 1:
			shredderLook(o);
			if (o->distX >= 0x40) {
				o->vx = 0;
				o->vy = above(o) ? 0x180 : -0x180;
			} else {
				o->vy = 0;
				o->vx = o->flag45 ? 0x180 : -0x180;
			}
			if (o->distY < 3)
				o->sub = 2;
			moveFlat(o);
			break;
		case 2:
			if (arcRandom(8)) {
				o->sub = 4;
				break;
			}
			o->sub = 3;
			arcAnim(o, HELMET(o, A(0x5b9b2), A(0x5b9be)));
			break;
		case 3:
			if (animDone(o)) {
				o->sub = 4;
				shredderLook(o);
			}
			break;
		default:
			shredderLook(o);
			o->vy = 0;
			o->vx = o->distX < 0x10 ? 0 : playerX(o->target) > (o->x >> 8) ? 0x180 : -0x180;
			if (o->distY >= 3)
				o->sub = 1;
			moveFlat(o);
		}
		break;
	case 0xF8: // straight at him
		if (!o->sub) {
			o->timer = 1;
			o->v40 = 1;
			o->sub = 1;
			shredderLook(o);
		}
		if (count(&o->v40)) {
			shredderLook(o);
			aim(o, o->target, 0x180);
			o->v40 = 8;
		}
		if (o->distX >= 0x3C || o->distY >= 0x20)
			moveFlat(o);
		break;
	case 0xFC: // braced, then strikes
		if (!o->sub) {
			arcAnim(o, HELMET(o, A(0x5b6ee), A(0x5b6f8)));
			off(o, AF_ATTACKS | AF_HURTABLE | AF_HAS_HIT);
			o->timer = 0x1E;
			o->sub = 1;
		} else if (count(&o->timer)) {
			o->phase = 0;
			strike(o, o->distX < 0x20 ? 0xA8 : o->distX < 0x28 ? 0xA0 : 0xAC);
		}
		break;
	case 0x100: // backs off, and gloats while his target's down
		switch (o->sub) {
		case 0: {
			o->timer = 0x40;
			o->v48 = 0x28;
			shredderLook(o);
			aim(o, o->target, 0x100);
			o->vx = -o->vx;
			o->vy = -o->vy;
			o->sub = 1;
			break;
		}
		case 1:
			shredderLook(o);
			moveFlat(o);
			if (count(&o->v48)) {
				o->sub = 2;
				sound("VO\\Shredder\\Callout");
				arcAnim(o, HELMET(o, A(0x5b032), A(0x5b03c)));
			}
			break;
		default:
			if (!playerDown(o->target)) {
				o->phase = 0;
				o->timer = 0;
			}
		}
		break;
	case 0xA0:
	case 0xA4:
	case 0xA8:
	case 0xAC:
		if (!o->sub) {
			arcAnim(o, o->move == 0xA0   ? HELMET(o, A(0x5b91e), A(0x5b968))
			           : o->move == 0xA4 ? HELMET(o, A(0x5bb0a), A(0x5bb54))
			           : o->move == 0xA8 ? HELMET(o, A(0x5b73a), A(0x5b784))
			                             : HELMET(o, A(0x5bd3e), A(0x5bd88)));
			startAttack(o, o->move <= 0xA4 ? 2 : 7, o->move <= 0xA4 ? 3 : o->move == 0xA8 ? 1 : 2, o->move <= 0xA4 ? 1 : 3);
			on(o, AF_ATTACKS);
			o->sub = 1;
		} else if (animDone(o)) {
			roam(o);
		}
		break;
	case 0xB0: // the ray that ends a turtle's fight
		switch (o->sub) {
		case 0:
			o->v48 = 0xF0;
			o->sub = 1;
			shredderLook(o);
			break;
		case 1:
			shredderLook(o);
			if (o->distX >= 0x50 || atEdgeAhead(o)) {
				o->vx = 0;
				o->vy = above(o) ? 0x280 : -0x280;
			} else {
				o->vy = 0;
				o->vx = isRight(o) ? -0x280 : 0x280;
				if (o->coll & (isRight(o) ? AC_LEFT : AC_RIGHT)) {
					o->vx = 0;
					o->vy = above(o) ? 0x280 : -0x280;
				}
			}
			moveFlat(o);
			if (count(&o->v48) || o->distY < 3) {
				o->sub = 2;
				arcAnim(o, A(0x5bf4c));
			}
			break;
		case 2:
			if (animDone(o)) {
				o->v48 = 12;
				o->sub = 3;
				arcAnim(o, A(0x5bf8a));
			}
			break;
		case 3:
			if (!count(&o->v48))
				break;
			right(o, playerX(o->target) > (o->x >> 8));
			arcChild(o, 0x6D, 0, -0x10, 1, 0);
			sound("Shredder_Electric");
			o->v48 = 0x3C;
			o->sub = 4;
			arcAnim(o, A(0x5bfae));
			break;
		default:
			if (count(&o->v48)) {
				gWorld.eggs = false;
				roam(o);
			}
		}
		break;
	}
}

static void shredder(Arc* o) // 52778
{
	static const int16_t kRay[8] = { 0x258, 0x258, 0x258, 0x21c, 0x1e0, 0x1a4, 0x168, 0x12c };
	static const uint8_t kStrike[8] = { 6, 6, 6, 6, 5, 4, 3, 2 }, kBrace[8] = { 8, 8, 8, 7, 6, 5, 4, 3 };
	static const uint8_t kDoubles[5] = { 0, 3, 6, 9, 12 };
	bool real = !(o->param & 0x80);
	switch (o->st) {
	case 0: {
		int life = o->life;
		o->target = nearestPlayer(o);
		o->t23 = 0x10;
		gWorld.enemies++;
		setHurt(o, 0, real ? 0xFF : life, 0x70, 0, 0, 4);
		o->boss = true;
		o->v24 = 3;
		o->v31 = kBrace[rank()];
		o->v4a = kStrike[rank()];
		o->v46 = kRay[rank()];
		o->st = 1;
		o->move = real ? 0xEC : 0x1A8;
		if (real)
			gWorld.clones = 0;
		else
			on(o, AF_SHOWN);
		arcAnim(o, real ? A(0x5ad40) : HELMET(o, A(0x5b032), A(0x5b03c)));
		break;
	}
	case 1:
		shredderMove(o);
		break;
	case ROAMING: {
		retarget(o);
		bool down = playerDown(o->target);
		if (o->flags & AF_HURTABLE) {
			if (real && gWorld.players >= gWorld.enemies && gWorld.clones < kDoubles[gWorld.players > 4 ? 4 : gWorld.players]) {
				gWorld.clones++;
				o->move = 0xF0;
				o->sub = 0;
			} else if (gWorld.shredderBeaten) { // (the doubles go with him)
				on(o, AF_SHOWN);
				off(o, AF_HURTABLE);
				o->move = 0xDC;
				o->st = REACTING;
				o->sub = 0;
				break;
			} else {
				if (o->phase == 0 && o->distX < 0x40 && o->distY < 0x40) {
					o->phase = 1;
					o->timer = 0;
					o->flag45 = playerX(o->target) < (o->x >> 8);
				} else if (o->phase == 1 && (o->distX >= 0x50 || o->distY >= 0x50)) {
					o->phase = 0;
					o->timer = 0;
				}
				if (o->phase == 1) {
					if (down) {
						o->phase = 3;
						o->timer = 0;
					} else if (count(&o->v31)) {
						o->v31 = kBrace[rank()];
						if (o->distY < 6 && o->distX < 0x50 && o->target->c.cvt->canCurrentlyDoDamage(&o->target->c)) {
							o->phase = 2; // (he's being swung at)
							o->timer = 0;
						}
					}
				}
				if (!down && o->phase != 2) {
					if (count(&o->v4a)) {
						o->v4a = kStrike[rank()];
						int m = o->distY > 5 ? 0 : o->distX < 0x20 ? 0xA8 : o->distX < 0x28 ? 0xA0 : o->distX < 0x32 ? 0xAC : o->distX < 0x50 ? 0xA4 : 0;
						if (m) {
							strike(o, m);
							break;
						}
					}
					if (o->life & 0x80 && !gWorld.eggs && count(&o->v46)) {
						o->v46 = kRay[rank()];
						gWorld.eggs = o->v49 = true;
						strike(o, 0xB0);
						break;
					}
				}
				if (o->timer <= 0) {
					static const int16_t kMoves[4] = { 0xF8, 0xF4, 0xFC, 0x100 };
					o->move = kMoves[o->phase & 3];
					o->sub = 0;
				}
			}
		}
		shredderMove(o);
		break;
	}
	case STRIKING:
		distTo(o, o->target);
		shredderMove(o);
		break;
	case BLOWN:
		sound("Slash_ShellImpact");
		off(o, AF_ATTACKS);
		on(o, AF_SHOWN);
		if (o->v49) {
			gWorld.eggs = false;
			o->v49 = 0;
		}
		if (o->life <= 0)
			arcBeaten(o, real ? BOSS_SCORE : 0); // (Shredder's Revenge's own doubles have none either)
		o->move = o->life <= 0 ? (real ? 0xD8 : 0xDC) : o->stun <= 0 ? 0xCC : fromBehind(o) ? 0xD4 : 0xD0;
		o->st = REACTING;
		o->sub = 0;
		break;
	default:
		switch (o->move) {
		case 0xCC: // his helmet's knocked off
			if (!o->sub) {
				o->v48 = 12;
				o->sub = 1;
				arcAnim(o, A(0x5b572));
			} else {
				if (o->v48 > 0 && count(&o->v48))
					arcChild(o, 0x6C, 0, 0x18, 0, 0x28);
				if (animDone(o)) {
					setHealth(o, shredderHealth(real ? 1 : 3));
					roam(o);
				}
			}
			break;
		case 0xD0:
		case 0xD4:
			if (!o->sub) {
				bool back = o->move == 0xD4;
				o->vx = 0;
				o->v48 = 0;
				if (count(&o->v24)) {
					o->v24 = 3;
					o->v48 = 0x10;
					o->vy = 0;
					o->vx = isRight(o) != back ? -0x200 : 0x200;
				}
				o->sub = 1;
				arcAnim(o, back ? HELMET(o, A(0x5b532), A(0x5b552)) : HELMET(o, A(0x5b4f2), A(0x5b512)));
			} else {
				if (o->v48 > 0) {
					o->v48--;
					moveFlat(o);
				}
				if (animDone(o))
					roam(o);
			}
			break;
		case 0xD8:
			if (o->sub <= 2) {
				if (fall(o, A(0x5b592), A(0x5b5a8))) {
					gWorld.shredderBeaten = true;
					gWorld.allClear = true;
					if (gAudioHooks && gAudioHooks->stopMusic)
						gAudioHooks->stopMusic(1);
					sound("VO\\Shredder\\KORnd");
					o->v48 = 0x78;
					o->sub = 3;
				}
			} else if (o->sub == 3 && count(&o->v48)) {
				o->sub = 4; // (he stays where he fell)
				gWorld.enemies--;
			}
			break;
		default: // a double's gone
			if (!o->sub) {
				off(o, AF_HURTABLE);
				arcAnim(o, HELMET(o, A(0x5b4f2), A(0x5b512)));
				o->sub = 1;
			} else if (o->sub == 1) {
				if (animDone(o)) {
					o->v48 = 0x78;
					o->sub = 2;
				}
			} else {
				if (!(o->v48 & 0x10))
					o->flags ^= AF_SHOWN;
				if (count(&o->v48))
					leave(o);
			}
		}
	}
}

//@ 6c
static void helmet(Arc* o) // 4c174
{
	if (!o->st) {
		on(o, AF_SHOWN);
		o->v4a = -1;
		o->vx = isRight(o) ? -0x300 : 0x300;
		o->vz = 0x100;
		o->st = 1;
		arcAnim(o, A(0x5b5be));
	}
	moveAll(o);
	o->vz -= 0x40;
	if (o->z <= 0) {
		o->z = 0;
		o->vz = -o->vz / 2;
		if (++o->v4a == 0)
			arcAnim(o, A(0x5b5c8));
	}
	deleteIfGone(o);
}

//@ 6d
static void shredderRay(Arc* o) // 4c1fc
{
	Arc* by = arcParent(o);
	if (!o->st) {
		setHurt(o, isRight(o) ? 0x98 : 0x18, 0, 0, 10, 3, 4);
		on(o, AF_SHOWN | AF_ATTACKS);
		o->timer = 0x3C;
		o->st = 1;
		arcAnim(o, A(0x5c220));
	} else if (!by || by->st == REACTING || count(&o->timer)) {
		arcDelete(o);
	}
}

ArcThink arcBossThink(int kind)
{
	switch (kind) {
	case 0x0F: return shredder;
	case 0x10: return bebop;
	case 0x11: return rocksteady;
	case 0x1D: case 0x1E: return rockBoss;
	case 0x34: return rockFlame;
	case 0x41: return rubble;
	case 0x48: return flungDoor;
	case 0x49: return shell;
	case 0x4C: case 0x4D: return field;
	case 0x54: return flyer;
	case 0x55: return flyerShot;
	case 0x5C: return baxter;
	case 0x5E: return droppedMouser;
	case 0x5F: return bullet;
	case 0x64: return bebopBolt;
	case 0x65: return krang;
	case 0x66: return krangRay;
	case 0x67: return krangMissile;
	case 0x68: return transporter;
	case 0x6C: return helmet;
	case 0x6D: return shredderRay;
	default: return NULL;
	}
}

// ---- Shredder's Revenge's own animations for theirs, by what they're doing

const char* arcBossSprite(const Arc* o)
{
	if (o->kind >= ARC_THIRD)
		return arcThirdSprite(o);
	if (o->kind >= ARC_SEQUEL)
		return arcTimeSprite(o);
	bool hits = o->flags & AF_ATTACKS;
	bool moving = o->st == ROAMING && (o->vx || o->vy);
	switch (o->kind) {
	case 0x11:
		if (o->st == REACTING && o->move == 0x9C)
			return o->sub <= 1 ? "Fall" : "Ko";
		if (o->st == REACTING && o->move == 0x98)
			return o->sub <= 1 ? "Fall" : o->sub <= 3 ? "Downed" : "Getup";
		if (o->st >= BLOWN)
			return "HitStun";
		if (o->st == STRIKING)
			switch (o->move) {
			case 0x8C: case 0x90: return "Kick";
			case 0x94: return "GunShoot";
			case 0x98:
				if (o->sub < 3)
					return "Walk";
				if (o->sub == 5)
					return "HitStun"; // fallthrough
			default: return hits ? "RhinoCharge" : "ChargeAntic";
			}
		if (o->st <= 1)
			return o->sub == 3 ? "Walk" : "Taunt";
		return o->move == 0xE8 ? "GunShoot" : o->move == 0xC0 || o->move == 0xC8 ? "Taunt" : o->move < 0xC8 ? "Idle" : moving ? "Walk" : "Idle";
	case 0x10:
		if (o->st == REACTING && o->move == 0xB8)
			return o->sub <= 1 ? "Fall" : "Ko";
		if (o->st == REACTING && o->move == 0xB4)
			return o->sub <= 1 ? "Fall" : o->sub <= 3 ? "Down" : "Getup";
		if (o->st >= BLOWN)
			return "Hitstun";
		if (o->st == STRIKING)
			switch (o->move) {
			case 0x7C: return "Punch";
			case 0x80: return "GunShoot";
			case 0x84:
				if (o->sub < 3)
					return "Walk";
				if (o->sub == 5)
					return "Dizzy"; // fallthrough
			default: return hits ? "Charge" : "ChargeAntic";
			}
		if (o->st <= 1)
			return o->sub == 7 ? "Walk" : o->sub == 6 ? "Taunt" : o->sub <= 4 ? "Fallin" : "Idle";
		return o->move == 0xE4 ? "Taunt" : moving ? "Walk" : "Idle";
	case 0x0F:
		if (o->st == REACTING && o->move == 0xD8)
			return o->sub <= 1 ? "Fall" : "Ko";
		if (o->st >= BLOWN)
			return "Hitstun";
		if (o->st == 1)
			return o->move == 0xEC ? (o->sub <= 1 ? "Appear" : "Walk") : "Idle";
		if (o->st == STRIKING)
			switch (o->move) {
			case 0xA0: return "Attack01";
			case 0xA4: return "Savate";
			case 0xA8: return "Attack02";
			case 0xAC: return "Attack03";
			default: return o->sub <= 1 ? "Walk" : "Thunderattack";
			}
		if (o->move == 0x100 && o->sub == 2)
			return "Laugh";
		return moving && o->move != 0xFC && o->move != 0xF0 ? "Walk" : "Idle";
	case 0x65:
		if (o->st == 6)
			return o->sub <= 1 ? "Hitstun" : "Ko";
		if (o->st == 7)
			return NULL; // (his head alone: the arcade's)
		if (o->st >= BLOWN)
			return "Hitstun";
		if (o->st == 3)
			return "Tremorfusion";
		if (o->st == 2)
			return o->sub == 0 ? "Strongkick" : o->sub == 1 ? "Beamstart" : "Beamloop";
		return o->st == 1 && o->sub < 3 ? "Walk" : "Idle";
	case 0x1E:
		if (o->st == 6)
			return o->sub <= 1 ? "Fall" : "Down";
		if (o->st >= BLOWN)
			return "Hitstun";
		if (o->st == 3)
			return (o->v26 & 1) ? "Punch" : "Punchfinisher";
		if (o->st == 2)
			return "Punch"; // (his flamethrower: Shredder's Revenge's stone soldiers have none)
		if (o->st == 1)
			return o->sub < 2 ? "Walk" : o->sub == 3 ? "Spawnloop" : o->sub == 4 ? "Spawnland" : "Idle";
		return o->sub == 3 ? (o->z > 0 ? "Spawnloop" : "Spawnland") : "Idle";
	case 0x1D:
		if (o->st == 6)
			return o->sub <= 1 ? "Fall" : "Ko";
		if (o->st >= BLOWN)
			return "Hitstun";
		if (o->st == 3)
			return "Bazookaswing";
		if (o->st == 2)
			return "Bazookablast";
		return o->st == 1 && o->sub < 2 ? "Walk" : "Idle";
	default:
		return NULL;
	}
}
