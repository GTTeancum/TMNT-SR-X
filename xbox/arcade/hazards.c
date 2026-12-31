// The arcade's hazards, scenery that's hit, entrances and projectiles, each as the arcade's own code runs it (the
// address by each kind is that code's table of states in version X). A kind's function runs once a frame; its object's
// state counts up from 0, and a player's blow puts it in state 4.
#include "actors.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define FRAME(mask) (gWorld.frame & (mask))
enum { BLOWN = 4 }; // the state a blow puts an object in

static void show(Arc* o, int flags, uint32_t anim)
{
	on(o, AF_SHOWN | flags);
	arcAnim(o, anim);
}
static bool count(int* t) { return --*t <= 0; }    // (a timer that acts as it reaches 0)
static bool over(int* t) { return --*t < 0; }      // (one that acts once it's below)
static void enemyIn(void) { gWorld.enemies++; }

// One turned by its sign: moving away from the side it's thrown from
static void throwSide(Arc* o, int vx)
{
	o->vx = isRight(o) ? vx : -vx;
	o->react = (uint8_t)((o->react & 0x7F) | (isRight(o) ? 0x80 : 0));
}

// ---- The burning building

//@ 3e
static void floorFire(Arc* o) // 4a89c
{
	if (!o->st) {
		setHurt(o, 0, 0, 0, 1, 1, 4);
		show(o, AF_ATTACKS, o->param == 0 ? A(0x4a8b0) : o->param == 4 ? A(0x4a8ba) : A(0x4a8c4));
		o->fire = true;
		o->st = 1;
	}
	if (!FRAME(63))
		o->damage.valid = false; // (it burns whoever stays in it, about once a second)
	deleteIfGone(o);
}

//@ 63 > 60
static void ballSpawner(Arc* o) // f8d2
{
	static const int16_t kAt[4] = { 0xA0, 0xD0, 0x100, 0x140 };
	if (!o->st) {
		o->st = 1;
		o->v2f = 3;
		return;
	}
	if (screenX(o) > kAt[o->v2f])
		return;
	Arc* ball = arcNew(0x60, 0, o->x, o->y, o->z);
	if (ball && --o->v2f < 0)
		arcDelete(o);
}

//@ 60 6e
static void giantBall(Arc* o) // f940, and faa0 across the Technodrome's platform on its way down
{
	bool slope = o->kind == 0x6E;
	if (slope && o->st) { // (fb8a)
		o->x += gWorld.riding;
		o->y -= gWorld.riding;
	}
	switch (o->st) {
	case 0:
		setHurt(o, slope ? 0x87 : 7, 16, 16, slope ? 4 : 3, 0x10, 8);
		show(o, 0, slope ? COL(P(0x15d68), 9) : P(0x15d68));
		o->st = 1;
		break;
	case 1:
		o->z -= 0x480;
		if (slope)
			o->x += 0x480;
		if (o->z >= (slope ? 0 : 0x3000))
			break;
		o->z = slope ? 0 : 0x3000;
		o->vx = slope ? 0x3C0 : 0x1E0;
		o->vy = slope ? 0 : -0x1E0;
		o->vz = slope ? 0x4E0 : 0x400;
		o->coll |= AC_SHADOW;
		on(o, AF_ATTACKS);
		sound("Boss_Land");
		shake(3);
		o->st = 2;
		break;
	default:
		moveAll(o);
		o->vz -= slope ? 0x40 : 0x60;
		if (o->y < 0 && !slope) {
			arcDelete(o);
			break;
		}
		if (o->z < 0) {
			o->vz = slope ? 0x4E0 : 0x400;
			o->z = 0;
			sound("Boss_Land");
			shake(2);
		}
		if (slope && screenX(o) >= 0x1A0 + 0x40)
			arcDelete(o);
	}
}

//@ 47
static void lamp(Arc* o) // 4a9ca: falls as a player comes under it
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 1, 3, 3);
		show(o, 0, A(0x4a9da));
		o->st = 1;
		break;
	case 1: {
		distTo(o, nearestPlayer(o));
		if (screenX(o) < 0x100 || (o->distX <= 0x10 && o->distY <= 0x10)) {
			on(o, AF_SHOWN | AF_ATTACKS);
			o->vz = -0x100;
			o->st = 2;
		}
		break;
	}
	case 2:
		o->z += o->vz;
		o->vz -= 0x40;
		if (o->z < 0) {
			o->z = 0;
			off(o, AF_ATTACKS);
			o->st = 3;
			sound("Object_GlassBreak_01");
			arcAnim(o, A(0x4aa16));
		}
		break;
	}
	deleteIfGone(o);
}

//@ 12 > 1a
static void breakingDoor(Arc* o) // 4c400: a soldier comes through it
{
	static const int8_t kPieces[4][3] = { { 0, 0x20 }, { 0x20, 0x20 }, { 0, 0 }, { 0x20, 0 } };
	switch (o->st) {
	case 0:
		show(o, 0, A(0x4c410));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x100)
			break;
		o->st = 2;
		sound("Object_WallBreak");
		arcAnim(o, A(0x4c41a));
		break;
	case 2:
		if (!animDone(o))
			break;
		for (int i = 0; i < 4; i++)
			arcChild(o, 0x1A, i, kPieces[i][0], -8, kPieces[i][1]);
		arcAnim(o, A(0x4c444)); // (himself, in the open doorway)
		o->st = 3;
		break;
	default: // 4c552: he's that soldier from here on (once there's a body for one)
		if (arcSoldier(0, o->x, o->y, o->z))
			arcDelete(o);
		else
			deleteIfGone(o);
	}
}

//@ 1a
static void doorPiece(Arc* o) // 4c564: toward the screen
{
	if (!o->st) {
		show(o, 0, PT(0x4c5d4, o->param & 3, 4));
		aim(o, nearestPlayer(o), 0x500);
		o->vz = 0x100;
		o->st = 1;
	}
	moveFlat(o);
	o->z += o->vz;
	o->vz -= 0x40;
	if (o->z < -0x1000)
		arcDelete(o);
	else
		deleteIfGone(o);
}

//@ 13
static void bashedDoor(Arc* o) // 4c64e: two or three run in through it
{
	switch (o->st) {
	case 0:
		show(o, 0, A(0x4c65e));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > (o->param ? 0xE0 : 0x160))
			break;
		o->v46 = o->param ? 0x1E : 1;
		o->st = 2;
		break;
	case 2:
		if (!count(&o->v46))
			break;
		sound("Object_WallBreak");
		arcAnim(o, A(0x4c668));
		o->st = 3;
		if (gWorld.players >= 3) {
			arcSoldier(0, o->x + 4 * 256, o->y - 0x1000, o->z);
			arcSoldier(0, o->x - 10 * 256, o->y - 0x1400, o->z);
		} else {
			arcSoldier(0, o->x - 3 * 256, o->y - 0x1200, o->z);
		}
		break;
	default:
		if (animDone(o))
			deleteIfGone(o);
	}
}

// ---- The street

//@ 20 > 21
static void hydrant(Arc* o) // fb9c: water runs out the side it's hit toward
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 4, 1, 0, 0, 8);
		show(o, AF_HURTABLE, P(0x1443e));
		o->st = 1;
		break;
	case 2:
		if (!over(&o->v30))
			break;
		if (over(&o->v31)) {
			o->st = 3;
			break;
		}
		{
			Arc* w = arcNew(0x21, 0, o->x + (o->v24 ? -0x2000 : 0x2000), o->y, o->z + 0xA00);
			if (w) {
				w->v2f = (o->v31 == 3 ? 0 : 1) + (o->v31 == 0 ? 1 : 0);
				right(w, !o->v24);
			}
		}
		o->v30 = 4;
		break;
	case BLOWN:
		sound("Object_Firehydrant");
		if (o->life > 0) {
			o->stun = 1;
			o->st = 5;
			o->v30 = 0x28;
			off(o, AF_HURTABLE);
			arcAnim(o, P(0x14442));
			break;
		}
		o->v24 = (o->gotReact & 0x80) != 0;
		arcAnim(o, o->v24 ? P(0x1444a) : P(0x14446));
		o->st = 2;
		o->v30 = 0;
		o->v31 = 4;
		off(o, AF_HURTABLE | AF_ATTACKS);
		break;
	case 5:
		if (!count(&o->v30))
			break;
		o->stun = 1;
		o->st = 1;
		on(o, AF_HURTABLE);
		break;
	}
	deleteIfGone(o);
}

//@ 21
static void water(Arc* o) // fcc8
{
	if (!o->st) {
		setHurt(o, 0, 0, 0, 3, 0x10, 12);
		show(o, AF_ATTACKS, PT(0x144e8, o->v2f & 3, 3));
		throwSide(o, 0x580);
		o->st = 1;
		return;
	}
	deleteIfGone(o);
	o->x += o->vx;
}

//@ 22 59 5a
static void cone(Arc* o) // fdde (a cone, a barrel, a pile): knocked along, taking down whoever it meets
{
	uint32_t still = o->kind == 0x22 ? P(0x1452a) : o->kind == 0x59 ? P(0x1456a) : P(0x15af6);
	uint32_t flying = o->kind == 0x22 ? P(0x1452e) : o->kind == 0x59 ? P(0x1456e) : P(0x15afa);
	switch (o->st) {
	case 0:
		setHurt(o, 4, 1, 1, 3, 0x10, o->kind == 0x5A ? 6 : 4);
		show(o, AF_HURTABLE, still);
		o->st = 1;
		break;
	case 2:
		o->x += o->vx;
		break;
	case BLOWN:
		right(o, o->gotReact & 0x80);
		throwSide(o, o->kind == 0x5A ? 0x600 : 0x500);
		arcAnim(o, flying);
		sound("Object_Cone");
		off(o, AF_HURTABLE);
		on(o, AF_ATTACKS);
		o->st = 2;
		break;
	}
	deleteIfGone(o);
}

//@ 5b
static void sign(Arc* o) // 1091a: swings at whoever's on the side it's hit toward, and comes back
{
	switch (o->st) {
	case 0:
		setHurt(o, 7, 16, 1, 3, 3, 4);
		show(o, AF_HURTABLE, P(0x15b36));
		o->st = 1;
		break;
	case 2:
		if (animDone(o)) {
			off(o, AF_ATTACKS);
			on(o, AF_HURTABLE);
			o->st = 1;
		}
		break;
	case BLOWN:
		arcAnim(o, o->gotReact & 0x80 ? P(0x15b3e) : P(0x15b3a));
		sound("Object_Cone");
		o->life = 16;
		o->stun = 1;
		o->damage.valid = false;
		on(o, AF_ATTACKS);
		off(o, AF_HURTABLE);
		o->st = 2;
		break;
	}
	deleteIfGone(o);
}

//@ 23
static void runnerBehind(Arc* o) // fed2: soldiers who only run by, behind
{
	static const int16_t kBack[4] = { 0, 0x140, 0xA0, -0x20 };
	static const uint8_t kRun[8] = { 0xE0, 0xA0, 0x60, 0x40, 0x30, 0x20, 0x10, 8 };
	switch (o->st) {
	case 0:
		o->vx = o->param & 0x80 ? 0x1C0 : -0x1C0;
		right(o, o->param & 0x80);
		o->x -= kBack[o->param & 3] * 256;
		o->v30 = kRun[arcRandom(8)];
		o->fresh = true;
		if (o->z > 0x1800) {
			o->vz = 0x500;
			o->st = 1;
			show(o, 0, P(0x14598));
		} else {
			o->st = 3;
			show(o, 0, P(0x145a0));
		}
		break;
	case 1:
		o->z -= o->vz;
		if (o->z < 0x1800) {
			o->z = 0x1800;
			arcAnim(o, P(0x1459c));
			o->v30 = 0x40;
			o->st = 2;
		}
		break;
	case 2:
		if (over(&o->v30)) {
			arcAnim(o, P(0x145a0));
			o->v30 = kRun[arcRandom(8)];
			o->st = 3;
		}
		break;
	default:
		if (over(&o->v30)) {
			arcAnim(o, P(0x1459c));
			o->v30 = 0x40;
			o->st = 2;
		} else {
			o->x += o->vx;
		}
		deleteIfGone(o);
	}
}

