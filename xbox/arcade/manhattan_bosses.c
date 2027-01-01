// The Manhattan Project's bosses from level 3 on, as the NES game's code has them (bank:address), one and a half times as large and
// as fast. A boss goes after someone, and by a count of his own frames (v24), who's near him and how mad the last blow has made
// him (v31) does one of his tricks; their looks are Shredder's Revenge's, in the NES game's colours.
#include "manhattan.h"

enum { M0 = B_MOVES, M1, M2, M3, M4, M5, M6, M7 };
enum { SLASH = 3, BEBOP, DIRTBAG, JAW_FOOT, LEATHERHEAD, RAHZAR, SHREDDER, TOKKA, KRANG, SUPER_SHREDDER, BEFORE /* Shredder, before he drinks it */, JAW_FOOT_2, TRUNK = 14 };
enum { LIFE_EACH = 0x30 };              // for each player more

static int who(const Arc* o)
{
	int k = o->kind & 15;
	return k == JAW_FOOT_2 ? JAW_FOOT : k == KRANG && o->param ? TRUNK : k;
}
static uint32_t key(const Arc* o, int n) { return BOSS_KEYS + 16 * (uint32_t)(who(o) - 3) + (uint32_t)n; }
static void plays(Arc* o, int n) { arcAnim(o, key(o, n)); o->srFor = 0; }
static void keeps(Arc* o, int n) { look(o, key(o, n)); }

static void enters(Arc* o, int life)
{
	o->st = ENTERING;
	o->sub = 0;
	o->boss = true;
	on(o, AF_SHOWN);
	gWorld.bosses++;
	o->v26 = life + LIFE_EACH * (gWorld.players > 1 ? gWorld.players - 1 : 0);
	setHurt(o, 0, o->v26, 1, 0, 0, 8);
	o->target = nearestPlayer(o);
	plays(o, B_STANDS);
}

// From here on his blows land
static void hits(Arc* o, int react, int hard)
{
	o->react = (uint8_t)react;
	o->dmgA = o->dmgB = hard;
	o->damage.valid = false;
	off(o, AF_HAS_HIT);
	on(o, AF_ATTACKS);
}

static void seeks(Arc* o)
{
	if (!o->target || !playerIn(o->target) || !(o->v24 & 31))
		o->target = nearestPlayer(o);
	face(o);
	if (o->timer > 0)
		o->timer--;
}

static void follows(Arc* o, int beside, int speed)
{
	o->vx = o->distX <= beside ? 0 : isRight(o) ? speed : -speed;
	o->vy = o->distY < 3 ? 0 : playerY(o->target) > (o->y >> 8) ? speed * 3 / 4 : -speed * 3 / 4;
	keeps(o, o->vx || o->vy ? B_WALKS : B_STANDS);
	moveFlat(o);
}

// A leap to there, over so many frames; true as he comes down
static void leaps(Arc* o, int x, int y, int frames)
{
	o->vx = (x - (o->x >> 8)) * 256 / frames;
	o->vy = (y - (o->y >> 8)) * 256 / frames;
	o->v41 = 0x50;
	o->vz = o->v41 * frames / 2;
}
static bool lands(Arc* o)
{
	moveAll(o);
	o->vz -= o->v41;
	if (o->z > 0 || o->vz > 0)
		return false;
	o->z = o->vz = 0;
	return true;
}
static int across(const Arc* o) { return leftEdge() + ((o->x >> 8) - leftEdge() > 200 ? 60 : 340); } // (the other side of the screen)
static bool atEdge(const Arc* o) { return o->coll & (isRight(o) ? AC_RIGHT : AC_LEFT); }

typedef void (*Part)(Arc* o);
// What's the same for all: going about, a trick, a blow taken, the end. steady: a blow doesn't stop him in the trick he's at
static void fights(Arc* o, Part roams, Part strikes, bool steady, const char* hurt, const char* ko)
{
	switch (o->st) {
	case ROAMING:
		o->v44 = 0;
		if (gWorld.players && letsUp(o)) { // (ahead of whatever he'd start, by the clock or not)
			seeks(o);
			keeps(o, B_STANDS);
		} else if (gWorld.players)
			roams(o);
		else
			keeps(o, B_STANDS);
		break;
	case STRIKING:
		strikes(o);
		o->v44 = o->sub; // (a blow clears it)
		break;
	case BLOWN:
		if (o->life <= 0) {
			o->st = DOWN;
			o->sub = 0;
			sound(ko);
			break;
		}
		o->stun = 1; // (here every blow counts)
		if (!o->sub) {
			if (o->v44 && (steady || o->z > 0)) {
				o->st = STRIKING;
				o->sub = (uint8_t)o->v44;
				o->flash = 1;
				break;
			}
			if (arcRandom(256) & 0x8F & o->v24) // 05:d2e1
				o->v31 = 1;
			off(o, AF_ATTACKS);
			o->v44 = 0;
			o->sub = 1;
			plays(o, B_HIT);
			if (!(o->life & 3))
				sound(hurt);
		} else if (animDone(o)) {
			roam(o, 0);
		}
		break;
	case DOWN:
		goesDown(o, key(o, B_FALLS), key(o, B_LIES));
		break;
	}
}

// ---- What they come with: a part that plays once before its boss, and hits

static void part(Arc* o)
{
	const Arc* boss = arcParent(o);
	if (!boss || boss->st != STRIKING) {
		arcDelete(o);
		return;
	}
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 3, 3, 10);
		arcAnim(o, (uint32_t)o->v40);
	} else if (animDone(o)) {
		arcDelete(o);
	}
}

// The monster truck Slash comes on, Dirtbag's mine cart: on through the screen, over whoever's in the way
static void truck(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN | AF_ATTACKS);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 3, 3, 14);
		arcAnim(o, F_TRUCK);
		o->vx = -0x3C0;
		sound("FootSoldier_CarRam");
	}
	o->x += o->vx;
	o->fresh = o->x >> 8 > leftEdge() - 200; // (there until all of it is off)
	deleteIfGone(o);
}

