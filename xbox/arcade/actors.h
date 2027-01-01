// The arcade's own objects (hazards, scenery that's hit, projectiles, bosses): the arcade's object rules, native, each
// shown and hit through a pooled body of the shared engine (a "puppet"). Units are the arcade's: positions in 1/256
// pixel (x along the level, y its depth, counted away from the screen, z the height), speeds in 1/256 pixel a frame.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "enemy.h"
#include "player.h"
#include "scene.h"

// An object's flags (the arcade's first two bytes)
enum { AF_USED = 1, AF_HURTABLE = 2, AF_ATTACKS = 4, AF_HAS_HIT = 8, AF_GONE = 0x20 /* left the screen */,
       AF_RIGHT = 0x40 /* facing right */, AF_SHOWN = 0x80 };
enum { AC_LEFT = 8, AC_RIGHT = 0x10 /* at the screen's edge */, AC_SHADOW = 0x80 };
#define REACT_KNOCKDOWN 7
#define ARC_OBJECTS     64
#define ARC_SEQUEL      0x100
#define ARC_THIRD       0x200 // (The Manhattan Project's)
#define ARC_KINDS       0x300
#define ARC_NO_COLOUR   0xFF
#define ZOOM_FULL       0x4F

typedef struct ArcStep { // one step of an arcade animation (build_campaign.py)
	uint8_t time;        // 0: the end (next < 0) or back to step `next`
	uint8_t hurtW, hurtH, attackDepth, attackW, attackH; // (half widths, heights; attackH 0: no attack box)
	int16_t next, frame, attackX, attackZ;
} ArcStep;

typedef struct Arc Arc;
struct Arc {
	uint8_t flags, coll, param, st, sub, react, gotReact;
	uint16_t kind;           // (Turtles in Time's are numbered from ARC_SEQUEL)
	int     life, stun;      // the two halves of its health: what's left, and what's left until it goes down
	int     dmgA, dmgB;
	int     x, y, z, vx, vy, vz;
	Player* target;
	Player* hitBy;           // whose the last blow was
	Arc*    parent;
	uint32_t serial, parentSerial; // (a slot is used again: its parent is the one it knew only while this matches)
	int     depthW, floor, move, dir, distX, distY;
	// the arcade's scratch fields, by their offsets
	int     lets; // (frames a boss still leaves someone who was down alone)
	int     timer, t23, v24, v26, phase, v2d, v2f, v30, v31, v40, v41, v44, v46, v47, v48, v49, v4a, v2a_safe;
	bool    flag45;
	uint32_t anim;           // its key
	int16_t step, first;     // the step on show, and its animation's first (-1: none)
	uint8_t animT, animSpeed;
	bool    boss, fire, fresh, beaten;
	bool    front;           // over everyone: the arcade's near layer
	bool    back;            // behind the level's picture, before what's far away
	int     zoom;            // its size, as the arcade has it (0: as drawn, ZOOM_FULL)
	int     flash;           // frames of the engine's hurt flash still asked for
	DamageInfo damage;       // of the attack it's in
	Enemy*  puppet;
	bool    ownSet;          // its puppet has Shredder's Revenge's sprites, not the arcade's
	bool    srHold;          // the next of its own animations goes on with the same one of those
	const char* srAnim;      // what its puppet plays then, and for which of its own animations
	uint32_t srFor;
};

// ---- Animations: by where the ROM keeps them. build_campaign.py reads these calls to know which each kind needs
// (the "//@" lines name the kinds a section is for, and after ">" those they make).
#define ARC_POINTER 0x100000u
#define A(address)              (address##u)                          // the steps themselves
#define P(address)              (address##u | ARC_POINTER)            // where the pointer to them is
#define PT(address, index, n)   ((address##u + 4u * (uint32_t)(index)) | ARC_POINTER) // ...in a table of n
#define S(address)              (address##u | 0x200000u)              // one sprite by itself (a shadow's place in an object)
#define L(address)              (address##u | 0x400000u)              // a band of the near layer that the arcade redraws as it burns
#define T(address)              (address##u | 0x800000u)              // a picture of the scenery's own tiles that moves by itself (sprites.py's PICTURES)
#define COL(key, colour)        ((key) | ((uint32_t)(colour) + 1) << 24) // in another of the area's palettes
void arcAnim(Arc* o, uint32_t key);
static inline bool animDone(const Arc* o) { return !o->animT; }

// ---- The scene as the arcade's code asks for it
typedef struct {
	Scene* scene;
	int    area, rank, frame, players;
	bool   sequel;               // Turtles in Time
	bool   third;                // The Manhattan Project
	int    enemies, bosses;      // (enemies: soldiers and objects that count as one)
	int    scroll, scrollEnd, floorBase;
	bool   allClear;             // 6131d: the last boss is down, the rest leave
	bool   listDone;             // every enemy of the area's list has come
	// what the bosses share
	bool   grab;                 // 61240: Bebop and Rocksteady's charge at each other
	uint8_t grabReady, grabSides;
	int    grabTimer;
	Player* grabTarget;
	int    pairHurt, pairSideTimer; // (5250, 5256: Tokka and Rahzar's)
	bool   pairSide;             // (5255)
	bool   pairIn;               // 6123d: the garage's van is through the wall, Bebop and Rocksteady with it
	int    pillar;               // 61310: the presses' common step
	int    clones, shredderHit, cloneTurn; // Shredder's
	bool   shredderBeaten, eggs; // (6123a, 6123b)
	int    krangArms, krangBeam; // (6131a, 6131b)
	int    flyers;               // (6130a)
	bool   discOut;              // (6130b)
	int    rate;                 // how fast the screen moves by itself, in 1/256 pixel a frame (0: with the players)
	int    pikes, pikeStep;      // (5302, 5301: the sewer's spiked poles, how many of the row are in and what they're at)
	int    monsters;             // (5310: its Pizza Monsters)
	bool   robotsGo;             // (5311: Krang's saucer is done with them)
	bool   holeOpen;             // (5304: someone's gone through the planks)
	bool   hold;                 // the screen waits (633c3)
	int    riding;               // the Technodrome's platform on its way down: how fast, in 1/256 pixel a frame both ways
	bool   watching;             // the players stand by: a scene of the arcade's plays in the room
} ArcWorld;
extern ArcWorld gWorld;

