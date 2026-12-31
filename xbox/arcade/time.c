// Turtles in Time's objects and bosses, each as that game's own code runs it (the addresses are its program's, UK set).
// Its kinds are numbered from 0x100 here, so none is taken for the first game's. Its screen counts from 0x100 at the left
// edge to 0x240 at the right (screenX). A player's blow puts an object in state 4, as in the first game; what the arcade
// has in its state 4 is state 6 here.
#include "actors.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { ROAMING = 2, STRIKING = 3, BLOWN = 4, REACTING = 5, SHIFTING = 6 };
#define WHIRLWIND_TIME 7 // (seconds: its pizza's in Shredder's Revenge)
#define FRAME(mask) (gWorld.frame & (mask))

static bool count(int* t) { return --*t <= 0; }
static void show(Arc* o, int flags, uint32_t anim)
{
	on(o, AF_SHOWN | flags);
	arcAnim(o, anim);
}
static int cosine(int dir, int size) { return (int)floorf(cosf((float)dir * (3.14159265f / 128)) * (float)size + 0.5f); } // 35e7a
static void go(Arc* o, int dir, int vx, int vy) // 35df6
{
	o->vx = cosine(dir, vx);
	o->vy = cosine(dir + 0x40, vy);
}
static int dirTo(const Arc* o, int x, int y) // 35ef4
{
	return (int)floorf(atan2f((float)((o->y >> 8) - y), (float)(x - (o->x >> 8))) * (128 / 3.14159265f) + 0.5f) & 0xFF;
}
static int ahead(const Arc* o, int v) { return isRight(o) ? v : -v; }

// ---- The Big Apple

//@ 17a > 17b
static void poleSpawner(Arc* o) // 42a80: Foot Soldiers come down a cable (param 0) or up one, one after the other
{
	static const uint8_t kHowMany[8] = { 1, 2, 2, 3, 3, 4, 4, 5 };
	switch (o->st) {
	case 0:
		o->back = true;
		show(o, 0, A(0x5473e));
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > 0x1E0)
			break;
		o->v46 = kHowMany[gWorld.rank & 7];
		o->timer = 1;
		o->st = 2;
		break;
	case 2:
		if (!count(&o->timer))
			break;
		arcChild(o, 0x17B, o->param, 0, 0, o->param ? -0x60 : 0xA0);
		o->timer = 0x6E;
		if (count(&o->v46))
			o->st = 3;
		break;
	default:
		deleteIfGone(o);
	}
}

//@ 17b
static void poleRider(Arc* o) // 42b54
{
	int way = o->param ? 2 * 256 : -2 * 256;
	switch (o->st) {
	case 0:
		o->back = true;
		right(o, true);
		show(o, 0, A(0x5472e));
		sound("FootSoldier_BallChain_01");
		o->st = 1;
		break;
	case 1:
		o->z += way;
		if (o->param ? o->z < 0x2000 : o->z > 0x2000)
			break;
		arcAnim(o, A(0x54736)); // (the empty hook)
		arcSoldier(0x100, o->x + 0x1100, o->y, o->z + 0x700);
		o->timer = o->param ? 0x14 : 0x1E;
		o->st = 2;
		break;
	case 2:
		if (count(&o->timer))
			o->st = 3;
		break;
	default:
		o->z += way;
		if (o->param ? o->z >= 0xA000 : o->z <= -0x6000)
			arcDelete(o);
	}
}

static void knockable(Arc* o, int depthW, int speed, uint32_t standing, uint32_t flying, const char* noise) // 13298
{
	switch (o->st) {
	case 0:
		setHurt(o, 5, 0, 1, 3, 0x10, depthW);
		show(o, AF_HURTABLE, standing);
		o->st = 1;
		break;
	case 2:
		o->x += o->vx;
		break;
	case BLOWN: // (away from the blow; drawn as it goes to the right)
		o->vx = o->gotReact & 0x80 ? speed : -speed;
		right(o, o->vx < 0);
		o->react = REACT_KNOCKDOWN;
		arcAnim(o, flying);
		sound(noise);
		off(o, AF_HURTABLE);
		on(o, AF_ATTACKS);
		o->st = 2;
		break;
	}
	deleteIfGone(o);
}

//@ 133 = 19
static void cone(Arc* o) // knocked along, taking down whoever it meets
{
	knockable(o, 4, 0x500, P(0x17f84), P(0x17f88), "Object_Cone");
}

//@ 138
static void wreckingBall(Arc* o) // 1371c: up and down the deck on its chain, and down on it every so often
{
	enum { NEAR = 0x1600, FAR = 0x5600, UP = 0x80 * 256 };
	if (o->st <= 2) {
		o->y += o->vy;
		if (o->y >= FAR || o->y < NEAR) {
			o->y = o->y >= FAR ? FAR : NEAR;
			o->vy = -o->vy;
		}
	}
	switch (o->st) {
	case 0:
		setHurt(o, 5, 0, 1, 3, 0x10, 8);
		show(o, 0, P(0x17ffc));
		o->coll |= AC_SHADOW;
		o->vy = 0x100;
		o->st = 1;
		break;
	case 1:
		if (screenX(o) < 0x238) {
			o->timer = 10;
			o->st = 2;
		}
		break;
	case 2:
		if (screenX(o) < 0xF0)
			break;
		if (--o->timer >= 0)
			break;
		o->react = 5;
		o->damage.valid = false;
		on(o, AF_ATTACKS);
		o->st = 3;
		break;
	case 3:
		o->z -= 8 * 256;
		if (o->z < 0x48 * 256)
			o->react = REACT_KNOCKDOWN;
		if (o->z > 0)
			break;
		o->z = 0;
		off(o, AF_ATTACKS);
		sound("Boss_Land");
		shake(3);
		o->timer = 0x1E;
		o->st = 7;
		break;
	case 7:
		if (--o->timer < 0)
			o->st = 8;
		break;
	case 8:
		o->z += 3 * 256;
		if (o->z < UP)
			break;
		o->z = UP;
		o->timer = 0x5A;
		o->st = 2;
		break;
	}
	deleteIfGone(o);
}

//@ 150
static void elevator(Arc* o) // 428b0: its door opens, and Foot Soldiers come out
{
	static const uint8_t kHowMany[8] = { 2, 3, 4, 5, 5, 6, 6, 7 };
	enum { HOLDS = 8 }; // (the screen waits for them)
	switch (o->st) {
	case 0:
		show(o, 0, A(0x54a36));
		o->animT = 0; // (shut)
		o->v46 = kHowMany[gWorld.rank & 7];
		o->st = 1;
		break;
	case 1:
		if (screenX(o) > 0x190)
			break;
		sound("Object_SlidingDoors");
		gWorld.enemies += HOLDS;
		o->animT = 1;
		o->timer = 1;
		o->st = 2;
		break;
	case 2:
		if (!count(&o->timer))
			break;
		arcSoldier(0x100, o->x - 0x200, o->y - 0x400, 0);
		o->timer = 0x24;
		if (count(&o->v46)) {
			gWorld.enemies -= HOLDS;
			o->st = 3;
		}
		break;
	default:
		deleteIfGone(o);
	}
}

//@ 137
static void pizza(Arc* o) // 1361e: `param` players must be in for it to be there. 0x80: a bomb, that sets him spinning (SR's own whirlwind)
{
	bool bomb = o->param & 0x80;
	o->x -= gWorld.rate;
	if (!o->st) {
		if (gWorld.players < (o->param & 0x7F)) {
			arcDelete(o);
			return;
		}
		show(o, 0, bomb ? P(0x17fec) : P(0x17fdc));
		o->st = 1;
	}
	if (bomb && ++o->timer > 0x24) {
		o->timer = 0;
		o->phase = (o->phase + 1) & 3;
		arcAnim(o, PT(0x17fec, o->phase, 4));
	}
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		Player* p = gWorld.scene->players[i];
		if (!playerIn(p) || playerDown(p) || abs(playerX(p) - (o->x >> 8)) > 20 || abs(playerY(p) - (o->y >> 8)) > 12 || playerZ(p) > 24)
			continue;
		if (bomb)
			playerAddStatusEffect(p, PLAYER_STATUS_WHIRLWIND, true, WHIRLWIND_TIME);
		else
			p->c.hp = p->c.maxHP;
		sound("Object_Pizza");
		arcDelete(o);
		return;
	}
	deleteIfGone(o);
}

static void burnable(Arc* o, uint32_t standing, uint32_t burning, uint32_t going) // hit, it burns a second, then goes up
{
	switch (o->st) {
	case 0:
		setHurt(o, 5, 0, 1, 3, 0x10, 8);
		show(o, AF_HURTABLE, standing);
		o->st = 1;
		break;
	case BLOWN:
		off(o, AF_HURTABLE);
		arcAnim(o, burning);
		sound("Object_Barrel_Hit");
		o->timer = 0x3C;
		o->st = 2;
		return;
	case 2:
		if (!count(&o->timer))
			return;
		arcAnim(o, going);
		arcChild(o, 0x14F, 1, 0, -2, 0);
		sound("Object_ExplodingBarrel");
		shake(3);
		o->st = 3;
		return;
	case 3:
		if (animDone(o))
			arcDelete(o);
		return;
	}
	deleteIfGone(o);
}

//@ 146 = 1b > 14f
static void barrel(Arc* o) // 13cea
{
	burnable(o, P(0x18014), P(0x1800c), P(0x18010));
}

