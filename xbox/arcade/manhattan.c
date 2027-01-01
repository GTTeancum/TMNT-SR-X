// The Manhattan Project's own objects: what its scenery does, and its bosses, as the NES game's code has them, one and a
// half times as large and as fast as there (its screen is 256 wide, this one 400). Addresses are bank:address in its ROM.
#include "actors.h"

#include <stdlib.h>

enum { ENTERING = 1, ROAMING, STRIKING, BLOWN, DOWN };
enum { PLAIN_FOOT = ARC_THIRD | 5 };
// manhattan_art.py's figures
enum { SIGN_UP = 1, SIGN_FALLS, DOORWAY, HOLE, BURSTS, HARPOON, HARPOON_UP,
       ROCK_STANDS = 0x10, ROCK_WALKS, ROCK_KICKS, ROCK_FIRES, ROCK_READY, ROCK_CHARGES, ROCK_HIT, ROCK_FALLS, ROCK_LIES, ROCK_COMES };

static bool count(int* t) { return --*t <= 0; }
static void look(Arc* o, uint32_t anim) { if (o->anim != anim) arcAnim(o, anim); }

// The screen waits while what's in the scenery has soldiers left to let out
static void starts(Arc* o) { gWorld.enemies++; o->st = 1; }
static void over(Arc* o) { gWorld.enemies--; o->st = 2; }

// ---- The scenery

// c0: one of the pier's boards. They fall over one after another, each with a Foot Soldier behind it
static void signBoard(Arc* o)
{
	enum { APART = 96, FROM = 193, EVERY = 33 };
	if (!o->st) {
		on(o, AF_SHOWN);
		look(o, SIGN_UP);
		if (gWorld.scroll < (o->x >> 8) - APART * o->param + FROM)
			return;
		starts(o);
		o->timer = 1 + EVERY * o->param;
	} else if (o->st == 1 && o->anim == SIGN_UP) {
		if (!count(&o->timer))
			return;
		arcAnim(o, SIGN_FALLS);
		sound("Object_WallBreak");
		arcSoldier(PLAIN_FOOT, o->x, o->y - 8 * 256, 0);
		over(o);
	}
}

// c3: five of them jump down from the two tall posts, now the one, now the other
static void posts(Arc* o)
{
	enum { HOW_MANY = 5, EVERY = 64, APART = 48, HIGH = 130, CROWD = 5 };
	if (!o->st) {
		starts(o);
		o->v24 = HOW_MANY;
		o->timer = 1;
	}
	if (o->timer > 1) {
		o->timer--;
	} else if (arcSoldiersIn() < CROWD && arcDropSoldier(PLAIN_FOOT, o->x + (o->v24 & 1 ? APART * 256 : 0), o->y, HIGH * 256)) {
		o->timer = EVERY;
		if (count(&o->v24))
			leave(o);
	}
}

// c5: two come out of the hut
static void door(Arc* o)
{
	if (!o->st) {
		starts(o);
		on(o, AF_SHOWN);
		arcAnim(o, DOORWAY);
		sound("Object_WallBreak");
		o->v24 = 2;
		o->timer = 9;
	} else if (o->st == 1 && count(&o->timer)) {
		o->timer = 16;
		arcSoldier(PLAIN_FOOT, o->x, o->y - 6 * 256, 0);
		if (count(&o->v24))
			over(o);
	}
}

// c6, c7: the pier's planks burst, and a hole stays. On the slope a soldier comes up out of each
static void planks(Arc* o)
{
	bool empty = o->param & 0x80;
	int nth = o->param & 0x7F;
	if (!o->st) {
		starts(o);
		o->timer = empty ? 28 + 8 * nth : 21 + 9 * nth;
	} else if (o->st == 1 && count(&o->timer)) {
		on(o, AF_SHOWN);
		arcAnim(o, HOLE);
		arcNew(ARC_THIRD | 0x86, 0, o->x, o->y - 16 * 256, 0);
		sound("Object_Explosion_01");
		shake(3);
		if (!empty)
			arcSoldier(PLAIN_FOOT, o->x, o->y - 20 * 256, 0);
		over(o);
	}
}

static void burst(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, BURSTS);
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

// ---- Rocksteady (04:a6e4)

enum { ROCK_LIFE = 0x40, ROCK_PER_PLAYER = 0x18 };
enum { KICK, FIRE, CHARGE };
static bool weak(const Arc* o) { return o->life < ROCK_LIFE / 2; } // (he flashes from here on: a79e)

static void face(Arc* o)
{
	distTo(o, o->target);
	right(o, playerX(o->target) > (o->x >> 8));
}

