// The Manhattan Project's objects, what its three files share: manhattan.c (levels 1 and 2), manhattan_levels.c (what's in the
// places from level 3 on, and who isn't one of Shredder's Revenge's soldiers) and manhattan_bosses.c (their bosses).
#pragma once
#include "actors.h"

#include <stdlib.h>

enum { ENTERING = 1, ROAMING, STRIKING, BLOWN, DOWN };
enum { PLAIN_FOOT = ARC_THIRD | 5, MOUSER = ARC_THIRD | 0x71 };
enum { DIVER = ARC_THIRD | 0x94 /* (the body of every soldier that isn't on Shredder's Revenge's own) */, BLAST_AT = ARC_THIRD | 0x97, SPLASH_AT = ARC_THIRD | 0x98 };
// What only these files make
enum { LOAD = ARC_THIRD | 0xA0, FLYING, BEAM, HOVERS, ONCE, TRUCK, CART, GIRDERS, JAWS, TRAIN, PART };

// Figures from level 3 on, drawn by manhattan_figures.py under these names (it reads them here)
enum {
	FIGURES = 0x200,
	F_BALL, F_WEIGHT, F_DRUM, F_LID, F_BALL_ROLLS, F_DRUM_ROLLS, F_LID_SPINS, F_BIG_BALL, F_EGG, F_EGG_CRACKS, F_ROBOT_ROLLS, F_ROBOT_LOOKS,
	F_SPIKES, F_DRONE, F_DISC, F_BEAM, F_BARREL, F_LOG, F_RUBBLE, F_RUBBLE_BREAKS, F_COPTER, F_TRAIN, F_ROLL_OPENS, F_ROLL_SHUTS, F_DOOR_OPENS, F_DOOR_SHUTS,
	F_WINDOW, F_MANHOLE, F_LID_FLIES, F_TUBE, F_TANK_SHAKES, F_TANK_BROKEN, F_PANEL_OPENS, F_PANEL_SHUTS, F_PIZZA, F_NEON, F_NEON_WARNS, F_FENCE, F_FENCE_WARNS,
	F_GIRDERS, F_TRUCK, F_CART, F_CART_ROLLS, F_JAWS, F_JAWS_OPEN, F_SNOUT, F_LIGHT, F_BEAM_DOWN, F_PELLET, F_ROCK, F_FROST, F_FIST, F_MISSILE, F_SHURIKEN, F_BOLT, F_LIGHTNING,
	F_FLAME, F_LASER, F_CHAIN, F_SMOKE, F_WATER_RING, F_SHOT,
	// Fugitoid
	G_STANDS, G_WALKS, G_AIMS, G_FIRES, G_RISES, G_JUMPS, G_FIRES_UP, G_HIT, G_FALLS, G_LIES, G_GETS_UP,
	// the soldiers of their own on Shredder's Revenge's body: how long each lasts, and where it hits
	S_STANDS, S_WALKS, S_RUNS, S_HIT, S_FALLS, S_LIES, S_ROLLS, S_HOLDS, S_THROWS, S_AIMS, S_RIDES, S_SPEAR, S_FLIPS, S_PUNCHES
};
// A boss's: sixteen each from here on, the first five the same for all
#define BOSS_KEYS 0x400
enum { B_STANDS, B_WALKS, B_HIT, B_FALLS, B_LIES, B_MOVES };

static inline bool count(int* t) { return --*t <= 0; }
static inline void look(Arc* o, uint32_t anim) { if (o->anim != anim) arcAnim(o, anim); }
// The screen waits while what's in the scenery has soldiers left to let out
static inline void starts(Arc* o) { gWorld.enemies++; o->st = 1; }
static inline void over(Arc* o) { gWorld.enemies--; o->st = 2; }

int  leftEdge(void);
bool seen(const Arc* o, int margin);
void onceOnly(Arc* o, uint32_t anim);
void blowsUp(Arc* o);
void face(Arc* o);
void roam(Arc* o, int rest);
void strike(Arc* o, int move);
bool letsUp(Arc* o); // whether to wait: no new attack on someone who's down, nor the moment they're up
void goesDown(Arc* o, uint32_t falls, uint32_t lies);
// What flies (manhattan_levels.c): its kinds
enum { SHOT_BALL, SHOT_WEIGHT, SHOT_DRUM, SHOT_LID, SHOT_PELLET, SHOT_ROCK, SHOT_FROST, SHOT_FIST, SHOT_MISSILE, SHOT_BOLT, SHOT_FLAME, SHOT_LASER, SHOT_BULLET, SHOT_STAR, SHOT_LIGHTNING };
Arc* throws(const Arc* o, int what, int dx, int dz, int vx, int vy, int vz);
Arc* shows(uint32_t figure, int x, int y, int z); // a picture that plays once

ArcThink arcLevelThink(int kind);                 // manhattan_levels.c
const char* arcLevelSprite(const Arc* o);
ArcThink arcLaterBossThink(int kind);             // manhattan_bosses.c
const char* arcLaterBossSprite(const Arc* o);
