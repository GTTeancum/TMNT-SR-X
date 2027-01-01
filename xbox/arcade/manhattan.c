// The Manhattan Project's own objects: what its scenery does, and its bosses, as the NES game's code has them, one and a
// half times as large and as fast as there (its screen is 256 wide, this one 400). Addresses are bank:address in its ROM.
#include "manhattan.h"

// manhattan_art.py's figures
enum { SIGN_UP = 1, SIGN_FALLS, DOORWAY, HOLE, BURSTS, HARPOON, HARPOON_UP,
       SPLASH = 0x20, MINE_UP, MINE_ARMED, BLAST, SHIP_FAR, LEAPS = 0x28, DIVES, DIVER_HIT,
       DOME_OPENS = 0x30, DOME_OPEN, DOME_FIRES, BALL, GUN_SHUT, GUN_OPENS, GUN_FIRES, GUN_CLOSES, SHOT, HATCH_OPENS, HATCH_CLOSES,
       GATE_OPENS, GATE_CLOSES, BAY, SHUTTER_UP, SHUTTER_DOWN, TORN, PIPE_HELD, PIPE_LOW, PIPE_SWUNG,
       CHUCK_STANDS = 0x50, CHUCK_WALKS, CHUCK_READY, CHUCK_CHARGES, CHUCK_STOPS, CHUCK_SWINGS, CHUCK_HIT, CHUCK_FALLS, CHUCK_LIES, CHUCK_PULLS,
       ROCK_STANDS = 0x10, ROCK_WALKS, ROCK_KICKS, ROCK_FIRES, ROCK_READY, ROCK_CHARGES, ROCK_HIT, ROCK_FALLS, ROCK_LIES, ROCK_COMES };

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
		arcNew(ARC_THIRD | 0x99, 0, o->x, o->y - 16 * 256, 0);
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

// ---- Out at sea

enum { MINE = ARC_THIRD | 0x96 };
enum { DOME_BALL = ARC_THIRD | 0x9A, GUN_SHOT, THE_BAY, SHUTTER, WALL_TORN, PIPE };

int leftEdge(void) { return sceneScreenZone(gWorld.scene).x; }
static int seaX(int x) { return (leftEdge() + 8) * 256 + x * 0x180; }             // (from the NES screen's)
static int seaY(int depth) { return (gWorld.floorBase - 138 - (depth - 112) * 5 / 4) * 256; } // (its rows 112 to 191, on ours)
bool seen(const Arc* o, int margin) { return (o->x >> 8) > leftEdge() + margin && (o->x >> 8) < leftEdge() + 400 - margin; }

// 15: a soldier leaps out of the water and dives back in
static void diver(Arc* o)
{
	switch (o->st) {
	case 0:
		o->st = 1;
		on(o, AF_SHOWN | AF_HURTABLE | AF_ATTACKS);
		setHurt(o, REACT_KNOCKDOWN, 3, 1, 2, 3, 8);
		right(o, o->param);
		o->vx = isRight(o) ? 0x540 : -0x540;
		o->vz = 0x9C0;
		o->z = 9 * 256;
		arcAnim(o, LEAPS);
		arcNew(SPLASH_AT, 0, o->x, o->y, 0);
		break;
	case 1:
		moveAll(o);
		o->vz -= 0x86;
		if (o->anim == LEAPS && o->vz < 0x200)
			arcAnim(o, DIVES);
		if (o->z <= 0) {
			arcNew(SPLASH_AT, 0, o->x, o->y, 0);
			arcDelete(o);
		}
		break;
	default:
		if (!o->sub) {
			o->sub = 1;
			off(o, AF_ATTACKS | AF_HURTABLE);
			arcBeaten(o, SOLDIER_SCORE);
			o->vx = o->gotReact & 0x80 ? 0x300 : -0x300;
			o->vz = 0x500;
			arcAnim(o, DIVER_HIT);
		}
		moveAll(o);
		o->vz -= 0x86;
		if (o->z <= 0) {
			arcNew(SPLASH_AT, 0, o->x, o->y, 0);
			arcDelete(o);
		}
	}
}

