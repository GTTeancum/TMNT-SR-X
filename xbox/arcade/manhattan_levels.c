// The Manhattan Project from level 3 on: who fights in a way of his own, what lets soldiers out, and what the places do by
// themselves. As manhattan.c, one and a half times the NES game's sizes and speeds; kinds are its own numbers.
#include "manhattan.h"

static Player* wanted(Arc* o)
{
	if (!o->target || !playerIn(o->target) || !(gWorld.frame & 31))
		o->target = nearestPlayer(o);
	return o->target;
}

// Toward whom it's after until it's so near him; true once it is
static bool closesIn(Arc* o, int beside, int speed, uint32_t anim)
{
	wanted(o);
	face(o);
	bool there = o->distX <= beside, level = o->distY < 4;
	o->vx = there ? 0 : isRight(o) ? speed : -speed;
	o->vy = level ? 0 : playerY(o->target) > (o->y >> 8) ? speed * 2 / 3 : -speed * 2 / 3;
	moveFlat(o);
	look(o, anim);
	return there && level;
}

Arc* shows(uint32_t figure, int x, int y, int z)
{
	Arc* c = arcNew(ONCE, 0, x, y, z);
	if (c)
		c->v40 = (int)figure;
	return c;
}
static void once(Arc* o) { onceOnly(o, (uint32_t)o->v40); }

// ---- What's thrown and shot

typedef struct {
	uint32_t anim, rolls;   // (rolls: once it has come down)
	uint8_t  falls, bounces, react, hard, life; // (life: in 4 frames, 0: until it's off the screen)
	bool     bursts, stays; // (stays: it goes on through whoever it hits)
} Shot;
static const Shot kShots[] = {
	[SHOT_BALL] = { F_BALL, F_BALL_ROLLS, 0x58, 2, REACT_KNOCKDOWN, 3, 0, false, true },
	[SHOT_WEIGHT] = { F_WEIGHT, F_WEIGHT, 0x68, 0, REACT_KNOCKDOWN, 3, 0, false, true },
	[SHOT_DRUM] = { F_DRUM, F_DRUM_ROLLS, 0x58, 1, REACT_KNOCKDOWN, 3, 0, false, true },
	[SHOT_LID] = { F_LID_SPINS, 0, 0, 0, REACT_KNOCKDOWN, 3, 0, false, false },
	[SHOT_PELLET] = { F_PELLET, 0, 0, 0, 0, 2, 0, false, false },
	[SHOT_ROCK] = { F_ROCK, F_RUBBLE_BREAKS, 0x40, 0, 0, 2, 0, false, false },
	[SHOT_FROST] = { F_FROST, 0, 0, 0, REACT_KNOCKDOWN, 3, 14, false, true },
	[SHOT_FIST] = { F_FIST, 0, 0, 0, REACT_KNOCKDOWN, 3, 0, false, true },
	[SHOT_MISSILE] = { F_MISSILE, 0, 0, 0, REACT_KNOCKDOWN, 3, 0, true, false },
	[SHOT_BOLT] = { F_BOLT, 0, 0, 0, REACT_KNOCKDOWN, 3, 0, false, false },
	[SHOT_FLAME] = { F_FLAME, 0, 0, 0, REACT_KNOCKDOWN, 3, 16, false, true },
	[SHOT_LASER] = { F_LASER, 0, 0, 0, 0, 2, 0, false, false },
	[SHOT_BULLET] = { F_SHOT, 0, 0, 0, 0, 2, 0, false, false },
	[SHOT_STAR] = { F_SHURIKEN, 0, 0, 0, 0, 1, 0, false, false },
	[SHOT_LIGHTNING] = { F_LIGHTNING, 0, 0, 0, REACT_KNOCKDOWN, 3, 6, false, true },
};

Arc* throws(const Arc* o, int what, int dx, int dz, int vx, int vy, int vz)
{
	Arc* c = arcChild(o, FLYING, what, -dx, -1, dz); // (dx: ahead of him)
	if (c) {
		c->vx = isRight(o) ? vx : -vx;
		c->vy = vy;
		c->vz = vz;
	}
	return c;
}

static void flying(Arc* o)
{
	const Shot* k = &kShots[o->param];
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, k->react, 1, 1, k->hard, k->hard, 8);
		if (k->falls)
			o->coll |= AC_SHADOW;
		arcAnim(o, k->anim);
		o->timer = k->life * 4;
	}
	moveAll(o);
	o->vz -= o->st == 1 ? k->falls : 0;
	if (o->st == 1 && k->falls && o->z <= 0) {
		o->z = 0;
		if (o->v24++ < k->bounces) {
			o->vz = -o->vz / 2;
			sound("Object_Barrel_Hit");
		} else if (o->param == SHOT_WEIGHT || o->param == SHOT_ROCK) {
			o->st = 2;
			o->vx = o->vy = o->vz = 0;
			off(o, AF_ATTACKS);
			arcAnim(o, k->rolls);
			o->timer = o->param == SHOT_WEIGHT ? 48 : 12;
			if (o->param == SHOT_WEIGHT) {
				shake(4);
				sound("FootSoldier_GroundPound");
			}
		} else {
			o->st = 3;
			o->vz = o->vy = 0;
			o->vx = o->vx > 0 ? 0x280 : 0x280 * -1;
			arcAnim(o, k->rolls);
		}
	}
	bool done = (o->timer > 0 && count(&o->timer)) || (o->flags & AF_HAS_HIT && !k->stays) || (o->param == SHOT_LASER && o->z < 0);
	if (done && k->bursts)
		blowsUp(o);
	else if (done)
		arcDelete(o);
	else
		deleteIfGone(o);
}

// ---- Who fights in a way of his own

static void comesIn(Arc* o, int life, uint32_t anim)
{
	gWorld.enemies++;
	o->st = ROAMING;
	on(o, AF_SHOWN | AF_HURTABLE);
	o->coll |= AC_SHADOW;
	setHurt(o, REACT_KNOCKDOWN, life, 1, 2, 3, 8);
	o->target = nearestPlayer(o);
	face(o);
	look(o, anim);
}