static void cart(Arc* o)
{
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		setHurt(o, REACT_KNOCKDOWN, 1, 1, 3, 3, 10);
	}
	look(o, o->vx ? F_CART_ROLLS : F_CART); // (its boss moves it)
	o->flags = o->vx ? o->flags | AF_ATTACKS : o->flags & ~AF_ATTACKS;
	o->fresh = true;
}

// ---- 3: Slash (04:ae44)

enum { SPINS = 1, SLASHES, LEAPS_OVER };
static void slashRoams(Arc* o)
{
	seeks(o);
	if (!(o->v24 & 0x7F))
		strike(o, SPINS);
	else if ((!o->timer || o->v31) && o->distX < 54 && o->distY < 16)
		strike(o, SLASHES);
	else if ((o->v24 & 0x7F) == 0x50)
		strike(o, LEAPS_OVER);
	else
		follows(o, 36, 0x180);
	if (o->st == STRIKING)
		o->v31 = 0;
}

static void slashStrikes(Arc* o)
{
	switch (o->move) {
	case SPINS:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			sound("Slash_ShellDefense");
		} else if (o->sub == 1 && animDone(o)) {
			o->sub = 2;
			o->timer = 80 + arcRandom(64);
			o->vx = isRight(o) ? 0x480 : -0x480;
			o->vy = playerY(o->target) > (o->y >> 8) ? 0x280 : -0x280;
			plays(o, M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Slash_SpinningStrike");
			o->v40 = 0;
		} else if (o->sub == 2) {
			if (o->coll & AC_LEFT)
				o->vx = abs(o->vx);
			if (o->coll & AC_RIGHT)
				o->vx = -abs(o->vx);
			if (o->y == o->v40) // (the floor's end threw him back)
				o->vy = -o->vy;
			o->v40 = o->y;
			moveFlat(o);
			if (o->flags & AF_HAS_HIT && !(gWorld.frame & 31)) {
				o->damage.valid = false;
				off(o, AF_HAS_HIT);
			}
			if (count(&o->timer)) {
				o->sub = 3;
				off(o, AF_ATTACKS);
				plays(o, M2);
			}
		} else if (o->sub == 3 && animDone(o)) {
			roam(o, 20);
		}
		break;
	case SLASHES:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M3);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Slash_SwordsBeingDrawn");
		} else if (animDone(o)) {
			roam(o, 30);
		}
		break;
	default:
		if (!o->sub) {
			o->sub = 1;
			right(o, across(o) > (o->x >> 8));
			leaps(o, across(o), playerY(o->target), 42);
			plays(o, M4);
			hits(o, REACT_KNOCKDOWN, 3);
		} else if (o->sub == 1 && lands(o)) {
			o->sub = 2;
			off(o, AF_ATTACKS);
			sound("Slash_Land");
			plays(o, M5);
		} else if (o->sub == 2 && animDone(o)) {
			roam(o, 16);
		}
	}
}

static void slash(Arc* o)
{
	enum { ROOF = 104, OFF_AT = 130 };
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0x40);
		o->v40 = o->y;
		o->x = (leftEdge() + 540) * 256;
		o->z = ROOF * 256;
		arcNew(TRUCK, 0, o->x, o->y, 0);
		plays(o, M4);
		sound("VO\\Slash\\Callout");
	} else if (o->st == ENTERING) {
		if (!o->sub) { // (on its roof)
			o->x -= 0x3C0;
			if ((o->x >> 8) - leftEdge() > OFF_AT)
				return;
			o->sub = 1;
			right(o, true);
			leaps(o, leftEdge() + 190, o->y >> 8, 30);
		} else if (o->sub == 1 && lands(o)) {
			o->sub = 2;
			shake(4);
			sound("Slash_Land");
			plays(o, M5);
		} else if (o->sub == 2 && animDone(o)) {
			o->v24 = 1;
			roam(o, 40);
		}
	} else {
		fights(o, slashRoams, slashStrikes, o->move == SPINS, "VO\\Slash\\Groan", "VO\\Slash\\KO");
	}
}

// ---- 4: Bebop (04:b1df)

enum { CHAIN = 1, BUTTS };
static void bebopRoams(Arc* o)
{
	seeks(o);
	if (!(o->v24 & 0x7F))
		strike(o, CHAIN);
	else if ((!o->timer && !(o->v24 & 3) && o->distX < 42 && o->distY < 16) || (o->v31 && o->distX < 110 && o->distY < 20))
		strike(o, BUTTS);
	else
		follows(o, 32, 0x180);
}

static void bebopStrikes(Arc* o)
{
	if (o->move == CHAIN) {
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			sound("FootSoldier_BallChain_01");
			Arc* c = arcChild(o, PART, 0, -20, -1, 44);
			if (c)
				c->v40 = F_CHAIN;
		} else if (animDone(o)) {
			roam(o, 10);
		}
		return;
	}
	if (!o->sub) {
		o->v31 = 0;
		o->sub = 1;
		plays(o, M1);
		hits(o, REACT_KNOCKDOWN, 3);
		sound("Bebop_ChargeAntic");
	} else if (o->sub == 1) {
		o->x += isRight(o) ? 0x280 : -0x280;
		if (animDone(o)) {
			o->sub = 2;
			o->timer = 40;
			off(o, AF_ATTACKS);
			plays(o, B_STANDS);
		}
	} else if (count(&o->timer)) {
		roam(o, 0);
	}
}

static void bebop(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0xA0);
		o->x = (leftEdge() + 440) * 256;
		plays(o, B_WALKS);
		sound("VO\\Bebop\\CalloutA");
	} else if (o->st == ENTERING) {
		o->x -= 0x180;
		if ((o->x >> 8) - leftEdge() < 300) {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, bebopRoams, bebopStrikes, false, "VO\\Bebop\\Surprised_01", "VO\\Bebop\\KO_01");
	}
}

// ---- 5: Dirtbag (05:d305)