// cc: a school of them. Each leap: how long until the next, which way, where and how far back (0A's four lists, from `base`)
typedef struct { uint8_t wait, right, dx, dy; } Leap;
static void divers(Arc* o)
{
	static const Leap kLeaps[] = {
		{ 16, 0, 144, 178 }, { 16, 0, 176, 190 }, { 16, 0, 208, 202 }, { 16, 0, 240, 214 }, { 16, 0, 16, 226 }, { 16, 0, 48, 238 },
		{ 64, 0, 80, 250 }, { 16, 0, 144, 250 }, { 16, 0, 176, 238 }, { 16, 0, 208, 226 }, { 16, 0, 240, 214 }, { 16, 0, 16, 202 },
		{ 16, 0, 48, 190 }, { 1, 0, 80, 178 }, { 0, 0, 0, 0 },
		{ 4, 0, 0, 214 }, { 4, 0, 32, 202 }, { 4, 0, 32, 226 }, { 4, 0, 64, 190 }, { 4, 0, 64, 238 }, { 4, 0, 96, 178 }, { 64, 0, 96, 250 },
		{ 4, 0, 0, 178 }, { 4, 0, 0, 250 }, { 4, 0, 32, 190 }, { 4, 0, 32, 238 }, { 4, 0, 64, 202 }, { 4, 0, 64, 226 }, { 64, 0, 96, 214 },
		{ 64, 0, 112, 214 }, { 1, 0, 64, 202 }, { 1, 0, 80, 214 }, { 64, 0, 64, 226 }, { 1, 0, 16, 190 }, { 1, 0, 32, 202 }, { 1, 0, 48, 214 },
		{ 1, 0, 32, 226 }, { 64, 0, 16, 238 }, { 1, 0, 224, 178 }, { 1, 0, 240, 190 }, { 1, 0, 0, 202 }, { 1, 0, 16, 214 }, { 1, 0, 0, 226 },
		{ 1, 0, 240, 238 }, { 1, 0, 224, 250 }, { 0, 0, 0, 0 },
		{ 8, 1, 160, 194 }, { 8, 0, 96, 202 }, { 8, 1, 160, 210 }, { 8, 0, 96, 218 }, { 8, 1, 160, 226 }, { 8, 0, 96, 234 }, { 8, 1, 160, 242 },
		{ 64, 0, 96, 250 }, { 4, 1, 0, 194 }, { 4, 0, 0, 202 }, { 4, 1, 0, 210 }, { 4, 0, 0, 218 }, { 4, 1, 0, 226 }, { 0, 0, 0, 0 },
		{ 4, 1, 144, 178 }, { 4, 0, 112, 194 }, { 4, 1, 144, 210 }, { 4, 0, 112, 226 }, { 4, 1, 144, 242 }, { 64, 0, 112, 0 }, { 1, 1, 144, 194 },
		{ 1, 0, 112, 194 }, { 1, 1, 144, 240 }, { 32, 0, 112, 240 }, { 1, 0, 224, 202 }, { 1, 1, 32, 202 }, { 1, 0, 224, 218 }, { 1, 1, 32, 218 },
		{ 0, 0, 0, 0 },
	};
	static const uint8_t kFirst[] = { 0, 15, 46, 60 }, kBase[] = { 240, 160, 128, 128 };
	if (!o->st) {
		starts(o);
		o->v24 = kFirst[o->param & 3];
		o->timer = 1;
	} else if (count(&o->timer)) {
		const Leap* l = &kLeaps[o->v24];
		if (!l->wait) {
			if (!arcFind(DIVER)) // (the last of them is back in the water)
				leave(o);
			return;
		}
		if (actorsOf(DIVER) >= 7) // (as many as have a body)
			return;
		arcNew(DIVER, l->right, seaX(kBase[o->param & 3] + (int8_t)l->dx), seaY(190 + (l->dy ? l->dy - 256 : 0)), 0);
		o->timer = l->wait;
		o->v24++;
	}
}

void onceOnly(Arc* o, uint32_t anim)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, anim);
	} else if (animDone(o)) {
		arcDelete(o);
	}
}
static void blast(Arc* o) { onceOnly(o, BLAST); }
static void splash(Arc* o)
{
	if (!o->st && !(o->serial & 3)) // (not each of a school's)
		sound("SuperShredder_PoisonSplash");
	onceOnly(o, SPLASH);
}