static void roam(Arc* o, int rest)
{
	off(o, AF_ATTACKS);
	on(o, AF_HURTABLE);
	o->st = ROAMING;
	o->sub = 0;
	o->timer = rest;
}

static void strike(Arc* o, int move)
{
	face(o);
	o->st = STRIKING;
	o->move = move;
	o->sub = 0;
	o->damage.valid = false;
	off(o, AF_HAS_HIT);
}

// 11, 12: his harpoons
static void harpoon(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		arcAnim(o, o->param ? HARPOON_UP : HARPOON);
		o->vx = isRight(o) ? 0x780 : -0x780;
		o->vz = o->param ? 0x600 : 0;
		o->dmgA = 2;
		o->dmgB = 3;
	}
	moveAll(o);
	if (o->flags & AF_HAS_HIT || o->z > 300 * 256)
		arcDelete(o);
	else
		deleteIfGone(o);
}

static void rockStrikes(Arc* o)
{
	switch (o->move) {
	case KICK: // a7e1, a858
		if (!o->sub) {
			o->sub = 1;
			arcAnim(o, ROCK_KICKS);
			o->react = REACT_KNOCKDOWN;
			o->dmgA = o->dmgB = 3;
			on(o, AF_ATTACKS);
		} else if (animDone(o)) {
			roam(o, 0x10);
		}
		break;
	case FIRE: { // a7fc, a872: three, ahead of him or up at who's in the air
		if (!o->sub) {
			o->sub = 1;
			o->v40 = 3;
			o->v41 = o->v30 ? 15 : 6;
			arcAnim(o, ROCK_FIRES);
			break;
		}
		if (!count(&o->v41))
			break;
		if (o->v40-- <= 0) {
			roam(o, 0x60);
			break;
		}
		o->v41 = o->v30 ? 25 : 15;
		arcAnim(o, ROCK_FIRES);
		sound("Rocksteady_GunShoot");
		arcChild(o, ARC_THIRD | 0x91, o->v30, o->v30 ? -40 : -56, 0, o->v30 ? 84 : 38);
		break;
	}
	default: // a82d, a8c9: shoulder first across the screen, and nothing stops him
		switch (o->sub) {
		case 0:
			o->sub = 1;
			o->timer = 0x20;
			arcAnim(o, ROCK_READY);
			break;
		case 1:
			if (!count(&o->timer))
				break;
			o->sub = 2;
			o->timer = 0x40;
			arcAnim(o, ROCK_CHARGES);
			o->react = REACT_KNOCKDOWN;
			o->dmgA = o->dmgB = 3;
			on(o, AF_ATTACKS);
			o->vx = isRight(o) ? 0x3C0 : -0x3C0;
			o->vy = 0;
			break;
		default:
			moveFlat(o);
			if (count(&o->timer) || o->coll & (isRight(o) ? AC_RIGHT : AC_LEFT))
				roam(o, 0x10);
		}
	}
}

// a79e: beside his target he kicks, from further off he fires; every 256 frames, or when a blow has made him mad, he charges
static void rockRoams(Arc* o)
{
	enum { NEAR = 72, LEVEL = 24, BESIDE = 36 };
	if (!gWorld.players) {
		look(o, ROCK_STANDS);
		return;
	}
	if (!o->target || !playerIn(o->target) || !(o->v24 & 31))
		o->target = nearestPlayer(o);
	face(o);
	if (o->timer > 0)
		o->timer--;
	if (!o->v24 || o->v31) {
		o->v31 = 0;
		strike(o, CHARGE);
		return;
	}
	if (playerZ(o->target) > 0 && !(o->v24 & 0x87)) {
		o->v30 = 1;
		strike(o, FIRE);
		return;
	}
	if (!o->timer && o->distX < NEAR && o->distY < LEVEL) {
		strike(o, KICK);
		return;
	}
	if (!o->timer && o->distX >= NEAR && o->v24 >= 0x20) {
		o->v30 = 0;
		strike(o, FIRE);
		return;
	}
	o->vx = o->distX <= BESIDE ? 0 : o->distX > 2 * NEAR ? 0x180 : 0xC0;
	if (!isRight(o))
		o->vx = -o->vx;
	o->vy = o->distY < 3 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x140 : -0x140;
	look(o, o->vx || o->vy ? ROCK_WALKS : ROCK_STANDS);
	moveFlat(o);
}