enum { DIGS = 1, LUNGES };
static void dirtbagRoams(Arc* o)
{
	seeks(o);
	bool high = playerZ(o->target) > 20 && o->distX < 110;
	if (o->v31 || (high && !(o->v24 & 15)) || (o->v46 >= 12 && !o->timer)) {
		o->v31 = o->v46 = 0;
		strike(o, LUNGES);
	} else if (!o->timer && o->distY < 12) {
		o->v46 += 3;
		strike(o, DIGS);
	} else {
		follows(o, 90, 0x180);
	}
}

static void dirtbagStrikes(Arc* o)
{
	enum { ROCKS = 5, EVERY = 8, LUNGE = 32, OUT_OF_BREATH = 80 };
	if (o->move == DIGS) { // (stones out of the ground before him)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 28;
			o->v40 = ROCKS;
			plays(o, M0);
			sound("Dirtbag_DigPoke");
		} else if (o->sub == 1 && count(&o->timer)) {
			if (!o->v40--) {
				roam(o, 50);
				return;
			}
			o->timer = EVERY;
			throws(o, SHOT_ROCK, 40, 12, 0x500, (o->v40 - 2) * 0x30, 0x1C0 + 0x60 * (o->v40 & 1));
			sound("Dirtbag_Dig_01");
		}
		return;
	}
	if (!o->sub) {
		o->sub = 1;
		o->v40 = 3;
		o->timer = 1;
	}
	if (o->sub == 1) {
		if (count(&o->timer)) {
			if (!o->v40--) {
				o->sub = 2;
				o->timer = OUT_OF_BREATH;
				off(o, AF_ATTACKS);
				plays(o, M2);
				return;
			}
			face(o);
			o->timer = LUNGE;
			o->vx = isRight(o) ? 0x480 : -0x480;
			o->vy = o->distY < 6 ? 0 : playerY(o->target) > (o->y >> 8) ? 0xC0 : -0xC0;
			plays(o, M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Dirtbag_Shovelslap");
		}
		if (o->timer > 10)
			moveFlat(o);
	} else if (count(&o->timer)) {
		roam(o, 10);
	}
}

static void dirtbag(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0xA0);
		o->x = (leftEdge() + 470) * 256;
		o->z = 18 * 256;
		plays(o, M3);
		Arc* c = arcChild(o, CART, 0, 0, -1, 0);
		if (c)
			c->z = 0;
		o->vx = -0x700;
		sound("FootSoldier_CarRoll_02");
	} else if (o->st == ENTERING) {
		Arc* c = arcFind(CART);
		if (o->sub < 2) { // (once across, and back)
			o->x += o->vx;
			if (c) {
				c->x = o->x;
				c->vx = o->vx;
				right(c, o->vx > 0);
			}
			right(o, o->vx > 0);
			int x = (o->x >> 8) - leftEdge();
			if (!o->sub) {
				o->vx += o->vx < -0x380 ? 4 : 0;
				if (x < -90) {
					o->sub = 1;
					o->vx = 0x2A0;
				}
			} else if (x > 130) {
				o->sub = 2;
				if (c)
					c->vx = 0;
				leaps(o, leftEdge() + 210, gWorld.floorBase - 190, 34);
				plays(o, M4);
				sound("VO\\Dirtbag\\Callout");
			}
		} else if (lands(o)) {
			o->v24 = 1;
			sound("Boss_Land");
			roam(o, 30);
		}
	} else {
		fights(o, dirtbagRoams, dirtbagStrikes, false, "VO\\Dirtbag\\Grunt", "VO\\Dirtbag\\KO");
	}
}

// ---- 6: Mother Mouser (05:d682), a Foot Soldier in a machine with a Mouser's jaws

enum { LAYS = 1, FIRES, DASHES };
static void jaws(Arc* o)
{
	const Arc* by = arcParent(o);
	if (!by || by->st == DOWN) {
		arcDelete(o);
		return;
	}
	o->x = by->x;
	o->y = by->y - 256;
	o->z = by->z;
	o->flags = (o->flags & ~AF_SHOWN) | (by->flags & AF_SHOWN);
	right(o, isRight(by));
	look(o, by->st == STRIKING && (by->move != FIRES || by->sub == 2) ? F_JAWS_OPEN : F_JAWS);
}

static void jawRoams(Arc* o)
{
	seeks(o);
	if (!o->timer && o->distY < 21)
		strike(o, o->v31 || o->distX < 70 ? DASHES : ++o->v46 % 3 == 0 && arcSoldiersIn() < 3 ? LAYS : o->v46 & 1 ? FIRES : DASHES);
	else
		follows(o, 80, 0x180);
}

static void jawStrikes(Arc* o)
{
	if (!o->sub) {
		o->sub = 1;
		o->v31 = 0;
		o->timer = o->move == FIRES ? 18 : o->move == LAYS ? 24 : 14;
		plays(o, M0);
		sound("Mouser_ChargeAntic");
	} else if (o->sub == 1 && count(&o->timer)) {
		o->sub = 2;
		o->timer = o->move == DASHES ? 32 : 18;
		if (o->move == FIRES) {
			throws(o, SHOT_BULLET, 46, 34, 0x500, 0, 0);
			sound("Object_LaserTurret_Shoot");
		} else if (o->move == LAYS) {
			arcSoldier(MOUSER, o->x + (isRight(o) ? 40 : -40) * 256, o->y, 0);
			sound("MouserModel3_Land");
		} else {
			hits(o, REACT_KNOCKDOWN, 3);
			plays(o, M1);
		}
	} else if (o->sub == 2) {
		if (o->move == DASHES)
			o->x += isRight(o) ? 0x480 : -0x480;
		if (count(&o->timer))
			roam(o, 48);
	}
}