void blowsUp(Arc* o)
{
	arcNew(BLAST_AT, 0, o->x, o->y - 2 * 256, o->z);
	sound("Object_Explosion_01");
	arcDelete(o);
}

// 70: a mine comes up out of the water, hangs there and then drifts at them
static void mine(Arc* o)
{
	switch (o->st) {
	case 0:
		o->st = 1;
		on(o, AF_SHOWN);
		setHurt(o, REACT_KNOCKDOWN, 3, 1, 2, 3, 8);
		arcAnim(o, MINE_UP);
		arcNew(SPLASH_AT, 0, o->x, o->y, 0);
		o->vz = 0x19C;
		o->timer = 28;
		break;
	case 1:
		moveAll(o);
		if (!count(&o->timer))
			break;
		o->st = 2;
		o->timer = 17;
		on(o, AF_HURTABLE | AF_ATTACKS);
		arcAnim(o, MINE_ARMED);
		break;
	case 2:
		if (!count(&o->timer))
			break;
		o->st = 3;
		o->vx = (gWorld.floorBase - (o->y >> 8)) > 188 ? -0x780 : -0x600; // (the near rows are faster)
		break;
	case 3:
		o->vx -= 8;
		moveFlat(o);
		if (o->flags & AF_HAS_HIT)
			blowsUp(o);
		else
			deleteIfGone(o);
		break;
	default:
		arcBeaten(o, 0);
		blowsUp(o);
	}
}

// c8: four rounds of them, each once there are fewer than three enemies left
static void mines(Arc* o)
{
	enum { ROUND = 128, ROUNDS = 4, FEW = 3, AT = 232 };
	if (!o->st) {
		starts(o);
		o->v24 = ROUNDS;
	}
	if (!o->timer) {
		if (arcSoldiersIn() >= FEW)
			return;
		if (o->v24-- <= 0) {
			if (!arcFind(MINE))
				leave(o);
			else
				o->v24 = 0;
			return;
		}
		o->timer = ROUND;
	}
	if (o->timer-- % (o->param & 1 ? 10 : 32))
		return;
	const Player* p = nearestPlayer(o);
	int depth = gWorld.floorBase - playerY(p) + arcRandom(40) - 20;
	depth = depth < 138 ? 138 : depth > 226 ? 226 : depth;
	arcNew(MINE, 0, seaX(AT), (gWorld.floorBase - depth) * 256, 0);
}

// d7: the battleship, at last, on the horizon
static void sighted(Arc* o)
{
	if (!o->st) {
		starts(o);
		on(o, AF_SHOWN);
		look(o, SHIP_FAR);
		o->timer = 300;
	}
	if ((o->x >> 8) > leftEdge() + 310)
		o->x -= 0xC0;
	if (o->st == 1 && count(&o->timer))
		over(o);
}

// ---- On its deck

// c1's: one of its three balls: to the left and at you, straight at you, to the right and at you
static void domeBall(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 2, 3, 6);
		arcAnim(o, BALL);
		o->vx = (o->param - 1) * 0x32E;
		o->vy = o->param == 1 ? -0x480 : -0x32E;
	}
	moveFlat(o);
	if (o->flags & AF_HAS_HIT || gWorld.floorBase - (o->y >> 8) > 270)
		arcDelete(o);
	else
		deleteIfGone(o);
}

// c1: a gun dome folds up out of the upper deck and fires three ways
static void dome(Arc* o)
{
	enum { APART = 32, REST = 128 };
	static const int8_t kMuzzle[] = { -18, 0, 19 };
	switch (o->st) {
	case 0:
		if (!seen(o, 24))
			return;
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, DOME_OPENS);
		sound("Object_SlidingDoors");
		break;
	case 1:
		if (!animDone(o))
			break;
		o->st = 2;
		o->timer = 16;
		break;
	default:
		if (count(&o->timer)) {
			arcAnim(o, DOME_FIRES);
			arcNew(DOME_BALL, o->v24, o->x + kMuzzle[o->v24] * 256, o->y - 2 * 256, 14 * 256);
			sound("Object_LaserTurret_Shoot");
			o->v24 = (o->v24 + 1) % 3;
			o->timer = o->v24 ? APART : REST;
		}
	}
	if (!o->fresh)
		deleteIfGone(o);
}