//@ 14f
static void explosion(Arc* o) // 145d0
{
	if (!o->st) {
		setHurt(o, REACT_KNOCKDOWN, 0, 0, 3, 0x10, 6);
		show(o, o->param ? AF_ATTACKS : 0, P(0x17fb8));
		o->fire = true;
		o->st = 1;
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

//@ 14c > 148
static void giantKrang(Arc* o) // 14a90: rises behind the deck, bobs, and fires from his eyes
{
	static const int8_t kBob[32] = { -16, -16, -15, -15, -14, -13, -11, -9, -7, -5, -3, -2, -1, -1, 0, 0,
		                             0, 0, -1, -1, -2, -3, -5, -7, -9, -11, -13, -14, -15, -15, -16, -16 };
	enum { HOLDS = 10 };
	switch (o->st) {
	case 0:
		o->z = -0x70 * 256;
		o->back = true;
		o->st = 1;
		break;
	case 1:
		if (screenX(o) >= 0x200)
			break;
		show(o, 0, P(0x18090));
		gWorld.enemies += HOLDS;
		sound("VO\\Krang\\Invincible_Laugh");
		o->st = 2;
		break;
	case 2:
		o->z += 256;
		if (o->z < -16 * 256)
			break;
		o->z = -16 * 256;
		o->phase = 10;
		gWorld.enemies -= HOLDS;
		o->st = 3;
		break;
	case 3:
		if (++o->phase < 0x80) {
			o->z = kBob[(o->phase & 0x7C) >> 2] * 256;
			o->x -= 0x18;
			break;
		}
		if (screenX(o) >= 0xF8) {
			arcChild(o, 0x148, 0, -16, -3, 0x43);
			arcChild(o, 0x148, 0, 16, -3, 0x43);
			sound("Krang_LaserBeam");
			shake(2);
		}
		o->timer = 0x3C;
		o->st = 5;
		break;
	case 5:
		if (--o->timer >= 0)
			break;
		o->phase = 0;
		o->st = 3;
		break;
	}
	if (o->st > 2)
		deleteIfGone(o);
}

//@ 148
static void eyeBeam(Arc* o) // 14cc0
{
	if (!o->st) {
		setHurt(o, 6, 0, 0, 2, 0x10, 6);
		show(o, AF_ATTACKS, P(0x18070));
		o->timer = 0x3C;
		o->st = 1;
		return;
	}
	if (FRAME(1) == o->param)
		on(o, AF_SHOWN);
	else
		off(o, AF_SHOWN);
	if (--o->timer < 0)
		arcDelete(o);
}

// ---- Baxter Stockman, the fly

//@ 125
static void bullet(Arc* o) // 436b0
{
	static const uint8_t kWay[3] = { 0x80, 0x60, 0x70 };
	if (!o->st) {
		int way = kWay[o->param < 3 ? o->param : 0];
		setHurt(o, 0, 0, 0, 2, 1, 2);
		show(o, AF_ATTACKS, o->param == 1 ? A(0x572ac) : o->param == 2 ? A(0x572bc) : A(0x5729c));
		o->vx = -ahead(o, cosine(way, 0x600));
		o->vz = cosine(way + 0x40, 0x600);
		o->st = 1;
		return;
	}
	if (o->st == 2) {
		if (animDone(o))
			arcDelete(o);
		return;
	}
	if (o->z <= 0 || o->flags & AF_HAS_HIT) {
		off(o, AF_ATTACKS);
		arcAnim(o, A(0x572cc));
		o->st = 2;
		return;
	}
	moveAll(o);
	deleteIfGone(o);
}

//@ 126
static void lightning(Arc* o) // 437a8: out of his gun for as long as he fires it
{
	Arc* from = arcParent(o);
	if (!from || from->st != STRIKING || (o->st && animDone(o))) {
		arcDelete(o);
		return;
	}
	if (!o->st) {
		setHurt(o, REACT_KNOCKDOWN, 0, 0, 2, 3, 2);
		right(o, isRight(from));
		show(o, AF_ATTACKS, o->param ? A(0x5708a) : A(0x56fd8));
		o->st = 1;
	}
	if (o->flags & AF_HAS_HIT)
		on(from, AF_HAS_HIT);
	o->x = from->x + ahead(o, o->param ? 0x1700 : 0x1E00);
	o->y = from->y - 0x100;
	o->z = from->z + (o->param ? 0x1500 : 0x2900);
}

//@ 11f
static void droppedGun(Arc* o) // 41ffe
{
	if (!o->st) {
		show(o, 0, A(0x5728c));
		o->vx = ahead(o, 0x500);
		o->vz = 0x200;
		o->st = 1;
	}
	moveAll(o);
	o->vz -= 0x40;
	if (landed(o)) {
		o->vz = -o->vz;
		if (!o->timer++)
			sound("Object_Barrel_Hit");
	}
	deleteIfGone(o);
}

//@ 115 = 1 > 125 126 11f
// What he does by `move`: 4a-51 how he moves about (4a, 4b flying with the first gun, 4c, 4d with the second, 4e-51 the
// same on foot), 2c-30 attacks, 4f'-58' knocked back. His fields: v48 on the ground, v30 the first gun's gone, param the
// strength he has left, v24 until his next attack, v26 until he goes for the other side, v2d that side, v31 until he takes
// off or lands, timer how long this move has, v40-v46 its own.
static void backToRoam(Arc* o) // 3692a
{
	off(o, AF_ATTACKS);
	on(o, AF_HURTABLE);
	o->st = ROAMING;
	o->timer = 0;
}

static void enter(Arc* o, int state, int move)
{
	o->st = state;
	o->sub = 0;
	o->move = move;
	off(o, AF_HAS_HIT);
}

static void face(Arc* o) { right(o, o->dir < 0x40 || o->dir >= 0xC0); } // 36ba0
static void flap(Arc* o) // 420a4
{
	o->phase = (o->phase + 4) & 0xFF;
	if (!FRAME(63))
		sound("Baxter_Wings");
}
static void sway(Arc* o) { o->z += cosine(o->phase, 0x100); } // 4208c

// To `far` pixels to his side of the player
static void toSide(Arc* o, int far, int speed)
{
	go(o, dirTo(o, playerX(o->target) + (o->v2d ? -far : far), playerY(o->target)), speed, speed);
}

// To the height he hovers at: true once there
static bool toHover(Arc* o)
{
	int up = (o->z >> 8) - 0x50;
	if (abs(up) <= 1)
		return true;
	o->vz = up < 0 ? 0x100 : -0x100;
	moveAll(o);
	return false;
}

// Up or down a dive's curve, on its way there
static void curve(Arc* o, int speed, int most)
{
	o->v40 = o->v40 + 1 > most ? most : o->v40 + 1;
	o->vz = cosine(o->v40, speed);
	moveAll(o);
}

static void moveAbout(Arc* o)
{
	o->timer--;
	switch (o->move) {
	case 0x4A: // 40b40: round the player, up and down
		flap(o);
		face(o);
		if (o->sub == 0) {
			o->timer = 0xFF;
			arcAnim(o, A(0x56eb6));
			o->vx = o->vy = 0;
			o->sub = 1;
		} else if (o->sub == 1) {
			sway(o);
			if (toHover(o)) {
				o->v40 = 0xFE;
				o->sub = 2;
			}
		} else {
			o->v40 = (o->v40 + 2) & 0xFF;
			if (!o->v40) {
				toSide(o, 0x20, 0x200);
				o->v40 = 0x80;
			}
			o->vz = cosine(o->v40, 0x200);
			moveAll(o);
		}
		break;
	case 0x4B: // 40c0c: dives past, side to side
		flap(o);
		face(o);
		if (o->sub == 0) {
			o->v46 = 8;
			o->v40 = 0xC0;
			o->vx = o->vy = 0;
			arcAnim(o, A(0x56eb6));
			o->sub = 1;
		} else if (o->sub == 1) {
			if (o->z >= 0x8000) {
				toSide(o, 0x40, 0x300);
				o->v40 = 0x80;
				o->v41 = 0x3C;
				o->v44 = 2;
				o->sub = 3;
			} else {
				curve(o, 0x300, 0xFF);
			}
		} else if (o->sub == 2) {
			if (o->z <= 0x4000) {
				o->vx = o->v2d ? -0x200 : 0x200;
				o->vy = 0;
				o->v40 = 0xC0;
				o->v41 = 0x3C;
				o->v44 = 1;
				o->sub = 3;
			} else {
				curve(o, 0x300, 0xBF);
			}
		} else {
			sway(o);
			if (count(&o->v41)) {
				o->sub = (uint8_t)o->v44;
				o->v46--;
			}
		}
		o->timer = o->v46 > 0 ? 1 : 0;
		break;
	case 0x4C: // 40d42: circles
		flap(o);
		face(o);
		if (o->sub == 0) {
			o->timer = 0xFF;
			arcAnim(o, A(0x56ebe));
			o->vx = o->vy = 0;
			o->sub = 1;
		} else if (o->sub == 1) {
			sway(o);
			if (toHover(o)) {
				o->v40 = 0;
				o->v41 = 1;
				o->v44 = o->dir;
				o->sub = 2;
			}
		} else {
			if (count(&o->v41)) {
				int way = dirTo(o, playerX(o->target) + (o->v2d ? -0x40 : 0x40), playerY(o->target));
				o->v44 = (o->v44 + ((int8_t)(way - o->v44) >= 0 ? 8 : -8)) & 0xFF;
				o->v41 = 4;
				go(o, o->v44, 0x200, 0x100);
			}
			o->v40 = (o->v40 + 2) & 0xFF;
			o->vz = cosine(o->v40, 0x200);
			moveAll(o);
		}
		break;
	case 0x4D: // 40e40: swoops at the player
		flap(o);
		face(o);
		if (o->sub == 0) {
			o->v40 = 0xC0;
			arcAnim(o, A(0x56ebe));
			o->sub = 1;
		} else if (o->sub == 1) {
			if (o->z >= 0x7000) {
				toSide(o, 0x50, 0x300);
				o->v40 = 0x80;
				o->sub = 2;
			} else {
				if (o->distX <= 4 && o->distY <= 4)
					o->vx = o->vy = 0;
				else
					go(o, o->dir, 0x300, 0x300);
				curve(o, 0x300, 0xFF);
			}
		} else if (o->z <= 0x4000) {
			o->v40 = 0xC0;
			o->sub = 1;
		} else {
			curve(o, 0x300, 0xBF);
		}
		o->timer = 1; // (until it's time to land)
		break;
	case 0x4E: case 0x50: { // 40f6e, 410c2: at the player, and off again once there
		int speed = o->move == 0x4E ? 0x180 : 0x200;
		face(o);
		if (o->sub == 0) {
			o->timer = 0xFF;
			o->v40 = 1;
			arcAnim(o, o->move == 0x4E ? A(0x56e0c) : A(0x56e42));
			o->sub = 1;
		} else if (o->sub == 1) {
			if (o->distX <= 0x10 && o->distY <= 4) {
				o->vx = isRight(o) ? -speed : speed;
				o->vy = 0;
				o->v40 = 0x20;
				o->sub = 2;
				break;
			}
			if (count(&o->v40)) {
				go(o, o->dir, speed, speed == 0x180 ? 0x100 : 0x180);
				o->v40 = 8;
			}
			moveFlat(o);
		} else {
			if (count(&o->v40)) {
				o->v40 = 1;
				o->sub = 1;
			}
			moveFlat(o);
		}
		break;
	}
	default: { // 4102c, 41180: into line with the player first
		int speed = o->move == 0x4F ? 0x180 : 0x200;
		face(o);
		if (o->sub == 0) {
			o->timer = 0xFF;
			o->vx = o->vy = 0;
			arcAnim(o, o->move == 0x4F ? A(0x56e0c) : A(0x56e42));
			o->sub = 1;
		} else if (o->sub == 1) {
			o->vy = o->distY <= 3 ? 0 : o->dir & 0x80 ? speed : -speed;
			if (!o->vy)
				o->sub = 2;
			else
				moveFlat(o);
		} else if (o->distY >= 5) {
			o->vx = 0;
			o->sub = 1;
		} else {
			o->vx = o->distX <= 2 ? 0 : ahead(o, speed);
			moveFlat(o);
		}
	}
	}
}

static void roam(Arc* o) // 4067c
{
	static const uint8_t kWait[8] = { 0x14, 0x12, 0x10, 0x0E, 0x0C, 0x0A, 0x08, 0x06 }; // (48cbe)
	static const int16_t kSwitch[8] = { 0x78, 0xB4, 0xF0, 0x12C, 0x14A, 0x168, 0x1A4, 0x1E0 };
	static const uint8_t kAttacks[4][4] = { { 6, 0x10, 0xC0, 0x2C }, { 8, 0x20, 0x78, 0x2E }, // (most depth, least and most far, which)
		                                    { 6, 0, 0xFF, 0x2D }, { 8, 0, 0x98, 0x2F } };
	int as = (o->v48 ? 2 : 0) + (o->v30 ? 1 : 0), x = screenX(o);
	if (count(&o->v26)) {
		o->v2d = !o->v2d;
		o->v26 = arcRandom(0xB4) + 0x3C;
	}
	if (count(&o->v31)) {
		o->v31 = kSwitch[arcRandom(8)];
		off(o, AF_HURTABLE);
		enter(o, SHIFTING, o->v48 ? 0x22 : 0x21);
		return;
	}
	if (x >= 0xF0 && x <= 0x250 && !playerDown(o->target) && count(&o->v24)) {
		const uint8_t* a = kAttacks[as];
		o->v24 = kWait[gWorld.rank & 7];
		if (o->distY <= a[0] && o->distX >= a[1] && o->distX <= a[2]) {
			enter(o, STRIKING, a[3]);
			return;
		}
	}
	if (o->timer <= 0) {
		o->move = 0x4A + 2 * as + (arcRandom(100) >= 0x28);
		o->sub = 0;
		o->timer = 1;
	}
	moveAbout(o);
}

static void fly(Arc* o) { arcAnim(o, o->v30 ? A(0x56ebe) : A(0x56eb6)); }

static void shift(Arc* o)
{
	if (o->move == 0x23) { // 4164e: laughs at who he's hit
		flap(o);
		sway(o);
		face(o);
		if (!o->sub) {
			on(o, AF_HURTABLE);
			arcAnim(o, A(0x57184));
			sound("VO\\Baxter\\Callout");
			o->timer = 0x60;
			o->sub = 1;
		}
		if (count(&o->timer))
			backToRoam(o);
		return;
	}
	flap(o);
	if (o->move == 0x21) { // 412b8: lands
		switch (o->sub) {
		case 0: {
			int middle = (o->x >> 8) + 0x1A0 - screenX(o);
			go(o, dirTo(o, middle, 0x40), 0x200, 0x200);
			fly(o);
			o->sub = 1;
			break;
		}
		case 1:
			face(o);
			o->vz = o->z < 0x5000 ? 0x80 : 0;
			if (!o->vz) {
				right(o, screenX(o) < 0x1A0);
				o->vx = ahead(o, 0x200);
				o->vy = 0;
				o->vz = -0x374;
				o->sub = 2;
			}
			moveAll(o);
			break;
		case 2:
			moveAll(o);
			if (!landed(o))
				break;
			sound("Baxter_Steps_01");
			o->v48 = 1;
			o->vx = ahead(o, 0x100);
			o->v40 = 0x10;
			arcAnim(o, o->v30 ? A(0x56e42) : A(0x56e0c));
			o->sub = 3;
			break;
		default:
			moveFlat(o);
			if (count(&o->v40))
				backToRoam(o);
		}
		return;
	}
	switch (o->sub) { // 41436: takes off
	case 0:
		o->v48 = 0;
		face(o);
		o->vy = 0;
		o->vx = -ahead(o, 0x38);
		o->vz = 0;
		fly(o);
		o->sub = 1;
		break;
	case 1:
		o->x -= ahead(o, 0x400);
		o->z += 0x1000;
		o->vx = ahead(o, 0x180);
		o->v40 = 0xFF - 0x100;
		o->sub = 2;
		break;
	default:
		if (o->z >= 0x6000) {
			backToRoam(o);
			break;
		}
		o->v40 = o->v40 < 0x30 ? o->v40 + 1 : 0x30;
		o->vz = cosine(o->v40, 0x300);
		moveAll(o);
	}
}

static void volley(Arc* o, int param, int dx, int dy, int dz) // 41756: three shots
{
	if (!count(&o->v41))
		return;
	arcChild(o, 0x125, param, dx, dy, dz);
	sound("Baxter_Gunshot");
	o->v41 = 8;
	if (count(&o->v40))
		backToRoam(o);
}

static void zap(Arc* o, int param, int frames)
{
	arcChild(o, 0x126, param, 0, 0, 0);
	sound("Baxter_CannonLaserShot");
	o->v40 = frames;
	o->sub++;
}

static void attack(Arc* o)
{
	if (!o->v48)
		flap(o);
	switch (o->move) {
	case 0x2C: // 416c8: shoots down from the air
		sway(o);
		if (!o->sub) {
			int up = abs((o->z >> 8) - playerZ(o->target));
			startAttack(o, 0, 2, 1);
			o->v44 = o->distX < (up * 0x18 + 15) / 16 ? 0 : 1;
			arcAnim(o, o->v44 ? A(0x56fb2) : A(0x56f8c));
			o->v40 = 3;
			o->v41 = 1;
			o->sub = 1;
		} else if (o->v44) {
			volley(o, 2, -0x30, 0, 8);
		} else {
			volley(o, 1, -0x24, 0, 1);
		}
		break;
	case 0x2D: // 41788: and standing
		if (!o->sub) {
			startAttack(o, 0, 2, 1);
			arcAnim(o, A(0x56f4c));
			o->sub = 1;
		} else if (o->sub == 1) {
			if (!animDone(o))
				break;
			o->v40 = 3;
			o->v41 = 1;
			arcAnim(o, A(0x56f66));
			o->sub = 2;
		} else {
			volley(o, 0, -0x1E, 0, 0x22);
		}
		break;
	case 0x2E: case 0x30: // 417ec, 4154e: lightning from the air (0x30: up there first)
		if (o->move == 0x30 && o->sub < 3) {
			if (!o->sub) {
				if (o->v48) {
					face(o);
					arcAnim(o, A(0x56eae));
				}
				o->v48 = 0;
				o->vx = o->vy = 0;
				o->sub = 2;
			} else {
				o->z += 0x200;
				if (o->z >= 0x6000)
					o->sub = 3;
			}
			break;
		}
		sway(o);
		if (o->sub == (o->move == 0x30 ? 3 : 0)) {
			startAttack(o, 0, 2, 3);
			arcAnim(o, o->move == 0x30 ? A(0x56ec6) : A(0x56f08));
			o->sub = 4;
		} else if (o->sub == 4) {
			if (animDone(o))
				zap(o, 1, 0x2B);
		} else if (count(&o->v40)) {
			if (o->flags & AF_HAS_HIT && o->move == 0x2E)
				enter(o, SHIFTING, 0x23);
			else
				backToRoam(o);
		}
		break;
	default: // 41882: and standing
		if (!o->sub) {
			startAttack(o, 0, 2, 3);
			arcAnim(o, A(0x56f2a));
			o->sub = 1;
		} else if (o->sub == 1) {
			if (animDone(o))
				zap(o, 0, 0x2D);
		} else if (count(&o->v40)) {
			backToRoam(o);
		}
	}
}

static int perPlayers(const uint8_t t[4])
{
	int n = gWorld.players;
	return t[n < 1 ? 0 : n > 4 ? 3 : n - 1];
}

static int stunNow(void) // 48cb6: his strength and what he takes before he's knocked back, by the difficulty
{
	static const uint8_t kStun[4] = { 0x18, 0x1E, 0x24, 0x2A };
	return kStun[gWorld.scene->difficulty & 3];
}

static void blown(Arc* o) // 4081a
{
	static const uint8_t kMoves[12] = { 0x51, 0x51, 0x55, 0x4F, 0x53, 0x57, 0x52, 0x52, 0x56, 0x50, 0x54, 0x58 };
	static const uint8_t kTakes[4] = { 8, 7, 6, 6 };
	off(o, AF_HURTABLE | AF_ATTACKS);
	sound("VO\\Baxter\\Groan");
	bool behind = ((o->gotReact & 0x80) != 0) == isRight(o);
	int i = (behind ? 0 : 6) + (o->v48 ? 3 : 0), move;
	if (o->stun > 0) {
		move = kMoves[i];
	} else {
		int takes = perPlayers(kTakes);
		o->param = (uint8_t)(o->param > takes ? o->param - takes : 0);
		if (!o->param) {
			enter(o, REACTING, 0x59);
			return;
		}
		o->stun = stunNow();
		i++;
		if (!o->v30 && o->param < o->v2f) {
			o->v30 = 1;
			i++;
		}
		move = kMoves[i];
	}
	enter(o, REACTING, move);
}

static void react(Arc* o)
{
	static const uint8_t kFromAir[4] = { 0, 0x1E, 0x28, 0x32 }, kStanding[4] = { 0, 0x0F, 0x14, 0x19 };
	if (o->move == 0x59) { // 41da8: beaten
		switch (o->sub) {
		case 0:
			arcBeaten(o, BOSS_SCORE);
			gWorld.bosses--;
			gWorld.allClear = true;
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
			sound("VO\\Baxter\\KO");
			o->vx = o->vy = 0;
			o->vz = 0x200;
			arcAnim(o, A(0x5724a));
			o->sub = 1;
			break;
		case 1:
			moveAll(o);
			o->vz -= 0x40;
			if (!landed(o))
				break;
			arcAnim(o, A(0x57252));
			sound("Boss_Land");
			o->sub = 2;
			break;
		case 2:
			if (animDone(o)) {
				o->v40 = 0x78;
				o->sub = 3;
			}
			break;
		default:
			if (!(o->v40 & 0x10) && FRAME(1))
				off(o, AF_SHOWN);
			else
				on(o, AF_SHOWN);
			if (count(&o->v40))
				leave(o);
		}
		return;
	}
	bool behind = o->move == 0x4F || o->move == 0x51 || o->move == 0x53 || o->move == 0x55 || o->move == 0x57;
	if (!o->sub) {
		o->sub = 1;
		o->v40 = o->move <= 0x50 ? 0xC : 0x20;
		if (o->move <= 0x50)
			o->vx = 0;
		else
			o->vx = ahead(o, (behind ? 1 : -1) * (o->move == 0x53 || o->move == 0x54 ? 0x500 : 0x400));
		o->vy = o->vz = 0;
		switch (o->move) {
		case 0x4F: case 0x53: arcAnim(o, o->v30 ? A(0x57164) : A(0x5715c)); break;
		case 0x50: case 0x54: arcAnim(o, o->v30 ? A(0x5717c) : A(0x57174)); break;
		case 0x51: arcAnim(o, o->v30 ? A(0x57134) : A(0x5712c)); break;
		case 0x52: arcAnim(o, o->v30 ? A(0x5714c) : A(0x57144)); break;
		case 0x55: arcAnim(o, A(0x57124)); break;
		case 0x56: arcAnim(o, A(0x5713c)); break;
		case 0x57: arcAnim(o, A(0x57154)); break;
		default: arcAnim(o, A(0x5716c)); break;
		}
		if (o->move >= 0x55)
			arcChild(o, 0x11F, 0, 0, 0, 0x1C);
	}
	moveFlat(o);
	slowDown(o, o->move == 0x53 || o->move == 0x54 ? 0x28 : 0x20, 0, 0);
	o->vz = 0;
	if (!count(&o->v40))
		return;
	if (o->move >= 0x55) {
		enter(o, STRIKING, 0x30);
	} else if (o->v30 && (o->move == 0x50 || o->move == 0x52) && arcRandom(100) < perPlayers(o->move == 0x50 ? kStanding : kFromAir)) {
		enter(o, STRIKING, o->move == 0x50 ? 0x2F : 0x2E);
	} else {
		if (o->move == 0x53 || o->move == 0x54)
			o->v31 = o->v31 / 4 + 1; // (off the ground soon)
		backToRoam(o);
	}
}

static void baxter(Arc* o)
{
	static const uint8_t kStrength[4] = { 0x30, 0x40, 0x50, 0x60 };
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x3C;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	distTo(o, o->target);
	switch (o->st) {
	case 0: // 405e8
		o->boss = true;
		gWorld.bosses++;
		gWorld.enemies++;
		setHurt(o, 0, 0, stunNow(), 0, 0, 6);
		o->param = kStrength[gWorld.scene->difficulty & 3];
		o->v2f = o->param / 2;
		o->v31 = 0x12C;
		o->v24 = o->v26 = 1;
		o->st = 1;
		break;
	case 1: // 41216: he's in once he's the only one left
		if (!o->sub) {
			if (arcSoldiersIn() || gWorld.enemies > 1 || !gWorld.listDone)
				break;
			o->x = (gWorld.scroll + 64) * 256;
			o->z = 0x6000;
			o->vx = -0x180;
			o->vy = 0;
			show(o, AF_HURTABLE, A(0x56eb6));
			o->coll |= AC_SHADOW;
			if (gAudioHooks && gAudioHooks->playMusic)
				gAudioHooks->playMusic("BOSS_Main_Loop_A", "", true, false, 1);
			o->v40 = 0x56;
			o->sub = 1;
			break;
		}
		flap(o);
		sway(o);
		moveFlat(o);
		if (count(&o->v40)) {
			sound("VO\\Baxter\\Science");
			backToRoam(o);
		}
		break;
	case ROAMING:  roam(o); break;
	case STRIKING: attack(o); break;
	case BLOWN:    blown(o); break;
	case REACTING: react(o); break;
	default:       shift(o);
	}
}

// Shredder's Revenge's own animations for him. It has him only flying or hovering: on foot he hovers low
static const char* baxterSprite(const Arc* o)
{
	switch (o->st) {
	case STRIKING:
		if (o->move == 0x2C || o->move == 0x2D)
			return o->move == 0x2D && o->sub < 2 ? "Quickfirestart" : "Quickfireactive";
		return o->move == 0x30 && o->sub < 3 ? "Idlewings" : o->sub <= (o->move == 0x2F ? 1 : 4) ? "Quickfirestart" : o->move == 0x2F ? "Quickfireend" : "Quickfireloop";
	case BLOWN: return "Hitstun";
	case REACTING:
		return o->move != 0x59 ? "Hitstun" : o->sub <= 1 ? "Falldescending" : "Ko";
	case SHIFTING:
		return o->move == 0x23 ? "Introangryloop" : "Idlewings";
	default: return "Idlewings";
	}
}

// ---- Alleycat Blues

//@ 132 = 18
static void barricade(Arc* o) // 1327c
{
	knockable(o, 8, 0x600, P(0x17f7c), P(0x17f80), "Object_RoadBlock");
}

//@ 130 = 9 > 131
static void hydrant(Arc* o) // 1305a: hit, it lets four jets go, away from the blow, and runs on
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 1, 0, 0, 4);
		show(o, AF_HURTABLE, P(0x17f94));
		o->st = 1;
		break;
	case BLOWN:
		off(o, AF_HURTABLE);
		o->dir = o->gotReact & 0x80 ? 0 : 0x80;
		arcAnim(o, o->dir ? P(0x17fa4) : P(0x17fa0));
		sound("Object_Firehydrant");
		o->timer = 0;
		o->v46 = 4;
		o->st = 2;
		return;
	case 2:
		if (--o->timer >= 0)
			break;
		if (--o->v46 < 0) {
			o->st = 3;
			break;
		}
		arcChild(o, 0x131, (o->v46 == 3 ? 0 : o->v46 ? 1 : 2) | (o->dir ? 0x80 : 0), o->dir ? -0x20 : 0x20, 0, 10);
		o->timer = 4;
		break;
	}
	deleteIfGone(o);
}