//@ 25
static void passer(Arc* o) // 10098: goes by; startled when hit
{
	if (!o->st) {
		setHurt(o, 0, 1, 1, 0, 0, 7);
		show(o, AF_HURTABLE, P(0x1461a));
		o->vx = -0x200;
		o->st = 1;
	} else if (o->st == BLOWN) {
		off(o, AF_HURTABLE);
		o->st = 1;
		arcAnim(o, P(0x1461e));
	}
	o->x += o->vx;
	deleteIfGone(o);
}

//@ 26
static void pizza(Arc* o) // 100fc: whoever touches it is healed
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 0, 0, 7);
		show(o, 0, PT(0x14636, o->param < 3 ? o->param : 2, 3));
		o->st = 1;
		break;
	case 1:
		for (int i = 0; i < gWorld.scene->playerCount; i++) {
			Player* p = gWorld.scene->players[i];
			if (!playerIn(p) || playerDown(p) || abs(playerX(p) - (o->x >> 8)) > 20 || abs(playerY(p) - (o->y >> 8)) > 12 ||
			    playerZ(p) > (o->z >> 8) + 24)
				continue;
			p->c.hp = p->c.maxHP;
			sound("Object_Pizza");
			arcAnim(o, PT(0x14646, o->param < 3 ? o->param : 2, 3));
			o->st = 2;
			break;
		}
		deleteIfGone(o);
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 27 > 2a
static void fallingSign(Arc* o) // 101e8: two drop from it as it comes down
{
	static const int16_t kAt[4] = { 0xE0, 0x100, 0x120, 0x150 };
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 0, 0, 4);
		show(o, 0, P(0x1480e));
		o->v44 = kAt[arcRandom(4)];
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > o->v44)
			break;
		for (int side = 0; side < 2; side++) {
			Arc* a = arcNew(0x2A, 0, o->x + (side ? -0x2000 : 0x2000), o->y + 0x100, o->z);
			if (a) {
				right(a, side);
				enemyIn();
			}
		}
		o->vz = 0x480;
		o->y -= 0x1000;
		o->x += 0x1000;
		setHurt(o, 7, 0, 0, 5, 0x10, 0x1C);
		on(o, AF_ATTACKS);
		arcAnim(o, P(0x14812));
		o->st = 2;
		break;
	case 2:
		o->z -= o->vz;
		if (o->z > 0)
			break;
		o->z = 0;
		sound("Object_WallBreak");
		shake(4);
		off(o, AF_ATTACKS);
		o->st = 3;
		break;
	default:
		deleteIfGone(o);
	}
}

//@ 2a
static void dropper(Arc* o) // 102f6: jumps down and is a soldier with a boomerang from there
{
	switch (o->st) {
	case 0:
		o->v30 = 0x28;
		show(o, 0, COL(P(0x14860), 6));
		o->st = 1;
		break;
	case 1:
		if (count(&o->v30)) {
			arcAnim(o, COL(P(0x14864), 6));
			o->vz = 0x400;
			o->vy = 0x100;
			o->st = 2;
		}
		break;
	case 2:
		o->y -= o->vy;
		o->z -= o->vz;
		if (o->z < 0) {
			o->z = 0;
			arcAnim(o, COL(P(0x14868), 6));
			o->v30 = 0x14;
			o->st = 3;
		}
		break;
	default:
		if (count(&o->v30)) {
			gWorld.enemies--;
			arcBecomeSoldier(o, 0x0B);
		}
	}
}

//@ 28 > 33
static void drum(Arc* o) // 10410: three blows, and it goes up
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 3, 1, 0, 0, 7);
		show(o, AF_HURTABLE, P(0x1488a));
		o->st = 1;
		break;
	case 2:
		if (count(&o->v30)) {
			o->st = 3;
			o->v30 = 0x1E;
			arcAnim(o, P(0x14896));
			if (arcNew(0x33, 0, o->x, o->y - 0x200, o->z))
				sound("Object_ExplodingBarrel");
			shake(4);
		}
		break;
	case 3:
		if (o->v30 > 0 && count(&o->v30))
			arcAnim(o, P(0x1489a));
		break;
	case BLOWN:
		sound("Object_Barrel_Hit");
		if (o->life > 0) {
			o->stun = 1;
			o->st = 5;
			o->v30 = 0x28;
			off(o, AF_HURTABLE);
			arcAnim(o, P(0x1488e));
		} else {
			arcAnim(o, P(0x14892));
			o->st = 2;
			o->v30 = 0x3C;
			off(o, AF_HURTABLE | AF_ATTACKS);
		}
		break;
	case 5:
		if (count(&o->v30)) {
			o->stun = 1;
			o->st = 1;
			on(o, AF_HURTABLE);
		}
		break;
	}
	deleteIfGone(o);
}

//@ 14 > 19
static void manhole(Arc* o) // 4c99e: a soldier out of a manhole, its cover thrown ahead
{
	switch (o->st) {
	case 0:
		enemyIn();
		right(o, o->param & 0x80);
		o->v44 = o->param & 0x80 ? 0xA0 : 0x160;
		show(o, 0, A(0x54f56));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > o->v44)
			break;
		o->y -= 0x1000;
		arcAnim(o, A(0x54eec));
		o->st = 2;
		break;
	case 2:
		if (!animDone(o))
			break;
		o->vy = o->param & 0x40 ? -0x80 : 0x80;
		o->vz = 0x400;
		o->coll |= AC_SHADOW;
		sound("Object_ManholeCover");
		o->st = 3;
		break;
	case 3:
		moveAll(o);
		o->vz -= 0x40;
		if (o->z < 0) {
			o->z = 0;
			arcAnim(o, A(0x54f20));
			o->st = 4;
		}
		break;
	default:
		if (o->st == 4 && animDone(o)) {
			Arc* c = arcChild(o, 0x19, o->param, -0x20, 0, 0x28);
			if (c)
				enemyIn();
			arcAnim(o, A(0x54f36));
			o->st = 5;
		} else if (o->st == 5 && animDone(o)) {
			gWorld.enemies--;
			arcBecomeSoldier(o, 0);
		}
	}
}

//@ 19 71
static void thrownCover(Arc* o) // 4ba42 (a manhole cover), 4ab3a (a board): hit it and it flies back
{
	bool board = o->kind == 0x71;
	switch (o->st) {
	case 0:
		if (board) {
			right(o, o->param);
			setHurt(o, 7, 1, 1, 2, 6, 6);
			enemyIn();
			throwSide(o, 0x300);
		} else {
			setHurt(o, 7, 1, 1, 3, 6, 6);
			right(o, o->param & 0x80);
			o->coll |= AC_SHADOW;
			throwSide(o, 0x400);
		}
		show(o, AF_ATTACKS, board ? A(0x5c632) : A(0x54f60));
		o->timer = 10;
		o->st = 1;
		break;
	case 1:
		if (count(&o->timer))
			on(o, AF_HURTABLE);
		moveFlat(o);
		break;
	case BLOWN:
		sound("Object_ManholeCover");
		off(o, AF_HURTABLE);
		o->timer = 10;
		if (board) { // (its rider falls off, a soldier on foot)
			arcSoldier(0, o->x, o->y, o->z);
			arcAnim(o, A(0x5c65c));
			off(o, AF_ATTACKS);
			o->st = 2;
			break;
		}
		right(o, !isRight(o));
		throwSide(o, 0x400);
		o->damage.valid = false;
		o->st = 1;
		break;
	default:
		moveFlat(o);
	}
	if (o->flags & AF_GONE)
		leave(o);
}

//@ 15 > 1f
static void fromWindow(Arc* o) // 4caea: jumps down out of a window
{
	static const uint8_t kAfter[6] = { 0, 0x0A, 0x14, 0x1E, 0x28, 0x32 };
	switch (o->st) {
	case 0:
		o->v44 = o->param < 3 ? 0x160 : 0x100;
		o->v47 = kAfter[o->param < 6 ? o->param : 0];
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > o->v44 || o->v47-- > 0)
			break;
		show(o, 0, A(0x4cafe));
		o->coll |= AC_SHADOW;
		o->vz = 0;
		arcChild(o, 0x1F, 0, 0, -2, 0);
		sound("Object_GlassBreak_02");
		o->st = 2;
		break;
	case 2:
		o->y -= 0x80;
		o->z += o->vz;
		o->vz = o->vz - 0x40 < -0x400 ? -0x400 : o->vz - 0x40;
		if (o->z < 0) {
			o->z = 0;
			arcAnim(o, A(0x4cb1e));
			o->st = 3;
		}
		break;
	default:
		if (animDone(o))
			arcBecomeSoldier(o, 0);
	}
}

//@ 16 > 1f
static void fromShop(Arc* o) // 4cd00: the same along the sloping street, in turn
{
	switch (o->st) {
	case 0:
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > 0x150 - 0x10 * (o->param & 3))
			break;
		show(o, 0, A(0x4cd10));
		o->coll |= AC_SHADOW;
		o->vz = 0;
		arcChild(o, 0x1F, 0x80, 0, -2, 0);
		sound("Object_GlassBreak_01");
		o->st = 2;
		break;
	case 2:
		o->x -= 0x280;
		o->z += o->vz;
		o->vz = o->vz - 0x40 < -0x400 ? -0x400 : o->vz - 0x40;
		if (o->z < 0) {
			o->z = 0;
			arcAnim(o, A(0x4cd26));
			o->st = 3;
		}
		break;
	default:
		if (animDone(o))
			arcBecomeSoldier(o, 0);
	}
}

//@ 1f
static void glass(Arc* o) // 4ce52
{
	if (!o->st) {
		show(o, 0, o->param & 0x80 ? A(0x4ce7a) : A(0x4ce5a));
		o->vy = o->param & 0x80 ? 0 : -0x80;
		o->vx = o->param & 0x80 ? -0x80 : 0;
		o->st = 1;
		return;
	}
	moveAll(o);
	o->vz -= 0x40;
	if (animDone(o))
		arcDelete(o);
}

//@ 18 > 70
static void bomber(Arc* o) // 4d344: comes to the screen's edge, throws a bomb, leaves
{
	switch (o->st) {
	case 0:
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x160)
			break;
		o->timer = 0x4A;
		show(o, 0, A(0x4d35c));
		o->st = 2;
		break;
	case 2:
		if (count(&o->timer)) {
			o->timer = 0x48;
			arcAnim(o, A(0x5ca64));
			o->st = 3;
		}
		break;
	case 3:
		if (o->timer > 0 && count(&o->timer)) {
			arcChild(o, 0x70, 0, 0x20, 0, 0x20);
			sound("FootSoldier_SpearSlice");
		}
		if (animDone(o)) {
			arcAnim(o, A(0x4d3a8));
			o->st = 4;
		}
		break;
	case 4:
		if (animDone(o)) {
			o->x += 0x1000;         // (out from behind his corner)
			arcBecomeSoldier(o, 0x18); // (the arcade's is an ordinary soldier from there on; here he stays the dynamite thrower)
			return;
		}
		break;
	}
	deleteIfGone(o);
}