static void gunShot(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 1, 3, 8);
		arcAnim(o, SHOT);
		o->vx = -0x480;
	}
	moveFlat(o);
	if (o->flags & AF_HAS_HIT)
		arcDelete(o);
	else
		deleteIfGone(o);
}

// c2: a gun under a trapdoor: up when someone is level with it on its left, four shots and down again. It can be broken then
static void deckGun(Arc* o)
{
	enum { FLUSH = 46 * 256, LEVEL = 24, LIFE = 7, SHOTS = 4, EVERY = 16, REST = 77 };
	enum { SHUT = 1, OPENS, FIRES, HIT, CLOSES };
	if (o->st == HIT) {
		if (o->life <= 0) {
			arcBeaten(o, SOLDIER_SCORE);
			blowsUp(o);
			return;
		}
		o->stun = 1;
		o->st = o->phase;
	}
	switch (o->st) {
	case 0:
		setHurt(o, 0, LIFE, 1, 0, 0, 8);
		on(o, AF_SHOWN);
		o->y += FLUSH; // (shut, it's part of the deck: whoever's on it is before it)
		arcAnim(o, GUN_SHUT);
		o->st = SHUT;
		break;
	case SHUT: {
		const Player* p = nearestPlayer(o);
		if (o->timer > 0)
			o->timer--;
		else if (seen(o, 40) && playerIn(p) && playerX(p) < (o->x >> 8) - 16 && abs(playerY(p) - ((o->y - FLUSH) >> 8)) < LEVEL) {
			o->y -= FLUSH;
			o->st = OPENS;
			arcAnim(o, GUN_OPENS);
			on(o, AF_HURTABLE);
			sound("Object_ManholeCover");
		}
		break;
	}
	case OPENS:
		if (animDone(o)) {
			o->st = FIRES;
			o->v24 = SHOTS;
			o->timer = 1;
		}
		break;
	case FIRES:
		if (!count(&o->timer))
			break;
		if (o->v24-- <= 0) {
			o->st = CLOSES;
			off(o, AF_HURTABLE);
			arcAnim(o, GUN_CLOSES);
			break;
		}
		o->timer = EVERY;
		arcAnim(o, GUN_FIRES);
		arcNew(GUN_SHOT, 0, o->x - 36 * 256, o->y, 24 * 256);
		sound("Object_LaserTurret_Shoot");
		break;
	default:
		if (animDone(o)) {
			o->st = SHUT;
			o->timer = REST;
			o->y += FLUSH;
			arcAnim(o, GUN_SHUT);
		}
	}
	o->phase = o->st;
	if (!o->fresh)
		deleteIfGone(o);
}

// d1: a red hatch lets three out, one after another
static void hatch(Arc* o)
{
	enum { FIRST = 64, EVERY = 59, CLIMB = 16, HOW_MANY = 3, CROWD = 5 };
	switch (o->st) {
	case 0:
		if (!seen(o, 20))
			return;
		for (Arc* other = arcFind(o->kind); other && other != o; other = NULL) // (one of them at a time)
			if (other->st)
				return;
		starts(o);
		o->v24 = HOW_MANY;
		o->timer = FIRST;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		o->timer = 1;
		if (arcSoldiersIn() >= CROWD)
			break;
		o->st = 3;
		o->timer = CLIMB;
		on(o, AF_SHOWN);
		arcAnim(o, HATCH_OPENS);
		sound("Object_ManholeCover");
		break;
	case 3:
		if (!count(&o->timer))
			break;
		o->timer = 1;
		if (!arcSoldier(PLAIN_FOOT, o->x, o->y - 3 * 256, 0))
			break;
		o->st = 5;
		o->timer = EVERY;
		break;
	default:
		if (--o->timer == EVERY - 20)
			arcAnim(o, HATCH_CLOSES);
		if (o->timer == EVERY - 29)
			off(o, AF_SHOWN);
		if (o->timer > 0)
			break;
		o->st = 1;
		if (!--o->v24)
			leave(o);
	}
}