//@ 131 = 13
static void waterJet(Arc* o) // 131aa: its head, middle or tail
{
	if (!o->st) {
		int part = o->param & 3;
		setHurt(o, 5, 0, 0, 3, 0x10, 12);
		right(o, o->param & 0x80);
		show(o, AF_ATTACKS, part == 0 ? P(0x17fa8) : part == 1 ? P(0x17fac) : P(0x17fb0));
		o->vx = isRight(o) ? -0x580 : 0x580;
		o->st = 1;
		return;
	}
	o->x += o->vx;
	deleteIfGone(o);
}

//@ 140
static void planks(Arc* o) // 13bea: rotten ones over a hole (the arcade's hole goes after two seconds: here it stays to be seen)
{
	if (!o->st) {
		show(o, 0, P(0x18020));
		o->st = 1;
	} else if (o->st == 1 && gWorld.holeOpen) {
		gWorld.holeOpen = false;
		arcAnim(o, P(0x18024));
		sound("Object_Crate");
		o->st = 2;
	}
	deleteIfGone(o);
}

//@ 15c
static void hole(Arc* o) // 13c44: whoever walks onto them falls in
{
	int x = screenX(o);
	if (x >= 0x130 && x < 0x200)
		for (int i = 0; i < gWorld.scene->playerCount; i++) {
			Player* p = gWorld.scene->players[i];
			if (playerIn(p) && !playerZ(p) && abs(playerX(p) - (o->x >> 8)) <= 16 && abs(playerY(p) - (o->y >> 8)) <= 8 && arcSwallow(o, p))
				gWorld.holeOpen = true;
		}
	deleteIfGone(o);
}

//@ 181
static void warriorDoor(Arc* o) // 42f28: stone warriors come out of it, one with a hammer and one with a gun in turn
{
	static const uint8_t kHowMany[8] = { 2, 2, 4, 4, 4, 6, 6, 6 };
	static const int16_t kWhen[3] = { 0x1A0, 0x150, 0x1F0 };
	enum { HOLDS = 8 };
	switch (o->st) {
	case 0:
		if (screenX(o) > kWhen[o->param < 3 ? o->param : 0])
			break;
		o->v46 = kHowMany[gWorld.rank & 7];
		o->timer = 1;
		gWorld.enemies += HOLDS;
		o->st = 1;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		if (o->phase++ & 1)
			arcSoldier(0x10F, o->x, o->y, 0);
		else
			arcSoldier(0x10E, o->x, o->y, 0);
		o->timer = 0x5A;
		if (count(&o->v46)) {
			gWorld.enemies -= HOLDS;
			o->st = 2;
		}
		break;
	default:
		deleteIfGone(o);
	}
}

