// The bonus arcade campaigns: the arcade games' own level logic, native, over the shared engine's scene.
#pragma once
#include <citro2d.h>
#include <stdbool.h>
#include <stdint.h>

#include "scene.h"
#include "stage.h"

// The campaign picked in the main menu (none: the game's own modes)
enum { ARCADE_NONE, ARCADE_TMNT, ARCADE_TURTLES_IN_TIME, ARCADE_MANHATTAN, ARCADE_CAMPAIGNS };
extern int gArcadeCampaign;

// Their stages, numbered past the game's own: Stage_21 on, Stage_41 on, Stage_61 on
#define ARCADE_TMNT_STAGE  21
#define ARCADE_TMNT_END    31 // (their endings: scenes, no stages)
#define ARCADE_TIME_STAGE  41
#define ARCADE_TIME_END    50
#define ARCADE_THIRD_STAGE 61
#define ARCADE_THIRD_END   76
#define ARCADE_END(c)      ((c) == ARCADE_MANHATTAN ? ARCADE_THIRD_END : (c) == ARCADE_TURTLES_IN_TIME ? ARCADE_TIME_END : ARCADE_TMNT_END)
#define ARCADE_STAGE(n)    ((n) >= ARCADE_TMNT_STAGE)
// A stage's number in its own campaign
#define ARCADE_LEVEL(n)    ((n) >= ARCADE_THIRD_STAGE ? arcadeThirdLevel(n) : \
                            (n) - ((n) >= ARCADE_TIME_STAGE ? ARCADE_TIME_STAGE - 1 : ARCADE_STAGE(n) ? ARCADE_TMNT_STAGE - 1 : 0))
static inline int arcadeThirdLevel(int n) // (its eight levels have fifteen stages)
{
	static const uint8_t kLevels[] = { 1, 2, 2, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 8 };
	return n < ARCADE_THIRD_STAGE + 15 ? kLevels[n - ARCADE_THIRD_STAGE] : 8;
}

// Whether a campaign's data is installed
bool arcadeInstalled(int campaign);
// A campaign's first stage
int arcadeFirstStage(int campaign);
// A stage's successor (0: the campaign's end)
int arcadeNextStage(int stage);
// Boss Rush (bossrush.h): whether a stage has a boss, and where the players start for him (false: as ever)
bool arcadeHasBoss(int stage);
bool arcadeBossPlace(int stage, float* x, float* y);
// The engine tells those an intro brings in of the level's end: so are those who come in without one
void arcadeLinkPlayers(Scene* s);
// The stage's enemy list (arcade/Stage_NN.arc), read as the stage starts; nothing for the game's own stages
void arcadeStart(Scene* s, int stage);
// One frame, after the scene's
void arcadeTick(Scene* s, float dt);
void arcadeStop(void);
// The stage's picture, just loaded: some of its colors change by themselves
void arcadeColors(Stage* st);
// While the arcade's code has the players stand and watch: something in the scene (NULL: they play)
SceneObject* arcadeCutsceneLock(const Scene* s);
// Whether there's nowhere to go yet: someone's left to beat, or the area's end is reached (the HUD's GO! stays off)
bool arcadeHoldsGo(const Scene* s);
// Keeps the view on what the level has drawn, and still up and down in the burning rooms
void arcadeHoldView(float* x, float* y);
// Which turtle had the best score as the last stage ended (Leonardo first, Michelangelo, Donatello, Raphael; he stands in for
// the rest)
int arcadeHero(void);
// The arcade's scene before a stage, if it has one, to its end or until A or START (film.c)
void arcadeFilm(C3D_RenderTarget* top, int stage);