// d6: one of the tower's doors: three at once
static void gate(Arc* o)
{
	switch (o->st) {
	case 0:
		if (!seen(o, 24) || gWorld.enemies > 0 || arcSoldiersIn() > 2) // (the other door's first)
			return;
		starts(o);
		on(o, AF_SHOWN);
		arcAnim(o, GATE_OPENS);
		sound("Object_SlidingDoors");
		o->timer = 12;
		o->v24 = 3;
		break;
	case 1:
		if (!count(&o->timer))
			break;
		o->timer = 4;
		if (!arcSoldier(PLAIN_FOOT, o->x + (o->v24 - 2) * 14 * 256, o->y - (4 + 5 * o->v24) * 256, 0))
			break;
		if (!count(&o->v24))
			break;
		over(o);
		o->timer = 40;
		break;
	case 2:
		if (count(&o->timer)) {
			o->st = 3;
			arcAnim(o, GATE_CLOSES);
			sound("Object_SlidingDoors");
		}
		break;
	default:
		if (animDone(o))
			arcDelete(o);
	}
}

// ---- The bosses


// Rocksteady (04:a6e4)
enum { ROCK_LIFE = 0x40, ROCK_PER_PLAYER = 0x18 };
enum { KICK, FIRE, CHARGE };
static bool weak(const Arc* o) { return o->life < ROCK_LIFE / 2; } // (he flashes from here on: a79e)

void face(Arc* o)
{
	distTo(o, o->target);
	right(o, playerX(o->target) > (o->x >> 8));
}

void roam(Arc* o, int rest)
{
	off(o, AF_ATTACKS);
	on(o, AF_HURTABLE);
	o->st = ROAMING;
	o->sub = 0;
	o->timer = rest;
}

bool letsUp(Arc* o)
{
	enum { UP_AGAIN = 30 };
	const Player* p = o->target;
	if (playerIn(p) && (playerDown(p) || p->c.state == PLAYER_STATE_GET_UP)) // (one who's out of the game isn't waited for)
		o->lets = UP_AGAIN;
	else if (o->lets > 0)
		o->lets--;
	return o->lets > 0;
}

void strike(Arc* o, int move)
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

// a8f6, a909: beaten, he falls, lies there and is gone
void goesDown(Arc* o, uint32_t falls, uint32_t lies)
{
	if (!o->sub) {
		off(o, AF_ATTACKS | AF_HURTABLE);
		arcBeaten(o, BOSS_SCORE);
		startKnock(o, o->gotReact & 0x80 ? 0x300 : -0x300, 0x400);
		right(o, !(o->gotReact & 0x80));
		o->vx = o->gotReact & 0x80 ? 0x300 : -0x300;
		o->sub = 1;
		arcAnim(o, falls);
		sound("Boss_Land");
		return;
	}
	if (o->sub == 1) {
		moveAll(o);
		slowDown(o, 8, -0x40, -0x600);
		if (!landed(o))
			return;
		o->sub = 2;
		arcAnim(o, lies);
		sound("Boss_Land");
		if (--gWorld.bosses <= 0 && gWorld.listDone) { // (level 3's first, and the sewer's, aren't the end of it)
			gWorld.allClear = true;
			if (gAudioHooks && gAudioHooks->stopMusic)
				gAudioHooks->stopMusic(1);
		}
		return;
	}
	if (!animDone(o))
		return;
	if (++o->sub & 2)
		on(o, AF_SHOWN);
	else
		off(o, AF_SHOWN);
	if (o->sub > 90)
		arcDelete(o);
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
	default:
		goesDown(o, ROCK_FALLS, ROCK_LIES);
	}
}

// ---- Groundchuck (04:a9a9)

enum { CHUCK_LIFE = 0x80, CHUCK_PER_PLAYER = 0x30 };
enum { STAMPEDE, TO_THE_PIPE, PULLS, SWINGS };
enum { ASIDE = 6 * 256, CHARGES = 3, PIPE_X = 2024, PIPE_ROW = 134 };
static bool armed(const Arc* o) { return o->v46; } // (he has the pipe)

// How he pulls himself up, paws the deck and the like: again each time it's over
static void again(Arc* o, uint32_t anim)
{
	if (o->anim == anim && !animDone(o))
		return;
	sound("Groundchuck_BullchargeAntic");
	arcAnim(o, anim);
	o->srFor = 0;
}