//@ 14d
static void burst(Arc* o) // 145bc
{
	if (!o->st) {
		show(o, 0, P(0x17fb4));
		o->st = 1;
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

// A robot's fists reach whoever is at its depth: anywhere ahead of it, or on either side
static bool lined(const Arc* o, bool eitherSide) // 15c00
{
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		const Player* p = gWorld.scene->players[i];
		int dx = playerX(p) - (o->x >> 8);
		if (playerIn(p) && !playerDown(p) && abs(playerY(p) - (o->y >> 8)) < 5 && (eitherSide || (isRight(o) ? dx > 0 : dx < 0)))
			return true;
	}
	return false;
}

//@ 158 = 27 > 14d
static void boxer(Arc* o) // 15616: rolls at a player, brakes, turns, and goes in with both fists whirling
{
	enum { CHOOSING = 1, WAITING, CHASING, TURNING = 5, PUNCHING, KNOCKED, DYING, LEAVING };
	static const uint8_t kPunches[8] = { 0x28, 0x24, 0x20, 0x1C, 0x12, 0x0E, 0x0A, 0x06 }; // (14fb2)
	if (o->st == CHOOSING || o->st == WAITING || o->st == CHASING) {
		if (!FRAME(255))
			o->v30++;
		if (gWorld.scroll + 32 >= 0x820 || o->v30 >= 7) { // (15bae)
			right(o, false);
			arcAnim(o, P(0x180fc));
			o->st = LEAVING;
		}
	}
	switch (o->st) {
	case 0:
		setHurt(o, 0, 4, 1, 2, 2, 6);
		o->coll |= AC_SHADOW;
		gWorld.enemies++;
		show(o, AF_HURTABLE | AF_ATTACKS, P(0x180fc));
		o->st = CHOOSING;
		break;
	case CHOOSING:
		on(o, AF_HURTABLE | AF_ATTACKS);
		o->target = randomPlayer();
		if (!o->target) {
			o->timer = 0x2D;
			arcAnim(o, P(0x180fc));
			o->st = WAITING;
			break;
		}
		right(o, playerX(o->target) >= (o->x >> 8));
		o->vx = ahead(o, 0x400);
		o->vy = 0;
		arcAnim(o, P(0x18100));
		o->st = CHASING;
		break;
	case WAITING:
		if (--o->timer < 0)
			o->st = CHOOSING;
		break;
	case CHASING: {
		moveFlat(o);
		if (lined(o, false)) {
			o->timer = 10;
			goto punch;
		}
		if (!playerIn(o->target) || playerDown(o->target)) {
			o->timer = 0x2D;
			arcAnim(o, P(0x180fc));
			o->st = WAITING;
			break;
		}
		int dx = playerX(o->target) - (o->x >> 8);
		if (isRight(o) ? dx < 0 : dx > 0) { // (past him)
			o->v44 = ahead(o, -0x40);
			arcAnim(o, P(0x180fc));
			o->st = TURNING;
		}
		break;
	}
	case TURNING:
		o->vx += o->v44;
		if (!o->vx) {
			right(o, !isRight(o));
			arcAnim(o, P(0x180fc));
		}
		o->vy = playerY(o->target) > (o->y >> 8) ? 0x100 : playerY(o->target) < (o->y >> 8) ? -0x100 : 0;
		moveFlat(o);
		if (abs(o->vx) < 0x400)
			break;
		if (!lined(o, false)) {
			o->st = CHOOSING;
			break;
		}
		o->timer = kPunches[arcRandom(8)];
	punch: // 157f0
		o->vx = ahead(o, 0x480);
		o->vy = 0;
		o->damage.valid = false;
		arcAnim(o, P(0x18104));
		sound("Roadkill_Rodney_Spinalattack");
		o->st = PUNCHING;
		break;
	case PUNCHING:
		moveFlat(o);
		if (o->timer) {
			o->timer--;
			break;
		}
		o->vx += ahead(o, -0x80);
		if (!o->vx) {
			o->timer = 10;
			arcAnim(o, P(0x180fc));
			o->st = WAITING;
		}
		break;
	case BLOWN: // 15880
		off(o, AF_HURTABLE | AF_ATTACKS);
		arcAnim(o, P(0x18108));
		sound("Object_Barrel_Hit");
		if (o->life) {
			o->stun = 1;
			o->vx = o->gotReact & 0x80 ? 0x4E0 : -0x4E0;
			o->v44 = o->vx > 0 ? -0x20 : 0x20;
			o->st = KNOCKED;
		} else {
			o->timer = 0x14;
			arcChild(o, 0x14D, 0, 0, -2, 12);
			sound("Roadkill_Rodney_Explosion");
			arcBeaten(o, SOLDIER_SCORE);
			o->st = DYING;
		}
		break;
	case KNOCKED:
		o->x += o->vx;
		o->vx += o->v44;
		if (!o->vx) {
			arcAnim(o, P(0x180fc));
			o->st = CHOOSING;
		}
		break;
	case DYING:
		if (--o->timer < 0) {
			leave(o);
			return;
		}
		break;
	case LEAVING:
		o->x -= 0x300;
		break;
	}
	if (o->flags & AF_GONE && o->st != CHASING && o->st != TURNING && o->st != 0)
		leave(o);
}

// ---- Metalhead

//@ 128
static void laser(Arc* o) // 438f0
{
	if (!o->st) {
		show(o, AF_ATTACKS, A(0x589f0));
		o->vx = ahead(o, 0x1C00);
		o->st = 1;
		return;
	}
	o->x += o->vx;
	deleteIfGone(o);
}

//@ 116 = 1 > 128 14f
// His moves by the arcade's numbers: 35 laser fire, 36 three rocket kicks at the player, 3c one straight ahead, 37-3b, 3d, 3e
// and 50 blows where he stands, 2b laughs at who's down, 5d-61 hit. His fields: param the strength he has left, v24 until his
// next 35 or 36, v26 until he goes for the other side, v2d that side, v40 hits until he may hit back, timer how long a step
// has, v41-v47 a move's own.
static void metalWalk(Arc* o) // 7b79c: to a spot beside the player
{
	face(o);
	if (o->move != 0x58) {
		o->move = 0x58;
		o->timer = 1;
		arcAnim(o, A(0x58416));
	}
	if (count(&o->timer)) {
		go(o, dirTo(o, playerX(o->target) + (o->v2d ? -0x20 : 0x20), playerY(o->target)), 0x1C0, 0x1C0);
		o->timer = 8;
	}
	moveFlat(o);
}

static void metalRoam(Arc* o) // 7b588
{
	static const struct { uint8_t near, far, chance, first, move[2]; } kMoves[5] = { // (48d4a)
		{ 0x00, 0x1E, 75, 50, { 0x38, 0x3A } }, { 0x1F, 0x26, 70, 50, { 0x37, 0x39 } }, { 0x27, 0x37, 50, 65, { 0x3B, 0x3D } },
		{ 0x38, 0x5A, 75, 30, { 0x3D, 0x3E } }, { 0x5B, 0x80, 30, 99, { 0x3C, 0x3C } } };
	int x = screenX(o);
	if (count(&o->v26)) {
		o->v2d = !o->v2d;
		o->v26 = arcRandom(0xB4) + 0x3C;
	}
	if (playerDown(o->target)) {
		enter(o, SHIFTING, 0x2B);
		return;
	}
	if (count(&o->v24)) {
		o->v24 = o->param >= 0x30 ? 0x21C : 0x3C;
		if (arcRandom(100) < 50) {
			enter(o, STRIKING, 0x35);
		} else {
			off(o, AF_HURTABLE);
			enter(o, STRIKING, 0x36);
		}
		return;
	}
	if (x >= 0xF0 && x <= 0x250 && o->distY <= 6)
		for (int i = 0; i < 5; i++) {
			if (o->distX < kMoves[i].near || o->distX > kMoves[i].far)
				continue;
			if (arcRandom(100) >= kMoves[i].chance)
				break;
			enter(o, STRIKING, kMoves[i].move[arcRandom(100) > kMoves[i].first]);
			return;
		}
	metalWalk(o);
}

static void crouch(Arc* o, int next)
{
	arcAnim(o, A(0x5888e));
	o->sub = (uint8_t)next;
}

static void metalAttack(Arc* o)
{
	on(o, AF_ATTACKS);
	switch (o->move) {
	case 0x35: // 7ba10: lines up with the player, and five shots
		if (!o->sub) {
			arcAnim(o, A(0x58416));
			o->vx = 0;
			o->timer = 1;
			o->sub = 1;
		} else if (o->sub == 1) {
			if (o->distY < 5) {
				startAttack(o, 0, 3, 1);
				arcAnim(o, A(0x58958));
				o->timer = 0x23;
				o->v41 = 5;
				o->sub = 2;
				break;
			}
			face(o);
			if (count(&o->timer)) {
				o->timer = 4;
				o->vy = o->dir & 0x80 ? 0x300 : -0x300;
			}
			moveFlat(o);
		} else if (o->sub == 2) {
			if (!count(&o->timer))
				break;
			Arc* shot = arcChild(o, 0x128, 0, -0x3C, 0, 0x24);
			if (shot)
				setHurt(shot, 0, 0, 0, 3, 1, 4);
			sound("Object_LaserTurret_Shoot");
			o->timer = 6;
			if (count(&o->v41)) {
				arcAnim(o, A(0x589be));
				o->sub = 3;
			}
		} else if (animDone(o)) {
			backToRoam(o);
		}
		break;
	case 0x36: // 7bade
		if (!o->sub) {
			o->v41 = 3;
			crouch(o, 1);
		} else if (o->sub == 1) {
			face(o);
			if (!animDone(o))
				break;
			startAttack(o, 0, 2, 2);
			o->v47 = o->dir;
			o->v44 = 0x80;
			go(o, o->v47, 0x80, 0x80);
			o->vz = 0x80;
			arcAnim(o, A(0x588a0));
			sound("MetalHead_Kick");
			o->sub = 2;
		} else if (o->sub == 2) {
			moveAll(o);
			o->v44 += 0x20;
			go(o, o->v47, o->v44, o->v44);
			if (!animDone(o))
				break;
			go(o, o->v47, 0x400, 0x400);
			o->vz = 0x400;
			o->damage.valid = false;
			arcAnim(o, A(0x58912));
			o->sub = 3;
		} else if (o->sub == 3) {
			moveAll(o);
			slowDown(o, 0, -0x40, -0x800);
			if (!landed(o))
				break;
			sound("MetalHead_Land");
			on(o, AF_HURTABLE);
			crouch(o, count(&o->v41) ? 4 : 1);
		} else if (animDone(o)) {
			backToRoam(o);
		}
		break;
	case 0x3C: // 7bc42
		if (!o->sub) {
			face(o);
			crouch(o, 1);
		} else if (o->sub == 1) {
			if (!animDone(o))
				break;
			startAttack(o, 0, 1, 3);
			o->vx = ahead(o, 0x80);
			o->vy = 0;
			o->vz = 0x80;
			arcAnim(o, A(0x588a0));
			sound("MetalHead_Kick");
			o->sub = 2;
		} else if (o->sub == 2) {
			moveAll(o);
			o->vx += ahead(o, 0x20);
			if (!animDone(o))
				break;
			o->vx = ahead(o, 0x400);
			o->vz = 0x200;
			o->sub = 3;
		} else if (o->sub == 3) {
			moveAll(o);
			slowDown(o, 0x10, -0x40, -0x800);
			if (!landed(o))
				break;
			sound("MetalHead_Land");
			crouch(o, 4);
		} else if (animDone(o)) {
			backToRoam(o);
		}
		break;
	default: // 7b9d6, 7b95e
		if (!o->sub) {
			switch (o->move) { // (48e34)
			case 0x37: startAttack(o, 2, 2, 1); arcAnim(o, A(0x584c2)); break;
			case 0x38: startAttack(o, 1, 2, 1); arcAnim(o, A(0x58524)); break;
			case 0x39: startAttack(o, 1, 2, 1); arcAnim(o, A(0x58844)); break;
			case 0x3A: startAttack(o, 3, 2, 1); arcAnim(o, A(0x58748)); break;
			case 0x3B: startAttack(o, 4, 1, 3); arcAnim(o, A(0x58586)); break;
			case 0x3D: startAttack(o, 3, 2, 2); arcAnim(o, A(0x587a2)); break;
			case 0x3E: startAttack(o, 0, 2, 2); arcAnim(o, A(0x58a00)); break;
			default:   startAttack(o, 1, 2, 3); arcAnim(o, A(0x58646)); break;
			}
			sound(o->move == 0x3B || o->move == 0x3D || o->move == 0x3E ? "MetalHead_ExpandPunch_01" : "MetalHead_Kick");
			o->sub = 1;
		} else if (animDone(o)) {
			backToRoam(o);
		}
	}
}

static void metalReact(Arc* o)
{
	static const uint8_t kAnswers[4] = { 20, 40, 60, 70 }; // (48d88)
	static const int8_t kBursts[4][2] = { { 0x18, 0x20 }, { -0x18, 0x10 }, { 0x18, 0 }, { -0x18, -0x10 } };
	if (o->move == 0x61) { // 7bf8a: beaten
		switch (o->sub) {
		case 0:
			arcBeaten(o, BOSS_SCORE);
			gWorld.bosses--;
			gWorld.allClear = true;
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
			sound("VO\\Metalhead\\KO");
			o->vx = o->vy = 0;
			o->vz = -0x100;
			o->timer = 0x78;
			arcAnim(o, A(0x58a6a));
			o->sub = 1;
			break;
		case 1:
			o->timer--;
			moveAll(o);
			o->vz -= 0x20;
			if (!landed(o))
				break;
			o->vz = 0;
			if (o->timer >= 0)
				break;
			arcAnim(o, A(0x58aa0));
			o->timer = 12;
			o->sub = 2;
			break;
		case 2:
			on(o, AF_SHOWN);
			if (count(&o->timer)) {
				off(o, AF_SHOWN);
				sound("MetalHead_IntroSpark");
				o->timer = 15;
			}
			if (!animDone(o))
				break;
			o->timer = 0xB4;
			o->v41 = 1;
			o->v44 = 0;
			o->sub = 3;
			break;
		default:
			on(o, AF_SHOWN);
			if (count(&o->v41)) {
				o->v41 = 12;
				arcChild(o, 0x14F, 0, kBursts[o->v44 & 3][0], -2, kBursts[o->v44 & 3][1]);
				o->v44++;
				sound("MetalHead_MissileExplosion");
			}
			if (count(&o->timer))
				leave(o);
		}
		return;
	}
	bool far = o->move >= 0x5F;
	if (!o->sub) {
		o->sub = 1;
		o->timer = far ? 0x20 : 9;
		o->vx = o->move == 0x5F ? ahead(o, -0x400) : far ? ahead(o, 0x400) : 0;
		o->vy = 0;
		o->vz = -0x100;
		switch (o->move) {
		case 0x5D: arcAnim(o, A(0x58b0a)); break;
		case 0x5F: arcAnim(o, A(0x58b76)); break;
		default:   arcAnim(o, A(0x58b40)); break;
		}
		return;
	}
	o->timer--;
	moveAll(o);
	slowDown(o, far ? 0x20 : 0, -0x20, -0x800);
	if (!landed(o) || (o->vz = 0, o->timer >= 0))
		return;
	if (o->move == 0x5F && gWorld.players > 1) {
		enter(o, STRIKING, 0x36);
	} else if (o->move == 0x5D && count(&o->v40)) {
		o->v40 = 3;
		if (arcRandom(100) < perPlayers(kAnswers))
			enter(o, STRIKING, o->distX < 0x32 ? 0x50 : 0x3E);
		else
			backToRoam(o);
	} else {
		backToRoam(o);
	}
}

static void metalhead(Arc* o)
{
	static const uint8_t kStrength[4] = { 0x28, 0x38, 0x48, 0x58 }, kTakes[4] = { 8, 7, 6, 6 };
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x1E;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	distTo(o, o->target);
	switch (o->st) {
	case 0: // 7b518
		o->boss = true;
		gWorld.bosses++;
		gWorld.enemies++;
		setHurt(o, 0, 0, stunNow(), 0, 0, 6);
		o->param = kStrength[gWorld.scene->difficulty & 3];
		o->v24 = 0x12C;
		o->v26 = 1;
		o->v40 = 3;
		o->st = 1;
		break;
	case 1: // 7b814: he's in once he's the only one left, spinning
		if (!o->sub) {
			if (arcSoldiersIn() || gWorld.enemies > 1 || !gWorld.listDone)
				break;
			o->x = (gWorld.scroll + 40) * 256;
			o->z = 0x4000;
			o->vx = -0x600;
			o->vy = o->vz = 0;
			show(o, 0, A(0x58912));
			sound("MetalHead_Kick");
			if (gAudioHooks && gAudioHooks->playMusic)
				gAudioHooks->playMusic("BOSS_Main_Loop_A", "", true, false, 1);
			o->sub = 1;
		} else if (o->sub == 1) {
			moveAll(o);
			slowDown(o, 0x10, -0x20, -0x800);
			if (!landed(o))
				break;
			sound("MetalHead_Land");
			crouch(o, 2);
		} else if (o->sub == 2) {
			if (!animDone(o))
				break;
			arcAnim(o, A(0x58610));
			sound("MetalHead_IntroSpark");
			o->timer = 0x58;
			o->sub = 3;
		} else if (count(&o->timer)) {
			sound("VO\\Metalhead\\Callout");
			backToRoam(o);
		}
		break;
	case ROAMING:  metalRoam(o); break;
	case STRIKING: metalAttack(o); break;
	case BLOWN: { // 7b732
		off(o, AF_HURTABLE | AF_ATTACKS);
		sound("Object_Barrel_Hit");
		bool behind = ((o->gotReact & 0x80) != 0) == isRight(o);
		int move = behind ? 0x5E : 0x5D;
		if (o->stun <= 0) {
			int takes = perPlayers(kTakes);
			o->param = (uint8_t)(o->param > takes ? o->param - takes : 0);
			o->stun = stunNow();
			move = o->param ? move + 2 : 0x61;
		}
		enter(o, REACTING, move);
		break;
	}
	case REACTING: metalReact(o); break;
	default: // 7b910
		if (!o->sub) {
			face(o);
			arcAnim(o, A(0x58610));
			o->timer = 0x37;
			o->sub = 1;
		} else if (--o->timer < 0 && !playerDown(o->target)) {
			o->move = 0;
			backToRoam(o);
		}
	}
}

// SR's own animations for him. It has neither his lasers nor his quick jabs: the missile launcher and the kick stand in
static const char* metalheadSprite(const Arc* o)
{
	bool wound = o->step - o->first >= 2; // (the blow itself, after its wind-up)
	switch (o->st) {
	case 0: case 1: return o->sub <= 1 ? "Savatekick" : o->sub == 2 ? "Jumpimpact" : "Intro";
	case STRIKING:
		switch (o->move) {
		case 0x35: return o->sub < 2 ? "Walk" : o->sub == 2 ? wound ? "Missilerainshoot" : "Missilerainstart" : "Missilerainend";
		case 0x36: case 0x3C: return o->sub <= 1 ? "Savatekickantic" : o->sub <= 3 ? "Savatekick" : "Savatekickrecovery";
		case 0x3B: case 0x3D: case 0x3E: return "Extendpunchhorz";
		default: return wound ? "Savatekick" : "Savatekickantic";
		}
	case BLOWN: return "Hitstun";
	case REACTING: return o->move == 0x61 && o->sub > 1 ? "Ko" : "Hitstun";
	case SHIFTING: return "Idle";
	default: return "Walk";
	}
}

// ---- Sewer Surfin': the screen goes by itself, and what's in the water with it

//@ 13d
static void pillar(Arc* o) // 134c6: one in front, going by twice as fast
{
	if (!o->st) {
		o->front = true;
		show(o, 0, P(0x18034));
		o->st = 1;
	}
	o->x -= 2 * gWorld.rate;
	deleteIfGone(o);
}

//@ 13e = 1b
static void mine(Arc* o) // 134e8
{
	if (!o->st) {
		setHurt(o, 4, 0, 1, 2, 0x10, 8);
		show(o, AF_ATTACKS, P(0x1802c));
		o->st = 1;
	}
	o->x -= gWorld.rate;
	deleteIfGone(o);
}

//@ 13f = 1b
static void pike(Arc* o) // 13932: six spiked poles from the ceiling in a slanted row, stabbing down together as the first says
{
	enum { ROW = 6, UP = 0x60 * 256, DOWN = 1, HELD, RISING }; // (pikeStep)
	bool leads = o->param & 0x80;
	o->x -= gWorld.rate;
	switch (o->st) {
	case 0:
		setHurt(o, 5, 0, 1, 2, 0x10, 5);
		show(o, AF_ATTACKS, P(0x18030));
		gWorld.pikeStep = 0;
		gWorld.pikes = leads ? 1 : gWorld.pikes + 1;
		o->st = 1;
		break;
	case 1:
		if (gWorld.pikes >= ROW) {
			o->timer = 1;
			o->st = 2;
		}
		break;
	case 2:
		if (leads && --o->timer < 0)
			gWorld.pikeStep = DOWN;
		if (gWorld.pikeStep == DOWN) {
			o->damage.valid = false;
			o->st = 3;
		}
		break;
	case 3:
		o->z -= 16 * 256;
		if (o->z > 0)
			break;
		o->z = 0;
		if (leads) {
			o->timer = 8;
			gWorld.pikeStep = HELD;
			sound("Object_Barrel_Hit");
		}
		o->st = 5;
		break;
	case 5:
		if (leads && --o->timer < 0)
			gWorld.pikeStep = RISING;
		if (gWorld.pikeStep == RISING)
			o->st = 6;
		break;
	default:
		o->z += 8 * 256;
		if (o->z < UP)
			break;
		o->z = UP;
		o->st = 2;
		if (leads) {
			o->timer = arcRandom(16) + 4;
			gWorld.pikeStep = 0;
		}
	}
	deleteIfGone(o);
}

// A Pizza Monster: comes up out of the water beside a player, claws at him or drops on him with a kick, and is gone
// again. `param` 2 or more: so many frames until it comes. phase counts how long it's been in all, v2f how long it stays
enum { LURKING = 1, RIPPLING, EMERGING, CLAWING = 5, LEAPING, KICKING, SINKING, BURSTING };

static void homeIn(Arc* o) // 14154: along its player's depth
{
	int dy = playerY(o->target) - (o->y >> 8);
	o->vy = abs(dy) < 4 ? 0 : dy > 0 ? 0x200 : -0x200;
	moveAll(o);
}

static bool comeUpBy(Arc* o) // 1417e: beside any player who's up
{
	static const int16_t kBeside[8] = { 0x50, -0x50, 0x70, -0x70, 0x90, -0x90, 0xB0, -0xB0 };
	Player* p = randomPlayer();
	if (!p)
		return false;
	int beside = kBeside[arcRandom(8)];
	o->target = p;
	right(o, beside < 0);
	o->x = (playerX(p) + beside) * 256;
	o->y = playerY(p) * 256;
	o->z = 0;
	return true;
}

static void monsterGone(Arc* o)
{
	gWorld.monsters--;
	leave(o);
}

static void sink(Arc* o) // 14080
{
	off(o, AF_ATTACKS | AF_HURTABLE);
	o->coll &= ~AC_SHADOW;
	o->vx = o->vy = o->vz = o->z = 0;
	sound("PizzaMonster_LeapEnd");
	arcAnim(o, P(0x1804c));
	o->st = SINKING;
}

//@ 141 = ef
static void pizzaMonster(Arc* o) // 13e12
{
	static const uint8_t kWait[8] = { 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10, 0x08 };
	if (o->st >= RIPPLING && o->st != BLOWN && o->st <= KICKING)
		o->phase++;
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 1, 3, 1, 8);
		o->v2f = o->param ? 900 : 600;
		gWorld.enemies++;
		gWorld.monsters++;
		o->st = LURKING;
		break;
	case LURKING:
		if (o->param >= 2) {
			o->param--;
			break;
		}
		if (++o->phase > o->v2f) {
			monsterGone(o);
			return;
		}
		if (!comeUpBy(o))
			break;
		o->stun = 1;
		o->vx = o->vz = 0;
		o->timer = 28;
		o->srHold = false;
		show(o, 0, P(0x18050));
		o->st = RIPPLING;
		break;
	case RIPPLING:
		homeIn(o);
		if (count(&o->timer)) {
			o->srHold = true;
			arcAnim(o, P(0x1803c));
			o->st = EMERGING;
		}
		break;
	case EMERGING:
		if (!animDone(o))
			break;
		o->z = 16 * 256;
		o->coll |= AC_SHADOW;
		o->damage.valid = false;
		on(o, AF_ATTACKS | AF_HURTABLE);
		sound("PizzaMonster_LeapStart");
		if (arcRandom(2)) {
			arcAnim(o, P(0x18038));
			o->vz = 0x380;
			o->st = LEAPING;
		} else {
			arcAnim(o, P(0x18040));
			sound("PizzaMonster_RangedMelee");
			o->vx = ahead(o, 0x400);
			o->vz = 0x280;
			o->st = CLAWING;
		}
		break;
	case CLAWING:
		homeIn(o);
		o->vz -= 0x20;
		if (o->z < 0)
			sink(o);
		break;
	case LEAPING:
		homeIn(o);
		if (o->z < 0x6000)
			break;
		sound("PizzaMonster_RangedMelee");
		o->vx = ahead(o, 0x600);
		o->vy = 0;
		o->vz = -0x400;
		arcAnim(o, P(0x18044));
		o->st = KICKING;
		break;
	case KICKING:
		moveAll(o);
		if (o->z < 0)
			sink(o);
		break;
	case BLOWN: // 14114
		off(o, AF_ATTACKS | AF_HURTABLE);
		arcBeaten(o, SOLDIER_SCORE);
		sound("PizzaMonster_LeapEnd");
		arcAnim(o, P(0x18048));
		o->st = BURSTING;
		break;
	case SINKING:
		if (!animDone(o))
			break;
		off(o, AF_SHOWN);
		o->param = kWait[arcRandom(8)];
		o->st = LURKING;
		break;
	case BURSTING:
		if (animDone(o))
			monsterGone(o);
		break;
	}
}