// Under a blow: stopped by it, or off his feet and gone with his last. False once he's over it
static bool struck(Arc* o, uint32_t hit, uint32_t falls, uint32_t lies)
{
	enum { KNOCKED = 10, LYING };
	if (o->life > 0) {
		o->stun = 1; // (here every blow counts)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 15;
			off(o, AF_ATTACKS);
			o->z = o->z > 0 && o->kind != (ARC_THIRD | 0x7A) && o->kind != (ARC_THIRD | 0x7C) ? 0 : o->z;
			arcAnim(o, hit);
			o->srFor = 0;
		}
		if (!count(&o->timer))
			return true;
		o->st = ROAMING;
		o->sub = 0;
		o->timer = 10;
		return false;
	}
	if (!o->sub) {
		o->sub = KNOCKED;
		off(o, AF_ATTACKS | AF_HURTABLE);
		arcBeaten(o, SOLDIER_SCORE);
		right(o, !(o->gotReact & 0x80));
		o->vx = o->gotReact & 0x80 ? 0x300 : -0x300;
		o->vz = 0x480;
		arcAnim(o, falls);
	} else if (o->sub == KNOCKED) {
		o->x += o->vx;
		o->z += o->vz;
		o->vz -= 0x60;
		if (o->z > 0)
			return true;
		o->z = 0;
		o->sub = LYING;
		o->timer = 44;
		arcAnim(o, lies);
	} else {
		if (o->timer < 24 && !(o->timer & 3))
			o->flags ^= AF_SHOWN;
		if (count(&o->timer))
			leave(o);
	}
	return true;
}
static bool knocked(Arc* o) { return struck(o, S_HIT, S_FALLS, S_LIES); }

// ...a machine: pushed a little, or it blows up
static bool broken(Arc* o)
{
	if (o->life <= 0) {
		if (gWorld.enemies > 0)
			gWorld.enemies--;
		arcBeaten(o, SOLDIER_SCORE);
		blowsUp(o);
		return true;
	}
	o->stun = 1;
	o->flash = 1;
	o->x += o->gotReact & 0x80 ? 0xC00 : -0xC00;
	o->st = ROAMING;
	o->sub = 0;
	o->timer = 20;
	return false;
}

// From here on he's one of Shredder's Revenge's
static void turnsSoldier(Arc* o)
{
	if (gWorld.enemies > 0)
		gWorld.enemies--;
	arcBecomeSoldier(o, PLAIN_FOOT);
}

// 0a, 0b, 0c, 0d: with an iron ball, a weight, an oil drum or a manhole's lid over his head, until he's near enough to throw it
static void carrier(Arc* o)
{
	enum { AHEAD = 118, LATEST = 300, LETS_GO = 16, LASTS = 36, LIFT = 64 };
	int what = (o->kind & 0xFF) - 0x0A;
	switch (o->st) {
	case 0:
		comesIn(o, 7, S_HOLDS);
		o->v47 = 1;
		arcChild(o, LOAD, what, 0, -1, LIFT);
		break;
	case ROAMING:
		if (closesIn(o, AHEAD, 0x180, S_HOLDS) || ++o->v24 > LATEST) {
			strike(o, 0);
			o->timer = 0;
			arcAnim(o, S_THROWS);
			sound("FootSoldier_Boomerang_Throw");
		}
		break;
	case STRIKING:
		if (++o->timer == LETS_GO) {
			o->v47 = 0;
			throws(o, SHOT_BALL + what, 20, LIFT, what == 1 ? 0x300 : what == 3 ? 0x500 : 0x380, 0, what == 3 ? -0x20 : 0x180);
		} else if (o->timer >= LASTS) {
			turnsSoldier(o);
		}
		break;
	default:
		if (o->v47) { // (he lets it fall)
			o->v47 = 0;
			throws(o, SHOT_BALL + what, 0, LIFT, -0x80, 0, 0);
		}
		if (!knocked(o))
			turnsSoldier(o);
	}
}

static void load(Arc* o)
{
	const Arc* by = arcParent(o);
	if (!by || !by->v47) {
		arcDelete(o);
		return;
	}
	on(o, AF_SHOWN);
	look(o, F_BALL + o->param);
	o->x = by->x;
	o->y = by->y - 256;
}

static void hits(Arc* o, bool hard)
{
	o->react = hard ? REACT_KNOCKDOWN : 1;
	o->dmgA = hard ? 2 : 1;
	o->dmgB = hard ? 3 : 1;
	o->damage.valid = false;
	on(o, AF_ATTACKS);
}

// 0f: he comes at you rolled up. 35's (param 1) roll right across the screen and back
// He walks up to you as any soldier; once in 64 frames, if you're level with him and not near, he rolls (the NES game's 02:B12D)
static void roller(Arc* o)
{
	enum { NEAR = 36, CLOCK = 64, WINDS_UP = 16, LASTS = 46, PUNCH = 30, REST = 40, PASSES = 4 };
	enum { PUNCHES, ROLLS };
	if (!o->st) {
		comesIn(o, 7, o->param ? S_ROLLS : S_WALKS);
		o->v40 = (int)(o->serial * 21 % CLOCK); // (not all of them at once)
		if (o->param) {
			o->v24 = PASSES;
			o->vx = isRight(o) ? 0x480 : -0x480;
		}
	}
	if (o->st == ROAMING && o->param) {
		on(o, AF_ATTACKS);
		look(o, S_ROLLS);
		moveFlat(o);
		int x = (o->x >> 8) - leftEdge();
		if ((o->vx > 0 && x > 400 + 40) || (o->vx < 0 && x < -40)) {
			o->vx = -o->vx;
			right(o, o->vx > 0);
			o->damage.valid = false;
			off(o, AF_HAS_HIT);
			if (count(&o->v24)) {
				o->param = 0;
				off(o, AF_ATTACKS);
			}
		}
	} else if (o->st == ROAMING) {
		o->v40++;
		if (letsUp(o)) {
			look(o, S_STANDS);
		} else if (o->timer > 0) {
			o->timer--;
			look(o, S_STANDS);
		} else if (closesIn(o, NEAR, 0x180, S_WALKS)) {
			strike(o, PUNCHES);
			o->timer = PUNCH;
			arcAnim(o, S_PUNCHES);
			hits(o, false); // (only the roll takes anyone off their feet)
			sound("FootSoldier_ShortMelee");
		} else if (o->v40 % CLOCK == 0 && o->distY < 12 && o->distX > NEAR) {
			strike(o, ROLLS);
			o->timer = WINDS_UP + LASTS;
			arcAnim(o, S_STANDS);
		}
	} else if (o->st == STRIKING) {
		if (o->move == ROLLS && o->timer == LASTS) {
			arcAnim(o, S_ROLLS);
			hits(o, true);
			o->vx = isRight(o) ? 0x480 : -0x480;
			o->vy = 0;
			sound("FootSoldier_Whip");
		}
		if (o->move == ROLLS && o->timer <= LASTS)
			moveFlat(o);
		if (count(&o->timer)) {
			off(o, AF_ATTACKS);
			o->st = ROAMING;
			o->timer = REST;
		}
	} else if (o->st >= BLOWN && !knocked(o) && o->param) {
		o->vx = isRight(o) ? 0x480 : -0x480;
		o->vy = 0;
	}
}