static void jawFoot(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) { // (through the wall)
		enters(o, 0x50);
		arcChild(o, JAWS, 0, 0, -1, 0);
		shows(F_RUBBLE_BREAKS, o->x, o->y, 40 * 256);
		shows(F_SMOKE, o->x, o->y, 20 * 256);
		sound("Object_BrickFall");
		shake(6);
		leaps(o, (o->x >> 8), (o->y >> 8) - 40, 30);
		plays(o, M1);
	} else if (o->st == ENTERING) {
		if (!o->sub && lands(o)) {
			o->sub = 1;
			o->timer = 24;
			shake(4);
			sound("MouserModel3_Land");
			plays(o, B_STANDS);
		} else if (o->sub && count(&o->timer)) {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		if (o->st == DOWN && !(gWorld.frame & 7) && o->sub < 20) {
			arcNew(BLAST_AT, 0, o->x + (arcRandom(60) - 30) * 256, o->y - 2 * 256, arcRandom(50) * 256);
			sound("Object_Explosion_02");
		}
		fights(o, jawRoams, jawStrikes, false, "Mouser_Explosion", "Object_Explosion_01");
	}
}

// ---- 7: Leatherhead (05:db1b)

enum { BITES = 1, RUNS, BACKS, HOLDS };
static void leatherRoams(Arc* o)
{
	seeks(o);
	if (!o->v24)
		strike(o, HOLDS);
	else if (!o->timer && o->distX < 34 && o->distY < 14)
		strike(o, BITES);
	else if (!o->timer && o->distX < 120 && o->distY < 20)
		strike(o, RUNS);
	else if (!o->timer && o->life < o->v26 / 3)
		strike(o, BACKS);
	else
		follows(o, 28, 0x180);
}

static void leatherStrikes(Arc* o)
{
	switch (o->move) {
	case BITES:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("VO\\Leatherhead\\Grunt_ALT1");
		} else if (animDone(o)) {
			roam(o, 34);
		}
		break;
	case RUNS:
		if (!o->sub) {
			o->sub = 1;
			o->timer = 16;
			plays(o, M2);
		}
		o->x += isRight(o) ? 0x300 : -0x300;
		if (count(&o->timer))
			strike(o, BITES);
		break;
	case BACKS: // (and a fan of five)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 30;
			plays(o, M3);
		} else if (o->sub == 1) {
			o->x += isRight(o) ? -0x480 : 0x480;
			if (count(&o->timer)) {
				o->sub = 2;
				o->timer = 20;
				plays(o, M4);
			}
		} else if (--o->timer == 8) {
			for (int i = -2; i <= 2; i++)
				throws(o, SHOT_PELLET, 30, 40, 0x4C0, i * 0x90, 0);
			sound("Object_LaserTurret_Shoot");
		} else if (o->timer <= 0) {
			roam(o, 40);
		}
		break;
	default: // (off to the edge, after someone, and hold of him: a blow each ten frames, then away with him)
		if (!o->sub) {
			o->sub = 1;
			right(o, (o->x >> 8) - leftEdge() > 200);
			plays(o, M2);
			sound("VO\\Leatherhead\\Laugh");
		} else if (o->sub == 1) {
			o->x += isRight(o) ? 0x480 : -0x480;
			if (atEdge(o)) {
				o->sub = 2;
				o->timer = 60;
				plays(o, M2);
			}
		} else if (o->sub == 2) {
			face(o);
			o->x += o->distX < 24 ? 0 : isRight(o) ? 0x480 : -0x480;
			o->y += o->distY < 4 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x300 : -0x300;
			if (o->distX < 30 && o->distY < 10 && playerZ(o->target) < 20) {
				o->sub = 3;
				o->timer = 10;
				o->v40 = 5;
				plays(o, M5);
				hits(o, 0, 1);
			} else if (count(&o->timer)) {
				roam(o, 10);
			}
		} else if (count(&o->timer)) {
			o->timer = 10;
			if (--o->v40 > 0) {
				hits(o, 0, 1);
			} else if (!o->v40) {
				plays(o, M1);
				hits(o, REACT_KNOCKDOWN, 3);
				o->timer = 27;
			} else {
				roam(o, 40);
			}
		}
	}
}

static void leatherhead(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) { // (only his head over the water)
		enters(o, 0xC0);
		off(o, AF_HURTABLE);
		o->v40 = o->y;
		o->x = (leftEdge() + 430) * 256;
		o->y = (gWorld.floorBase - 259) * 256;
		plays(o, M0);
		sound("VO\\Leatherhead\\Callout");
	} else if (o->st == ENTERING) {
		int x = (o->x >> 8) - leftEdge();
		if (!o->sub) {
			o->x -= 0x280;
			if (x < -40) {
				o->sub = 1;
				right(o, true);
				o->y = (gWorld.floorBase - 146) * 256;
			}
		} else if (o->sub == 1) {
			o->x += 0x280;
			if (x > 240) {
				o->sub = 2;
				arcNew(SPLASH_AT, 0, o->x, o->y, 0);
				sound("SuperShredder_PoisonSplash");
				leaps(o, o->x >> 8, gWorld.floorBase - 200, 40);
				plays(o, M6);
			}
		} else if (lands(o)) {
			shake(4);
			sound("Boss_Land");
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, leatherRoams, leatherStrikes, o->move == HOLDS, "VO\\Leatherhead\\Grunt", "VO\\Leatherhead\\KO");
	}
}

// ---- 8: Rahzar (04:b8b5)

enum { BREATHES = 1, CLAWS, CHASES };
static void rahzarRoams(Arc* o)
{
	seeks(o);
	if (!(o->v24 & 0x7F))
		strike(o, BREATHES);
	else if ((!o->timer && o->distX < 48 && o->distY < 14) || (o->v31 && o->distX < 80))
		strike(o, CLAWS);
	else if ((o->v24 & 0x7F) == 0x40)
		strike(o, CHASES);
	else
		follows(o, 34, 0x180);
}