// SR's own animations for it: it has no claws in the air, and leaps instead
static const char* monsterSprite(const Arc* o)
{
	switch (o->st) {
	case RIPPLING: case EMERGING: return "Leapgroundstart";
	case CLAWING: return o->vz > 0x100 ? "Leapascend" : o->vz > -0x100 ? "Leapapex" : "Leapdescend";
	case LEAPING: return "Leapascend";
	case KICKING: return "Leapdescend";
	case SINKING: return "Leapgroundend";
	case BURSTING: case BLOWN: return "Death";
	default: return "Idle"; // (out of sight)
	}
}

//@ 174 > 141
static void lastStand(Arc* o) // 14260: the screen has stopped: Pizza Monsters for half a minute, so many at once
{
	static const uint8_t kMost[5] = { 3, 3, 6, 7, 8 }, kFew[5] = { 0, 0, 3, 3, 3 }; // (1437e, 1438e)
	int rank = gWorld.rank < 4 ? gWorld.rank : 4;
	switch (o->st) {
	case 0:
		gWorld.enemies++;
		o->st = 1;
		return;
	case 1:
		if (!gWorld.rate && gWorld.enemies == 1 && !arcSoldiersIn())
			o->st = 2;
		return;
	case 2:
		arcNew(0x141, 16, 0, 0, 0);
		o->timer = 0x14;
		o->st = gWorld.monsters + 1 < kMost[rank] ? 3 : 5;
		break;
	case 3:
		if (--o->timer < 0)
			o->st = 2;
		break;
	default:
		if (gWorld.monsters <= kFew[rank])
			o->st = 2;
	}
	if (++o->phase >= 0x708)
		leave(o);
}

// ---- Prehistoric Turtlesaurus

static bool nearPlayer(const Arc* o, int dx, int dy)
{
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		const Player* p = gWorld.scene->players[i];
		if (playerIn(p) && !playerDown(p) && abs(playerX(p) - (o->x >> 8)) < dx && abs(playerY(p) - (o->y >> 8)) < dy)
			return true;
	}
	return false;
}

//@ 135
static void foreground(Arc* o) // 13504: tree trunks and rocks in front, going by half as fast again
{
	if (!o->st) {
		if (!o->param || o->param > 4) { // (0: a shaft of shadow, never on in this set)
			arcDelete(o);
			return;
		}
		o->front = true;
		o->z = -16 * 256; // (down to this view's edge: it shows more than the arcade's screen)
		show(o, 0, PT(0x17fcc, o->param - 1, 4));
		o->st = 1;
	} else {
		o->x -= (gWorld.scroll - o->v44) * 128;
	}
	o->v44 = gWorld.scroll;
	deleteIfGone(o);
}

//@ 142
static void stalactite(Arc* o) // 13ad0: hangs out of sight, and falls once someone's under it
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 1, 2, 0x10, 6);
		o->st = 1;
		break;
	case 1:
		if (screenX(o) < 0x200)
			o->st = 2;
		break;
	case 2:
		if (!nearPlayer(o, 0x10, 0x10))
			break;
		show(o, AF_ATTACKS, P(0x18064));
		o->coll |= AC_SHADOW;
		o->vz = -0x100;
		o->st = 3;
		return;
	case 3:
		o->vz = o->vz - 0x20 < -0x600 ? -0x600 : o->vz - 0x20;
		moveAll(o);
		if (o->z >= 0)
			break;
		o->z = 0;
		off(o, AF_ATTACKS);
		o->coll &= ~AC_SHADOW;
		sound("Cutscene_Stage16_RockFall");
		arcAnim(o, P(0x18068));
		o->st = 5;
		return;
	case 5:
		if (animDone(o))
			arcDelete(o);
		return;
	}
	deleteIfGone(o);
}

static int bob(Arc* o, const int8_t table[32]) { return table[(o->phase++ & 0x3E) >> 1]; } // 148d8

//@ 143 = c2 > 14a
static void pteranodon(Arc* o) // 14746: flies over, and lets its egg go above a player. Drawn as it goes to the right
{
	static const int8_t kWave[32] = { 0, 3, 6, 9, 11, 13, 14, 15, 16, 15, 14, 13, 11, 9, 6, 3,
		                              0, -3, -6, -9, -11, -13, -14, -15, -16, -15, -14, -13, -11, -9, -6, -3 };
	static const int8_t kReel[32] = { 0, 2, 3, 2, 0, -2, -3, -2, 0, 3, 5, 3, 0, -3, -5, -3,
		                              0, 5, 9, 13, 15, 13, 9, 5, 0, -5, -9, -13, -15, -13, -9, -5 };
	switch (o->st) {
	case 0:
		setHurt(o, 5, 0, 1, 0, 0, 6);
		o->vx = o->param ? 0x180 : -0x180;
		right(o, !o->param); // (mirrored)
		o->v46 = o->z;
		o->coll |= AC_SHADOW;
		show(o, AF_HURTABLE, P(0x18054));
		o->st = 1;
		break;
	case 1: case 2:
		o->x += o->vx;
		o->z = o->v46 + bob(o, kWave) * 256;
		if (o->st == 1 && nearPlayer(o, 0x18, 0x10)) {
			arcChild(o, 0x14A, 0, isRight(o) ? -8 : 8, 0, -8);
			arcAnim(o, P(0x18058));
			o->st = 2;
		}
		break;
	case BLOWN: // (up and away, reeling)
		off(o, AF_HURTABLE);
		sound("Triceraton_KO");
		arcAnim(o, P(0x1805c));
		o->v46 = o->x;
		o->vx = o->vz = 0;
		o->st = 5;
		break;
	default:
		o->vz = o->vz + 0x18 > 0x400 ? 0x400 : o->vz + 0x18;
		o->z += o->vz;
		o->x = o->v46 + bob(o, kReel) * 256;
		if (o->z >= 0xC000) {
			arcDelete(o);
			return;
		}
	}
	deleteIfGone(o);
}