// (abreast: all three on the floor, however near its edge they come)
static void threeRollers(Arc* o)
{
	enum { APART = 24, EDGE = 12 };
	int middle = o->y >> 8 < EDGE + APART ? EDGE + APART : o->y >> 8;
	for (int i = -1; i <= 1; i++) {
		Arc* one = arcNew(ARC_THIRD | 0x0F, 1, o->x, (middle + i * APART) * 256, 0);
		if (one)
			one->vx = o->vx;
	}
	arcDelete(o);
}

// 13, 14: two with a beam between their guns. They cross the screen with it, one further back than the other
static void beamPair(Arc* o)
{
	enum { ACROSS = 36, APART = 46, PAST = 130, BODY = 4 };
	bool second = (o->kind & 0xFF) == 0x14;
	Arc* first = second ? arcParent(o) : NULL;
	if (!o->st) {
		comesIn(o, 7, S_AIMS);
		if (!second) { // (the other one toward the players' side, and both with floor under them: the first makes room)
			int ahead = playerY(o->target) < (o->y >> 8) ? 1 : -1;
			for (int room = 0; room <= APART; room += BODY) {
				int y = o->y + ahead * room * 256, x = o->x + ahead * ACROSS * 256;
				if (!arcOnFloor(o->x, y + ahead * BODY * 256) || !arcOnFloor(x, y - ahead * (APART + BODY) * 256))
					continue;
				o->y = y;
				break;
			}
			Arc* other = arcNew(ARC_THIRD | 0x14, 0, o->x + ahead * ACROSS * 256, o->y - ahead * APART * 256, 0);
			if (other) {
				other->parent = o;
				other->parentSerial = o->serial;
			}
			o->v40 = ahead;
			o->v47 = gWorld.frame;
			Arc* beam = arcChild(o, BEAM, 0, 0, 0, 0);
			if (beam)
				sound("Shredder_Electric");
			o->vx = isRight(o) ? 0xE0 : -0xE0;
		}
	}
	if (o->st >= BLOWN) {
		knocked(o);
		return;
	}
	if (second) {
		if (!first || first->st > BLOWN || first->life <= 0) { // (alone: with his fists)
			turnsSoldier(o);
			return;
		}
		first->v47 = gWorld.frame;
		first->v48 = o->life <= 0 ? DOWN : o->st;
		if (first->st == ROAMING)
			o->x = first->x + first->v40 * ACROSS * 256;
		right(o, isRight(first));
	} else {
		if (gWorld.frame - o->v47 > 2 || o->v48 == DOWN) {
			turnsSoldier(o);
			return;
		}
		int past = (o->x >> 8) - playerX(wanted(o)), x = (o->x >> 8) - leftEdge();
		if ((o->vx > 0 && (past > PAST || x > 370)) || (o->vx < 0 && (past < -PAST || x < 30))) {
			o->vx = -o->vx;
			right(o, o->vx > 0);
		}
		if (o->v48 != BLOWN)
			o->x += o->vx;
	}
	look(o, S_AIMS);
}

// (on the screen it slants from the upper one's gun down to the lower one's)
static void beam(Arc* o)
{
	enum { LOW = 46, WIDE = 36, REACH = 15 };
	const Arc* first = arcParent(o);
	if (!first || first->life <= 0 || first->v48 == DOWN) {
		arcDelete(o);
		return;
	}
	bool lit = first->st == ROAMING && first->v48 != BLOWN;
	int upper = first->v40 > 0 ? first->x : first->x - WIDE * 256, row = first->v40 > 0 ? first->y : first->y + LOW * 256;
	o->x = upper + WIDE * 128 + (isRight(first) ? 20 * 256 : -20 * 256);
	o->y = row - LOW * 128;
	o->flags = lit ? o->flags | AF_SHOWN : o->flags & ~AF_SHOWN;
	right(o, false);
	look(o, F_BEAM);
	if (!o->react)
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 8);
	off(o, AF_ATTACKS);
	for (int i = 0; lit && i < gWorld.scene->playerCount; i++) {
		const Player* p = gWorld.scene->players[i];
		int down = (o->y >> 8) + LOW / 2 - playerY(p), at = (o->x >> 8) - WIDE / 2 + down * WIDE / LOW;
		if (playerIn(p) && down >= -4 && down <= LOW + 4 && abs(playerX(p) - at) < REACH)
			on(o, AF_ATTACKS);
	}
	if (o->flags & AF_HAS_HIT && !(gWorld.frame & 31)) {
		off(o, AF_HAS_HIT);
		o->damage.valid = false;
	}
}