static void rahzarStrikes(Arc* o)
{
	switch (o->move) {
	case CLAWS:
		if (!o->sub) {
			o->sub = 1;
			o->v31 = 0;
			plays(o, M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("VO\\Rahzar\\Growl");
		} else if (animDone(o)) {
			roam(o, 30);
		}
		break;
	case CHASES:
		if (!o->sub) {
			o->sub = 1;
			o->v40 = 60;
		}
		face(o);
		follows(o, 24, 0x2A0);
		if ((o->distX < 34 && o->distY < 12) || count(&o->v40))
			strike(o, CLAWS);
		break;
	default: // (to the edge; from there three, up, level and down)
		if (!o->sub) {
			o->sub = 1;
			right(o, (o->x >> 8) - leftEdge() > 200);
			plays(o, M2);
		} else if (o->sub == 1) {
			o->x += isRight(o) ? 0x300 : -0x300;
			if (atEdge(o)) {
				right(o, !isRight(o));
				o->sub = 2;
				o->v40 = 3;
				o->timer = 20;
				plays(o, M0);
			}
		} else if (count(&o->timer)) {
			if (!o->v40--) {
				roam(o, 20);
				break;
			}
			o->timer = 26;
			plays(o, M0);
			throws(o, SHOT_FROST, 44, 30, 0x480, (1 - o->v40) * 0x100, 0);
			sound("Rahzar_Gas");
		}
	}
}

static void rahzar(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0xC0);
		shows(F_RUBBLE_BREAKS, o->x, o->y, 40 * 256);
		shows(F_SMOKE, o->x, o->y, 20 * 256);
		sound("Object_WallBreak");
		sound("Tokka_Rahzar_Appear");
		shake(6);
		o->timer = 50;
		plays(o, B_WALKS);
	} else if (o->st == ENTERING) {
		o->y -= 0x80;
		if (count(&o->timer)) {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, rahzarRoams, rahzarStrikes, false, "VO\\Rahzar\\Growl", "VO\\Rahzar\\KO");
	}
}

// ---- 9: Shredder (04:bc4c)

enum { CUTS = 1, CUTS_TWICE, TAKES_HOLD, LEAPS_FAR, RUNS_ACROSS };
static void shredderRoams(Arc* o)
{
	seeks(o);
	int beat = o->v24 & 0x7F;
	bool near = o->distX < 45 && o->distY < 12; // (30 by 8 there)
	if (!(o->v24 & 0x3F) && near)
		strike(o, TAKES_HOLD);
	else if ((!o->timer || o->v31) && near)
		strike(o, ++o->v46 & 1 ? CUTS : CUTS_TWICE);
	else if (beat == 0x60 && o->distX > 90)
		strike(o, LEAPS_FAR);
	else if (beat == 0x20 && o->distX > 90)
		strike(o, RUNS_ACROSS);
	else
		follows(o, 36, 0x1C0);
	if (o->st == STRIKING)
		o->v31 = 0;
}

static void shredderStrikes(Arc* o)
{
	switch (o->move) {
	case CUTS: case CUTS_TWICE:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			hits(o, o->move == CUTS ? REACT_KNOCKDOWN : 0, 3);
			sound("Shredder_Attack1");
		} else if (animDone(o)) {
			if (o->move == CUTS || o->sub == 2) {
				roam(o, 26);
				break;
			}
			o->sub = 2;
			plays(o, M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Shredder_Attack2");
		}
		break;
	case TAKES_HOLD: // (three light ones that don't let him go, and away with him)
		if (!o->sub) {
			o->sub = 1;
			o->v40 = 3;
			o->timer = 8;
			plays(o, M2);
			hits(o, 0, 2);
			sound("Shredder_Attack3");
		} else if (count(&o->timer)) {
			o->timer = 10;
			if (--o->v40 > 0) {
				hits(o, 0, 1);
			} else if (!o->v40) {
				plays(o, M1);
				hits(o, REACT_KNOCKDOWN, 3);
				o->timer = 22;
			} else {
				roam(o, 30);
			}
		}
		break;
	case LEAPS_FAR:
		if (!o->sub) {
			o->sub = 1;
			right(o, across(o) > (o->x >> 8));
			leaps(o, across(o), playerY(o->target), 40);
			plays(o, M3);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("VO\\Shredder\\Callout");
		} else if (lands(o)) {
			sound("Boss_Land");
			roam(o, 14);
		}
		break;
	default:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M4);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Shredder_Attack3");
		} else if (o->sub == 1) {
			o->x += isRight(o) ? 0x780 : -0x780;
			if (atEdge(o)) {
				right(o, !isRight(o));
				o->sub = 2;
				plays(o, M1);
				hits(o, REACT_KNOCKDOWN, 3);
			}
		} else if (animDone(o)) {
			roam(o, 20);
		}
	}
}

static void shredder(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) { // (the door, the light behind him)
		enters(o, 0x100);
		shows(F_LIGHT, o->x, o->y + 256, 0);
		o->timer = 130;
		sound("Object_SlidingDoors");
		sound("VO\\Shredder\\Callout_ALT1");
		plays(o, B_STANDS);
	} else if (o->st == ENTERING) {
		if (o->timer < 60) {
			keeps(o, B_WALKS);
			o->y -= 0xC0;
		}
		if (count(&o->timer)) {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, shredderRoams, shredderStrikes, false, "VO\\Shredder\\Groan", "VO\\Shredder\\KO");
	}
}

// ---- 10: Tokka (04:b395)

enum { SNAPS = 1, GRABS, SLAMS, POUNCES };
static void tokkaRoams(Arc* o)
{
	seeks(o);
	if (!o->v24)
		strike(o, SLAMS);
	else if (o->v24 == 0x80 && o->distX < 70)
		strike(o, GRABS);
	else if ((o->v24 & 0x7F) == 100)
		strike(o, POUNCES);
	else if ((!o->timer || o->v31) && o->distX < 50 && o->distY < 16)
		strike(o, SNAPS);
	else
		follows(o, 36, 0x180);
	if (o->st == STRIKING)
		o->v31 = 0;
}