//@ 14a
static void egg(Arc* o) // 1498e: bounces once, then breaks
{
	switch (o->st) {
	case 0:
		setHurt(o, 0, 0, 1, 2, 1, 6);
		o->vx = isRight(o) ? -0x80 : 0x80;
		o->coll |= AC_SHADOW;
		show(o, AF_ATTACKS, P(0x18060));
		o->st = 1;
		return;
	case 1:
		o->vz = o->vz - 0x50 < -0x600 ? -0x600 : o->vz - 0x50;
		moveAll(o);
		if (o->z >= 0)
			break;
		o->z = 0;
		off(o, AF_ATTACKS);
		o->vz = 0x200;
		o->st = 2;
		break;
	case 2:
		o->vz -= 0x40;
		moveAll(o);
		if (o->z >= 0)
			break;
		o->z = 0;
		o->coll &= ~AC_SHADOW;
		setHurt(o, 0, 0, 1, 2, 0x10, 6);
		on(o, AF_ATTACKS);
		sound("Object_Crate");
		arcAnim(o, P(0x17fb4));
		o->st = 3;
		return;
	default:
		if (animDone(o))
			arcDelete(o);
		return;
	}
	deleteIfGone(o);
}

//@ 153 = 1
static void dinosaurRider(Arc* o) // 3c308: runs up and down the screen three times, and breathes fire at who's near
{
	enum { FLEEING = 7, PASSES = 3 };
	static const uint8_t kWait[8] = { 0x78, 0xF0, 0xD2, 0x96, 0xF0, 0x78, 0xD2, 0x96 };
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x1E;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	if (o->st && (o->flags & AF_GONE || (gWorld.allClear && o->st != FLEEING))) {
		leave(o);
		return;
	}
	distTo(o, o->target);
	int x = screenX(o);
	switch (o->st) {
	case 0:
		gWorld.enemies++;
		setHurt(o, 0, 0, 1, 0, 0, 8);
		o->v2d = x < 0x1A0; // (which way he's to go: to the right)
		o->v41 = PASSES;
		o->v24 = 0xF0;
		o->v46 = 10;
		show(o, AF_HURTABLE, A(0x54aa0));
		o->st = 1;
		break;
	case 1:
		if (count(&o->v24)) {
			o->v24 = kWait[o->v26++ & 7];
			enter(o, STRIKING, 0x33);
			break;
		}
		if (!playerDown(o->target) && count(&o->v46)) {
			o->v46 = 10;
			if (o->distX <= 0x60 && o->distY <= 8) {
				enter(o, STRIKING, 0x33);
				break;
			}
		}
		if (!o->sub) { // 3c470
			right(o, o->v2d);
			o->vx = ahead(o, 0x140);
			o->vy = 0;
			arcAnim(o, A(0x54aa0));
			o->sub = 1;
		} else if (o->v41 && (isRight(o) ? x >= 0x1F0 : x <= 0x130)) {
			o->v41--;
			o->v2d = !o->v2d;
			o->sub = 0;
		}
		moveFlat(o);
		break;
	case STRIKING: // 3c51e
		if (!o->sub) {
			startAttack(o, 0x0F, 1, 3);
			off(o, AF_ATTACKS);
			o->fire = true;
			arcAnim(o, A(0x54b2c));
			o->timer = 0x1E;
			o->sub = 1;
		} else if (o->sub == 1) {
			if (!count(&o->timer))
				break;
			sound("SuperShredder_FireBurst");
			on(o, AF_ATTACKS);
			o->sub = 2;
		} else if (animDone(o)) {
			off(o, AF_ATTACKS);
			o->st = 1;
			o->sub = 0;
		}
		break;
	case BLOWN: // 3c456, 3c57c: he's off it, and it runs away
		off(o, AF_HURTABLE | AF_ATTACKS);
		sound("Triceraton_KO");
		arcSoldier(0x100, o->x, o->y, o->z);
		o->vx = ahead(o, 0x280);
		o->vy = 0;
		arcAnim(o, A(0x54ae6));
		o->st = FLEEING;
		break;
	default:
		o->x += o->vx;
	}
}

//@ 17e
static void carrier(Arc* o) // 42d34: a Pteranodon with a Foot Soldier hanging from it, who lets go
{
	bool toRight = o->param & 0x80;
	int x = screenX(o);
	switch (o->st) {
	case 0:
		o->vx = toRight ? 0x180 : -0x180;
		right(o, toRight);
		show(o, 0, A(0x549fa));
		o->st = 1;
		break;
	case 1:
		if (toRight ? x < 0x190 : x > 0x1B0) {
			o->v40 = (o->v40 + 4) & 0xFF;
			o->vz = cosine(o->v40, 0x100);
			moveAll(o);
			break;
		}
		arcSoldier(0x100, o->x + ahead(o, 0x200), o->y, o->z - 0x5400);
		o->v40 = 0xC0;
		arcAnim(o, A(0x54a18));
		o->st = 2;
		break;
	default:
		o->vz = cosine(o->v40, 0x180);
		moveAll(o);
		o->v40 = o->v40 >= 0xFE || !o->v40 ? 0 : o->v40 + 2;
		if (o->z > 0x10000) {
			arcDelete(o);
			return;
		}
	}
	deleteIfGone(o);
}