// 40: Fugitoid. Level with someone he goes down on a knee and fires; now and then he leaps and fires from up there
static void fugitoid(Arc* o)
{
	enum { NEAR = 70, FAR = 200, LEVEL = 9, SHOTS = 3, KNEEL, LEAP };
	switch (o->st) {
	case 0:
		comesIn(o, 12, G_WALKS);
		o->timer = 20;
		break;
	case ROAMING:
		if (o->timer > 0)
			o->timer--;
		closesIn(o, NEAR, 0x180, G_WALKS);
		if (!o->vx && !o->vy)
			look(o, G_STANDS);
		if (o->timer || o->distX > FAR || (o->distY > LEVEL && playerZ(o->target) <= 0))
			break;
		strike(o, playerZ(o->target) > 0 || ++o->v24 % 3 == 0 ? LEAP : KNEEL);
		break;
	case STRIKING:
		if (o->move == KNEEL) {
			if (!o->sub) {
				o->sub = 1;
				o->v41 = SHOTS;
				arcAnim(o, G_AIMS);
			} else if (o->sub == 1 && animDone(o)) {
				if (o->v41-- <= 0) {
					o->sub = 2;
					arcAnim(o, G_RISES);
					break;
				}
				arcAnim(o, G_FIRES);
				sound("Object_LaserTurret_Shoot");
				throws(o, SHOT_LASER, 42, 31, 0x600, 0, 0);
			} else if (o->sub == 2 && animDone(o)) {
				o->st = ROAMING;
				o->timer = 50;
			}
			break;
		}
		if (!o->sub) {
			o->sub = 1;
			arcAnim(o, G_JUMPS);
			o->vx = isRight(o) ? 0x180 : -0x180;
			o->vz = 0x700;
		}
		o->x += o->vx;
		o->z += o->vz;
		o->vz -= 0x48;
		if (o->sub == 1 && o->vz < 0x80) {
			o->sub = 2;
			arcAnim(o, G_FIRES_UP);
			sound("Object_LaserTurret_Shoot");
			throws(o, SHOT_LASER, 34, 34, 0x500, 0, -0x1C0);
		}
		if (o->z <= 0) {
			o->z = 0;
			o->st = ROAMING;
			o->timer = 40;
		}
		break;
	default:
		if (o->life > 0 && o->gotReact & REACT_KNOCKDOWN) { // (off his feet, and up again)
			o->stun = 1;
			if (!o->sub) {
				o->sub = 1;
				off(o, AF_HURTABLE);
				o->vx = o->gotReact & 0x80 ? 0x280 : -0x280;
				o->vz = 0x380;
				arcAnim(o, G_FALLS);
			} else if (o->sub == 1) {
				o->x += o->vx;
				o->z += o->vz;
				o->vz -= 0x60;
				if (o->z > 0)
					break;
				o->z = 0;
				o->sub = 2;
				o->timer = 30;
				arcAnim(o, G_LIES);
			} else if (o->sub == 2 && count(&o->timer)) {
				o->sub = 3;
				arcAnim(o, G_GETS_UP);
			} else if (o->sub == 3 && animDone(o)) {
				on(o, AF_HURTABLE);
				o->st = ROAMING;
				o->sub = 0;
				o->timer = 16;
			}
			break;
		}
		struck(o, G_HIT, G_FALLS, G_LIES);
	}
}

// 43: on top of a great ball, which he runs along under him; 45: the ball by itself, from above
static void ballRider(Arc* o)
{
	enum { TALL = 50, MOST = 0x2A0 };
	bool ridden = (o->kind & 0xFF) == 0x43;
	switch (o->st) {
	case 0:
		comesIn(o, 3, F_BIG_BALL);
		o->z = o->param * 2 * 256;
		o->vz = 0;
		if (ridden)
			arcChild(o, HOVERS, 0, 0, -1, TALL);
		on(o, AF_ATTACKS);
		break;
	case ROAMING:
		wanted(o);
		if (o->z > 0 || o->vz) {
			o->z += o->vz;
			o->vz -= 0x60;
			if (o->z <= 0) {
				o->z = 0;
				o->vz = o->vz < -0x300 ? -o->vz / 3 : 0;
				shake(3);
				sound("FootSoldier_GroundPound");
			}
		}
		distTo(o, o->target);
		o->vx += playerX(o->target) > (o->x >> 8) ? 10 : -10;
		o->vx = o->vx > MOST ? MOST : o->vx < -MOST ? -MOST : o->vx;
		o->vy = o->distY < 4 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x60 : -0x60;
		moveFlat(o);
		right(o, o->vx > 0);
		if (o->flags & AF_HAS_HIT && !(gWorld.frame & 63)) {
			off(o, AF_HAS_HIT);
			o->damage.valid = false;
		}
		break;
	default: // (off it goes without him)
		if (!o->sub) {
			o->sub = 1;
			off(o, AF_HURTABLE | AF_ATTACKS);
			o->vx = o->gotReact & 0x80 ? 0x600 : -0x600;
			sound("Object_Barrel_Hit");
			if (gWorld.enemies > 0)
				gWorld.enemies--;
			if (!ridden)
				arcBeaten(o, SOLDIER_SCORE);
		}
		o->x += o->vx;
		deleteIfGone(o);
	}
}

// Who or what goes with another: a soldier on top of it (0), the disc under his feet (1)
static void hovers(Arc* o)
{
	const Arc* by = arcParent(o);
	if (!by || by->st >= BLOWN) {
		if (o->param) {
			shows(F_SMOKE, o->x, o->y, o->z);
			arcDelete(o);
		} else if (by) {
			arcBecomeSoldier(o, PLAIN_FOOT);
		} else {
			arcDelete(o);
		}
		return;
	}
	o->x = by->x;
	o->y = by->y + (o->param ? 256 : -256);
	o->z = by->z + (o->param ? -8 : 50) * 256;
	right(o, isRight(by));
	on(o, AF_SHOWN);
	look(o, o->param ? F_DISC : S_RIDES);
}

// 7a, 7c: on hover discs, from one side of the screen to the other and back; the one throws stars, the other has a spear
static void discRider(Arc* o)
{
	enum { PASSES = 6, LEVEL = 10, STAR_FROM = 190, SPEAR_FROM = 150 };
	bool spear = (o->kind & 0xFF) == 0x7C;
	switch (o->st) {
	case 0:
		comesIn(o, 4, spear ? S_SPEAR : S_STANDS);
		o->z = (spear ? 14 : 20) * 256;
		o->vx = isRight(o) ? 0x240 : -0x240;
		o->v24 = PASSES;
		o->v26 = arcRandom(64);
		arcChild(o, HOVERS, 1, 0, 1, 0);
		sound("Object_FlyingSkate_Speed");
		break;
	case ROAMING: {
		wanted(o);
		distTo(o, o->target);
		look(o, spear ? S_SPEAR : S_STANDS);
		bool toward = (playerX(o->target) > (o->x >> 8)) == (o->vx > 0);
		int dash = spear && toward && o->distX < SPEAR_FROM && o->distY < LEVEL ? 2 : 1;
		o->flags = dash > 1 ? o->flags | AF_ATTACKS : o->flags & ~AF_ATTACKS;
		o->x += o->vx * dash;
		o->v26++;
		o->y += (o->distY < 6 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x90 : -0x90);
		o->z = ((spear ? 14 : 20) + (o->v26 & 32 ? 32 - (o->v26 & 31) : o->v26 & 31) / 6) * 256;
		if (!spear && toward && o->distX < STAR_FROM && o->distY < LEVEL && !o->v30) {
			o->v30 = 1;
			sound("FootSoldier_Kunai");
			throws(o, SHOT_STAR, 16, 32, 0x580, 0, -0x60);
		}
		int x = (o->x >> 8) - leftEdge();
		if ((o->vx > 0 && x > 400 + 30) || (o->vx < 0 && x < -30)) {
			o->vx = -o->vx;
			right(o, o->vx > 0);
			o->v30 = 0;
			off(o, AF_HAS_HIT);
			o->damage.valid = false;
			if (count(&o->v24)) // (he's had enough)
				leave(o);
		}
		break;
	}
	default:
		if (!knocked(o))
			o->vx = isRight(o) ? 0x240 : -0x240;
	}
}