static void tokkaStrikes(Arc* o)
{
	switch (o->move) {
	case SNAPS: case GRABS:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			hits(o, o->move == GRABS ? 0 : REACT_KNOCKDOWN, 3);
			sound("Tokka_Slash");
		} else if (animDone(o)) {
			if (o->move == SNAPS || o->sub == 3) {
				roam(o, 30);
				break;
			}
			o->sub++;
			plays(o, M0);
			hits(o, o->sub == 3 ? REACT_KNOCKDOWN : 0, 3);
		}
		break;
	case SLAMS: // (after someone, then three times down on his belly, then he's worn out)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 80;
			sound("VO\\Tokka\\Callout");
		} else if (o->sub == 1) {
			face(o);
			follows(o, 30, 0x2A0);
			if (count(&o->timer) || (o->distX < 40 && o->distY < 10)) {
				o->sub = 2;
				o->v40 = 3;
				face(o);
				leaps(o, (o->x >> 8) + (isRight(o) ? 54 : -54), o->y >> 8, 22);
				plays(o, M1);
			}
		} else if (o->sub == 2) {
			if (!lands(o))
				break;
			hits(o, REACT_KNOCKDOWN, 3);
			shake(5);
			sound("Tokka_Rahzar_BigKO");
			if (--o->v40 > 0) {
				face(o);
				leaps(o, (o->x >> 8) + (isRight(o) ? 54 : -54), o->y >> 8, 22);
			} else {
				o->sub = 3;
				o->timer = 6;
			}
		} else if (o->sub == 3 && count(&o->timer)) {
			o->sub = 4;
			o->timer = 50;
			off(o, AF_ATTACKS);
			plays(o, M3);
		} else if (o->sub == 4 && count(&o->timer)) {
			roam(o, 0);
		}
		break;
	default: // (down, then on top of someone)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 30;
			plays(o, M2);
			sound("VO\\Tokka\\Growl");
		} else if (o->sub == 1 && count(&o->timer)) {
			o->sub = 2;
			face(o);
			leaps(o, playerX(o->target), playerY(o->target), 46);
			plays(o, M1);
		} else if (o->sub == 2) {
			if (o->vz < 0 && !(o->flags & AF_ATTACKS))
				hits(o, REACT_KNOCKDOWN, 3);
			if (!lands(o))
				break;
			shake(7);
			sound("Tokka_Rahzar_BigKO");
			o->sub = 3;
			o->timer = 8;
		} else if (o->sub == 3 && count(&o->timer)) {
			roam(o, 40);
		}
	}
}

static void tokka(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0xD0);
		o->z = 260 * 256;
		o->v41 = 0x50;
		o->vx = o->vy = o->vz = 0;
		plays(o, M1);
		sound("Tokka_Rahzar_Appear");
	} else if (o->st == ENTERING) {
		if (!o->sub && lands(o)) {
			o->sub = 1;
			o->timer = 30;
			shake(8);
			sound("Tokka_Rahzar_BigKO");
			plays(o, B_STANDS);
		} else if (o->sub && count(&o->timer)) {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, tokkaRoams, tokkaStrikes, o->move == SLAMS && o->sub > 1, "VO\\Tokka\\Growl_ALT1", "VO\\Tokka\\KO");
	}
}

// ---- 11: Krang (05:c767). Half beaten he comes apart, until his legs have had enough

enum { FIST = 1, KRANG_KICKS, MISSILES, PARTS, JOINS, HOPS };
enum { WHOLE, APART, AGAIN };                // v46
static void krangRoams(Arc* o)
{
	seeks(o);
	if (o->v46 == WHOLE && o->life < o->v26 / 2) {
		strike(o, PARTS);
		return;
	}
	if (o->v46 == APART) { // (the legs: kicks and leaps)
		if (o->life < o->v26 / 4) {
			strike(o, JOINS);
		} else if (!o->timer && o->distX < 54 && o->distY < 14) {
			strike(o, KRANG_KICKS);
		} else if (!(o->v24 & 0x3F)) {
			strike(o, HOPS);
		} else {
			o->vx = o->distX <= 30 ? 0 : isRight(o) ? 0x240 : -0x240;
			o->vy = o->distY < 3 ? 0 : playerY(o->target) > (o->y >> 8) ? 0x180 : -0x180;
			keeps(o, M4);
			moveFlat(o);
		}
		return;
	}
	if ((!o->timer || o->v31) && o->distX < 56 && o->distY < 14)
		strike(o, KRANG_KICKS);
	else if (!(o->v24 & 0x7F))
		strike(o, FIST);
	else if ((o->v24 & 0x7F) == 0x40)
		strike(o, MISSILES);
	else
		follows(o, 40, 0x180);
	if (o->st == STRIKING)
		o->v31 = 0;
}