// The bay he comes out of: what's in it, and its shutter before him
static void bay(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, BAY);
	} else if (!arcFind(SHUTTER)) {
		arcDelete(o);
	}
}

static void shutterMoves(Arc* o)
{
	const Arc* chuck = arcParent(o);
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		arcAnim(o, SHUTTER_UP);
		sound("Object_ElevatorStop");
	} else if (o->st == 1 && (!chuck || chuck->st > ENTERING)) {
		o->st = 2;
		arcAnim(o, SHUTTER_DOWN);
		sound("Object_SlidingDoors");
	} else if (o->st == 2 && animDone(o)) {
		arcDelete(o);
	}
}

static void wallTorn(Arc* o)
{
	on(o, AF_SHOWN);
	look(o, TORN);
}

// The pipe, in his hand
static void pipe(Arc* o)
{
	const Arc* chuck = arcParent(o);
	if (!chuck || chuck->st == DOWN) {
		if (!o->st) {
			o->st = 1;
			off(o, AF_ATTACKS);
			look(o, PIPE_LOW);
			o->vx = isRight(o) ? -0x200 : 0x200;
			o->vz = 0x500;
			sound("Object_Barrel_Hit");
		}
		moveAll(o);
		o->vz -= 0x60;
		if (o->z < -30 * 256)
			arcDelete(o);
		return;
	}
	if (!o->react)
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 3, 3, 8);
	o->x = chuck->x;
	o->y = chuck->y - 256;
	right(o, isRight(chuck));
	on(o, AF_SHOWN);
	if (chuck->anim == CHUCK_SWINGS) {
		if (chuck->v47 != o->v47) { // (another swing)
			o->v47 = chuck->v47;
			o->damage.valid = false;
			arcAnim(o, PIPE_SWUNG);
		}
		on(o, AF_ATTACKS);
	} else {
		off(o, AF_ATTACKS);
		look(o, chuck->anim == CHUCK_CHARGES || chuck->anim == CHUCK_READY ? PIPE_LOW : PIPE_HELD);
	}
}

static void chuckSwings(Arc* o)
{
	o->v47++;
	o->srFor = 0;
	arcAnim(o, CHUCK_SWINGS);
	sound("FootSoldier_SpearSlice");
}

