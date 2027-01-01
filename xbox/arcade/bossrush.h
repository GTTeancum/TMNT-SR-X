// Boss Rush: a campaign's bosses one after another, each level begun at its boss. Lives and score carry over; health
// starts full at each.
#pragma once
#include <stdbool.h>

#include "scene.h"
#include "stageroom.h"

struct Player;

extern bool gBossRush; // (picked in the main menu, with gArcadeCampaign)

// The campaign's first stage with a boss, and the next one after a stage (0: that was the last)
int bossRushFirst(void);
int bossRushNext(int stage);
// The level loaded, before its scenes' first reset: what comes before each room's boss is taken out, and the players
// start where he does
void bossRushSetup(Scene* scenes, int rooms);
// The level starts: its first player in at the boss's (once he's in by the stage's own start), then on to the first
// room that has one
void bossRushSpawn(Scene* s, struct Player* p);
void bossRushStart(StageRooms* st, Scene* s);
// A room's in play: a scrolling stage's backdrop as it is by the time the boss comes
void bossRushEnter(Scene* s);