static void krangStrikes(Arc* o)
{
	switch (o->move) {
	case FIST:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			sound("Krang_ChainShot_01");
		} else if (o->sub == 1 && animDone(o)) {
			o->sub = 2;
			o->timer = 100;
			Arc* f = throws(o, SHOT_FIST, 44, 46, 0x680, 0, 0);
			if (f) {
				f->parent = o;
				f->parentSerial = o->serial;
				o->v40 = (int)f->serial;
			}
			sound("Krang_ChainShot_02");
		} else if (o->sub == 2) {
			Arc* f = arcFind(FLYING);
			bool back = f && f->param == SHOT_FIST && o->timer < 74;
			if (back) { // (and home)
				f->vx = f->x < o->x ? 0x680 : -0x680;
				f->x += f->x < o->x ? 0x40 : -0x40;
			}
			if (count(&o->timer) || (back && abs(f->x - o->x) < 50 * 256)) {
				if (back)
					arcDelete(f);
				sound("Krang_ChainShot_03");
				roam(o, 20);
			}
		}
		break;
	case KRANG_KICKS:
		if (!o->sub) {
			o->sub = 1;
			plays(o, o->v46 == APART ? M5 : M1);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Krang_Kick");
		} else if (animDone(o)) {
			roam(o, 30);
		}
		break;
	case MISSILES:
		if (!o->sub) {
			o->sub = 1;
			o->timer = 22;
			o->v40 = 5;
			plays(o, M2);
			sound("VO\\Krang\\Invincible_Laugh");
		} else if (count(&o->timer)) {
			if (!o->v40--) {
				roam(o, 30);
				break;
			}
			o->timer = 10;
			throws(o, SHOT_MISSILE, 30, 50, 0x480, (o->v40 - 2) * 0xB0, -0x30);
			sound("Object_FlyingMissileHazard");
		}
		break;
	case PARTS:
		if (!o->sub) {
			o->sub = 1;
			off(o, AF_HURTABLE);
			plays(o, M3);
			sound("Krang_SplitThruster");
		} else if (animDone(o)) {
			o->v46 = APART;
			Arc* c = arcChild(o, ARC_THIRD | 0x80 | KRANG, 1, 0, 2, 62);
			if (c)
				c->target = o->target;
			roam(o, 30);
		}
		break;
	case JOINS:
		if (!o->sub) {
			o->sub = 1;
			off(o, AF_HURTABLE);
			o->timer = 70;
			plays(o, M6);
			sound("VO\\Krang\\Groan");
		}
		if (!(o->timer & 15))
			arcNew(BLAST_AT, 0, o->x + (arcRandom(50) - 25) * 256, o->y - 2 * 256, arcRandom(50) * 256);
		if (count(&o->timer)) {
			o->v46 = AGAIN;
			roam(o, 20);
		}
		break;
	default:
		if (!o->sub) {
			o->sub = 1;
			leaps(o, playerX(o->target), playerY(o->target), 36);
			plays(o, M5);
			hits(o, REACT_KNOCKDOWN, 3);
		} else if (lands(o)) {
			sound("Boss_Land");
			roam(o, 20);
		}
	}
}

// (his upper half, over them meanwhile)
static void krangTrunk(Arc* o)
{
	Arc* legs = arcParent(o);
	if (!legs || legs->st == DOWN || legs->v46 != APART) {
		arcDelete(o);
		return;
	}
	if (!o->st) {
		o->st = 1;
		on(o, AF_SHOWN);
		plays(o, B_STANDS);
		o->timer = 50;
	}
	if (legs->st == STRIKING && legs->move == JOINS) { // (down onto them again)
		o->x += (legs->x - o->x) / 8;
		o->y += (legs->y + 256 - o->y) / 8;
		o->z += (40 * 256 - o->z) / 8;
		return;
	}
	Player* p = nearestPlayer(o);
	distTo(o, p);
	right(o, playerX(p) > (o->x >> 8));
	int from = o->distX - 120;
	o->x += abs(from) < 6 ? 0 : (from > 0) == isRight(o) ? 0x1C0 : -0x1C0;
	o->y += o->distY < 4 ? 0 : playerY(p) > (o->y >> 8) ? 0xC0 : -0xC0;
	o->z = (78 + abs(gWorld.frame % 64 - 32) / 4) * 256;
	if (count(&o->timer)) {
		o->timer = 70;
		throws(o, SHOT_LASER, 30, 20, 0x480, 0, -0x200);
		sound("Krang_LaserBeam");
	}
}

static void krang(Arc* o)
{
	if (o->param) {
		krangTrunk(o);
		return;
	}
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) {
		enters(o, 0x100);
		off(o, AF_SHOWN);
		shows(F_BEAM_DOWN, o->x, o->y - 2 * 256, 0);
		sound("StoneWarrior_TeleportIn");
		o->timer = 40;
	} else if (o->st == ENTERING) {
		if (!count(&o->timer))
			return;
		if (!o->sub++) {
			on(o, AF_SHOWN);
			o->timer = 60;
			sound("VO\\Krang\\Callout");
		} else {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, krangRoams, krangStrikes, o->move >= PARTS, "VO\\Krang\\Groan_ALT1", "VO\\Krang\\KO");
	}
}

// ---- 12: Super Shredder (05:c1ba)

enum { BLOWS = 1, BOLT, STORM, FIRE_DASH };
static void superRoams(Arc* o)
{
	seeks(o);
	if (!o->v24)
		strike(o, STORM);
	else if ((!o->timer || o->v31) && o->distX < 46 && o->distY < 14)
		strike(o, BLOWS);
	else if ((o->v24 & 0x7F) == 0x50)
		strike(o, FIRE_DASH);
	else if (!(o->v24 & 0x3F) && o->distY < 12)
		strike(o, BOLT);
	else
		follows(o, 34, 0x1C0);
	if (o->st == STRIKING)
		o->v31 = 0;
}

static void superStrikes(Arc* o)
{
	switch (o->move) {
	case BLOWS:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M0);
			hits(o, 0, 3);
			sound("Shredder_Attack1");
		} else if (animDone(o)) {
			if (o->sub == 2) {
				roam(o, 24);
				break;
			}
			o->sub = 2;
			plays(o, M0);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("Shredder_Attack2");
		}
		break;
	case BOLT:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M1);
			sound("SuperShredder_FireBurst");
		} else if (o->sub == 1 && animDone(o)) {
			o->sub = 2;
			o->timer = 20;
			throws(o, SHOT_BOLT, 36, 42, 0x600, 0, 0);
			sound("Shredder_Electric");
		} else if (o->sub == 2 && count(&o->timer)) {
			roam(o, 20);
		}
		break;
	case STORM: // (lightning comes down here and there; then he's somewhere else)
		if (!o->sub) {
			o->sub = 1;
			o->timer = 110;
			plays(o, M2);
			sound("SuperShredder_BarrierStart");
		} else if (o->sub == 1) {
			if (o->timer < 90 && !(o->timer % 10)) {
				const Player* p = o->timer % 30 ? NULL : o->target;
				int x = p ? playerX(p) : leftEdge() + 30 + arcRandom(340), y = p ? playerY(p) : gWorld.floorBase - 170 - arcRandom(76);
				arcNew(FLYING, SHOT_LIGHTNING, x * 256, y * 256, 0);
				sound("Shredder_Electric");
			}
			if (count(&o->timer)) {
				o->sub = 2;
				off(o, AF_HURTABLE);
				plays(o, M3);
				sound("SuperShredder_TeleportOut");
			}
		} else if (o->sub == 2 && animDone(o)) {
			o->sub = 3;
			o->x = (leftEdge() + 50 + arcRandom(300)) * 256;
			o->y = playerY(o->target) * 256;
			face(o);
			plays(o, M4);
			sound("SuperShredder_TeleportIn");
		} else if (o->sub == 3 && animDone(o)) {
			roam(o, 6);
		}
		break;
	default:
		if (!o->sub) {
			o->sub = 1;
			plays(o, M6);
			sound("VO\\SuperShredder\\Callout");
		} else if (o->sub == 1 && animDone(o)) {
			o->sub = 2;
			o->v40 = 2;
			plays(o, M5);
			hits(o, REACT_KNOCKDOWN, 3);
			sound("SuperShredder_FireTrail");
		} else if (o->sub == 2) {
			o->x += isRight(o) ? 0x480 : -0x480;
			if (!(gWorld.frame % 7))
				arcNew(FLYING, SHOT_FLAME, o->x, o->y + 256, 0);
			if (atEdge(o)) {
				right(o, !isRight(o));
				hits(o, REACT_KNOCKDOWN, 3);
				if (count(&o->v40))
					roam(o, 20);
			}
		}
	}
}