int  arcRandom(int n);
int  screenX(const Arc* o);                      // its x on the arcade's screen (its left edge 0x60, its right 0x1a0; the sequel's 0x100, 0x240)
bool onStage(const Arc* o);                      // 48592: well on the screen
bool playerIn(const Player* p), playerDown(const Player* p);
int  playerX(const Player* p), playerY(const Player* p), playerZ(const Player* p); // (pixels)
Player* nearestPlayer(const Arc* o);
Player* randomPlayer(void);
void distTo(Arc* o, const Player* p);            // distX, distY, dir
void aim(Arc* o, const Player* p, int speed);    // vx, vy toward it
void sound(const char* name);
void shake(float amount);

#define ARC_LAYER_DX 6 // the arcade's tilemap chip (K052109) draws its pictures so far right of where its sprites count from
Arc* arcNew(int kind, int param, int x, int y, int z);
Arc* arcChild(const Arc* o, int kind, int param, int dx, int dy, int dz); // (dx, dy, dz in pixels, dx turned with it)
void arcDelete(Arc* o);
Arc* arcParent(const Arc* o);
Arc* arcFind(int kind);                          // the one of its kind
void arcBecomeSoldier(Arc* o, int kind);         // it's an enemy from here on, one of Shredder's Revenge's
bool arcSoldier(int kind, int x, int y, int z);  // one more of those
bool arcDropSoldier(int kind, int x, int y, int z); // ...who falls from there first
void setHurt(Arc* o, int react, int life, int stun, int dmgA, int dmgB, int depthW); // (180e0)
void startAttack(Arc* o, int react, int dmgA, int dmgB);
void moveAll(Arc* o);                            // by its speeds
void moveFlat(Arc* o);
bool arcOnFloor(int x, int y); // (in 256ths)
bool landed(Arc* o);                             // at or under its floor: put on it
void startKnock(Arc* o, int vx, int vz);
void slowDown(Arc* o, int dx, int dz, int minZ);
void deleteIfGone(Arc* o);
bool arcSwallow(Arc* o, Player* p);              // he falls into it, to climb out again beside it (Shredder's Revenge's manhole)
void arcBeaten(Arc* o, int score);              // it goes down for good: a KO, and its score (a boss's to everyone)
void leave(Arc* o);                              // deleted, one enemy fewer
void explodeAt(const Arc* o, int dx, int dz);    // (10f80: a burst in front of it)
static inline void right(Arc* o, bool on) { o->flags = on ? o->flags | AF_RIGHT : o->flags & ~AF_RIGHT; }
static inline bool isRight(const Arc* o) { return o->flags & AF_RIGHT; }
static inline void on(Arc* o, int f) { o->flags |= f; }
static inline void off(Arc* o, int f) { o->flags &= ~f; }

// What SR gives for a soldier and for a boss, and the arcade the same
#define SOLDIER_SCORE 1
#define BOSS_SCORE 10

// ---- What each kind does in a frame
typedef void (*ArcThink)(Arc* o);
ArcThink arcHazardThink(int kind);               // hazards.c
ArcThink arcBossThink(int kind);                 // bosses.c
ArcThink arcTimeThink(int kind);                 // time.c: Turtles in Time's, bosses and all
bool arcTimeBoss(int kind);
ArcThink arcThirdThink(int kind);                // manhattan.c: The Manhattan Project's
bool arcThirdBoss(int kind);
int  arcThirdBody(int kind);                      // (the pool of Shredder's Revenge's its body is from)
const char* arcThirdSprite(const Arc* o);
const char* arcTimeSprite(const Arc* o);
const char* arcBossSprite(const Arc* o);            // the SR animation for a boss as it is now, NULL for none

// ---- The campaign's side (arcade.c)
bool arcKnown(int kind);
void actorsStart(Scene* s, int area, int floorBase, const uint32_t* keys, int keyCount, const ArcStep* steps);
void actorsTick(Scene* s);
void actorsStop(void);
int  actorsBosses(void);                         // the bosses still in
int  actorsOf(int kind);                         // how many of a kind are in
int  actorsFighting(void);                       // The Manhattan Project's enemies that are objects
void actorsClear(void);                          // ...gone, all of them
int  actorsTargets(SceneObject** out, int max);  // what can be hit (the test build's player)
SceneObject* arcSpawnSoldier(Scene* s, int kind, float x, float y, float z, bool falls); // (arcade.c's)
int  arcSoldiersIn(void);