//@ 70
static void bomb(Arc* o) // 4c31a: bounces three times, then goes off
{
	switch (o->st) {
	case 0:
		setHurt(o, 7, 0, 0, 2, 6, 0);
		show(o, 0, A(0x5cb10));
		aim(o, nearestPlayer(o), 0x100);
		o->v4a = 3;
		o->vz = 0x400;
		o->st = 1;
		break;
	case 1:
		moveAll(o);
		o->vz -= 0x40;
		if (o->z > 0)
			break;
		o->z = 0;
		o->vz = -o->vz / 2;
		if (count(&o->v4a)) {
			sound("Object_Explosion_01");
			arcAnim(o, A(0x5ceee));
			on(o, AF_ATTACKS);
			o->st = 2;
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- The sewer

//@ 17
static void swimmer(Arc* o) // 4d0a8: a soldier under the water, coming up to throw
{
	switch (o->st) {
	case 0:
		enemyIn();
		show(o, 0, A(0x4d0bc));
		o->vx = -0x80;
		o->v46 = 0x5A;
		o->st = 1;
		break;
	case 1: {
		int x = screenX(o);
		if (x < 0xA0)
			o->vx = 0x80;
		else if (x >= 0x160)
			o->vx = -0x80;
		moveFlat(o);
		if (o->flags & AF_GONE) {
			leave(o);
			break;
		}
		if (count(&o->v46)) {
			sound("SuperShredder_PoisonSplash");
			arcAnim(o, A(0x4d0d6));
			o->st = 2;
		}
		break;
	}
	default:
		if (animDone(o)) { // (up: a soldier with a spear, as the arcade's kind 24)
			arcAnim(o, A(0x4d100));
			gWorld.enemies--;
			arcBecomeSoldier(o, 5);
		}
	}
}

//@ 4f
static void sewerPipe(Arc* o) // 51ad2: Mousers out of a pipe (or a factory's hatch)
{
	static const uint8_t kHow[7][8] = { { 2, 2, 4, 4, 5, 6, 8, 8 }, { 3, 3, 5, 7, 8, 9, 9, 9 }, { 2, 2, 5, 6, 6, 6, 6, 6 },
		                                { 3, 3, 5, 5, 7, 7, 8, 8 }, { 3, 3, 5, 6, 7, 7, 7, 7 }, { 2, 2, 4, 4, 5, 6, 8, 8 },
		                                { 2, 2, 4, 4, 5, 6, 8, 8 } };
	int look = o->param >> 4 & 3;
	switch (o->st) {
	case 0:
		o->v46 = kHow[(o->param & 15) % 7][gWorld.rank & 7];
		show(o, 0, look == 0 ? A(0x5822c) : look == 1 ? A(0x58256) : A(0x58280));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x100 + 0x40)
			break;
		gWorld.enemies += 6;
		arcAnim(o, look == 0 ? A(0x58236) : look == 1 ? A(0x58260) : A(0x5828a));
		sound("Object_WallBreak");
		o->st = 2;
		break;
	case 2:
		if (animDone(o)) {
			o->timer = 0x10;
			o->st = 3;
		}
		break;
	default:
		if (!count(&o->timer))
			break;
		arcSoldier(0x4E, o->x, o->y - 0x2000, o->z);
		o->timer = 0x3C;
		if (count(&o->v46)) {
			gWorld.enemies -= 6;
			o->flags = AF_USED | AF_SHOWN;
			o->st = 9;
		}
		break;
	case 9:
		deleteIfGone(o);
	}
}

//@ 51 > 50
static void ambush(Arc* o) // 1128c: something under the water, that jumps at whoever passes over
{
	switch (o->st) {
	case 0:
		off(o, AF_SHOWN);
		o->v30 = 0x28;
		o->v31 = 0x0C;
		o->v2f = 0;
		arcAnim(o, P(0x157a0));
		o->st = 1;
		break;
	case 1:
		o->y += o->v2f & 1 ? 0x100 : -0x100;
		if (o->y >= 0x4000 || o->y < 0x800)
			o->v2f ^= 1;
		if (o->v30 > 0) {
			o->v30--;
			break;
		}
		for (int i = 0; i < gWorld.scene->playerCount; i++) {
			Player* p = gWorld.scene->players[i];
			if (!playerIn(p) || playerDown(p) || abs(playerY(p) - (o->y >> 8)) >= 4 || abs(playerX(p) - (o->x >> 8)) < 0x30)
				continue;
			Arc* shot = arcNew(0x50, 0, o->x, o->y, o->z);
			if (!shot)
				break;
			shot->v2f = playerX(p) > (o->x >> 8);
			right(shot, shot->v2f);
			on(o, AF_SHOWN);
			arcAnim(o, P(0x157a4));
			o->st = 2;
			break;
		}
		deleteIfGone(o);
		break;
	default:
		if (!animDone(o))
			break;
		off(o, AF_SHOWN);
		o->v30 = 0x64;
		o->st = 1;
		if (over(&o->v31))
			arcDelete(o);
	}
}

//@ 50 > 31
static void jumper(Arc* o) // 11432: up out of the water, then straight across
{
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (isRight(o) ? 0x80 : 0), 1, 1, 2, 2, 6);
		show(o, AF_HURTABLE | AF_ATTACKS, P(0x1579c));
		o->vz = 0x200;
		sound("SuperShredder_PoisonSplash");
		o->st = 1;
		break;
	case 1:
		moveAll(o);
		if (o->z >= 0x2000) {
			o->vx = isRight(o) ? 0x480 : -0x480;
			o->vz = 0;
			o->st = 2;
		}
		break;
	case 2:
		moveAll(o);
		deleteIfGone(o);
		break;
	case BLOWN:
		off(o, AF_HURTABLE | AF_ATTACKS);
		sound("Buzzer_Explosion");
		arcBeaten(o, SOLDIER_SCORE);
		arcAnim(o, P(0x14c3a));
		o->st = 5;
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 52
static void press(Arc* o) // 110fe: a row of them, all by the last one's clock
{
	bool leads = o->param & 0x80;
	if (!FRAME(15) && o->st && o->param & 1)
		o->damage.valid = false;
	switch (o->st) {
	case 0:
		setHurt(o, 7, 0, 0, 4, 0x10, 6);
		show(o, o->param & 1 ? AF_ATTACKS : 0, P(0x15838));
		gWorld.pillar = 0;
		o->st = 1;
		break;
	case 1:
		if (leads && screenX(o) < 0x160)
			gWorld.pillar = 1;
		if (gWorld.pillar == 1) {
			o->v30 = 10;
			o->st = 2;
		}
		break;
	case 2:
		if (leads && over(&o->v30))
			gWorld.pillar = 2;
		if (gWorld.pillar == 2) {
			o->vz = 0x600;
			on(o, AF_ATTACKS);
			o->st = 3;
		}
		break;
	case 3:
		o->z -= o->vz;
		if (o->z < 0x1800) {
			o->z = 0x1800;
			o->st = 4;
			if (leads) {
				o->v30 = 0x28;
				gWorld.pillar = 3;
				sound("Boss_Land");
				shake(4);
			}
		}
		break;
	case 4:
		if (leads && over(&o->v30))
			gWorld.pillar = 4;
		if (gWorld.pillar == 4) {
			o->vz = 0x300;
			o->st = 5;
		}
		break;
	default:
		o->z += o->vz;
		if (o->z >= 0x8000) {
			o->z = 0x8000;
			off(o, AF_ATTACKS);
			o->st = 2;
			if (leads) {
				o->v30 = 0x1E;
				gWorld.pillar = 0;
			}
		}
	}
	deleteIfGone(o);
}

// ---- The garage and the road

//@ 1b > 1a
static void wallBreaker(Arc* o) // 4d6a4: the wall gives, two come through
{
	switch (o->st) {
	case 0:
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x100)
			break;
		show(o, 0, A(0x5cda0));
		sound("Object_WallBreak");
		arcSoldier(3, o->x + 0x1000, o->y + 0x400, o->z);
		arcSoldier(3, o->x - 0x1000, o->y + 0x400, o->z);
		o->st = 2;
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 1c
static void van(Arc* o) // 4a738: through the garage's wall, Bebop and Rocksteady behind it
{
	switch (o->st) {
	case 0:
		show(o, 0, A(0x5ce06));
		o->st = 1;
		break;
	case 1:
		if (gWorld.scroll < 0x3F0)
			break;
		o->v46 = 0x5A;
		sound("Object_WallBreak");
		shake(6);
		arcAnim(o, A(0x5ce10));
		o->st = 2;
		break;
	default:
		if (!animDone(o))
			break;
		off(o, AF_SHOWN);
		if (count(&o->v46)) {
			gWorld.pairIn = true;
			arcDelete(o);
		}
	}
}

//@ 45
static void hatch(Arc* o) // 4d74c: soldiers with axes out of it, more the higher the rank
{
	static const uint8_t kHow[8] = { 2, 2, 2, 3, 4, 5, 6, 7 };
	switch (o->st) {
	case 0:
		show(o, 0, A(0x5ce9e));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x140)
			break;
		arcSoldier(2, o->x, o->y + 0x800, o->z);
		sound("Object_WallBreak");
		o->v46 = 0x18;
		o->v47 = kHow[gWorld.rank & 7];
		arcAnim(o, A(0x5cea8));
		o->st = 2;
		break;
	default:
		if (o->st == 2 && animDone(o)) {
			off(o, AF_SHOWN);
			o->st = 3;
		}
		if (count(&o->v46)) {
			o->v46 = 0x18;
			arcSoldier(2, o->x, o->y + 0x800, o->z);
			if (count(&o->v47))
				arcDelete(o);
		}
	}
}

//@ 6a
static void coverThrower(Arc* o) // 4c87c: out of a manhole on the road
{
	switch (o->st) {
	case 0:
		enemyIn();
		right(o, o->param & 0x80);
		o->v44 = o->param & 0x80 ? 0xA0 : 0x168;
		show(o, 0, A(0x5c890));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) <= o->v44) {
			o->y -= 0x1000;
			arcAnim(o, A(0x5c846));
			o->st = 2;
		}
		break;
	case 2:
		if (animDone(o)) {
			o->coll |= AC_SHADOW;
			o->vy = o->param & 0x40 ? -0x80 : 0x80;
			o->vz = 0x400;
			o->st = 3;
		}
		break;
	case 3:
		moveAll(o);
		o->vz -= 0x40;
		if (o->z < 0) {
			o->z = 0;
			arcAnim(o, A(0x5c87a));
			o->st = 4;
		}
		break;
	default:
		if (animDone(o)) {
			sound("Object_ManholeCover");
			gWorld.enemies--;
			arcBecomeSoldier(o, 0);
		}
	}
}

//@ 56 > 6f
static void walkingMine(Arc* o) // 4d544: walks up, throws what it carries, is a soldier after
{
	switch (o->st) {
	case 0:
		enemyIn();
		setHurt(o, 0, 1, 1, 0, 0, 4);
		show(o, AF_HURTABLE, A(0x5c92a));
		o->vx = -0x40;
		o->v46 = 1;
		o->st = 1;
		break;
	case 1:
		if (count(&o->v46)) {
			o->v46 = 8;
			o->target = nearestPlayer(o);
		}
		distTo(o, o->target);
		o->vy = playerY(o->target) > (o->y >> 8) ? 0x80 : -0x80;
		moveFlat(o);
		if (screenX(o) < 0x170 && o->distY < 0x10) {
			arcAnim(o, A(0x5c944));
			o->st = 2;
		}
		break;
	case 2:
		if (!animDone(o))
			break;
		off(o, AF_HURTABLE);
		arcChild(o, 0x6F, 0, -0x20, 0, 0x28);
		sound("FootSoldier_SpearSlice");
		arcAnim(o, A(0x54f36));
		o->st = 3;
		break;
	case BLOWN: // (hit first: it drops it)
		arcChild(o, 0x6F, 1, 0, 0, 0x28);
		gWorld.enemies--;
		arcBecomeSoldier(o, 0);
		break;
	default:
		if (animDone(o)) {
			gWorld.enemies--;
			arcBecomeSoldier(o, 0);
		}
	}
}

