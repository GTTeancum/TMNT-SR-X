// The test build (build_windows.py --playtest): it presses its own way through the menus to the TMNT Arcade campaign, then
// walks and fights. Never in the game itself.
#ifdef ARCADE_TEST
#include <3ds.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arcade.h"
#include "enemy.h"
#include "player.h"
#include "save.h"
#include "testinput.h"
#undef hidKeysDown
#undef hidKeysHeld
#undef fopen // (the disc's own root, not the game data's)
unsigned long DbgPrint(const char* format, ...); // (the kernel's: xemu's serial log)
#define printf DbgPrint

#define ATTACK KEY_Y

typedef struct { const char* screen; int frame; u32 keys; } Step;
static const Step kSteps[] = {
	{ "title", 120, KEY_A },
	{ "mainmenu", 90, KEY_DOWN }, { "mainmenu", 120, KEY_A }, // Arcade
	{ "mainmenu", 150, KEY_A },                               // its tutorial, the first time
	{ "mainmenu", 300, KEY_DOWN }, { "mainmenu", 420, KEY_A }, // TMNT Arcade (long enough to be seen)
	{ "mainmenu", 540, KEY_A },                                // Normal
	{ "charselect", 150, KEY_A }, { "charselect", 210, KEY_A }, { "charselect", 270, KEY_A }, { "charselect", 330, KEY_A },
	{ "charselect", 390, KEY_A },
};
static const char* gScreen = "";
static int gFrame;
static u32 gHeld, gDown;
static bool gPlaying;

void testScreen(const char* name)
{
	gPlaying = false;
	if (strcmp(name, gScreen)) {
		printf("playtest: %s\n", name);
		gScreen = name;
		gFrame = 0;
		saveGet()->hasSeenHowToPlayArcade = 1; // (else a new save's first game is the How To Play)
	} else {
		gFrame++;
	}
}

u32 testKeysDown(void)
{
	if (gPlaying)
		return gDown;
	u32 keys = hidKeysDown();
	static int calls;
	if (!*gScreen) // (the logos and the opening video: skipped)
		return ++calls % 60 ? keys : keys | KEY_A;
	for (size_t i = 0; i < sizeof(kSteps) / sizeof(kSteps[0]); i++)
		if (!strcmp(kSteps[i].screen, gScreen) && kSteps[i].frame == gFrame)
			keys |= kSteps[i].keys;
	return keys;
}

u32 testKeysHeld(void) { return gPlaying ? gHeld : hidKeysHeld() | testKeysDown(); }

// The stage to start at: the disc's start.txt (0: the campaign's first)
int arcadeTestStage(void)
{
	static int stage = -1;
	if (stage < 0) {
		char text[16] = "";
		FILE* f = fopen("D:\\start.txt", "r");
		if (f) {
			fread(text, 1, sizeof(text) - 1, f);
			fclose(f);
		}
		stage = !strncmp(text, "START=", 6) ? atoi(text + 6) : 0;
	}
	return stage;
}

// The level's over: its score seen, then A
void arcadeTestEnd(void)
{
	static int frame;
	gHeld = gDown = ++frame % 1200 ? 0 : KEY_A;
}

// Toward the nearest enemy and at it; with none in, on to the right
void arcadeTestPlay(const Scene* s, SceneObject* const* enemies, int count, int next, int scroll)
{
	static int frame;
	gPlaying = true;
	gDown = gHeld = 0;
	const Player* p = s->players[0];
	Vec3 at = p->c.obj.pos;
	static const float kLanes[5] = { 0, 148, 246, 170, 208 }; // (the edges first: the road's barriers leave those open)
	static int lane; // (of five: another after each blow taken with nobody in, or a barrier would stop it for good)
	if (p->c.hp < p->c.maxHP && !count && s->stageNumber != 29) // (not down the shaft)
		lane = (lane + 1) % 5;
	((Player*)p)->c.hp = p->c.maxHP; // (to see every area)
	for (int i = 0; i < count; i++) { // (soldiers one blow each, or an area takes too long to see)
		Character* c = &((Enemy*)enemies[i])->c;
		if (!c->obj.keepFromPoolRemoval && c->hp > 1)
			c->hp = 1;
	}
	const SceneObject* near = NULL;
	for (int i = 0; i < count; i++)
		if (!near || fabsf(enemies[i]->pos.x - at.x) < fabsf(near->pos.x - at.x))
			near = enemies[i];
	float dx = near ? near->pos.x - at.x : 100, dy = near ? near->pos.y - at.y : lane ? kLanes[lane] - at.y : 0, dz = near ? near->pos.z - at.z : 0;
	if (fabsf(dx) > 40)
		gHeld |= dx > 0 ? KEY_DRIGHT : KEY_DLEFT;
	if (fabsf(dy) > 6)
		gHeld |= dy > 0 ? KEY_DDOWN : KEY_DUP;
	static int planks; // (once)
	if (s->stageNumber == 42 && !near && planks < 150 && at.x > 762 && at.x < 786 && fabsf(at.y - 212) > 4) // (onto the planks over the hole)
		gHeld = at.y > 212 ? KEY_DUP : KEY_DDOWN, planks++;
	static float lastX;
	static int still;
	still = fabsf(at.x - lastX) > 0.2f || (near && fabsf(dx) < 60) ? 0 : still + 1;
	lastX = at.x;
	static int around; // (frames left of going round what's in the way)
	if (still > 6)
		around = 40;
	if (around > 0) { // (against a wall: the slopes run down to the right)
		around--;
		gHeld = (gHeld & ~(u32)(KEY_DUP | KEY_DDOWN)) | (still / 90 % 2 ? KEY_DUP : KEY_DDOWN);
	}
	if (s->stageNumber == 29 && !near && at.x > 1600 && at.x < 4300) // (the shaft runs down to the right all the way)
		gHeld = KEY_DRIGHT | KEY_DDOWN;
	if (near && fabsf(dz) > 24 && fabsf(dx) < 60 && frame % 60 == 0) // (up there)
		gHeld |= KEY_B, gDown |= KEY_B;
	if (near && fabsf(dx) < 46 && fabsf(dy) < 12 && frame % 12 == 0)
		gHeld |= ATTACK, gDown |= ATTACK;
	static Vec3 before; // (a standoff: everyone in it is told)
	bool stuck = frame % 300 == 0 && fabsf(before.x - at.x) + fabsf(before.y - at.y) < 8;
	if (frame % 300 == 0)
		before = at;
	if (frame % 300 == 0)
		for (int i = 0; i < count && (count <= 4 || stuck); i++) {
			const Enemy* e = (const Enemy*)enemies[i];
			if (e->c.obj.keepFromPoolRemoval)
				continue; // (one of the arcade's own)
			printf("  %s %d,%d,%d state %d hp %d target %d dest %d %d,%d ring %d pending %d\n", e->c.obj.name, (int)e->c.obj.pos.x, (int)e->c.obj.pos.y,
			       (int)e->c.obj.pos.z, e->c.state, (int)e->c.hp, e->target != NULL, e->hasSeekDestination, (int)e->seekDestination[0],
			       (int)e->seekDestination[1], e->slot != NULL, e->spawnState);
		}
	if (frame++ % 300 == 0)
		printf("playtest: player %d,%d; %d enemies in; spawn %d; scroll %d; %d KB free; rides %d %d\n", (int)at.x, (int)at.y, count, next, scroll,
		       (int)(linearSpaceFree() / 1024), p->c.vehicleType, p->c.vehicle.hasAnim);
}
#endif