static void superShredder(Arc* o)
{
	o->v24 = (o->v24 + 1) & 0xFF;
	if (!o->st) { // (as himself, and the mutagen)
		enters(o, 0x100);
		off(o, AF_SHOWN);
		arcChild(o, ARC_THIRD | 0x80 | BEFORE, 0, 0, 0, 0);
		o->timer = 309;
		sound("VO\\SuperShredder\\Transformation");
	} else if (o->st == ENTERING) {
		if (!o->sub && o->timer < 40) // (now the one, now the other)
			o->flags = o->timer & 4 ? o->flags | AF_SHOWN : o->flags & ~AF_SHOWN;
		if (o->timer == 250)
			sound("SuperShredder_CanisterBreak");
		if (!count(&o->timer))
			return;
		if (!o->sub++) {
			on(o, AF_SHOWN);
			o->timer = 50;
			shake(6);
			sound("SuperShredder_FireBurst");
		} else {
			o->v24 = 1;
			roam(o, 20);
		}
	} else {
		fights(o, superRoams, superStrikes, o->move == STORM || o->move == FIRE_DASH, "VO\\SuperShredder\\Groan", "VO\\SuperShredder\\KO");
	}
}

static void beforeHeDrinks(Arc* o)
{
	const Arc* after = arcParent(o);
	if (!after || after->sub || after->st != ENTERING) {
		arcDelete(o);
		return;
	}
	if (!o->st) {
		o->st = 1;
		plays(o, M0);
		o->coll |= AC_SHADOW;
	}
	o->flags = after->flags & AF_SHOWN ? o->flags & ~AF_SHOWN : o->flags | AF_SHOWN;
}

// ---- Which is which

ArcThink arcLaterBossThink(int kind)
{
	switch (kind) {
	case PART: return part;
	case TRUCK: return truck;
	case CART: return cart;
	case JAWS: return jaws;
	}
	switch (kind - (ARC_THIRD | 0x80)) {
	case SLASH: return slash;
	case BEBOP: return bebop;
	case DIRTBAG: return dirtbag;
	case JAW_FOOT: case JAW_FOOT_2: return jawFoot;
	case LEATHERHEAD: return leatherhead;
	case RAHZAR: return rahzar;
	case SHREDDER: return shredder;
	case TOKKA: return tokka;
	case KRANG: return krang;
	case SUPER_SHREDDER: return superShredder;
	case BEFORE: return beforeHeDrinks;
	default: return NULL;
	}
}

// Shredder's Revenge's animation for each of a boss's (NULL: one of our own figures)
const char* arcLaterBossSprite(const Arc* o)
{
	static const char* const kSprites[TRUNK - 2][13] = {
		[SLASH - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Shelldefensebegin", "Spinningstrikeloop", "Spinningstrikeend", "Tornadograbthrow", "Jumpfall", "Jumpland" },
		[BEBOP - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Punch", "Charge" },
		[DIRTBAG - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Digpoke", "Shovelslap", "Taunt", "Idle", "Jumpapex" },
		[JAW_FOOT - 3] = { "ArbaletIdle", "ArbaletWalk", "Hitstun", "KnockdownAscending", "Down", "ArbaletIdle", "ArbaletWalk" },
		[LEATHERHEAD - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", NULL, "Tailslap", "Walk", "Walkback", "Laugh", "Biteloop", "Headbuttup" },
		[RAHZAR - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Burp", "Kick", "Walk" },
		[SHREDDER - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Kodown", "Attack01", "Attack02", "Attack03", "Diveclaw", "Savate" },
		[TOKKA - 3] = { "Idle", "Walk", "Hitstun", "Falldescending", "Ko", "Slash", "Falldescending", "Spinningshellantic", "Smellystun" },
		[KRANG - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Ballchainstart", "Strongkick", "Beamloop", "Splitup", "Splitwalk", "Splitkick", "Splitlegs" },
		[SUPER_SHREDDER - 3] = { "Idle", "Idle", "Hitstun", "Stunned", "DeathStart", "Facegrab", "FiretrailStart", "MutagendefectLoop", "TeleportOut", "TeleportIn", "FiretrailLoop", "FiretrailStart" },
		[BEFORE - 3] = { "Idle", "Walk", "Hitstun", "Fall", "Ko", "Superintro" },
		[TRUNK - 3] = { "Torsoidle", "Torsorun", "Hitstuntorso", "Fallinghead", "Fallinghead" },
	};
	if (o->anim < BOSS_KEYS)
		return NULL;
	int n = (int)(o->anim - BOSS_KEYS);
	return n / 16 < TRUNK - 2 && n % 16 < 13 ? kSprites[n / 16][n % 16] : NULL;
}
