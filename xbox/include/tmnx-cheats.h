#pragma once
#include <stdbool.h>

struct Player;
extern bool tmnxMaxRank, tmnxUnlockStages, tmnxUnlimitedLives;
extern int tmnxMaxLevel;
int tmnxEarnedRank(int earned, int score);
void tmnxApplyRank(struct Player* p, int earned, bool story);
static inline int tmnxSavedRank(int earned, int current, int score)
{
	return tmnxMaxRank ? tmnxEarnedRank(earned, score) : current;
}