// 72: falls, lies there, and a Mouser climbs out
static void egg(Arc* o)
{
	switch (o->st) {
	case 0:
		comesIn(o, 2, F_EGG);
		o->z = (o->param ? o->param * 2 : 200) * 256;
		break;
	case ROAMING:
		if (o->sub == 0) {
			o->vz -= 0x40;
			o->z += o->vz;
			if (o->z > 0)
				break;
			o->z = 0;
			o->sub = 1;
			o->timer = 56;
			sound("MouserModel3_Land");
		} else if (o->sub == 1 && count(&o->timer)) {
			o->sub = 2;
			arcAnim(o, F_EGG_CRACKS);
			sound("Mouser_GroundSpawn");
		} else if (o->sub == 2 && animDone(o)) {
			arcSoldier(MOUSER, o->x, o->y, 0);
			leave(o);
		}
		break;
	default:
		shows(F_RUBBLE_BREAKS, o->x, o->y, o->z);
		arcBeaten(o, 0);
		sound("Mouser_Explosion");
		leave(o);
	}
}

// 73: a ball off the ceiling that opens its eyes, and rolls at whoever it sees
static void rollingRobot(Arc* o)
{
	enum { LOOKS = 44, ROLLS = 52 };
	switch (o->st) {
	case 0:
		comesIn(o, 9, F_ROBOT_ROLLS);
		o->z = o->param * 2 * 256;
		o->timer = LOOKS;
		break;
	case ROAMING:
		if (o->z > 0 || o->vz) {
			o->z += o->vz;
			o->vz -= 0x50;
			if (o->z <= 0) {
				o->z = 0;
				o->vz = o->vz < -0x280 ? -o->vz / 2 : 0;
				sound("Object_Barrel_Hit");
			}
			break;
		}
		if (o->sub) {
			moveFlat(o);
			if (count(&o->timer)) {
				o->sub = 0;
				o->timer = LOOKS;
				off(o, AF_ATTACKS);
			}
			break;
		}
		look(o, F_ROBOT_LOOKS);
		wanted(o);
		face(o);
		if (count(&o->timer)) {
			aim(o, o->target, 0x420);
			o->sub = 1;
			o->timer = ROLLS;
			arcAnim(o, F_ROBOT_ROLLS);
			o->damage.valid = false;
			off(o, AF_HAS_HIT);
			on(o, AF_ATTACKS);
			sound("Slash_ShellDefense");
		}
		break;
	default:
		broken(o);
	}
}

// 74: a ball of spikes, through the air at someone
static void spikedBall(Arc* o)
{
	switch (o->st) {
	case 0:
		comesIn(o, 3, F_SPIKES);
		on(o, AF_ATTACKS);
		o->z = 40 * 256;
		o->timer = 30;
		o->vy = -0x200;
		o->v24 = 480;
		break;
	case ROAMING:
		if (o->timer > 0) {
			o->timer--;
			o->y += o->vy;
			break;
		}
		if (!(gWorld.frame & 31) || !o->target)
			aim(o, wanted(o), 0x200);
		moveFlat(o);
		o->z = (28 + abs((int)((gWorld.frame + o->serial * 9) % 48) - 24)) * 256;
		if (o->flags & AF_HAS_HIT || count(&o->v24)) {
			if (gWorld.enemies > 0)
				gWorld.enemies--;
			blowsUp(o);
		}
		break;
	default:
		broken(o);
	}
}

// 76: a flying eye: keeps over someone's head, then comes down at him
static void drone(Arc* o)
{
	enum { HIGH = 66, AFTER = 80 };
	switch (o->st) {
	case 0:
		comesIn(o, 3, F_DRONE);
		o->z = 50 * 256;
		o->timer = 30 + arcRandom(60);
		sound("Buzzer_BombDrop");
		break;
	case ROAMING: {
		wanted(o);
		distTo(o, o->target);
		face(o);
		int side = o->serial & 1 ? 54 : -54, dx = playerX(o->target) + side - (o->x >> 8);
		o->x += abs(dx) < 4 ? 0 : dx > 0 ? 0x200 : -0x200;
		o->y += o->distY < 4 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x120 : -0x120;
		o->z += o->z < HIGH * 256 ? 0x100 : 0;
		if (o->timer > 0)
			o->timer--;
		else if (abs(dx) < 16 && o->distY < 8) {
			strike(o, 0);
			on(o, AF_ATTACKS);
			o->vx = isRight(o) ? 0x380 : -0x380;
			o->vy = 0;
			o->vz = -0x380;
		}
		break;
	}
	case STRIKING:
		moveAll(o);
		if (o->z < 18 * 256)
			o->vz = 0x200;
		if (o->vz > 0 && o->z > HIGH * 256) {
			off(o, AF_ATTACKS);
			o->st = ROAMING;
			o->timer = AFTER;
		}
		break;
	default:
		broken(o);
	}
}

// ---- What lets soldiers out: how many, while there are fewer than so many in; the first after so long, then one each so often;
// from how high up; its picture as it opens, and shuts again; where each is from its middle; who