//@ 17f
static void lurker(Arc* o) // 42e1a: a Foot Soldier jumps out of the swamp
{
	switch (o->st) {
	case 0:
		if (screenX(o) > 0x1B0)
			break;
		sound("PizzaMonster_LeapStart");
		show(o, 0, A(0x54940));
		o->timer = 6;
		o->st = 1;
		return;
	case 1:
		if (count(&o->timer)) {
			arcSoldier(0x100, o->x - 0x400, o->y + 0x200, 0);
			o->st = 2;
		}
		return;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- Cement Man

//@ 127
static void cement(Arc* o) // 43846: a lump of himself
{
	if (!o->st) {
		setHurt(o, 1, 0, 0, 3, 3, 6);
		o->vx = -ahead(o, cosine(0x70, 0x680));
		o->vz = cosine(0x70 + 0x40, 0x680);
		o->coll |= AC_SHADOW;
		show(o, AF_ATTACKS, A(0x5a3fe));
		o->st = 1;
	} else if (o->flags & AF_HAS_HIT || (o->st == 2 && count(&o->timer))) {
		arcDelete(o);
	} else if (o->st == 1) {
		if (o->z >= 0) {
			moveAll(o);
			return;
		}
		o->z = 0;
		off(o, AF_ATTACKS);
		o->coll &= ~AC_SHADOW;
		o->timer = 7;
		o->st = 2;
	}
}

//@ 117 = 1 > 127 14f
// His moves by the arcade's numbers: 52-55 how he goes about (stands, steps and rests, straight in, round the player), 31 a
// blow, 32 a lump thrown, 24 and 25 as a puddle along the floor (to the far side, to the player), 4d and 4e hit, 5a beaten.
// His fields: param the strength he has left, v24 until his next 25, v26 until he goes for the other side, v2d that side,
// v30 until he looks for a blow, v40 how worn he is (his moves go by it), v41 hits until he may hit back, timer how long a
// move has, v44-v48 its own.
static void pose(Arc* o, uint32_t anim, int next)
{
	arcAnim(o, anim);
	o->sub = (uint8_t)next;
}

static void cementStrike(Arc* o, int move)
{
	enter(o, STRIKING, move);
	if (move == 0x31)
		o->sub = 2; // (the quick one)
}

static void cementWalk(Arc* o) // 420d8, 4210c, 421d0, 4224c
{
	o->timer--;
	face(o);
	bool started = o->sub;
	switch (o->move) {
	case 0x52:
		if (!started) {
			o->timer = 0x3C;
			pose(o, A(0x5a6aa), 1);
		}
		return;
	case 0x53:
		if (!started) {
			o->timer = 0xB4;
			o->v44 = 1;
			o->v46 = 4;
			o->vx = o->vy = 0;
			pose(o, A(0x5a32c), 1);
			return;
		}
		if (o->sub == 2) {
			if (count(&o->v44)) {
				o->v44 = 0x10;
				pose(o, A(0x5a32c), 1);
			}
			return;
		}
		if (count(&o->v44)) {
			o->v44 = 0x10;
			if (count(&o->v46)) {
				o->v46 = 4;
				pose(o, A(0x5a386), 2);
				return;
			}
			toSide(o, 0x48, 0x100);
		}
		break;
	default:
		if (!started) {
			o->timer = o->move == 0x54 ? 0x78 : 0xB4;
			o->v44 = 1;
			o->v48 = o->v2d ? 0x40 : 0;
			o->vx = o->vy = 0;
			pose(o, A(0x5a34a), 1);
			return;
		}
		if (count(&o->v44)) {
			o->v44 = 8;
			if (o->move == 0x54)
				toSide(o, 0x20, 0x1C0);
			else
				go(o, (o->dir & 0xC0) + o->v48, 0x180, 0x180);
		}
	}
	moveFlat(o);
}

static void cementRoam(Arc* o) // 40930
{
	static const uint8_t kWait[8] = { 0x17, 0x15, 0x13, 0x11, 0x0F, 0x0D, 0x0B, 0x09 }; // (48d12)
	static const uint8_t kOdds[5][4] = { { 50, 30, 10, 10 }, { 40, 30, 20, 10 }, { 25, 25, 25, 25 }, { 20, 20, 30, 30 }, { 10, 10, 10, 70 } };
	int x = screenX(o);
	if (count(&o->v26)) {
		o->v2d = !o->v2d;
		o->v26 = arcRandom(0xB4) + 0x3C;
	}
	if (count(&o->v24)) {
		o->v24 = o->param >= 0x28 ? 0x21C : 0x78;
		off(o, AF_HURTABLE);
		enter(o, SHIFTING, 0x25);
		return;
	}
	if (x >= 0xF0 && x <= 0x250 && !playerDown(o->target) && count(&o->v30)) {
		o->v30 = kWait[gWorld.rank & 7];
		if (o->distY <= 0x0C && o->distX <= 0x4A) {
			enter(o, STRIKING, 0x31);
			return;
		}
		if (o->distY <= 8 && o->distX >= 0x4B && o->distX <= 0x80) {
			enter(o, STRIKING, 0x32);
			return;
		}
	}
	if (o->timer <= 0) {
		int chance = arcRandom(100), pick = 0;
		while (pick < 3 && (chance -= kOdds[o->v40][pick]) >= 0)
			pick++;
		o->move = 0x52 + pick;
		o->sub = 0;
	}
	cementWalk(o);
}

static void cementAttack(Arc* o)
{
	if (o->move == 0x32) { // 425a6
		if (!o->sub) {
			startAttack(o, 1, 3, 3);
			o->timer = 0x1C;
			pose(o, A(0x5a3a4), 1);
		} else if (o->sub == 1) {
			if (!count(&o->timer))
				return;
			arcChild(o, 0x127, 0, -0x48, 0, 0x28);
			sound("StoneWarrior_GrenadeThrow");
			o->sub = 2;
		} else if (animDone(o)) {
			backToRoam(o);
		}
		return;
	}
	if (o->sub != 3) { // 4251c
		startAttack(o, 0, 2, 3);
		on(o, AF_ATTACKS);
		sound("StoneWarrior_Punch");
		if (o->sub)
			pose(o, A(0x5a5fe), 3);
		else
			pose(o, A(0x5a512), 3);
	} else if (animDone(o)) {
		backToRoam(o);
	}
}

static void cementFlow(Arc* o) // 42392, 4245e: down into a puddle, over the floor, and up again
{
	int x = screenX(o);
	switch (o->sub) {
	case 0:
		o->vx = o->vy = o->vz = 0;
		sound("Dirtbag_Dig_01");
		pose(o, A(0x5a702), 1);
		break;
	case 1:
		if (!animDone(o))
			break;
		o->v44 = 1;
		if (o->move == 0x24) {
			right(o, x < 0x1A0);
			o->vx = ahead(o, 0x280);
		}
		pose(o, A(0x5a368), 2);
		break;
	case 2: {
		bool there;
		if (o->move == 0x24) {
			there = o->vx > 0 ? x >= 0x220 : x <= 0x120;
		} else {
			there = o->distX < 0x10 && o->distY < 4;
			face(o);
			if (count(&o->v44)) {
				go(o, o->dir, 0x280, 0x280);
				o->v44 = 8;
			}
		}
		if (!there) {
			moveFlat(o);
			break;
		}
		face(o);
		sound("Dirtbag_Dig_02");
		pose(o, A(0x5a6e0), 3);
		break;
	}
	default:
		if (animDone(o))
			cementStrike(o, o->move == 0x25 || o->distX < 0x40 ? 0x31 : 0x32);
	}
}

static void cementReact(Arc* o)
{
	static const uint8_t kAnswers[2][4] = { { 30, 50, 80, 100 }, { 60, 70, 80, 100 } }, kQuick[4] = { 65, 75, 85, 95 }; // (48d22)
	static const int8_t kBursts[4][2] = { { 0x30, 0x40 }, { -0x20, 0x18 }, { -0x30, 0x40 }, { 0x20, 0x18 } };
	if (o->move == 0x5A) { // 42786
		if (!o->sub) {
			arcBeaten(o, BOSS_SCORE);
			gWorld.bosses--;
			gWorld.allClear = true;
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
			sound("VO\\StatueOfTyranny\\KO");
			o->timer = 0xB4;
			o->v46 = 1;
			o->v47 = 0;
			pose(o, A(0x5a68c), 1);
		} else if (o->sub == 1) {
			if (count(&o->v46)) {
				o->v46 = 12;
				arcChild(o, 0x14F, 0, kBursts[o->v47 & 3][0], -2, kBursts[o->v47 & 3][1]);
				o->v47++;
				sound("Object_ExplodingBarrel");
			}
			if (count(&o->timer)) {
				sound("Dirtbag_Dig_01");
				o->timer = 0x38;
				pose(o, A(0x5a702), 2);
			}
		} else {
			if (FRAME(1))
				on(o, AF_SHOWN);
			else
				off(o, AF_SHOWN);
			if (count(&o->timer))
				leave(o);
		}
		return;
	}
	bool far = o->move == 0x4E, pushed = o->gotReact & 0x80;
	if (!o->sub) {
		o->vx = far ? 0x500 : 0x200;
		o->v47 = -0x28;
		if (!pushed) {
			o->vx = -o->vx;
			o->v47 = -o->v47;
		}
		o->vy = 0;
		o->timer = far ? 0x20 : 0x10;
		if (far)
			pose(o, A(0x5a66e), 1);
		else
			pose(o, A(0x5a650), 1);
		return;
	}
	moveFlat(o);
	o->vx = far ? o->vx + o->v47 : -o->vx;
	if (!count(&o->timer))
		return;
	if (!far && !count(&o->v41)) { // 4264a
		backToRoam(o);
		return;
	}
	o->v41 = 3;
	if (arcRandom(100) >= perPlayers(kAnswers[far]))
		backToRoam(o);
	else if (far) // 42714
		cementStrike(o, o->distX < 0x40 ? 0x31 : 0x32);
	else if (arcRandom(100) < perPlayers(kQuick))
		cementStrike(o, 0x31);
	else
		enter(o, SHIFTING, 0x24);
}

static void cementMan(Arc* o)
{
	static const uint8_t kStrength[4] = { 0x30, 0x40, 0x50, 0x60 }, kTakes[4] = { 8, 7, 6, 6 }, kWorn[4] = { 0x10, 0x0C, 8, 4 };
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x78;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	distTo(o, o->target);
	switch (o->st) {
	case 0: // 408c4
		o->boss = true;
		gWorld.bosses++;
		gWorld.enemies++;
		setHurt(o, 0, 0, stunNow(), 0, 0, 12);
		o->param = kStrength[gWorld.scene->difficulty & 3];
		o->v24 = 0x12C;
		o->v26 = o->v30 = 1;
		o->v41 = 3;
		o->st = 1;
		break;
	case 1: // 422ca: a puddle where he'll stand, once he's the only one left
		if (!o->sub) {
			if (arcSoldiersIn() || gWorld.enemies > 1 || !gWorld.listDone)
				break;
			o->x -= 0x9000;
			show(o, 0, A(0x5a6e0));
			o->animT = 0;
			o->timer = 0xC0;
			sound("Dirtbag_Dig_01");
			o->sub = 1;
		} else if (o->sub == 1) {
			if (!count(&o->timer))
				break;
			o->animT = 4;
			sound("Dirtbag_Dig_02");
			o->sub = 2;
		} else if (animDone(o)) {
			if (gAudioHooks && gAudioHooks->playMusic)
				gAudioHooks->playMusic("BOSS_Main_Loop_A", "", true, false, 1);
			backToRoam(o);
		}
		break;
	case ROAMING:  cementRoam(o); break;
	case STRIKING: cementAttack(o); break;
	case BLOWN: // 40abc
		off(o, AF_HURTABLE | AF_ATTACKS);
		sound("Ennemy_WallSplat");
		if (o->stun > 0) {
			enter(o, REACTING, 0x4D);
			break;
		}
		int takes = perPlayers(kTakes);
		o->param = (uint8_t)(o->param > takes ? o->param - takes : 0);
		o->stun = stunNow();
		if (o->v40 < 4 && o->param <= kWorn[o->v40])
			o->v40++;
		enter(o, REACTING, o->param ? 0x4E : 0x5A);
		break;
	case REACTING: cementReact(o); break;
	default: cementFlow(o);
	}
}

// ---- Skull and Crossbones

//@ 13b
static void rigging(Arc* o) // 13406: a rope in front of everyone
{
	if (!o->st) {
		o->front = true;
		show(o, 0, P(0x18018));
		o->st = 1;
	}
	deleteIfGone(o);
}

//@ 13c
static void mast(Arc* o) // 13410
{
	if (!o->st) {
		show(o, 0, P(0x1801c));
		o->st = 1;
	}
	deleteIfGone(o);
}

//@ 136
static void loosePlank(Arc* o) // 13598: part of the deck, until someone steps on its end and has the other in his face
{
	enum { END = -24, REACH = 13, DEPTH = 5 }; // (its attack box, and a player's)
	if (!o->st) {
		setHurt(o, 2, 0, 0, 2, 0x10, 4);
		arcAnim(o, P(0x17fc0));
		o->st = 1;
	} else if (o->st == 2) {
		if (animDone(o)) {
			arcDelete(o);
			return;
		}
	} else if (o->flags & AF_HAS_HIT) {
		off(o, AF_ATTACKS);
		o->y += 0x1000;
		show(o, 0, P(0x17fc4));
		sound("Object_Crate");
		o->st = 2;
		return;
	} else {
		off(o, AF_SHOWN | AF_ATTACKS);
		for (int i = 0; i < gWorld.scene->playerCount && screenX(o) < 0x200; i++) {
			const Player* p = gWorld.scene->players[i];
			if (playerIn(p) && !playerDown(p) && !playerZ(p) && abs(playerX(p) - (o->x >> 8) - END) <= REACH && abs(playerY(p) - (o->y >> 8)) <= DEPTH)
				on(o, AF_SHOWN | AF_ATTACKS);
		}
	}
	deleteIfGone(o);
}

//@ 147 = 1b > 14f
static void fireworks(Arc* o) // 13cce: a crate of them, as a barrel
{
	burnable(o, P(0x18094), P(0x1809c), P(0x180a0));
}

// ---- Tokka and Rahzar

//@ 1f0
static void pup(Arc* o) // what's left of one of them: a turtle (0) or a wolf cub, for three seconds
{
	if (!o->st) {
		show(o, 0, o->param ? A(0x61b5e) : A(0x61430));
		o->timer = 0xB4;
		o->st = 1;
		return;
	}
	if (--o->timer < 0x3C) {
		if (FRAME(1))
			on(o, AF_SHOWN);
		else
			off(o, AF_SHOWN);
	}
	if (o->timer <= 0)
		arcDelete(o);
}

//@ 11b 11c = 1 > 1f0
// The pair, by the same code but for their numbers. Their moves by the arcade's: 68-6b and 6c-6f how they go about (beside
// the player, three jumps, a roar), 4d and 51 a blow, 4e and 52 a charge, 4f and 53 both at once from the two sides, 28 and
// 29 a taunt, 64 and 66 hit, 65 and 67 knocked back, 6b' and 6c' run into each other (HOPS here).
// Their fields: param the strength one has left, timer how long a move has, v40-v46 its own. What they share: pairHurt how
// many are being hit, pairSide who's on which side of the player, grabTimer until they charge together, grabReady 0x40 for
// each that's in its place then (0x80: go, or no charge), grabSides the sides taken.
enum { HOPS = 0x6C, READY = 0x80 };
static bool isTokka(const Arc* o) { return o->kind == 0x11B; }
static void stand(Arc* o, int next) { pose(o, isTokka(o) ? A(0x611f4) : A(0x61976), next); }
static void walk(Arc* o, int next) { pose(o, isTokka(o) ? A(0x61252) : A(0x619b4), next); }
static void squat(Arc* o, int next) { pose(o, isTokka(o) ? A(0x61288) : A(0x619ea), next); }
static void touchDown(Arc* o, int next)
{
	sound("Boss_Land");
	pose(o, isTokka(o) ? A(0x612c6) : A(0x61a20), next);
}
static bool edgeOn(const Arc* o, bool toRight) { return o->coll & (toRight ? AC_RIGHT : AC_LEFT); }

static void line(Arc* o, int speed, int near) // along the player's depth
{
	o->vy = o->distY <= near ? 0 : o->dir >= 0x80 ? speed : -speed;
}

static void pairWalk(Arc* o)
{
	bool tokka = isTokka(o);
	o->timer--;
	switch (o->move) {
	case 0x68: case 0x6C: // 3f878
		if (!o->sub) {
			o->timer = 0xB4;
			o->v40 = 1;
			o->vx = o->vy = 0;
			walk(o, 1);
		} else if (o->sub == 1) {
			if (o->distY <= 8 && o->distX <= 0x30) {
				o->v40 = tokka ? 0x20 : 0x10;
				stand(o, 2);
				break;
			}
			if (count(&o->v40)) {
				int speed = tokka ? 0x120 : 0x1C0;
				face(o);
				go(o, dirTo(o, playerX(o->target) + (gWorld.pairSide == tokka ? 0x20 : -0x20), playerY(o->target)), speed, speed);
				o->v40 = tokka ? 0x10 : 8;
			}
			moveFlat(o);
		} else if (count(&o->v40)) {
			o->v40 = tokka ? 0x20 : 0x10;
			if (o->distY > 8 || o->distX > 0x30) {
				o->v40 = 1;
				walk(o, 1);
			}
		}
		break;
	case 0x69: case 0x6D: // 3f95e: three jumps
		o->timer = 1;
		if (!o->sub) {
			o->v41 = 3;
			squat(o, 1);
		} else if (o->sub == 1) {
			if (!animDone(o))
				break;
			int far = o->distX + o->distY;
			face(o);
			o->vx = o->vy = 0;
			if (far < 0x20 || far >= 0x30)
				go(o, o->dir + (far < 0x20 ? 0x80 : 0), 0x100, 0x100);
			o->vz = 0x500;
			pose(o, tokka ? A(0x612a2) : A(0x619fc), 2);
		} else if (o->sub == 2) {
			moveAll(o);
			o->vz -= 0x40;
			if (!landed(o))
				break;
			o->vz = 0;
			if (count(&o->v41)) {
				touchDown(o, 3);
			} else {
				sound("Boss_Land");
				squat(o, 1);
			}
		} else if (animDone(o)) {
			o->timer = 0;
		}
		break;
	default: // 3fa84
		if (!o->sub) {
			o->timer = tokka ? 0xC6 : 0x78;
			o->v40 = 1;
			stand(o, 1);
		} else if (count(&o->v40)) {
			o->v40 = 8;
			face(o);
		}
	}
}

static void pairRoam(Arc* o) // 3ef3c
{
	static const uint16_t kCharge[8] = { 0x258, 0x2D0, 0x348, 0x3C0, 0x438, 0x4B0, 0x528, 0x5A0 }; // (48dd0)
	bool tokka = isTokka(o);
	if (count(&gWorld.pairSideTimer)) {
		gWorld.pairSide = !gWorld.pairSide;
		gWorld.pairSideTimer = 0x1E0;
	}
	if (!o->z) {
		int x = screenX(o);
		if (playerDown(o->target)) {
			enter(o, SHIFTING, tokka ? 0x28 : 0x29);
			return;
		}
		if (!gWorld.pairHurt) {
			if (count(&gWorld.grabTimer)) {
				gWorld.grabTimer = kCharge[arcRandom(8)];
				gWorld.grabTarget = o->target;
				gWorld.grabReady = gWorld.grabSides = 0;
			}
			if (!(gWorld.grabReady & READY)) {
				enter(o, STRIKING, tokka ? 0x4F : 0x53);
				return;
			}
		}
		if (x >= 0xF0 && x <= 0x250 && o->distX < 0x100 && o->distY <= 8) {
			int close = tokka ? 0x38 : 0x3F, most = tokka ? 0x80 : 0xC0;
			bool blow = o->distX <= close;
			if (o->distX <= most && arcRandom(100) < (blow ? 40 : 30)) {
				enter(o, STRIKING, (tokka ? 0x4D : 0x51) + !blow);
				return;
			}
		}
	}
	if (o->timer <= 0) {
		int chance = arcRandom(100);
		o->move = (tokka ? 0x68 : 0x6C) + (chance < 50 ? 0 : chance < 85 ? 1 : 3);
		o->sub = 0;
	}
	pairWalk(o);
}

static void pairPush(Arc* o) { o->gotReact = isRight(o) ? 0 : 0x80; } // 4005c: back the way it came

// They run into each other: Tokka goes up on Rahzar (it's one picture in the arcade), and down they both come
static bool collide(Arc* o)
{
	Arc* tokka = arcFind(0x11B);
	if (!tokka || tokka->st != STRIKING || tokka->move != 0x4F || tokka->sub < 3 || abs((o->x - tokka->x) >> 8) >= 0x20 ||
	    abs((o->y - tokka->y) >> 8) >= 0x10)
		return false;
	sound("Tokka_Rahzar_BigKO");
	shake(3);
	Arc* both[2] = { o, tokka };
	tokka->x = o->x + ahead(o, 0x2000);
	tokka->y = o->y;
	for (int i = 0; i < 2; i++) {
		Arc* b = both[i];
		pairPush(b);
		off(b, AF_ATTACKS | AF_HURTABLE);
		enter(b, REACTING, HOPS);
		b->vx = b->vy = 0;
		b->vz = 0x600;
		b->z = 256;
	}
	return true;
}

static void pairCharge(Arc* o) // 3fbb6, 3fe96: to the two sides of the screen, then at each other
{
	bool tokka = isTokka(o);
	if (o->sub < 3 && gWorld.pairHurt) {
		backToRoam(o);
		return;
	}
	switch (o->sub) {
	case 0: {
		bool toRight = screenX(o) >= 0x1A0;
		if (gWorld.grabSides & (toRight ? 2 : 1))
			toRight = !toRight;
		gWorld.grabSides |= toRight ? 2 : 1;
		right(o, toRight);
		o->vx = ahead(o, 0x280);
		if (gWorld.grabTarget && playerIn(gWorld.grabTarget))
			o->target = gWorld.grabTarget;
		walk(o, 1);
		break;
	}
	case 1: { // (and to the middle of the deck)
		int off_ = (o->y >> 8) - 0x40;
		o->vy = abs(off_) < 8 ? 0 : off_ < 0 ? 0x180 : -0x180;
		moveFlat(o);
		if (!edgeOn(o, isRight(o)))
			break;
		gWorld.grabReady += 0x40;
		right(o, !isRight(o));
		stand(o, 2);
		break;
	}
	case 2:
		if (!(gWorld.grabReady & READY))
			break;
		off(o, AF_HURTABLE);
		startAttack(o, 0, 3, 3);
		o->v40 = 4;
		o->v41 = 2;
		o->vx = ahead(o, 0x400);
		o->vy = 0;
		if (tokka) {
			squat(o, 3);
		} else {
			sound("Tokka_Rahzar_Appear");
			pose(o, A(0x61a5a), 3);
		}
		break;
	case 3:
		if (!tokka) { // 3ff34
			if (collide(o))
				break;
			on(o, AF_ATTACKS);
			if (count(&o->v40)) {
				o->v40 = 4;
				line(o, 0x100, 2);
			}
			moveFlat(o);
			if (edgeOn(o, o->vx > 0))
				backToRoam(o);
			break;
		}
		if (!animDone(o))
			break;
		o->vx = ahead(o, 0x800);
		line(o, 0x140, 2);
		o->z = 0x1000;
		o->v40 = 0x12;
		o->damage.valid = false;
		sound("Tokka_Spin");
		pose(o, A(0x612f8), 4);
		break;
	case 4: // 3fd58
		on(o, AF_ATTACKS);
		if (!count(&o->v40)) {
			line(o, 0x140, 2);
			moveFlat(o);
			break;
		}
		o->z = 0;
		off(o, AF_ATTACKS);
		if (count(&o->v41))
			pose(o, A(0x612ac), 5);
		else
			squat(o, 3);
		break;
	default:
		if (animDone(o))
			backToRoam(o);
	}
}

static void pairAttack(Arc* o)
{
	switch (o->move) {
	case 0x4F: case 0x53:
		pairCharge(o);
		break;
	case 0x4E: // 3fb12
		if (!o->sub) {
			startAttack(o, 0, 1, 3);
			squat(o, 1);
		} else if (o->sub == 1) {
			if (!animDone(o))
				break;
			o->vx = ahead(o, 0x800);
			o->vy = 0;
			o->z = 0x1000;
			o->v40 = 0x10;
			sound("Tokka_Spin");
			pose(o, A(0x612f8), 2);
		} else if (o->sub == 2) {
			on(o, AF_ATTACKS);
			if (!count(&o->v40)) {
				moveFlat(o);
				break;
			}
			o->z = 0;
			off(o, AF_ATTACKS);
			pose(o, A(0x612ac), 3);
		} else if (animDone(o)) {
			backToRoam(o);
		}
		break;
	case 0x52: // 3fdd6
		if (!o->sub) {
			startAttack(o, 0, 1, 3);
			o->v40 = 4;
			o->vx = ahead(o, 0x400);
			o->vy = 0;
			pose(o, A(0x61a5a), 1);
			break;
		}
		on(o, AF_ATTACKS);
		if (count(&o->v40)) {
			o->v40 = 4;
			line(o, 0x180, 8);
		}
		moveFlat(o);
		if (edgeOn(o, o->vx > 0))
			backToRoam(o);
		break;
	default: // 3fad8
		if (!o->sub) {
			startAttack(o, 0, 2, 2);
			on(o, AF_ATTACKS);
			sound("Tokka_Slash");
			if (isTokka(o))
				pose(o, A(0x6135a), 1);
			else
				pose(o, A(0x61aa0), 1);
		} else if (animDone(o)) {
			backToRoam(o);
		}
	}
}

static void pairBlown(Arc* o) // 3f0e0
{
	static const uint8_t kTakes[4] = { 8, 7, 6, 6 };
	bool tokka = isTokka(o), stagger = o->stun > 0 && o->z <= 0;
	gWorld.pairHurt++;
	gWorld.grabReady = READY;
	gWorld.grabSides = 0;
	off(o, AF_HURTABLE | AF_ATTACKS);
	sound("Ennemy_WallSplat");
	if (o->stun <= 0) {
		int takes = perPlayers(kTakes);
		o->param = (uint8_t)(o->param > takes ? o->param - takes : 0);
		o->stun = stunNow();
	}
	enter(o, REACTING, (tokka ? 0x64 : 0x66) + !stagger);
}

static void pairReact(Arc* o)
{
	static const uint8_t kAnswers[4] = { 10, 15, 20, 25 }; // (48de0)
	bool tokka = isTokka(o);
	if (o->move == HOPS) { // 404ea, 40562
		moveAll(o);
		o->vz -= 0x40;
		if (o->z > 256 || o->vz > 0)
			return;
		o->z = 256;
		o->stun = o->stun > 3 ? o->stun - 3 : 1;
		pairBlown(o);
		return;
	}
	if (o->move == 0x64 || o->move == 0x66) { // 40074
		if (!o->sub) {
			o->timer = 0x14;
			right(o, !(o->gotReact & 0x80));
			pose(o, tokka ? A(0x6139c) : A(0x61ad2), 1);
		} else if (count(&o->timer)) {
			if (o->sub == 1 && arcRandom(100) < perPlayers(kAnswers)) {
				o->timer = 0x24;
				o->sub = 2;
				return;
			}
			bool answers = o->sub == 2;
			gWorld.pairHurt--;
			backToRoam(o);
			if (answers)
				enter(o, STRIKING, tokka ? 0x4D : 0x51);
		}
		return;
	}
	switch (o->sub) { // 4011a
	case 0:
		right(o, !(o->gotReact & 0x80));
		o->vx = ahead(o, -0x400);
		o->vy = 0;
		o->vz = 0x300;
		pose(o, tokka ? A(0x613ca) : A(0x61b00), 1);
		break;
	case 1:
		moveAll(o);
		slowDown(o, 0x20, -0x40, -0x400);
		if (!landed(o))
			break;
		o->vz = 0;
		sound("Boss_Land");
		pose(o, tokka ? A(0x613d4) : A(0x61b0a), 2);
		break;
	case 2:
		moveFlat(o);
		slowDown(o, 0x20, 0, 0);
		if (!animDone(o))
			break;
		o->timer = o->param ? 0x1E : 0x58;
		o->sub = o->param ? 3 : 5;
		break;
	case 3:
		if (count(&o->timer))
			pose(o, tokka ? A(0x6140e) : A(0x61b44), 4);
		break;
	case 4:
		if (animDone(o)) {
			gWorld.pairHurt--; // (beaten, it's never taken off: the other one goes on alone)
			backToRoam(o);
		}
		break;
	case 5: // 4023c: it shrinks, flashing (here it only flashes)
		if (!o->beaten) {
			arcBeaten(o, BOSS_SCORE);
			sound("Tokka_Rahzar_KO");
			if (!--gWorld.bosses) {
				gWorld.allClear = true;
				if (gAudioHooks && gAudioHooks->stopMusic)
					gAudioHooks->stopMusic(1);
			}
		}
		if (o->timer & 2)
			on(o, AF_SHOWN);
		else
			off(o, AF_SHOWN);
		if (!count(&o->timer))
			break;
		off(o, AF_SHOWN);
		arcChild(o, 0x1F0, !tokka, 0, 0, 0);
		o->timer = 0xB4;
		o->sub = 6;
		break;
	default:
		if (count(&o->timer))
			leave(o);
	}
}

static void pairMember(Arc* o)
{
	static const uint8_t kStrength[4] = { 0x20, 0x30, 0x40, 0x50 }; // (48dc8)
	bool tokka = isTokka(o);
	if (!o->target || count(&o->t23)) {
		o->t23 = 0x3C;
		if (gWorld.players || !o->target)
			o->target = nearestPlayer(o);
	}
	distTo(o, o->target);
	// (Shredder's Revenge has him walk, not run)
	if (o->puppet && o->srAnim && !strcmp(o->srAnim, "Walk"))
		o->puppet->c.anim.playSpeed = o->st == STRIKING && abs(o->vx) >= 0x400 ? 2.5f : 1;
	switch (o->st) {
	case 0: // 3eeb8, 3f250
		o->boss = true;
		gWorld.bosses++;
		gWorld.enemies++;
		gWorld.grabReady = READY;
		gWorld.grabTimer = 0x3C0;
		gWorld.pairSideTimer = 0x1E0;
		setHurt(o, 0, 0, stunNow(), 0, 0, tokka ? 6 : 8);
		o->param = kStrength[gWorld.scene->difficulty & 3];
		o->st = 1;
		break;
	case 1: // 3f2be, 3f6ec: down from the cabin, once the two are the only ones left
		if (!o->sub) {
			if (arcSoldiersIn() || gWorld.enemies > 2 || !gWorld.listDone || gWorld.bosses < 2)
				break;
			o->vx = -0x180;
			on(o, AF_SHOWN);
			walk(o, 1);
			if (tokka && gAudioHooks && gAudioHooks->playMusic)
				gAudioHooks->playMusic("BOSS_Main_Loop_A", "", true, false, 1);
		} else if (o->sub == 1) {
			moveFlat(o);
			if (screenX(o) <= 0x238)
				squat(o, 2);
		} else if (o->sub == 2) {
			if (!animDone(o))
				break;
			o->vx = -0x300; // (further than the arcade's, over the rail)
			o->vy = 0;
			o->vz = 0x480;
			sound("Tokka_Rahzar_Appear");
			pose(o, tokka ? A(0x612a2) : A(0x619fc), 3);
		} else if (o->sub == 3) {
			moveAll(o);
			o->vz -= 0x40;
			if (!landed(o))
				break;
			o->vz = 0;
			touchDown(o, 4);
		} else if (animDone(o)) {
			backToRoam(o);
		}
		break;
	case ROAMING:  pairRoam(o); break;
	case STRIKING: pairAttack(o); break;
	case BLOWN:    pairBlown(o); break;
	case REACTING: pairReact(o); break;
	default: // 3f7e8: a step back, and a roar
		if (!o->sub) {
			int speed = tokka ? 0x120 : 0x1C0;
			go(o, o->dir + 0x80, speed, speed);
			o->timer = tokka ? 0x1C : 0x12;
			face(o);
			walk(o, 1);
		} else if (o->sub == 1) {
			moveFlat(o);
			if (count(&o->timer))
				stand(o, 2);
		} else if (!playerDown(o->target)) {
			backToRoam(o);
		}
	}
}

// SR's own animations for the two. Tokka has none for a jump, and Rahzar none for a run
static const char* pairSprite(const Arc* o)
{
	bool tokka = isTokka(o);
	switch (o->st) {
	case 0: return "Idle";
	case 1:
		if (o->sub < 2)
			return "Walk";
		return tokka ? "Idle" : o->sub == 2 ? "Jumpantic" : o->sub == 3 ? "Jumploop" : "Jumpend";
	case ROAMING:
		if (o->move == 0x69 || o->move == 0x6D)
			return tokka ? "Idle" : o->sub < 2 ? "Jumpantic" : o->sub == 2 ? "Jumploop" : "Jumpend";
		return o->sub == 1 && (o->move == 0x68 || o->move == 0x6C) ? "Walk" : "Idle";
	case STRIKING:
		if (o->move == 0x4D)
			return "Slash";
		if (o->move == 0x51)
			return "Kick";
		if (!tokka)
			return o->move == 0x53 && o->sub == 2 ? "Idle" : "Walk";
		int at = o->move == 0x4E ? o->sub + 2 : o->sub;
		return at < 2 ? "Walk" : at == 2 && o->move == 0x4F ? "Idle" : at <= 3 ? "Spinningshellantic" : at == 4 ? "Spinningshellloop" : "Spinningshellend";
	case BLOWN: return "Hitstun";
	case REACTING:
		if (o->move == 0x64 || o->move == 0x66 || o->move == HOPS)
			return "Hitstun";
		if (o->sub < 2)
			return tokka ? "Falldescending" : "FallDescending";
		return o->sub == 4 ? tokka ? "Spinningshellend" : "Getup" : "Kosurvival";
	default: return o->sub < 2 ? "Walk" : "Idle";
	}
}

const char* arcTimeSprite(const Arc* o)
{
	if (o->kind == 0x11B || o->kind == 0x11C)
		return pairSprite(o);
	return o->kind == 0x115 ? baxterSprite(o) : o->kind == 0x116 ? metalheadSprite(o) : o->kind == 0x141 ? monsterSprite(o) : NULL;
}

bool arcTimeBoss(int kind) { return kind == 0x115 || kind == 0x116 || kind == 0x11B || kind == 0x11C || kind == 0x141; }

ArcThink arcTimeThink(int kind)
{
	switch (kind) {
	case 0x115: return baxter;
	case 0x116: return metalhead;
	case 0x117: return cementMan;
	case 0x11B: case 0x11C: return pairMember;
	case 0x11F: return droppedGun;
	case 0x125: return bullet;
	case 0x126: return lightning;
	case 0x127: return cement;
	case 0x128: return laser;
	case 0x130: return hydrant;
	case 0x131: return waterJet;
	case 0x132: return barricade;
	case 0x133: return cone;
	case 0x135: return foreground;
	case 0x136: return loosePlank;
	case 0x137: return pizza;
	case 0x138: return wreckingBall;
	case 0x13B: return rigging;
	case 0x13C: return mast;
	case 0x13D: return pillar;
	case 0x13E: return mine;
	case 0x13F: return pike;
	case 0x140: return planks;
	case 0x141: return pizzaMonster;
	case 0x142: return stalactite;
	case 0x143: return pteranodon;
	case 0x146: return barrel;
	case 0x147: return fireworks;
	case 0x148: return eyeBeam;
	case 0x14A: return egg;
	case 0x14C: return giantKrang;
	case 0x14D: return burst;
	case 0x14F: return explosion;
	case 0x150: return elevator;
	case 0x153: return dinosaurRider;
	case 0x158: return boxer;
	case 0x15C: return hole;
	case 0x174: return lastStand;
	case 0x17A: return poleSpawner;
	case 0x17B: return poleRider;
	case 0x17E: return carrier;
	case 0x17F: return lurker;
	case 0x181: return warriorDoor;
	case 0x1F0: return pup;
	default: return NULL;
	}
}
