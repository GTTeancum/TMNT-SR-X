#ifndef MARVEL_PRODUCT_ACHIEVEMENT_OWNER_H
#define MARVEL_PRODUCT_ACHIEVEMENT_OWNER_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_product_local_services.h"
#include <SDL_thread.h>
#include <SDL_atomic.h>
enum {MARVEL_ORIGINAL_ACHIEVEMENTS=35};
typedef enum MarvelProductAchievementKind {MARVEL_ACH_BASE,MARVEL_ACH_STORY,MARVEL_ACH_STAT,MARVEL_ACH_TEAM,MARVEL_ACH_CHALLENGES,MARVEL_ACH_CAST} MarvelProductAchievementKind;
typedef struct MarvelProductAchievementRow {
 const char *name,*stage;
 char title[72],description[72];
 uint64_t id;
 MarvelProductAchievementKind kind;
 int32_t stat,requirement;
 bool hidden,initialized;
} MarvelProductAchievementRow;
typedef struct MarvelProductAchievementOps {
 void *ctx;
 bool (*owns_native_manager)(void*,uint64_t,uint64_t);
 bool (*read_actual_steam_initialized)(void*,bool*);
 bool (*read_actual_cpu_count)(void*,unsigned*);
 /* Original SaveSystem.ThreadLock / GetSaves<StatsAchievementsSave>
  * false filter, InitAchievements per existing native source save object. */
 bool (*initialize_actual_existing_saves)(void*,const MarvelProductAchievementRow*,size_t,size_t*);
 bool (*owns_existing_save_initialization)(void*,size_t);
 /* Original CompleteCast Init reaches GetSingleton even before source
  * CharacterManager global tail. Exact same actual character catalog. */
 bool (*read_actual_character_dlc)(void*,const MarvelStage01CharacterInfo*,bool*);
 /* Source derived Init registers two actual logical callback subscribers
  * (Steam provider absent; no external calls or claimed Steam handles). */
 bool (*register_local_callback)(void*,uint64_t,unsigned,uint64_t*);
 bool (*owns_local_callback)(void*,uint64_t,unsigned,uint64_t);
} MarvelProductAchievementOps;
typedef struct MarvelProductAchievementOwner {
 const MarvelProductAchievementOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelProductLocalServices *local;
 MarvelCookedBytes game;
 MarvelProductAchievementRow rows[MARVEL_ORIGINAL_ACHIEVEMENTS];
 uint64_t manager,epoch,receipt[3],callbacks[2],*serial;
 size_t count,initialized,save_count;
 SDL_mutex *lock;
 SDL_Thread *thread;
 SDL_threadID thread_id;
 SDL_atomic_t stop,started,thread_failed,wait_visits;
 bool prepared,validated,added,ready,can_unlock,failed;
} MarvelProductAchievementOwner;
bool marvel_product_achievement_prepare(MarvelProductAchievementOwner*,const MarvelProductAchievementOps*,MarvelProductGlobalServices*,MarvelProductLocalServices*,MarvelCookedBytes,uint64_t,uint64_t,uint64_t*);
bool marvel_product_achievement_visit(void*,MarvelSourceGlobalBootStep,uint64_t*);
bool marvel_product_achievement_owns(void*,MarvelSourceGlobalBootStep,uint64_t);
bool marvel_product_achievement_shutdown(MarvelProductAchievementOwner*);
#endif
