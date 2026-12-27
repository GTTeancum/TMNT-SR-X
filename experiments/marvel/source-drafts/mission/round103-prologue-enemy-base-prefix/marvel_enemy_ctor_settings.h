#ifndef MARVEL_ENEMY_CTOR_SETTINGS_H
#define MARVEL_ENEMY_CTOR_SETTINGS_H
#include "cooked_game_settings.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Source GameSettings properties reached at Game.exe Enemy.#7465
 * IL 0069..0143. The source reader retains these at original GameSettings
 * construction, not a late guessed settings object. */
typedef struct MarvelEnemyCtorSettings {
 uint8_t armor[4],reinforced[4],reinforced_break[4],burn_start[4],burn_end[4];
 float armor_out,reinforced_out,reinforced_break_out,burn_start_time,burn_blend,burn_hold,burn_end_time;
 bool prepared;
} MarvelEnemyCtorSettings;
typedef enum MarvelEnemyCtorSettingVisit {
 MECS_ARMOR_COLOR=1,MECS_ARMOR_DURATION,
 MECS_REINFORCED_COLOR,MECS_REINFORCED_DURATION,
 MECS_BREAK_COLOR,MECS_BREAK_DURATION,
 MECS_BURN_START1,MECS_BURN_START2,MECS_BURN_END1,MECS_BURN_END2,
 MECS_BURN_START_TIME,MECS_BURN_BLEND,MECS_BURN_HOLD,MECS_BURN_END_TIME
} MarvelEnemyCtorSettingVisit;
typedef struct MarvelEnemyCtorSettingValue {
 bool color;uint8_t rgba[4];float seconds;
} MarvelEnemyCtorSettingValue;
bool marvel_enemy_ctor_settings_read(MarvelCookedBytes,MarvelEnemyCtorSettings*);
bool marvel_enemy_ctor_settings_value(const MarvelEnemyCtorSettings*,MarvelEnemyCtorSettingVisit,MarvelEnemyCtorSettingValue*);
/* Pure original #17974/#17975 construction math, not a flash allocation,
 * slot publication, ability to render, or proof of source getter visits. */
bool marvel_enemy_ctor_flash_count(const MarvelEnemyCtorSettings*,unsigned slot,unsigned*);
bool marvel_enemy_ctor_flash_colors(const MarvelEnemyCtorSettings*,unsigned slot,uint8_t (*)[4],unsigned);
#endif
#endif