typedef struct {
	uint8_t  kind, many, crowd, first, every, high, who;
	uint16_t opens, shuts;
	int8_t   dx[3];
	bool     near;              // wherever someone is
	const char* heard;
} Opening;
static const Opening kOpenings[] = {
	{ 0xD9, 3, 9, 1, 16, 170, 0x05, 0, 0, { -96, 0, 60 }, false, NULL },           // off the roofs
	{ 0xDA, 3, 9, 1, 16, 170, 0x05, 0, 0, { -96, 0, 60 }, false, NULL },
	{ 0xDB, 3, 6, 1, 32, 0, 0x05, 0, 0, { 0, 0, 0 }, false, NULL },                // out of a sewer's arch
	{ 0xDD, 3, 9, 1, 8, 0, 0x05, 0, 0, { 90, -96, 0 }, false, NULL },
	{ 0xDC, 3, 9, 1, 12, 20, 0x05, 0, 0, { 0, -30, 30 }, false, "SuperShredder_PoisonSplash" }, // out of the water
	{ 0xE1, 3, 9, 14, 6, 0, 0x05, F_DOOR_OPENS, F_DOOR_SHUTS, { -14, 0, 14 }, false, "Object_SlidingDoors" },
	{ 0xEE, 3, 9, 14, 6, 0, 0x05, F_DOOR_OPENS, F_DOOR_SHUTS, { -14, 0, 14 }, false, "Object_SlidingDoors" },
	{ 0xEF, 4, 3, 14, 24, 0, 0x05, F_DOOR_OPENS, F_DOOR_SHUTS, { 0, 0, 0 }, false, "Object_SlidingDoors" },
	{ 0xF2, 4, 3, 14, 24, 0, 0x05, F_DOOR_OPENS, F_DOOR_SHUTS, { 0, 0, 0 }, false, "Object_SlidingDoors" },
	{ 0xEA, 3, 9, 30, 8, 0, 0x05, F_ROLL_OPENS, F_ROLL_SHUTS, { -18, 0, 18 }, false, "Object_GarageDoorOpen" },
	{ 0xEB, 3, 9, 30, 8, 0, 0x05, F_ROLL_OPENS, F_ROLL_SHUTS, { -18, 0, 18 }, false, "Object_GarageDoorOpen" },
	{ 0xEC, 1, 9, 5, 1, 34, 0x05, F_WINDOW, 0, { 0, 0, 0 }, false, "Object_GlassBreak_01" },
	{ 0xF0, 3, 5, 8, 8, 0, 0x05, F_TUBE, 0, { 0, 0, 0 }, false, "Object_GlassBreak_02" },
	{ 0xC9, 8, 7, 1, 64, 0, 0x71, 0, 0, { 0, 0, 0 }, true, "Mouser_GroundSpawn" },
	{ 0xCA, 4, 2, 1, 64, 0, 0x72, 0, 0, { 0, 0, 0 }, true, NULL },
	{ 0xCD, 8, 4, 1, 24, 150, 0x05, 0, 0, { -40, 0, 40 }, false, NULL },
	{ 0xD0, 4, 9, 22, 24, 0, 0x76, F_PANEL_OPENS, F_PANEL_SHUTS, { 0, 0, 0 }, false, "Object_SlidingDoors" },
	{ 0xDE, 6, 4, 22, 64, 0, 0x74, F_PANEL_OPENS, F_PANEL_SHUTS, { 0, 0, 0 }, false, "Object_SlidingDoors" },
	{ 0xE4, 7, 3, 1, 64, 0, 0x7A, 0, 0, { 0, 0, 0 }, false, NULL },
	{ 0xE5, 6, 2, 1, 40, 180, 0x05, 0, 0, { 0, 0, 0 }, true, NULL },
	{ 0xE6, 7, 3, 1, 64, 0, 0x7A, 0, 0, { 0, 0, 0 }, false, NULL },
	{ 0xE7, 1, 5, 1, 1, 0, 0x05, 0, 0, { 0, 0, 0 }, false, NULL },                 // one where the list has him (param: how high, in twos; 1: out of the water)
};

static bool letsOut(const Arc* o, const Opening* k, int nth)
{
	int x = o->x + k->dx[nth % 3] * 256, y = o->y - (k->high ? 0 : 7) * 256, high = k->kind == 0xE7 ? o->param * 2 : k->high, who = k->who;
	if (k->near) {
		const Player* p = nearestPlayer(o);
		x = (playerX(p) + arcRandom(160) - 80) * 256;
		y = playerY(p) * 256;
		int left = (leftEdge() + 30) * 256, wide = 340 * 256;
		x = x < left ? left : x > left + wide ? left + wide : x;
	}
	if (who >= 0x72) { // (not Shredder's Revenge's: 7a and 7c from the sides)
		bool rides = who == 0x7A, fromLeft = nth & 1;
		if (rides && o->param)
			who = 0x7C;
		if (rides) {
			const Player* p = nearestPlayer(o);
			x = (leftEdge() + (fromLeft ? -30 : 430)) * 256;
			y = (playerY(p) + arcRandom(40) - 20) * 256;
		}
		return arcNew(ARC_THIRD | who, 0, x, y, 0) != NULL;
	}
	if (k->kind == 0xDC || (k->kind == 0xE7 && o->param == 1)) { // (out of the water)
		arcNew(SPLASH_AT, 0, x, y, 0);
		high = 20;
	}
	return high ? arcDropSoldier(ARC_THIRD | who, x, y, high * 256) : arcSoldier(ARC_THIRD | who, x, y, 0);
}

static void opening(Arc* o)
{
	const Opening* k = kOpenings;
	while (k->kind != (o->kind & 0xFF))
		k++;
	switch (o->st) {
	case 0:
		if (k->opens && !seen(o, 20))
			return;
		starts(o);
		o->timer = k->first;
		if (k->opens) {
			on(o, AF_SHOWN);
			arcAnim(o, k->opens);
		}
		if (k->heard)
			sound(k->heard);
		break;
	case 1:
		if (o->timer > 1) {
			o->timer--;
			break;
		}
		if (arcSoldiersIn() + actorsFighting() >= k->crowd + gWorld.players - 1 || !letsOut(o, k, o->v24))
			break;
		o->timer = k->every;
		if (++o->v24 < k->many)
			break;
		over(o);
		o->timer = 50;
		if (!k->opens)
			arcDelete(o);
		break;
	case 2:
		if (!k->shuts) {
			deleteIfGone(o);
		} else if (count(&o->timer)) {
			o->st = 3;
			arcAnim(o, k->shuts);
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// e0: a great glass tank that shakes, and bursts: one out of it, two from the sides
static void tank(Arc* o)
{
	if (!o->st) {
		if (!seen(o, 30))
			return;
		starts(o);
		on(o, AF_SHOWN);
		arcAnim(o, F_TANK_SHAKES);
		o->timer = 84;
		sound("SuperShredder_Vibe");
	} else if (o->st == 1 && count(&o->timer)) {
		arcAnim(o, F_TANK_BROKEN);
		sound("Object_GlassBreak_02");
		shake(4);
		arcDropSoldier(PLAIN_FOOT, o->x, o->y - 8 * 256, 20 * 256);
		for (int side = -1; side <= 1; side += 2)
			arcSoldier(PLAIN_FOOT, (leftEdge() + 200 + side * 178) * 256, o->y - 40 * 256, 0);
		over(o);
	} else if (o->st == 2) {
		deleteIfGone(o);
	}
}

// ed: a manhole's lid flies off; who was under it comes by himself (e7)
static void manhole(Arc* o)
{
	if (!o->st) {
		if (!seen(o, 10))
			return;
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, F_MANHOLE);
		shows(F_LID_FLIES, o->x, o->y - 256, 0);
		sound("Object_ManholeCover");
	}
	deleteIfGone(o);
}

// ---- What the places do by themselves

enum { BARREL = ARC_THIRD | 0xB0, LOG, RUBBLE, RIPPLE };

// 77, f5: barrels down the street at you, by its list (4 frames each, how far back)
static void barrel(Arc* o)
{
	if (!o->st) {
		o->st = ENTERING;
		on(o, AF_SHOWN | AF_ATTACKS | AF_HURTABLE);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 8);
		arcAnim(o, F_BARREL);
		o->vx = o->param ? 0x3C0 : -0x3C0;
	} else if (o->st >= BLOWN) {
		shows(F_RUBBLE_BREAKS, o->x, o->y, o->z);
		sound("Object_ExplodingBarrel");
		arcDelete(o);
		return;
	}
	o->x += o->vx;
	deleteIfGone(o);
}

static void barrels(Arc* o)
{
	static const struct { uint8_t at, right, row; } kList[] = { { 1, 1, 0x84 }, { 17, 1, 0x82 }, { 21, 1, 0xA6 }, { 33, 1, 0x70 }, { 37, 1, 0x94 }, { 41, 1, 0xB8 },
		                                                        { 81, 0, 0xA6 }, { 85, 0, 0x82 }, { 91, 1, 0x70 }, { 95, 1, 0x94 }, { 99, 1, 0xB8 } };
	if (!o->st)
		starts(o);
	if (++o->timer % 4)
		return;
	while (o->v24 < 11 && kList[o->v24].at <= o->timer / 4) {
		int row = (kList[o->v24].row - 0x68) * 5 / 4 + 6;
		arcNew(BARREL, !kList[o->v24].right, (leftEdge() + (kList[o->v24].right ? 440 : -40)) * 256, o->y - row * 256, 0);
		sound("Object_Barrel_Hit");
		if (++o->v24 == 11) {
			leave(o);
			return;
		}
	}
}

// 78, d4: beams through the hall, one after another, high and low
static void flyingLog(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		o->coll |= AC_SHADOW;
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 8);
		arcAnim(o, F_LOG);
		o->vx = -0x680;
	}
	o->x += o->vx;
	deleteIfGone(o);
}