static void rocksteady(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (o->st > ENTERING && o->st < DOWN && weak(o) && !(gWorld.frame & 31))
		o->flash = 1;
	switch (o->st) {
	case 0: // a72a: out of the sky from beyond the railing, over 38 frames
		o->st = ENTERING;
		o->boss = true;
		on(o, AF_SHOWN);
		gWorld.bosses++;
		setHurt(o, 0, ROCK_LIFE + ROCK_PER_PLAYER * (gWorld.players - 1), 1, 0, 0, 8);
		o->v40 = o->y;
		o->y += 171 * 256;
		o->vy = -0x480;
		o->vz = 0x900;
		o->timer = 64;
		arcAnim(o, ROCK_COMES);
		sound("Rocksteady_GunShoot");
		off(o, AF_SHOWN);
		break;
	case ENTERING:
		if (o->sub == 0) { // (only a glint at first: a6ec)
			if (count(&o->timer)) {
				o->sub = 1;
				on(o, AF_SHOWN);
			}
		} else if (o->sub == 1) {
			moveAll(o);
			o->vz -= 0x78;
			if (landed(o) || o->y <= o->v40) {
				o->y = o->v40;
				o->z = 0;
				o->sub = 2;
				o->timer = 32;
				sound("Boss_Land");
				shake(6);
				arcAnim(o, ROCK_STANDS);
			}
		} else if (count(&o->timer)) {
			o->v24 = 1;
			roam(o, 0x10);
		}
		break;
	case ROAMING:
		rockRoams(o);
		break;
	case STRIKING:
		rockStrikes(o);
		o->v44 = o->sub; // (a blow clears it)
		break;
	case BLOWN: // a962
		if (o->life <= 0) {
			o->st = DOWN;
			o->sub = 0;
			break;
		}
		o->stun = 1; // (here every blow counts)
		if (!o->sub) {
			if (o->move == CHARGE && o->v44 == 2 && o->flags & AF_ATTACKS) { // (not while he charges)
				o->st = STRIKING;
				o->sub = 2;
				break;
			}
			if (o->v24 & (weak(o) ? 0x8F : 2) & arcRandom(256)) // 05:d2e1
				o->v31 = 1;
			off(o, AF_ATTACKS);
			o->v44 = 0;
			o->sub = 1;
			arcAnim(o, ROCK_HIT);
		} else if (animDone(o)) {
			roam(o, 0);
		}
		break;
	default: // a8f6
		if (!o->sub) {
			off(o, AF_ATTACKS | AF_HURTABLE);
			arcBeaten(o, BOSS_SCORE);
			startKnock(o, o->gotReact & 0x80 ? 0x300 : -0x300, 0x400);
			right(o, !(o->gotReact & 0x80));
			o->vx = o->gotReact & 0x80 ? 0x300 : -0x300;
			o->sub = 1;
			arcAnim(o, ROCK_FALLS);
			sound("Boss_Land");
			break;
		}
		if (o->sub == 1) {
			moveAll(o);
			slowDown(o, 8, -0x40, -0x600);
			if (!landed(o))
				break;
			o->sub = 2;
			arcAnim(o, ROCK_LIES);
			sound("Boss_Land");
			if (--gWorld.bosses <= 0) {
				gWorld.allClear = true;
				if (gAudioHooks && gAudioHooks->stopMusic)
					gAudioHooks->stopMusic(1);
			}
			break;
		}
		if (!animDone(o))
			break;
		if (++o->sub & 2)
			on(o, AF_SHOWN);
		else
			off(o, AF_SHOWN);
		if (o->sub > 90)
			arcDelete(o);
	}
}

// ---- Which is which

ArcThink arcThirdThink(int kind)
{
	switch (kind - ARC_THIRD) {
	case 0x81: return rocksteady;
	case 0x86: return burst;
	case 0x91: return harpoon;
	case 0xC0: return signBoard;
	case 0xC3: return posts;
	case 0xC5: return door;
	case 0xC6: return planks;
	default: return NULL;
	}
}

bool arcThirdBoss(int kind) { return kind == (ARC_THIRD | 0x81); }

const char* arcThirdSprite(const Arc* o)
{
	if (o->kind != (ARC_THIRD | 0x81))
		return NULL;
	switch (o->anim) {
	case ROCK_COMES: return "FallDescending";
	case ROCK_WALKS: return "Walk";
	case ROCK_KICKS: return "Kick";
	case ROCK_FIRES: return "GunShoot";
	case ROCK_READY: return "ChargeAntic";
	case ROCK_CHARGES: return "RhinoCharge";
	case ROCK_HIT: return "HitStun";
	case ROCK_FALLS: return "Fall";
	case ROCK_LIES: return "Ko";
	default: return "Idle";
	}
}