//@ 6f
static void barrel(Arc* o) // 4c258: an arc, then a burst
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 1, 2, 3);
		show(o, AF_ATTACKS, A(0x5c95a));
		throwSide(o, o->param ? 0 : 0x400);
		o->coll |= AC_SHADOW;
		o->vz = 0x200;
		o->st = 1;
		break;
	case 1:
		moveAll(o);
		o->vz -= 0x80;
		if (landed(o)) {
			sound("Object_ExplodingBarrel");
			arcAnim(o, P(0x15258));
			o->react |= REACT_KNOCKDOWN;
			o->dmgB = 3;
			o->damage.valid = false;
			o->st = 2;
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 61 62
static void roadside(Arc* o) // fa14, fa60: scenery, one of it in the way
{
	if (!o->st) {
		if (o->kind == 0x61) {
			setHurt(o, 4, 0, 1, 1, 3, 0);
			show(o, o->param ? AF_ATTACKS : 0, o->param ? P(0x15ec2) : P(0x15ebe));
		} else {
			show(o, 0, o->param ? P(0x15eee) : P(0x15eea));
		}
		o->st = 1;
	}
	if (!FRAME(63))
		o->damage.valid = false;
	deleteIfGone(o);
}

//@ 35 > 36
static void truck(Arc* o) // 12a16: fires three times as it comes, then its crew gets out
{
	static const int8_t kDepth[4] = { 0x6C, 0x54, 0x3C, 0x24 };
	switch (o->st) {
	case 0:
		show(o, 0, P(0x15042));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0xE0 + 0x40)
			break;
		o->v30 = 10;
		o->st = 2;
		break;
	case 2:
		if (!over(&o->v30))
			break;
		for (int i = 0; i < 3; i++)
			arcNew(0x36, i, o->x, o->y - i * 0x800, 0);
		o->v30 = 0x38;
		o->st = 3;
		break;
	case 3:
		if (!count(&o->v30))
			break;
		o->v30 = gWorld.players > 1 ? 4 : 3;
		o->v31 = 0;
		o->st = 4;
		break;
	default:
		if (!over(&o->v31))
			break;
		if (over(&o->v30)) {
			arcDelete(o);
			break;
		}
		arcSoldier(9, o->x + 0x1000, kDepth[o->v30 & 3] * 256, 0);
		o->v31 = 8;
	}
}

//@ 36
static void truckShot(Arc* o) // 12bc4
{
	if (!o->st) {
		setHurt(o, 7, 0, 0, 3, 0x10, 8);
		show(o, AF_ATTACKS, P(0x15046));
		sound("Object_LaserTurret_Shoot");
		o->st = 1;
	}
	o->x -= 0x400;
	o->y -= 0x100;
	if (o->y < 0)
		arcDelete(o);
	else
		deleteIfGone(o);
}

// ---- The boards' chase

//@ 43 > 44 46 32
static void hoverGunner(Arc* o) // 12d32: param's bit 0: drops bombs instead of firing; bit 7: comes from the left
{
	static const uint8_t kWait[8] = { 0x40, 0x30, 0x20, 0x18, 0x70, 0x60, 0x40, 0x30 };
	static const int16_t kFloat[16] = { 0, 0x200, 0x400, 0x600, 0x800, 0xA00, 0xC00, 0xA00, 0xC00, 0xA00, 0xC00, 0xB00,
		                                0x880, 0x600, 0x380, 0x100 };
	bool drops = o->param & 1;
	if (o->st && o->st < 6) {
		o->z = 0x4000 + kFloat[(gWorld.frame & 0x3C) >> 2];
	}
	if (o->st >= 1 && o->st <= 3) {
		o->y += o->v2f & 1 ? -0x100 : 0x100;
		if (o->y >= 0x7800 || o->y < 0x1000)
			o->v2f ^= 1;
		const Player* p = nearestPlayer(o);
		if (--o->distX < 0) { // (its time up: off it goes)
			o->x -= 0x300;
			if (o->flags & AF_GONE) {
				gWorld.flyers--;
				leave(o);
				return;
			}
		} else {
			int at = playerX(p) + (isRight(o) ? -1 : 1) * (0x50 + (gWorld.frame & 63));
			int v = abs(playerY(p) - (o->y >> 8)) < 6 ? 0x200 : 0x80;
			o->x += (o->x >> 8) < at ? v : -v;
		}
	}
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (o->param & 0x80), 4, 1, 2, 0x10, 0x14);
		show(o, AF_HURTABLE | AF_ATTACKS, drops ? P(0x152f2) : P(0x152ee));
		o->coll |= AC_SHADOW;
		right(o, o->param & 0x80);
		o->distX = 0x384;
		o->v30 = kWait[arcRandom(4) + (drops ? 4 : 0)] - gWorld.scene->difficulty * 8;
		enemyIn();
		gWorld.flyers++;
		o->st = 1;
		break;
	case 1:
		if (over(&o->v30)) {
			o->v30 = 0;
			o->v31 = drops ? 3 : 4;
			o->st = drops ? 3 : 2;
		}
		break;
	case 2:
	case 3:
		if (!over(&o->v30))
			break;
		if (over(&o->v31)) {
			o->st = 1;
			o->v30 = kWait[arcRandom(4) + (drops ? 4 : 0)] - gWorld.scene->difficulty * 8;
			break;
		}
		if (drops) {
			Arc* b = arcNew(0x46, 0, o->x, o->y, o->z + 0x1000);
			if (b)
				right(b, isRight(o));
			o->v30 = 7;
		} else {
			Arc* b = arcNew(0x44, 0, o->x + (isRight(o) ? 0x2B00 : -0x3800), o->y - 0x100, o->z - 0x2200);
			if (b)
				right(b, isRight(o));
			o->v30 = 5;
		}
		break;
	case BLOWN:
		if (o->life > 0) {
			o->stun = 1;
			o->v30 = 0x28;
			off(o, AF_HURTABLE);
			o->st = 5;
		} else {
			off(o, AF_HURTABLE | AF_ATTACKS);
			explodeAt(o, 0, 0);
			arcBeaten(o, SOLDIER_SCORE);
			o->st = 6;
			o->vz = 0;
		}
		break;
	case 5:
		if (count(&o->v30)) {
			o->stun = 1;
			on(o, AF_HURTABLE);
			o->st = 1;
		}
		break;
	default: // (down)
		o->vz -= 0x40;
		o->z += o->vz;
		o->x -= 0x200;
		if (o->z < 0 || o->flags & AF_GONE) {
			explodeAt(o, 0, 0);
			gWorld.flyers--;
			leave(o);
		}
	}
}

//@ 44
static void hoverShot(Arc* o) // 13158
{
	switch (o->st) {
	case 0:
		setHurt(o, 4 | (isRight(o) ? 0x80 : 0), 0, 0, 3, 0x10, 2);
		show(o, AF_ATTACKS, P(0x15360));
		o->vx = isRight(o) ? 0x500 : -0x500;
		o->vz = -0x500;
		sound("FootSoldier_JetPack_Shoot");
		o->st = 1;
		break;
	case 1:
		moveAll(o);
		if (o->flags & AF_HAS_HIT || o->z < 0) {
			off(o, AF_ATTACKS);
			arcAnim(o, o->z < 0 ? P(0x15368) : P(0x14aa6));
			if (o->z < 0)
				o->z = 0;
			o->st = 2;
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 46
static void hoverBomb(Arc* o) // 1326e
{
	switch (o->st) {
	case 0:
		setHurt(o, 7, 0, 0, 4, 0x10, 8);
		show(o, AF_ATTACKS, o->param ? P(0x1534a) : P(0x1536c));
		o->vz = o->param ? 0x800 : 0x300;
		enemyIn();
		sound("Buzzer_BombDrop");
		o->st = 1;
		break;
	case 1:
		o->z -= o->vz;
		if (o->z < 0) {
			o->z = 0;
			sound("Object_Explosion_02");
			arcAnim(o, P(0x15258));
			o->damage.valid = false;
			o->st = 2;
		}
		break;
	default:
		if (animDone(o))
			leave(o);
	}
}

//@ 7a
static void board(Arc* o) // (its rider's shadow sprite, in the arcade: 5ca54, 5ca5c)
{
	const Arc* rider = arcParent(o);
	if (!rider) {
		arcDelete(o);
		return;
	}
	if (!o->st) {
		show(o, 0, S(0x5ca54));
		o->st = 1;
	}
	o->x = rider->x;
	o->y = rider->y + 0x100; // (behind it)
	if (!(gWorld.frame & 3))
		arcAnim(o, gWorld.frame & 4 ? S(0x5ca54) : S(0x5ca5c));
}

//@ 69 > 04 7a
static void boardFoot(Arc* o) // 4ef40: a soldier on a board: keeps to a spot by its player, strikes when lined up
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 3, 6, 1, 1, 3);
		show(o, AF_HURTABLE, (o->param & 3) == 0 ? A(0x569fe) : (o->param & 3) == 1 ? A(0x575a0) : A(0x5707e));
		arcChild(o, 0x7A, 0, 0, 0, 0);
		o->target = nearestPlayer(o);
		enemyIn();
		o->t23 = 0x10;
		o->timer = 0x40 + arcRandom(0x40);
		o->v44 = arcRandom(2) ? 0x30 : -0x30;
		o->st = 1;
		break;
	case 1:
		if (count(&o->t23)) {
			o->t23 = 0x10;
			o->target = nearestPlayer(o);
		}
		distTo(o, o->target);
		right(o, playerX(o->target) > (o->x >> 8));
		{
			int dx = playerX(o->target) + o->v44 - (o->x >> 8), dy = playerY(o->target) - (o->y >> 8);
			o->vx = abs(dx) < 3 ? 0 : dx > 0 ? 0x180 : -0x180;
			o->vy = abs(dy) < 3 ? 0 : dy > 0 ? 0x100 : -0x100;
			moveFlat(o);
		}
		if (count(&o->timer) && o->distY < 8) {
			o->timer = 0x50 + arcRandom(0x40) - gWorld.rank * 6;
			startAttack(o, isRight(o) ? 0x80 : 0, 1, 1);
			if ((o->param & 3) == 2) {
				arcChild(o, 0x04, 0, -0x18, 0, 0x28);
				o->v44 = arcRandom(2) ? 0x70 : -0x70;
			} else {
				on(o, AF_ATTACKS);
				o->v44 = arcRandom(2) ? 0x30 : -0x30;
				o->v30 = 0x18;
				o->vx = isRight(o) ? 0x300 : -0x300;
				o->st = 2;
			}
		} else if (o->timer < 0) {
			o->timer = 8;
		}
		break;
	case 2: // (its lunge)
		if (o->distX > 0x10)
			moveFlat(o);
		if (count(&o->v30)) {
			off(o, AF_ATTACKS);
			o->st = 1;
		}
		break;
	case BLOWN:
		off(o, AF_ATTACKS);
		sound("Ennemy_Bounce");
		o->v30 = o->life > 0 ? 0x14 : 0x28;
		startKnock(o, 0, o->life > 0 ? 0 : 0x300);
		o->vx = o->gotReact & 0x80 ? 0x200 : -0x200;
		if (o->life <= 0) {
			off(o, AF_HURTABLE);
			arcBeaten(o, SOLDIER_SCORE);
		}
		o->st = 5;
		break;
	default:
		o->x += o->vx;
		if (o->life <= 0) { // (off his board and left behind)
			o->z += o->vz;
			o->vz -= 0x30;
			if (o->z < 0)
				o->z = 0;
			o->x -= 0x400;
			if (o->flags & AF_GONE)
				leave(o);
		} else {
			o->vx -= o->vx / 8;
			if (count(&o->v30)) {
				o->stun = 6;
				o->st = 1;
			}
		}
	}
}

// ---- The factory and the Technodrome