static void logs(Arc* o)
{
	enum { HOW_MANY = 32, EVERY = 32 };
	static const uint8_t kHigh[] = { 6, 30, 6, 46 };
	if (!o->st) {
		starts(o);
		o->v24 = HOW_MANY;
	}
	if (o->timer-- > 0)
		return;
	o->timer = EVERY;
	const Player* p = nearestPlayer(o);
	arcNew(LOG, 0, (leftEdge() + 450) * 256, (playerY(p) + arcRandom(50) - 25) * 256, kHigh[o->v24 & 3] * 256);
	sound("FootSoldier_SpearSlice");
	if (!--o->v24)
		leave(o);
}

// 7b, e8: what comes down the lift's shaft, four rounds of it
static void rubble(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		o->coll |= AC_SHADOW;
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 8);
		arcAnim(o, F_RUBBLE);
		o->vz = -0x100;
	}
	o->vz -= 0x28;
	o->z += o->vz;
	if (o->z > 0)
		return;
	shows(F_RUBBLE_BREAKS, o->x, o->y, 0);
	if (o->serial & 1)
		sound("Object_Rubbles_01");
	arcDelete(o);
}

static void rubbleFalls(Arc* o)
{
	enum { ROUNDS = 4, EACH = 12, EVERY = 13, BETWEEN = 90 };
	if (!o->st) {
		starts(o);
		o->v24 = ROUNDS * EACH;
	}
	if (o->timer-- > 0)
		return;
	const Player* p = randomPlayer();
	if (p) {
		int x = playerX(p) + arcRandom(120) - 60, y = playerY(p) + arcRandom(50) - 25, low = gWorld.floorBase - 262, high = gWorld.floorBase - 160;
		arcNew(RUBBLE, 0, x * 256, (y < low ? low : y > high ? high : y) * 256, 230 * 256);
	}
	o->timer = --o->v24 % EACH ? EVERY : BETWEEN;
	if (o->v24 <= 0)
		leave(o);
}

// d2: the lift on its way up: the shaft's girders go by behind it
static void girders(Arc* o)
{
	enum { EVERY = 120 };
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		o->back = true;
		look(o, F_GIRDERS);
		if (o->kind != GIRDERS)
			for (int i = 1; i < 4; i++)
				arcNew(GIRDERS, 0, o->x, o->y, i * EVERY * 256);
	}
	o->z -= 0x200;
	if (o->z < -EVERY * 256)
		o->z += 4 * EVERY * 256;
	o->fresh = true; // (it's never gone)
}

// d5, e2: the Foot's sign, a wall of bare wires: they crackle, and then whoever's next to them gets it
static void shocks(Arc* o)
{
	enum { REST = 110, WARNS = 36, LASTS = 26 };
	bool sign = (o->kind & 0xFF) == 0xD5;
	switch (o->st) {
	case 0:
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 8);
		o->st = 1;
		o->timer = REST / 2;
		break;
	case 1:
		if (!seen(o, 0) || !count(&o->timer))
			break;
		o->st = 2;
		o->timer = WARNS;
		on(o, AF_SHOWN);
		arcAnim(o, sign ? F_NEON_WARNS : F_FENCE_WARNS);
		sound("Object_ControlPanel_Electric");
		break;
	case 2:
		if (!count(&o->timer))
			break;
		o->st = 3;
		o->timer = LASTS;
		on(o, AF_ATTACKS);
		off(o, AF_HAS_HIT);
		o->damage.valid = false;
		arcAnim(o, sign ? F_NEON : F_FENCE);
		sound("Shredder_Electric");
		break;
	default:
		if (!count(&o->timer))
			break;
		o->st = 1;
		o->timer = REST;
		off(o, AF_ATTACKS | AF_SHOWN);
	}
	deleteIfGone(o);
}

// fc, fd: a pizza, as in the other campaigns
static void pizza(Arc* o)
{
	on(o, AF_SHOWN);
	look(o, F_PIZZA);
	for (int i = 0; i < gWorld.scene->playerCount; i++) {
		Player* p = gWorld.scene->players[i];
		if (!playerIn(p) || playerDown(p) || abs(playerX(p) - (o->x >> 8)) > 20 || abs(playerY(p) - (o->y >> 8)) > 12 || playerZ(p) > 24)
			continue;
		p->c.hp = p->c.maxHP;
		sound("Object_Pizza");
		arcDelete(o);
		return;
	}
	deleteIfGone(o);
}