static void chuckStrikes(Arc* o)
{
	enum { PAWS = 0x60, BETWEEN = 0x20, BREATH = 0x80, SLOWEST = 0x480, FASTEST = 0x780 };
	switch (o->move) {
	case STAMPEDE: // aae3: three times across the screen, each at where someone is
		switch (o->sub) {
		case 0:
			o->sub = 1;
			o->timer = PAWS;
			o->v40 = CHARGES;
			sound("VO\\Groundchuck\\Callout");
			break;
		case 1:
			again(o, CHUCK_READY);
			if (!count(&o->timer))
				break;
			if (!playerIn(o->target))
				o->target = nearestPlayer(o);
			face(o);
			o->sub = 2;
			arcAnim(o, CHUCK_CHARGES);
			sound(o->v40 & 1 ? "Groundchuck_Charge_01" : "Groundchuck_Charge_02");
			o->react = REACT_KNOCKDOWN;
			o->dmgA = o->dmgB = 3;
			o->damage.valid = false;
			on(o, AF_ATTACKS);
			o->vx = o->distX * 8 < SLOWEST ? SLOWEST : o->distX * 8 > FASTEST ? FASTEST : o->distX * 8; // (ab4d: there in 32 frames)
			if (!isRight(o))
				o->vx = -o->vx;
			o->vy = playerY(o->target) > (o->y >> 8) ? o->distY * 8 : -o->distY * 8;
			break;
		case 2:
			moveFlat(o);
			if (!(gWorld.frame & 15))
				shake(2);
			if (!(o->coll & (isRight(o) ? AC_RIGHT : AC_LEFT)))
				break;
			off(o, AF_ATTACKS);
			right(o, !isRight(o));
			sound("Boss_ChargeImpact");
			if (--o->v40 > 0) {
				o->sub = 1;
				o->timer = BETWEEN;
			} else {
				o->sub = 3;
				o->timer = BREATH;
				arcAnim(o, CHUCK_STOPS);
				sound("Groundchuck_BullchargeEnd");
			}
			break;
		default: // abc4
			if (animDone(o))
				look(o, CHUCK_STANDS);
			if (count(&o->timer))
				roam(o, 0);
		}
		break;
	case TO_THE_PIPE: { // abf9
		int dx = PIPE_X - 30 - (o->x >> 8), dy = gWorld.floorBase - PIPE_ROW - (o->y >> 8);
		right(o, dx > 0);
		o->vx = abs(dx) < 3 ? 0 : dx > 0 ? 0x240 : -0x240;
		o->vy = abs(dy) < 3 ? 0 : dy > 0 ? 0x180 : -0x180;
		look(o, CHUCK_WALKS);
		moveFlat(o);
		if (o->vx || o->vy) {
			if (++o->sub < 240) // (something's in his way: from where he is, then)
				break;
		}
		strike(o, PULLS);
		right(o, true);
		break;
	}
	case PULLS: // ac3c
		if (!o->sub) {
			o->sub = 1;
			arcAnim(o, CHUCK_PULLS);
			sound("VO\\Groundchuck\\Grunts_Ugh");
		} else if (animDone(o)) {
			o->v46 = 1;
			sound("Object_SteamPipe");
			sound("Object_WallBreak");
			shake(5);
			arcNew(WALL_TORN, 0, (PIPE_X + 10) * 256, (gWorld.floorBase - 108) * 256, 0);
			arcChild(o, PIPE, 0, 0, 0, 0);
			sound("VO\\Groundchuck\\Laugh");
			roam(o, 0x10);
		}
		break;
	default: // ad07: the one way and the other
		if (!o->sub) {
			o->sub = 1;
			chuckSwings(o);
		} else if (animDone(o)) {
			if (o->sub++ == 1) {
				right(o, !isRight(o));
				chuckSwings(o);
			} else {
				roam(o, 0x20);
			}
		}
	}
}

// aa85, ac8f: after someone. From the screen's edge, and every 64 frames (256 with the pipe) or mad from a blow, he charges;
// with the pipe he swings it at who's near or leaps at him
static void chuckRoams(Arc* o)
{
	enum { EDGE_IN = 36, NEAR = 78, LEVEL = 34, LEAP = 126, BESIDE = 40 };
	if (!gWorld.players) {
		look(o, CHUCK_STANDS);
		return;
	}
	if (!o->target || !playerIn(o->target) || !(o->v24 & 31))
		o->target = nearestPlayer(o);
	face(o);
	if (o->timer > 0)
		o->timer--;
	if (!armed(o) && o->life < o->v26 * 3 / 4) {
		strike(o, TO_THE_PIPE);
		return;
	}
	int x = (o->x >> 8) - leftEdge();
	if (armed(o) && ((!o->timer && o->distX < NEAR) || (playerZ(o->target) > 0 && o->distX < LEAP)) && o->distY < LEVEL) {
		strike(o, SWINGS);
		return;
	}
	if (!(o->v24 & (armed(o) ? 0xFF : 0x3F)) || o->v31 || x < EDGE_IN || x > 400 - EDGE_IN) {
		o->v31 = 0;
		strike(o, STAMPEDE);
		return;
	}
	o->vx = o->distX <= BESIDE ? 0 : isRight(o) ? 0x180 : -0x180;
	o->vy = o->distY < 3 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x100 : -0x100;
	look(o, o->vx || o->vy ? CHUCK_WALKS : CHUCK_STANDS);
	moveFlat(o);
}