//@ 2b > 2c
static void wallGun(Arc* o) // 1053c: up and down along a wall, firing across
{
	static const uint8_t kWait[4] = { 0x40, 0x30, 0x28, 0x20 };
	static const int16_t kPath[4][4] = { { 0x40, -0x80, -0x40, 0x80 }, { 0x80, -0x100, -0x80, 0x100 },
		                                 { 0x100, -0x200, -0x100, 0x200 }, { 0x180, -0x300, -0x180, 0x300 } };
	if (o->st == 1 || o->st == 2 || o->st == 5) {
		const int16_t* v = &kPath[o->param & 3][o->v2f & 1 ? 2 : 0];
		o->x += v[0];
		o->y += v[1];
		if (o->y >= 0x7000 || o->y < 0x1000)
			o->v2f ^= 1;
	}
	switch (o->st) {
	case 0:
		setHurt(o, 0, 4, 1, 0, 0, 5);
		show(o, AF_HURTABLE, P(0x14a26));
		o->coll |= AC_SHADOW;
		right(o, o->param & 0x80);
		o->v30 = kWait[arcRandom(4)];
		o->st = 1;
		break;
	case 1:
		if (over(&o->v30)) {
			o->v30 = 0;
			o->v31 = 4;
			o->st = 2;
		}
		break;
	case 2:
		if (!over(&o->v30))
			break;
		if (over(&o->v31)) {
			o->v30 = kWait[arcRandom(4)];
			o->st = 1;
			break;
		}
		{
			Arc* b = arcNew(0x2C, 0, o->x + (isRight(o) ? 0x2000 : -0x2000), o->y, o->z + 0x800);
			if (b)
				right(b, isRight(o));
		}
		o->v30 = 3;
		break;
	case 3:
		if (count(&o->v30)) {
			if (o->v2f++ < 6) {
				explodeAt(o, (arcRandom(0x30) - 0x18) * 256, arcRandom(0x30) * 256);
				o->v30 = 4;
			} else {
				arcDelete(o);
				return;
			}
		}
		break;
	case BLOWN:
		sound("Object_LaserTurret_Explosion");
		if (o->life > 0) {
			o->stun = 1;
			o->v30 = 0x28;
			off(o, AF_HURTABLE);
			arcAnim(o, P(0x14a2a));
			o->st = 5;
		} else {
			arcAnim(o, P(0x14a2e));
			off(o, AF_HURTABLE | AF_ATTACKS);
			o->v30 = 1;
			o->v2f = 0;
			o->st = 3;
		}
		break;
	case 5:
		if (count(&o->v30)) {
			o->stun = 1;
			on(o, AF_HURTABLE);
			o->st = 1;
		}
		break;
	}
	deleteIfGone(o);
}

//@ 2c
static void gunBolt(Arc* o) // 107b4
{
	switch (o->st) {
	case 0:
		setHurt(o, 4 | (isRight(o) ? 0x80 : 0), 0, 0, 2, 2, 4);
		show(o, AF_ATTACKS, P(0x14aa2));
		o->coll |= AC_SHADOW;
		o->vx = isRight(o) ? 0x800 : -0x800;
		sound("Object_LaserTurret_Shoot");
		o->st = 1;
		break;
	case 1:
		if (o->flags & AF_HAS_HIT) {
			o->coll &= ~AC_SHADOW;
			off(o, AF_ATTACKS);
			arcAnim(o, P(0x14aa6));
			o->st = 2;
			break;
		}
		o->x += o->vx;
		deleteIfGone(o);
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ 2f > 2e
static void handTrap(Arc* o) // 109c6: watches its spots on the floor
{
	static const uint8_t kSpots[3][5] = { { 0x18, 0x30, 0x48, 0x60, 0x78 }, { 0x0C, 0x24, 0x3C, 0x54, 0x6C }, { 0x18, 0x30, 0x48, 0x60, 0x78 } };
	if (!o->st) {
		show(o, 0, P(0x156f0));
		o->st = 1;
	}
	if (!o->v2f)
		for (int i = 0; i < 5 && !o->v2f; i++)
			for (int k = 0; k < gWorld.scene->playerCount; k++) {
				Player* p = gWorld.scene->players[k];
				int away = (o->x >> 8) - playerX(p), up = kSpots[o->param % 3][i];
				if (!playerIn(p) || playerDown(p) || away < 0 || away >= 0x40 || abs((o->y >> 8) - up - playerY(p)) >= 8)
					continue;
				Arc* h = arcNew(0x2E, 0, o->x, o->y - up * 256, o->z);
				if (h) {
					h->parent = o;
					h->parentSerial = o->serial;
					o->v2f = 1;
				}
				break;
			}
	deleteIfGone(o);
}

//@ 2e > 32
static void hand(Arc* o) // 10ad8: up out of the floor, live for a second
{
	Arc* trap = arcParent(o);
	switch (o->st) {
	case 0:
		setHurt(o, 1, 1, 1, 3, 1, 4);
		show(o, 0, P(0x14ad6));
		o->v30 = 0x15;
		o->st = 1;
		break;
	case 1:
		if (count(&o->v30)) {
			on(o, AF_HURTABLE);
			o->v30 = 10;
			o->st = 2;
		}
		break;
	case 2:
		if (!count(&o->v30))
			break;
		if (!o->sub) {
			on(o, AF_ATTACKS);
			o->v30 = 0x3C;
			o->sub = 1;
			sound("Object_ControlPanel_Electric");
			arcAnim(o, P(0x14ada));
		} else {
			off(o, AF_HURTABLE | AF_ATTACKS);
			o->v30 = 0x15;
			o->sub = 0;
			o->st = 3;
			arcAnim(o, P(0x14ade));
		}
		break;
	case 3:
		if (count(&o->v30)) {
			if (trap)
				trap->v2f = 0;
			arcDelete(o);
			return;
		}
		break;
	case BLOWN: // (broken: the trap won't send another)
		off(o, AF_HURTABLE | AF_ATTACKS);
		if (trap)
			trap->v2f = 2;
		arcAnim(o, P(0x14ae2));
		explodeAt(o, 0, 0x1000);
		o->st = 5;
		break;
	}
	deleteIfGone(o);
}

//@ 30
static void beam(Arc* o) // 10c4a: on for a second, off for less and less certain a time
{
	static const uint8_t kWait[8] = { 0x80, 0x70, 0x60, 0x50, 0x50, 0x40, 0x30, 0x20 };
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 3, 3, 4);
		off(o, AF_SHOWN | AF_ATTACKS);
		o->v30 = kWait[arcRandom(8)];
		o->st = 1;
		break;
	case 1:
		if (over(&o->v30)) {
			show(o, AF_ATTACKS, P(0x14ba0));
			o->damage.valid = false;
			o->v30 = 0x3C;
			if (onStage(o))
				sound("Object_LaserHazardVertical");
			o->st = 2;
		}
		break;
	default:
		if (over(&o->v30))
			o->st = 0;
	}
	deleteIfGone(o);
}

//@ 39 > 3a
static void jetSpout(Arc* o) // 10cce
{
	static const uint8_t kWait[8] = { 0xC0, 0xC0, 0xA0, 0xA0, 0x80, 0x80, 0x60, 0x60 };
	switch (o->st) {
	case 0:
		o->v30 = kWait[arcRandom(8)];
		o->st = 1;
		break;
	case 1:
		if (over(&o->v30)) {
			o->v30 = kWait[arcRandom(8)];
			Arc* j = arcNew(0x3A, 0, o->x, o->y - 0x1000, o->z);
			if (j) {
				j->parent = o;
				j->parentSerial = o->serial;
				o->v2f = 0;
				o->st = 2;
			}
		}
		break;
	default:
		if (o->v2f) {
			o->v2f = 0;
			o->st = 1;
		}
	}
	deleteIfGone(o);
}

//@ 3a
static void jet(Arc* o) // 10d6a
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 0, 3, 3, 6);
		show(o, AF_ATTACKS, P(0x150e8));
		if (onStage(o))
			sound("Object_SteamPipe");
		o->st = 1;
		break;
	case 1:
		if (animDone(o)) {
			o->v30 = 0x30;
			o->st = 2;
		}
		break;
	case 2:
		if (FRAME(1))
			on(o, AF_SHOWN);
		else
			off(o, AF_SHOWN);
		if (over(&o->v30)) {
			arcAnim(o, P(0x150ec));
			on(o, AF_SHOWN);
			o->st = 3;
		}
		break;
	default:
		if (!animDone(o)) {
			o->y -= 0x1000 / 16;
			break;
		}
		if (arcParent(o))
			o->parent->v2f = 1;
		arcDelete(o);
	}
}

//@ 4b
static void idler(Arc* o) // 108c0: stands there until seen
{
	if (!o->st) {
		setHurt(o, 0, 1, 1, 0, 0, 8);
		show(o, AF_HURTABLE, COL(P(0x156fe), 7));
		o->st = 1;
	} else if (o->st == BLOWN || screenX(o) < 0x140) {
		arcBecomeSoldier(o, 3);
	}
}

// ---- Bursts and shots the rest use