// f6: a wave over the sewer's boards, each time the water's so far
static void ripple(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, 0, 1, 1, 1, 2, 8);
		arcAnim(o, F_WATER_RING);
		o->vx = -0x240;
	}
	o->x += o->vx;
	if (o->flags & AF_HAS_HIT)
		arcDelete(o);
	else
		deleteIfGone(o);
}

static void ripples(Arc* o)
{
	o->fresh = true;
	if (gWorld.allClear || gWorld.frame % 192)
		return;
	const Player* p = nearestPlayer(o);
	arcNew(RIPPLE, 0, (leftEdge() + 430) * 256, playerY(p) * 256, 0);
}

// e3: the train comes in behind the platform, stops, lets four off and goes on
static void train(Arc* o)
{
	enum { CAR = 300, STOPS = 120, HOW_MANY = 4, DOOR = 74 };
	if (o->kind == TRAIN) { // (its second car)
		const Arc* engine = arcParent(o);
		if (!engine) {
			arcDelete(o);
			return;
		}
		on(o, AF_SHOWN);
		look(o, F_TRAIN);
		o->x = engine->x + CAR * 256;
		return;
	}
	int x = (o->x >> 8) - leftEdge();
	switch (o->st) {
	case 0:
		starts(o);
		on(o, AF_SHOWN);
		arcAnim(o, F_TRAIN);
		o->x = (leftEdge() + 620) * 256;
		arcChild(o, TRAIN, 0, CAR, 0, 0);
		sound("FootSoldier_CarRoll");
		break;
	case 1:
		o->vx = (x - STOPS) * 14 + 40;
		o->vx = o->vx > 0xA00 ? 0xA00 : o->vx;
		o->x -= o->vx;
		if (x > STOPS)
			break;
		o->st = 3;
		o->timer = 24;
		o->v24 = HOW_MANY;
		sound("Object_SlidingDoors");
		break;
	case 3:
		if (!count(&o->timer))
			break;
		o->timer = 14;
		if (!arcSoldier(PLAIN_FOOT, o->x + ((o->v24 & 1 ? DOOR : -DOOR) + (o->v24 > 2 ? CAR : 0)) * 256, o->y - 8 * 256, 0))
			break;
		if (--o->v24)
			break;
		over(o);
		o->timer = 50;
		o->vx = 0;
		break;
	default:
		if (o->timer > 0) {
			o->timer--;
			break;
		}
		o->vx += 20;
		o->x -= o->vx;
		if (x < -700)
			arcDelete(o);
	}
	if (o->flags)
		o->fresh = true;
}

// d8: a helicopter over the roof's edge: three jump out, and it's back with more once they're beaten
static void helicopter(Arc* o)
{
	enum { ROUNDS = 3, HIGH = 92, OVER = 190 };
	int x = (o->x >> 8) - leftEdge();
	o->z = (HIGH + abs(gWorld.frame % 64 - 32) / 6) * 256;
	switch (o->st) {
	case 0:
		starts(o);
		on(o, AF_SHOWN);
		arcAnim(o, F_COPTER);
		o->v24 = ROUNDS;
		o->x = (leftEdge() + 560) * 256;
		sound("Object_GroundFan");
		break;
	case 1:
		o->x -= (x - OVER) * 6 + 0x60;
		if (x > OVER)
			break;
		o->st = 3;
		o->v26 = 3;
		o->timer = 20;
		break;
	case 3:
		if (!count(&o->timer))
			break;
		o->timer = 20;
		if (arcDropSoldier(PLAIN_FOOT, o->x + (o->v26 - 2) * 26 * 256, o->y - 20 * 256, (HIGH - 12) * 256) && !--o->v26) {
			o->st = 4;
			o->v24--;
		}
		break;
	case 4: // (off, and about)
		if (x < 620)
			o->x += 0x300;
		else if (!o->v24)
			leave(o);
		else if (!arcSoldiersIn())
			o->st = 1;
		break;
	}
	if (o->flags)
		o->fresh = true;
}

// ---- Which is which

ArcThink arcLevelThink(int kind)
{
	switch (kind) {
	case LOAD: return load;
	case FLYING: return flying;
	case BEAM: return beam;
	case HOVERS: return hovers;
	case ONCE: return once;
	case TRAIN: return train;
	case GIRDERS: return girders;
	case BARREL: return barrel;
	case LOG: return flyingLog;
	case RUBBLE: return rubble;
	case RIPPLE: return ripple;
	}
	kind -= ARC_THIRD;
	switch (kind) {
	case 0x0A: case 0x0B: case 0x0C: case 0x0D: return carrier;
	case 0x0F: return roller;
	case 0x13: case 0x14: return beamPair;
	case 0x35: return threeRollers;
	case 0x40: return fugitoid;
	case 0x43: case 0x45: return ballRider;
	case 0x72: return egg;
	case 0x73: return rollingRobot;
	case 0x74: return spikedBall;
	case 0x76: return drone;
	case 0x7A: case 0x7C: return discRider;
	case 0xD2: return girders;
	case 0xD4: return logs;
	case 0xD5: case 0xE2: return shocks;
	case 0xD8: return helicopter;
	case 0xE0: return tank;
	case 0xE3: return train;
	case 0xE8: return rubbleFalls;
	case 0xED: return manhole;
	case 0xF5: return barrels;
	case 0xF6: return ripples;
	case 0xFC: case 0xFD: return pizza;
	}
	for (size_t i = 0; i < sizeof(kOpenings) / sizeof(kOpenings[0]); i++)
		if (kOpenings[i].kind == kind)
			return opening;
	return NULL;
}

// What a soldier of their own plays on Shredder's Revenge's body (NULL: a figure of ours)
const char* arcLevelSprite(const Arc* o)
{
	switch (o->anim) {
	case S_STANDS: return "Idle";
	case S_WALKS: return "Walk";
	case S_RUNS: return "Run";
	case S_HIT: return "Hitstun";
	case S_FALLS: return "KnockdownAscending";
	case S_LIES: return "Down";
	case S_ROLLS: case S_FLIPS: return "JumpSpin";
	case S_HOLDS: return "AboveholdWalk";
	case S_THROWS: return "AboveholdThrow";
	case S_AIMS: return "ArbaletWalk";
	case S_RIDES: return "Run";
	case S_SPEAR: return "SpearChargeRun";
	case S_PUNCHES: return "Attack";
	default: return NULL;
	}
}
