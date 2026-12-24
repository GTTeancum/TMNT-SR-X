#ifndef MARVEL_GAMEINFO_PRELOAD_PLAN_H
#define MARVEL_GAMEINFO_PRELOAD_PLAN_H
#include "cooked_boot_settings.h"
#include "cooked_game_settings.h"
enum {MARVEL_GAMEINFO_PRELOAD_MAX_VISITS=256};
typedef enum MarvelGameInfoPreloadKind {MARVEL_PRELOAD_FALLEN_HERO,MARVEL_PRELOAD_SLOWED,MARVEL_PRELOAD_COSMIC_HOLD,
 MARVEL_PRELOAD_HIT_LIGHT,MARVEL_PRELOAD_HIT_BLOCKED,MARVEL_PRELOAD_HIT_ELECTRIC,MARVEL_PRELOAD_HIT_FIRE} MarvelGameInfoPreloadKind;
typedef struct MarvelGameInfoPreloadVisit {MarvelGameInfoPreloadKind kind;size_t source_index;MarvelCookedBytes key;int32_t count;bool persistent;} MarvelGameInfoPreloadVisit;
typedef struct MarvelGameInfoPreloadPlan {MarvelCookedBytes engine,game;MarvelGameInfoPreloadVisit visits[MARVEL_GAMEINFO_PRELOAD_MAX_VISITS];size_t count;uint64_t generation;bool prepared;} MarvelGameInfoPreloadPlan;
/* Exact typed original source plan. Borrow real immutable settings spans;
 * no native pool readiness until original worker actual execution. */
bool marvel_gameinfo_preload_plan_read(MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation,MarvelGameInfoPreloadPlan *);
typedef struct MarvelGameInfoPreloadOps {
 void *ctx;
 /* Actual original worker ThreadType2 reached and PreloadState bit4 set,
  * all returned settings remain the exact same original global sources. */
 bool (*owns_worker)(void*,const MarvelGameInfoPreloadPlan *);
 bool (*owns_settings)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 /* Actual GameObjectPoolManager AddPool(key,count,true) source call using
  * same actual global dictionary and original physical class owner. */
 bool (*add_original_pool)(void*,const MarvelGameInfoPreloadVisit *);
 bool (*owns_original_pool)(void*,const MarvelGameInfoPreloadVisit *);
} MarvelGameInfoPreloadOps;
typedef struct MarvelGameInfoPreloadRuntime {const MarvelGameInfoPreloadPlan *plan;const MarvelGameInfoPreloadOps *ops;size_t visits;bool started,complete,failed;} MarvelGameInfoPreloadRuntime;
bool marvel_gameinfo_preload_run(MarvelGameInfoPreloadRuntime *,const MarvelGameInfoPreloadPlan *,const MarvelGameInfoPreloadOps *);
bool marvel_gameinfo_preload_still_live(const MarvelGameInfoPreloadRuntime *);
#endif