//@ 31 32 33 42 57
static void burst(Arc* o) // 11080
{
	if (!o->st) {
		uint32_t look = o->kind == 0x31 ? P(0x14c3a) : o->kind == 0x32 ? P(0x14c86) : o->kind == 0x33 ? P(0x14d1c)
		                : o->kind == 0x42 ? P(0x15258) : P(0x15aa0);
		setHurt(o, 7, 0, 0, 5, 3, 7);
		show(o, o->kind == 0x33 ? AF_ATTACKS : 0, look);
		o->st = 1;
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

//@ 04
static void shuriken(Arc* o) // 4bb1e: also Rocksteady's bullets
{
	if (o->st < 2) {
		if (!o->st) {
			setHurt(o, 0, 1, 1, 2, 2, 2);
			show(o, AF_ATTACKS | AF_HURTABLE, A(0x5711a));
			throwSide(o, 0x400);
			o->st = 1;
		}
		moveFlat(o);
		if (o->flags & AF_HAS_HIT) {
			off(o, AF_ATTACKS | AF_HURTABLE);
			arcAnim(o, A(0x5712c));
			o->st = 2;
		}
		deleteIfGone(o);
	} else if (o->st == BLOWN) {
		sound("Object_ManholeCover");
		off(o, AF_ATTACKS | AF_HURTABLE);
		arcAnim(o, A(0x5712c));
		o->st = 2;
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

//@ f0
static void band(Arc* o) // 1fe4e: the fire along the front, and (1fee2) the smoke under the second room's ceiling
{
	if (!o->st) {
		o->st = 1;
		o->front = true;
		show(o, 0, o->param >= 3 ? L(0x200fa) : gWorld.area ? L(0x200f2) : L(0x203d2));
		if (o->param >= 3)
			o->z = 16 * 256; // (as far down from the top of this view as from the arcade's, 16 lines lower)
	}
	int left = sceneScreenZone(gWorld.scene).x;
	o->x = ((left >> 8) + o->param % 3) * 256 * 256; // (three of its 256 pixels fill the screen)
}

//@ f2
static void drillPiece(Arc* o) { (void)o; } // (moved by the drill)

static bool drillBrings(const Arc* o)
{
	enum { ROCKSTEADY_AT = 360 - ARC_LAYER_DX, BUGS = 7 };
	if (!o->param)
		return arcNew(0x11, 0, ROCKSTEADY_AT * 256, 0x11400, 0);
	for (int i = 0; i < BUGS; i++) // (133fe)
		arcNew(0x54, i, o->x, 0x8800, 0);
	return true;
}

//@ f1 > f2
static void drill(Arc* o) // 303ce: up through the floor, its door slides down and Rocksteady's in it. param 1: in the
{                         // laboratory, with the flying bugs, and the screen waits for it
	static Arc *hole, *body, *door;
	const int up = o->param ? 0x2000 : 0; // (how much further back it's drawn there)
	if (!o->st)
		o->x = (o->param ? 1367 - ARC_LAYER_DX : 374 - ARC_LAYER_DX) * 256;
	if (o->st == 1 || o->st == 2 || (o->st == 3 && o->timer > 0x30))
		if (!FRAME(7))
			shake(2);
	switch (o->st) {
	case 0:
		if (o->param && gWorld.scroll < 0x4B0 + 320)
			break;
		gWorld.hold = o->param;
		gWorld.enemies++;
		o->timer = 0xC0;
		o->st = 1;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		hole = arcNew(0xF2, 0, o->x, 0x6500 + up, 0);
		body = arcNew(0xF2, 1, o->x, 0x7300 + up, 0);
		door = arcNew(0xF2, 2, o->x, 0x6700 + up, 0);
		if (!hole || !body || !door) { // (no room for it: they come without)
			drillBrings(o);
			gWorld.hold = false;
			leave(o);
			break;
		}
		show(hole, 0, up ? A(0x2d7f8) : A(0x2d7ba));
		show(body, 0, A(0x2d796));
		show(door, 0, A(0x2d836));
		sound("Object_WallBreak");
		o->st = 2;
		break;
	case 2:
		body->y += 0xC0;
		door->y += 0xC0;
		if (body->y - up < 0x12500)
			break;
		body->animT = 0;
		o->timer = 0x70;
		o->st = 3;
		break;
	case 3:
		if (o->timer == 0x30) {
			body->y = 0x12500 + up;
			door->y = 0x11900 + up;
		}
		if (count(&o->timer))
			o->st = 4;
		break;
	default:
		door->y -= 0x200;
		if (!up && door->y == 0x11300)
			drillBrings(o);
		if (door->y - up > 0xA000)
			break;
		arcDelete(door);
		if (up)
			drillBrings(o);
		gWorld.hold = false;
		leave(o);
	}
}

//@ 54 > 55 57
static void bug(Arc* o) // 133e2: a flying bug out of the drill. It circles toward whoever's nearest, and shoots
{
	static const struct { uint8_t dir, turn; bool back; } kFirst[7] = { { 9, 0x10, 1 }, { 10, 0x20, 1 }, { 11, 0x30, 1 }, { 12, 8, 0 },
		                                                                { 13, 0x30, 0 }, { 14, 0x20, 0 }, { 15, 0x10, 0 } };
	static const int16_t kWay[16][2] = { { 512, 0 }, { 474, 196 }, { 362, 362 }, { 196, 474 }, { 0, 512 }, { -196, 474 }, { -362, 362 }, { -474, 196 },
		                                 { -512, 0 }, { -474, -196 }, { -362, -362 }, { -196, -474 }, { 0, -512 }, { 196, -474 }, { 362, -362 }, { 474, -196 } };
	static const uint8_t kLook[16] = { 0x81, 0x81, 0x82, 0x82, 0x82, 2, 2, 1, 1, 1, 0, 0, 0, 0x80, 0x80, 0x81 }; // (0x80: to the right)
	static const int16_t kFloat[32] = { 0, 256, 512, 768, 1024, 1536, 2048, 2560, 3584, 4352, 5120, 6144, 7168, 7680, 7936, 8192,
		                                8192, 7936, 7680, 7168, 6144, 5120, 4352, 3584, 2560, 2048, 1536, 1024, 768, 512, 256, 0 };
	static const int16_t kShaken[4] = { 1024, 2048, 512, 1536 };
	static const uint8_t kWait[4] = { 0x60, 0x48, 0x28, 0x20 };
	enum { HEIGHT = 0x2C00, OUT = 0x12, STAYS = 0x708, NEAR = 0x1000, FAR = 0x7C00, SHOTS = 4 };
	// (its fields: v40 the way it flies, 1/256 of a sixteenth of a turn; v41 how fast it turns; phase which way round;
	// v44 where it is in its floating; v24 how long it stays; v2f which side of it is seen)
	bool flies = o->st == 1 || o->st == 2;
	if (flies && o->v24 > 0) {
		o->z = HEIGHT + kFloat[(o->v44 & 0x3E) >> 1];
		o->v44 = (o->v44 + 1) & 0x3F;
	}
	if (flies) {
		if (!FRAME(0x7F) || !o->target || !playerIn(o->target))
			o->target = nearestPlayer(o);
		if (o->target) {
			bool toLeft = o->x >> 8 >= playerX(o->target); // (round and back, always by way of his side)
			o->v40 = (o->v40 + (o->phase ? -o->v41 : o->v41)) & 0xFFF;
			if (o->v40 >> 8 == (toLeft != o->phase ? 12 : 4))
				o->phase = !o->phase;
			o->y += o->y >> 8 < playerY(o->target) ? 0x100 : -0x101;
		}
	}
	if ((flies && o->target) || (!o->st && o->sub == 1)) {
		o->x += kWay[o->v40 >> 8][0];
		o->y += kWay[o->v40 >> 8][1];
		if (flies) {
			if (screenX(o) < 0x20)
				o->x += 0x2000;
			o->y = o->y < NEAR ? NEAR : o->y > FAR ? FAR : o->y;
		}
	}
	if (flies || !o->st) {
		int look = kLook[o->v40 >> 8 & 15];
		right(o, o->st && o->target ? o->x >> 8 < playerX(o->target) : look & 0x80);
		o->v2f = look & 3;
	}
	switch (o->st) {
	case 0:
		if (!o->sub) {
			int i = o->param < 7 ? o->param : 0;
			setHurt(o, 7, 2, 1, 0, 0, 10);
			o->v40 = kFirst[i].dir << 8;
			o->v41 = kFirst[i].turn;
			o->phase = kFirst[i].back;
			o->v44 = i * 4;
			o->z = 0x2000 + kFloat[o->v44 & 31];
			o->coll |= AC_SHADOW;
			on(o, AF_SHOWN);
			enemyIn();
			o->v30 = OUT;
			o->sub = 1;
			break;
		}
		o->z = o->z + 0x100 > HEIGHT ? HEIGHT : o->z + 0x100;
		if (!over(&o->v30))
			break;
		on(o, AF_HURTABLE);
		o->v30 = kWait[arcRandom(4)] - gWorld.scene->difficulty * 8;
		o->v24 = STAYS;
		o->st = 1;
		break;
	case 1:
		if (!o->v24) { // (its time up: off through the ceiling)
			o->z += 0x100;
			if (o->z >= 0xE000) {
				leave(o);
				return;
			}
			break;
		}
		o->v24--;
		if (over(&o->v30)) {
			o->v30 = 0;
			o->v31 = SHOTS;
			o->st = 2;
		}
		break;
	case 2:
		if (!over(&o->v30))
			break;
		if (over(&o->v31)) {
			o->v30 = kWait[arcRandom(4)] - gWorld.scene->difficulty * 8;
			o->st = 1;
			break;
		}
		Arc* shot = arcNew(0x55, o->v2f, o->x, o->y, o->z);
		if (shot)
			right(shot, isRight(o));
		o->v30 = 7;
		break;
	case BLOWN:
		off(o, AF_HURTABLE);
		if (o->life <= 0) {
			arcNew(0x57, 0, o->x, o->y - 0x1600, o->z);
			sound("Object_Explosion_01");
			arcBeaten(o, SOLDIER_SCORE);
			leave(o);
			return;
		}
		o->stun = 1;
		o->v30 = 0x1E;
		o->st = 5;
		break;
	default:
		o->z = HEIGHT + kShaken[(gWorld.frame & 6) >> 1];
		if (count(&o->v30)) {
			on(o, AF_HURTABLE);
			o->st = 1;
		}
	}
	arcAnim(o, PT(0x1584e, o->v2f * 4 + (gWorld.frame & 3), 12));
}

//@ 55
static void bugShot(Arc* o) // 13a78: down at the floor, where it bursts
{
	static const int16_t kFrom[2][3][2] = { { { -0x600, -0x1A00 }, { -0x1800, -0xB00 }, { -0x1000, -0xE00 } },
		                                    { { 0x600, -0x1A00 }, { 0x1800, -0xB00 }, { 0x1000, -0xE00 } } };
	static const int16_t kSpeed[2][3][2] = { { { -0x200, -0x200 }, { -0x400, 0 }, { -0x200, 0x200 } },
		                                     { { 0x200, -0x200 }, { 0x400, 0 }, { 0x200, 0x200 } } };
	int side = isRight(o), look = o->param < 3 ? o->param : 0;
	switch (o->st) {
	case 0:
		setHurt(o, 7 | (side ? 0x80 : 0), 0, 0, 2, 3, 4);
		o->x += kFrom[side][look][0];
		o->z += kFrom[side][look][1];
		o->vx = kSpeed[side][look][0];
		o->vy = kSpeed[side][look][1];
		o->vz = -0x400;
		show(o, AF_ATTACKS, PT(0x15938, 2 * look, 6));
		sound("Object_LaserTurret_Shoot");
		o->st = 1;
		break;
	case 1:
		if (!animDone(o))
			break;
		arcAnim(o, PT(0x15938, 2 * look + 1, 6));
		off(o, AF_ATTACKS); // (its flash hurts, and where it lands: not on its way)
		o->st = 2;
		break;
	case 2:
		moveAll(o);
		if (o->flags & AF_HAS_HIT) {
			arcAnim(o, P(0x14aa6));
			o->st = 3;
		} else if (o->z < 0) {
			o->z = 0;
			on(o, AF_ATTACKS);
			arcAnim(o, P(0x15950));
			o->st = 3;
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

//@ f5
static void carried(Arc* o) // 19ff8: Splinter, carried off on Mousers' backs as the laboratory begins
{
	if (!o->st) {
		o->st = 1;
		o->x = 64 * 256;
		o->y = 0x3800;
		o->z = 0;
		show(o, 0, A(0x2e0ec));
	}
	o->x += 0x200;
	deleteIfGone(o);
}

//@ f6
static void splinter(Arc* o) // 1f3c0: on his rope by the shaft, struggling now and again
{
	if (!o->st) {
		o->st = 1;
		o->x = (0x840 - 0x60 - ARC_LAYER_DX) * 256;
		o->y = 0x6000;
		o->z = 0x3800;
		show(o, 0, A(0x2dae6));
	} else if (o->st == 1 && !FRAME(0xFF)) {
		o->phase = !o->phase;
		arcAnim(o, o->phase ? A(0x2db0a) : A(0x2dae6));
	}
}

// A scene the players stand by for, at a level's end: true once they all do (the engine's own state for it starts by idling
// them). They're held until the next level: none walks back in
static bool standBy(Arc* o)
{
	enum { STATE = PLAYER_STATE_CUTSCENE, TOO_LONG = 5 * 60 };
	Scene* s = gWorld.scene;
	gWorld.watching = true;
	bool ready = true;
	for (int i = 0; i < s->playerCount; i++) {
		const Player* p = s->players[i];
		if (charIsDead(&p->c) ? p->lifeCount > 0 : p->c.state != STATE)
			ready = false;
	}
	if (!ready && ++o->phase < TOO_LONG)
		return false;
	o->phase = 0;
	return true;
}

//@ f7 > f6
static void rescue(Arc* o) // 2b506, 2ce72: he's let down, and sends the turtles down the shaft
{
	enum { SHAFT_X = 1760 + 0x100 - 0x60 - ARC_LAYER_DX, SHAFT_Y = 0x90, INSIDE = 0x84, JUMP_FROM = 0x70, REACH = 16, WALK = 2 };
	static struct { uint8_t st; int wait, z, speed; } way[SCENE_MAX_PLAYERS];
	static Arc* him;
	Scene* s = gWorld.scene;
	switch (o->st) {
	case 0:
		if (!standBy(o))
			break;
		memset(way, 0, sizeof(way));
		him = arcFind(0xF6);
		if (!him) // (never seen: not before the shaft)
			him = arcNew(0xF6, 0, 0, 0, 0);
		if (him && !him->st) {
			on(him, AF_SHOWN);
			him->x = (0x840 - 0x60 - ARC_LAYER_DX) * 256;
			him->y = 0x6000;
			him->z = 0x3800;
		}
		if (him) {
			him->st = 2;
			arcAnim(him, A(0x2db0a));
		}
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			charSetFlipped(&p->c, playerX(p) > (him ? him->x >> 8 : SHAFT_X));
			if (p->chr && !charIsDead(&p->c))
				playerCutscenePlayAnimation(p, p->chr->idleAnim);
		}
		o->st = 1;
		break;
	case 1:
		if (him) {
			him->z -= 0x100;
			if (him->z == 0x2000)
				arcAnim(him, A(0x2db1e));
			if (him->z > 0)
				break;
			him->z = 0;
			arcAnim(him, A(0x2db28));
		}
		o->timer = 0x80;
		o->st = 2;
		break;
	case 2:
		if (!count(&o->timer))
			break;
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			charSetFlipped(&p->c, playerX(p) > SHAFT_X);
			if (p->chr && !charIsDead(&p->c))
				playerCutscenePlayAnimation(p, p->chr->runAnim);
		}
		o->st = 3;
		break;
	default: {
		bool left = false;
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			Vec3* at = &p->c.obj.pos;
			if (charIsDead(&p->c) || way[i].st == 4)
				continue;
			left = true;
			bool there = playerY(p) >= JUMP_FROM && abs(playerX(p) - SHAFT_X) <= REACH;
			if (!way[i].st && there) {
				way[i].st = 1;
				way[i].wait = 8;
				playerCutscenePlayAnimation(p, p->chr ? p->chr->idleAnim : "Idle");
			} else if (way[i].st == 1 && count(&way[i].wait)) {
				way[i].st = 2;
				way[i].speed = 0x500;
				playerCutscenePlayAnimation(p, "JumpUp");
			} else if (way[i].st == 2) {
				way[i].z += way[i].speed;
				way[i].speed -= 0x30;
				if (way[i].speed < 0) {
					way[i].st = 3;
					playerCutscenePlayAnimation(p, "JumpFall");
				}
			} else if (way[i].st == 3) {
				way[i].z += way[i].speed;
				way[i].speed -= 0x20;
				if (way[i].z < 0) { // (gone, down the shaft)
					way[i].st = 4;
					*at = (Vec3){ SHAFT_X, (float)(gWorld.floorBase - JUMP_FROM), 0 }; // (on the floor: the level can't end with him in the wall)
					playerCutscenePlayAnimation(p, p->chr ? p->chr->idleAnim : "Idle");
					charSetVisible(&p->c, false);
					p->c.speed = (Vec3){ 0, 0, 0 };
					charSyncBodyPosition(&p->c);
					continue;
				}
			}
			float px = SHAFT_X - at->x, py = (float)(gWorld.floorBase - SHAFT_Y) - at->y, away = sqrtf(px * px + py * py);
			if (way[i].st != 1 && away >= WALK && (!way[i].st || playerY(p) < INSIDE)) {
				at->x += px / away * WALK;
				at->y += py / away * WALK;
			}
			at->z = (float)way[i].z / 256;
			p->c.speed = (Vec3){ 0, 0, 0 };
			charSyncBodyPosition(&p->c);
		}
		if (left)
			break;
		if (him)
			arcDelete(him);
		arcDelete(o);
	}
	}
}

//@ f3
static void april(Arc* o) // 1e38a, 3002c: against the desk, shaking
{
	if (!o->st) {
		o->st = 1;
		show(o, 0, A(0x2d8ae));
	} else if (o->animT == 0x30) {
		o->phase = !o->phase;
		o->x += o->phase ? -0x400 : 0x400;
	}
}

//@ f4 > f3
static void escape(Arc* o) // 2b728: Shredder takes April and leaps out of the window, the turtles after him
{
	enum { FROM = 352 - ARC_LAYER_DX, GRABS = 240 - ARC_LAYER_DX, OUT_X = 440 - ARC_LAYER_DX, OUT_Y = 0x70, AFTER_X = 400, AFTER_Y = 0x40 }; // (the arcade's 0x58 is in this level's wall)
	Scene* s = gWorld.scene;
	switch (o->st) {
	case 0:
		if (!standBy(o))
			break;
		o->timer = 0x20;
		o->st = 1;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		o->x = FROM * 256;
		o->y = 0x6000;
		on(o, AF_SHOWN);
		o->coll |= AC_SHADOW;
		arcAnim(o, A(0x2d842));
		for (int i = 0; i < s->playerCount; i++)
			charSetFlipped(&s->players[i]->c, playerX(s->players[i]) > FROM);
		sound("VO\\Shredder\\Callout");
		o->timer = 0x20;
		o->st = 2;
		break;
	case 2:
		if (count(&o->timer)) {
			arcAnim(o, A(0x2d84c));
			o->st = 3;
		}
		break;
	case 3:
		o->x -= 0x300;
		if (o->x >> 8 >= GRABS)
			break;
		arcAnim(o, A(0x2d88e));
		o->timer = 0x18;
		o->st = 4;
		break;
	case 4:
		if (o->timer && count(&o->timer)) {
			Arc* a = arcFind(0xF3);
			if (a)
				arcDelete(a);
			sound("VO\\April\\KnockedDown");
		}
		if (o->timer || !animDone(o))
			break;
		o->vz = 0x380;
		o->st = 5;
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			charSetFlipped(&p->c, playerX(p) > AFTER_X);
			if (p->chr && !charIsDead(&p->c))
				playerCutscenePlayAnimation(p, p->chr->runAnim);
		}
		break;
	default: {
		float dx = (float)(OUT_X * 256 - o->x), dy = (float)(OUT_Y * 256 - o->y), far = sqrtf(dx * dx + dy * dy);
		if (dx <= 0x300 || far < 1) {
			sound("Object_GlassBreak_01");
			arcDelete(o);
			break;
		}
		o->x += (int)(dx * 0x300 / far);
		o->y += (int)(dy * 0x300 / far);
		o->y += o->vz; // (up, slower and slower, while he's steered back down to the window)
		o->vz = o->vz > 0x10 ? o->vz - 0x10 : 0;
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			Vec3* at = &p->c.obj.pos;
			float px = AFTER_X - at->x, py = (float)(gWorld.floorBase - AFTER_Y) - at->y, away = sqrtf(px * px + py * py);
			if (away < 1.5f || charIsDead(&p->c))
				continue;
			at->x += px / away * 1.5f;
			at->y += py / away * 1.5f;
			charSyncBodyPosition(&p->c);
		}
	}
	}
}

// ---- The ways out that the players take by themselves

static void playersPlay(bool run) // (or they stand)
{
	Scene* s = gWorld.scene;
	for (int i = 0; i < s->playerCount; i++) {
		Player* p = s->players[i];
		if (p->chr && !charIsDead(&p->c))
			playerCutscenePlayAnimation(p, run ? p->chr->runAnim : p->chr->idleAnim);
	}
}

static void place(Player* p, float x, float y, int z) // (y: the arcade's; z in 1/256 pixel)
{
	p->c.obj.pos = (Vec3){ x, (float)gWorld.floorBase - y, (float)z / 256 };
	p->c.speed = (Vec3){ 0, 0, 0 };
	charSyncBodyPosition(&p->c);
}

static bool walkTo(Player* p, int x, int y, float speed) // a step there; true once he is
{
	float px = x - p->c.obj.pos.x, py = (float)(gWorld.floorBase - y) - p->c.obj.pos.y, away = sqrtf(px * px + py * py);
	bool there = away <= speed;
	if (!there) {
		if (fabsf(px) > speed)
			charSetFlipped(&p->c, px < 0);
		px *= speed / away;
		py *= speed / away;
	}
	place(p, p->c.obj.pos.x + px, (float)gWorld.floorBase - p->c.obj.pos.y - py, 0);
	return there;
}

static void isOut(Player* p, int x, int y) // out of sight, on the floor: the level can't end with him in the air or in a wall
{
	place(p, x, y, 0);
	if (p->chr)
		playerCutscenePlayAnimation(p, p->chr->idleAnim);
	charSetVisible(&p->c, false); // (last: an animation started shows him)
}

//@ fe
static void bound(Arc* o) // 1f252: April by the car park's lift, struggling now and again
{
	if (!o->st) {
		o->st = 1;
		o->x = (0x4d0 - 0x60 - ARC_LAYER_DX) * 256;
		o->y = 0xF000;
		show(o, 0, A(0x2e11a));
	} else if (o->st == 1 && !FRAME(0xFF)) {
		o->phase = !o->phase;
		if (o->phase)
			o->animT = 0;
		else
			arcAnim(o, A(0x2e11a));
	}
}

//@ fc
static void wagonDoor(Arc* o) // (moved by the van)
{
	if (!o->st) {
		o->st = 1;
		show(o, 0, A(0x2d8e2));
	}
}

//@ fb > fc fe
static void wagon(Arc* o) // 2b400, 2bef4: the Party Wagon picks up April and the turtles
{
	enum { AT = 1328 - 320 - 0x60 - ARC_LAYER_DX, STOPS = AT + 0x168, DEPTH = 0xA0, SPEED = 0x7A0, SLOWS = 0x14, OPEN = 64 * 256, DOOR_X = AT + 0xD0, DOOR_Y = 0x50,
	       GONE = 1328 + 240 };
	static struct { uint8_t st; int wait, z, speed; } way[SCENE_MAX_PLAYERS];
	static Arc* door;
	Scene* s = gWorld.scene;
	bool left = false;
	switch (o->st) {
	case 0:
		if (!standBy(o))
			break;
		memset(way, 0, sizeof(way));
		door = arcFind(0xFE);
		if (door) {
			door->st = 2;
			arcAnim(door, A(0x2e134));
			sound("VO\\April\\Victory");
		}
		playersPlay(true);
		o->st = 1;
		break;
	case 1: // each to his place
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			if (charIsDead(&p->c) || way[i].st)
				continue;
			if (!walkTo(p, AT + 0xA0 + 0x40 * (i & 3), 0x40, 2)) {
				left = true;
				continue;
			}
			way[i].st = 1;
			charSetFlipped(&p->c, playerX(p) > DOOR_X);
			if (p->chr)
				playerCutscenePlayAnimation(p, p->chr->idleAnim);
		}
		if (left)
			break;
		o->vx = SPEED;
		o->x = STOPS * 256;
		for (int v = SPEED - SLOWS; v > 0; v -= SLOWS)
			o->x -= v;
		o->y = DEPTH * 256;
		show(o, 0, A(0x2d8c8));
		door = arcNew(0xFC, 0, o->x >> 8, DEPTH - 4, 0);
		sound("FootSoldier_CarRoll");
		o->st = 2;
		break;
	case 2:
		o->vx -= SLOWS;
		if (o->vx == SPEED - 60 * SLOWS)
			sound("Tenderizer_TireScreech_01");
		if (o->vx > 0) {
			o->x += o->vx;
			break;
		}
		if (arcFind(0xFE))
			arcDelete(arcFind(0xFE)); // (she's in)
		sound("Object_SlidingDoors");
		o->timer = OPEN;
		o->st = 3;
		break;
	case 3:
		o->timer -= 0x300;
		if (o->timer > 0)
			break;
		playersPlay(true);
		o->st = 4;
		break;
	case 4: // and in they leap
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			if (charIsDead(&p->c) || way[i].st == 4)
				continue;
			left = true;
			if (way[i].st == 1) {
				if (walkTo(p, DOOR_X, DOOR_Y, 2)) {
					way[i].st = 2;
					way[i].wait = 8;
					playerCutscenePlayAnimation(p, p->chr ? p->chr->idleAnim : "Idle");
				}
			} else if (way[i].wait) {
				if (count(&way[i].wait)) {
					way[i].speed = 0x400;
					playerCutscenePlayAnimation(p, "JumpUp");
				}
			} else {
				way[i].z += way[i].speed;
				way[i].speed -= 0x40;
				if (way[i].st == 2 && way[i].speed < 0) {
					way[i].st = 3;
					playerCutscenePlayAnimation(p, "JumpFall");
				}
				if (way[i].st == 3 && way[i].z < 0x1800) {
					way[i].st = 4;
					isOut(p, DOOR_X, DOOR_Y);
				} else {
					place(p, DOOR_X, DOOR_Y, way[i].z);
				}
			}
		}
		if (left)
			break;
		sound("Object_SlidingDoors");
		o->t23 = OPEN; // (how far it's open)
		o->timer = 0x97;
		o->st = 5;
		break;
	case 5: { // the engine
		static const int16_t kShakes[8][2] = { { 0x200, 0 }, { -0x200, 0x200 }, { 0x200, -0x200 }, { -0x200, 0 }, { 0, 0x200 }, { 0, -0x200 }, { 0x200, 0 }, { -0x200, 0 } };
		if (o->t23 > 0) {
			o->t23 -= 0x300;
		} else if (!FRAME(1)) {
			o->x += kShakes[o->v2f & 7][0];
			o->y += kShakes[o->v2f++ & 7][1];
		}
		if (!count(&o->timer))
			break;
		o->x = STOPS * 256;
		o->y = DEPTH * 256;
		sound("FootSoldier_CarRam");
		o->st = 6;
		break;
	}
	default:
		o->x += 0x600;
		if (o->x >> 8 < GONE)
			break;
		if (door)
			arcDelete(door);
		arcDelete(o);
		return;
	}
	if (o->st >= 2 && door) { // (0x2c18e: it slides back along the side)
		int open = o->st < 3 ? 0 : o->st == 3 ? OPEN - o->timer : o->st == 4 ? OPEN : o->t23 > 0 ? o->t23 : 0;
		door->x = o->x - (open < OPEN ? open : OPEN);
		door->y = o->y - 0x400;
	}
}

