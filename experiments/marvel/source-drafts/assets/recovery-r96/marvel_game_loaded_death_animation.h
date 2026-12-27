#ifndef MARVEL_GAME_LOADED_DEATH_ANIMATION_H
#define MARVEL_GAME_LOADED_DEATH_ANIMATION_H
#include "cooked_game_settings.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "tintedflash.h"
/* Exact original GameSettings.GameLoaded #3649 death animation only;
 * not stock gEnemyDeathFlash/DimStart globals or an external FX asset. */
typedef struct MarvelGameLoadedDeathSettings {
 uint8_t pre[4],start[4],end[4],dim_start[4],dim_end[4];
 float start_time,blend_time,hold_time,end_time,dim_time;
 int32_t start_steps,blend_steps,end_steps;
} MarvelGameLoadedDeathSettings;
typedef enum MarvelDeathAllocation {
 MGD_SMOOTH_COLORS=1,MGD_SMOOTH_OBJECT,MGD_DIM_COLORS,MGD_DIM_OBJECT,MGD_APPENDED_COLORS
} MarvelDeathAllocation;
typedef struct MarvelDeathArray {uint8_t (*colors)[4];unsigned count;uint64_t identity;} MarvelDeathArray;
typedef struct MarvelDeathAnimation {
 FlashAnim native;
 const MarvelDeathArray *current;
 uint64_t identity;
} MarvelDeathAnimation;
typedef struct MarvelGameLoadedDeathOwner MarvelGameLoadedDeathOwner;
typedef struct MarvelGameLoadedDeathOps {
 void*ctx;
 /* Actual pending/retained original typed GameSettings object and bytes,
  * game identity assigned before source singleton publication. */
 bool(*owns_settings)(void*,const MarvelGameLoadedDeathOwner*,const void*settings,MarvelCookedBytes,uint64_t game_id,uint64_t generation);
 /* Exact #18384 source CreateOrLoad after UseGlobalContentManager=false,
  * Filename GameSettings and actual noneditor GameLoaded virtual call. */
 bool(*owns_game_loaded_visit)(void*,const MarvelGameLoadedDeathOwner*,const void*settings,uint64_t);
 bool(*visit_base_game_loaded)(void*,MarvelGameLoadedDeathOwner*,const void*settings); /* #18382 literal ret */
 /* Real native allocation + independent source identity at actual source
  * newarr/newobj occurrence. No fixture id or preexisting stock global. */
 bool(*register_allocation)(void*,MarvelGameLoadedDeathOwner*,MarvelDeathAllocation,const void*,size_t,uint64_t*);
 bool(*owns_allocation)(void*,const MarvelGameLoadedDeathOwner*,MarvelDeathAllocation,const void*,size_t,uint64_t);
 /* Actual source GameSettings._enemyDeathAnimation field write, prior to
  * temporary Dim CreateLerp allocation. Same object survives AppendFX. */
 bool(*store_enemy_animation)(void*,MarvelGameLoadedDeathOwner*,const void*settings,const MarvelDeathAnimation*);
 bool(*owns_enemy_animation)(void*,const MarvelGameLoadedDeathOwner*,const void*settings,const MarvelDeathAnimation*);
} MarvelGameLoadedDeathOps;
struct MarvelGameLoadedDeathOwner {
 const MarvelGameLoadedDeathOps*ops;
 const void*settings;
 MarvelCookedBytes source;
 uint64_t game_identity,generation;
 MarvelGameLoadedDeathSettings fields;
 MarvelDeathArray smooth_colors,dim_colors,appended_colors;
 MarvelDeathAnimation *smooth,*dim; /* actual separately allocated source objects */
 const MarvelDeathAnimation *enemy_death;
 unsigned smooth_count,dim_count;
 bool base_visited,field_stored,appended,ready,failed;
};
/* Pure exact existing source reader and original source math; no source
 * owner, field store or runtime allocation proof by these helpers alone. */
bool marvel_game_loaded_death_settings(MarvelCookedBytes,MarvelGameLoadedDeathSettings*);
bool marvel_game_loaded_death_counts(const MarvelGameLoadedDeathSettings*,unsigned*,unsigned*);
bool marvel_game_loaded_death_smooth(const MarvelGameLoadedDeathSettings*,uint8_t (*)[4],unsigned);
bool marvel_game_loaded_death_dim(const MarvelGameLoadedDeathSettings*,uint8_t (*)[4],unsigned);
bool marvel_game_loaded_death_build(MarvelGameLoadedDeathOwner*,const MarvelGameLoadedDeathOps*,const void*,MarvelCookedBytes,uint64_t game_id,uint64_t generation);
bool marvel_game_loaded_death_owns(const MarvelGameLoadedDeathOwner*);
const FlashAnim *marvel_game_loaded_death_get(const MarvelGameLoadedDeathOwner*);
#endif
#endif