static void groundchuck(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	switch (o->st) {
	case 0: // a9c5, aa06: behind the shutter
		o->st = ENTERING;
		o->boss = true;
		on(o, AF_SHOWN);
		gWorld.bosses++;
		o->v26 = CHUCK_LIFE + CHUCK_PER_PLAYER * (gWorld.players > 1 ? gWorld.players - 1 : 0);
		setHurt(o, 0, o->v26, 1, 0, 0, 8);
		arcNew(THE_BAY, 0, o->x - ASIDE, (gWorld.floorBase - 108) * 256, 0);
		arcChild(o, SHUTTER, 0, -ASIDE / 256, -6, 0);
		o->timer = 156;
		arcAnim(o, CHUCK_STANDS);
		break;
	case ENTERING: // aa53: out onto the deck
		if (!count(&o->timer)) {
			o->y += o->sub ? -0x60 : 0;
			break;
		}
		if (!o->sub) {
			o->sub = 1;
			o->timer = 160;
			arcAnim(o, CHUCK_WALKS);
			break;
		}
		o->v24 = 1;
		roam(o, 0x10);
		break;
	case ROAMING:
		o->v44 = 0;
		chuckRoams(o);
		break;
	case STRIKING:
		chuckStrikes(o);
		o->v44 = o->sub; // (a blow clears it)
		break;
	case BLOWN:
		if (o->life <= 0) {
			o->st = DOWN;
			o->sub = 0;
			sound("VO\\Groundchuck\\KO");
			break;
		}
		o->stun = 1; // (here every blow counts)
		if (!o->sub) {
			if (o->v44 && o->move != SWINGS && !(o->move == STAMPEDE && o->v44 == 3)) { // (he doesn't stop for it)
				o->st = STRIKING;
				o->sub = o->v44;
				break;
			}
			if (arcRandom(256) & 0x8F & o->v24) // 05:d2e1
				o->v31 = 1;
			off(o, AF_ATTACKS);
			o->v44 = 0;
			o->sub = 1;
			arcAnim(o, CHUCK_HIT);
			sound("VO\\Groundchuck\\Grunts_Hurt");
			o->srFor = 0;
		} else if (animDone(o)) {
			roam(o, 0);
		}
		break;
	default:
		goesDown(o, CHUCK_FALLS, CHUCK_LIES);
	}
}

static const char* chuckSprite(const Arc* o)
{
	switch (o->anim) {
	case CHUCK_WALKS: return "Walk";
	case CHUCK_READY: return "BullChargeAntic";
	case CHUCK_CHARGES: return "BullChargeRun";
	case CHUCK_STOPS: return "BullChargeEnd";
	case CHUCK_SWINGS: return "BullChargeEnd";
	case CHUCK_PULLS: return "RocketHornAntic";
	case CHUCK_HIT: return "Hitstun";
	case CHUCK_FALLS: return "Fall";
	case CHUCK_LIES: return "Ko";
	default: return "Idle";
	}
}

// ---- Which is which

ArcThink arcThirdThink(int kind)
{
	switch (kind - ARC_THIRD) {
	case 0x81: return rocksteady;
	case 0x82: return groundchuck;
	case 0x99: return burst;
	case 0x91: return harpoon;
	case 0x94: return diver;
	case 0x96: return mine;
	case 0x97: return blast;
	case 0x98: return splash;
	case 0x9A: return domeBall;
	case 0x9B: return gunShot;
	case 0x9C: return bay;
	case 0x9D: return shutterMoves;
	case 0x9E: return wallTorn;
	case 0x9F: return pipe;
	case 0xC0: return signBoard;
	case 0xC1: return dome;
	case 0xC2: return deckGun;
	case 0xC3: return posts;
	case 0xC5: return door;
	case 0xC6: return planks;
	case 0xC8: return mines;
	case 0xCC: return divers;
	case 0xD1: return hatch;
	case 0xD6: return gate;
	case 0xD7: return sighted;
	}
	ArcThink think = arcLaterBossThink(kind);
	return think ? think : arcLevelThink(kind);
}

bool arcThirdBoss(int kind) { return kind >= (ARC_THIRD | 0x81) && kind <= (ARC_THIRD | 0x8E); }

// Whose body of Shredder's Revenge's it has: a boss his own, every soldier with a way of his own the same
int arcThirdBody(int kind) { return arcThirdBoss(kind) ? kind : DIVER; }

const char* arcThirdSprite(const Arc* o)
{
	if (o->kind == DIVER)
		return o->anim == LEAPS ? "JumpSpin" : o->anim == DIVES ? "JumpFall" : "KnockdownAscending";
	if (o->kind == (ARC_THIRD | 0x82))
		return chuckSprite(o);
	if (o->kind != (ARC_THIRD | 0x81))
		return arcThirdBoss(o->kind) ? arcLaterBossSprite(o) : arcLevelSprite(o);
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