//@ ee
static void ladder(Arc* o) // 2bca4: out of the sewer
{
	enum { LADDER = 1144, UNDER = 0x78, TOP = 0xE000 };
	static struct { uint8_t st; int wait, z; } way[SCENE_MAX_PLAYERS];
	Scene* s = gWorld.scene;
	bool left = false;
	if (!o->st) {
		if (!standBy(o))
			return;
		memset(way, 0, sizeof(way));
		playersPlay(true);
		o->st = 1;
	}
	for (int i = 0; i < s->playerCount; i++) {
		Player* p = s->players[i];
		if (charIsDead(&p->c) || way[i].st == 3)
			continue;
		left = true;
		if (way[i].st == 0) {
			if (!walkTo(p, LADDER, UNDER, 3))
				continue;
			way[i].st = 1;
			way[i].wait = 0x20;
			playerCutscenePlayAnimation(p, p->chr ? p->chr->idleAnim : "Idle");
		} else if (way[i].st == 1) {
			if (!count(&way[i].wait))
				continue;
			way[i].st = 2;
			playerCutscenePlayAnimation(p, "JumpUp");
		} else {
			way[i].z += 0x800;
			if (way[i].z >= TOP) {
				way[i].st = 3;
				isOut(p, LADDER, UNDER);
			} else {
				place(p, LADDER, UNDER, way[i].z);
			}
		}
	}
	if (left)
		return;
	arcDelete(o);
}

//@ fd
static void collapse(Arc* o) // 2d600: the Technodrome comes apart, and they run for it
{
	enum { OUT_X = -32, INSIDE = 64 };
	Scene* s = gWorld.scene;
	bool left = false;
	if (o->st && !FRAME(7))
		shake(4);
	if (o->st && !FRAME(31))
		sound(FRAME(32) ? "Object_Explosion_01" : "Object_Explosion_03");
	switch (o->st) {
	case 0:
		if (!standBy(o))
			break;
		if (!o->timer)
			o->timer = 0x40;
		if (!count(&o->timer))
			break;
		playersPlay(false);
		sound("Object_WarpPortalRumble");
		o->timer = 0x10;
		o->st = 1;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		playersPlay(true);
		o->st = 2;
		break;
	case 2:
		o->phase++;
		for (int i = 0; i < s->playerCount; i++) {
			Player* p = s->players[i];
			if (charIsDead(&p->c) || o->v2f >> i & 1)
				continue;
			left = true;
			if (walkTo(p, OUT_X, playerY(p), 3) || o->phase > 6 * 60) { // (whatever holds him up)
				o->v2f |= 1 << i;
				isOut(p, INSIDE, 0x40);
			}
		}
		if (left)
			break;
		o->timer = 0x80;
		o->st = 3;
		break;
	default:
		if (!count(&o->timer))
			break;
		arcDelete(o);
	}
}

// ---- Scenery that moves by itself

//@ f8
static void television(Arc* o) // 1eeaa: in the shop's window, April and then Shredder
{
	enum { APRIL = 0x10, SHREDDER = 0xA0, HE_SPEAKS = 0xB0, OVER = 0x170, GONE_BY = 480 + 320 };
	if (!o->st) {
		o->st = 1;
		o->x = 480 * 256;
		o->y = (gWorld.floorBase - 16 - 128) * 256;
		o->z = 64 * 256;
		show(o, 0, T(0x1f0d8));
		return;
	}
	o->timer++;
	if (o->timer == APRIL) {
		sound("VO\\April\\KnockedDown_ALT1");
	} else if (o->timer == SHREDDER) {
		arcAnim(o, T(0x1f118));
	} else if (o->timer == HE_SPEAKS) {
		sound("VO\\Shredder\\Callout_ALT1");
	} else if (o->timer >= OVER || gWorld.scroll >= GONE_BY) {
		arcDelete(o);
	}
}

//@ f9
static void car(Arc* o) // 1f848, 4a97e: Foot soldiers driving by, over whoever's in the way
{
	enum { HALF = 96 };
	Rect zone = sceneScreenZone(gWorld.scene);
	if (!o->st) {
		o->st = 1;
		o->x = (zone.x - HALF) * 256;
		o->y = 0x6000;
		o->z = 0;
		setHurt(o, 0x87, 16, 16, 4, 3, 0x10);
		show(o, AF_ATTACKS, o->param == 0 ? T(0x1faa8) : o->param == 1 ? COL(T(0x1faa8), 0x40) : COL(T(0x1faa8), 0x80));
		sound("Object_CheapSkate_Speed");
	}
	o->x += 0x480;
	if (o->x >> 8 > zone.x + zone.w + HALF)
		arcDelete(o);
}

// The way down is the picture's, at 45 degrees: the camera's middle goes from (BEND, 128 lines down) on
enum { BEND = 1568, WAY = 2560, SLOWS = 2176 };

static void rideCamera(int down)
{
	StageCamera* c = gWorld.scene->camera;
	float x = (float)(BEND + down), y = (float)(136 + down);
	c->x = c->destX = x - CAMERA_FRAME_W / 2.0f;
	c->y = c->destY = y - CAMERA_FRAME_H / 2.0f;
	c->speedX = c->speedY = c->pathSpeed = 0;
	c->pathRatio = cameraFlatRatio(c, x, y);
	c->dragRatio = -1;
	int zone[4] = { (int)c->x, (int)c->y, CAMERA_FRAME_W, CAMERA_FRAME_H };
	cameraSetBlock(c, zone, c->pathRatio, c->pathRatio);
}

//@ fa
static void platform(Arc* o) // 1f420: once everyone's on it, down the shaft. param 1: the edge it stops at
{
	enum { LEFT = 1408, TOP_ROW = 128, ABOARD = 1680, BACK = 1672, FRONT = 1836, LOWEST = 238, WAITS = 30, FULL = 0x400, LAST = 0x100 };
	Scene* s = gWorld.scene;
	const int base = gWorld.floorBase * 256;
	if (o->param) {
		if (!o->st) {
			o->st = 1;
			o->x = (LEFT + WAY + 352 - ARC_LAYER_DX) * 256;
			o->y = base - (16 + TOP_ROW + WAY) * 256;
			show(o, 0, A(0x2db6c));
		}
		return;
	}
	switch (o->st) {
	case 0:
		o->phase = o->v24 = 0; // (how far down it is, and how fast it goes)
		o->timer = WAITS;
		show(o, 0, T(0x1e6c0));
		o->st = 1;
		break;
	case 1: {
		bool aboard = !arcSoldiersIn() && s->camera->x + CAMERA_FRAME_W / 2 >= BEND - 1;
		if (s->camera->x + CAMERA_FRAME_W / 2 > BEND) // (no further without it)
			rideCamera(0);
		for (int i = 0; i < s->playerCount; i++) {
			const Vec3* at = &s->players[i]->c.obj.pos;
			aboard &= charIsDead(&s->players[i]->c) || at->x + at->y - 16 > ABOARD;
		}
		if (!aboard)
			o->timer = WAITS;
		else if (count(&o->timer)) {
			arcNew(0xFA, 1, 0, 0, 0);
			sound("Object_GarageDoorOpen");
			o->st = 2;
		}
		break;
	}
	case 2: {
		bool slowing = o->phase >= SLOWS * 256;
		if (slowing && o->v24 == 0x110)
			sound("Object_SlidingDoors");
		o->v24 += slowing ? -0x10 : 4;
		o->v24 = o->v24 > FULL ? FULL : slowing && o->v24 < LAST ? LAST : o->v24;
		int before = o->phase >> 8;
		o->phase += o->v24;
		if (o->phase >= WAY * 256)
			o->phase = WAY * 256;
		int down = o->phase >> 8;
		gWorld.riding = o->v24;
		rideCamera(down);
		for (int i = 0; i < s->playerCount; i++) {
			Vec3* at = &s->players[i]->c.obj.pos;
			at->x += (float)(down - before);
			at->y += (float)(down - before);
		}
		if (o->phase == WAY * 256) {
			gWorld.riding = 0;
			sound("Object_ElevatorStop");
			shake(2);
			cameraClearBlock(s->camera);
			o->st = 3;
		}
		break;
	}
	default: // (there: everyone's free to go)
		break;
	}
	int down = o->phase >> 8;
	o->x = (LEFT + down) * 256;
	o->y = base - (16 + TOP_ROW + down) * 256;
	for (int i = 0; i < s->playerCount && o->st < 3; i++) { // (off it there's only the shaft)
		Player* p = s->players[i];
		Vec3* at = &p->c.obj.pos;
		float along = at->x + at->y - 16 - 2.0f * (float)down;
		float off = along > FRONT ? along - FRONT : o->st == 2 && along < BACK ? along - BACK : 0;
		at->x -= off / 2;
		at->y -= off / 2;
		float low = at->y - 16 - (float)down - LOWEST;
		if (o->st == 2 && low > 0)
			at->y -= low;
		charSyncBodyPosition(&p->c);
	}
}

ArcThink arcHazardThink(int kind)
{
	switch (kind) {
	case 0xF8: return television;
	case 0xF9: return car;
	case 0xFA: return platform;
	case 0xF0: return band;
	case 0xF1: return drill;
	case 0xF2: return drillPiece;
	case 0xF3: return april;
	case 0xF4: return escape;
	case 0xF5: return carried;
	case 0xF6: return splinter;
	case 0xF7: return rescue;
	case 0xFB: return wagon;
	case 0xFC: return wagonDoor;
	case 0xFD: return collapse;
	case 0xFE: return bound;
	case 0xEE: return ladder;
	case 0x54: return bug;
	case 0x55: return bugShot;
	case 0x04: return shuriken;
	case 0x12: return breakingDoor;
	case 0x13: return bashedDoor;
	case 0x14: return manhole;
	case 0x15: return fromWindow;
	case 0x16: return fromShop;
	case 0x17: return swimmer;
	case 0x18: return bomber;
	case 0x19: case 0x71: return thrownCover;
	case 0x1A: return doorPiece;
	case 0x1B: return wallBreaker;
	case 0x1C: return van;
	case 0x1F: return glass;
	case 0x20: return hydrant;
	case 0x21: return water;
	case 0x22: case 0x59: case 0x5A: return cone;
	case 0x23: return runnerBehind;
	case 0x25: return passer;
	case 0x26: return pizza;
	case 0x27: return fallingSign;
	case 0x28: return drum;
	case 0x2A: return dropper;
	case 0x2B: return wallGun;
	case 0x2C: return gunBolt;
	case 0x2E: return hand;
	case 0x2F: return handTrap;
	case 0x30: return beam;
	case 0x31: case 0x32: case 0x33: case 0x42: case 0x57: return burst;
	case 0x35: return truck;
	case 0x36: return truckShot;
	case 0x39: return jetSpout;
	case 0x3A: return jet;
	case 0x3E: return floorFire;
	case 0x43: return hoverGunner;
	case 0x44: return hoverShot;
	case 0x45: return hatch;
	case 0x46: return hoverBomb;
	case 0x47: return lamp;
	case 0x4B: return idler;
	case 0x4F: return sewerPipe;
	case 0x50: return jumper;
	case 0x51: return ambush;
	case 0x52: return press;
	case 0x56: return walkingMine;
	case 0x5B: return sign;
	case 0x60: case 0x6E: return giantBall;
	case 0x61: case 0x62: return roadside;
	case 0x63: return ballSpawner;
	case 0x69: return boardFoot;
	case 0x6A: return coverThrower;
	case 0x7A: return board;
	case 0x6F: return barrel;
	case 0x70: return bomb;
	default: return NULL;
	}
}
