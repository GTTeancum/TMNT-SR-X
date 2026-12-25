#ifndef MARVEL_PRODUCT_LATE_SAVE_WORKER_H
#define MARVEL_PRODUCT_LATE_SAVE_WORKER_H
#include "marvel_product_initial_save_owner.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_stage01_product_paris_tick.h"
/* Same actual SaveSystemBase singleton/list/lock as original ctor.
 * Original SaveSystem.Tick -> DoLoad -> one true SDL worker, no saves
 * written or accepted legal prompt in this fresh missing-file route. */
typedef struct MarvelProductLateSaveWorker {
 MarvelProductInitialSaveOwner*system;
 MarvelProductPlayerSaveRegistry*players;
 MarvelProductParisTick*paris;
 SDL_Thread*thread;
 SDL_TLSID tls;
 SDL_atomic_t state; /* 0 never,1 alive,2 stopped,3 fault,4 joined */
 SDL_threadID worker_thread;
 uint64_t last_outer;
 size_t worker_visits,joined_visits;
 bool prepared;
} MarvelProductLateSaveWorker;
bool marvel_product_late_save_prepare(MarvelProductLateSaveWorker*,MarvelProductInitialSaveOwner*,MarvelProductPlayerSaveRegistry*,MarvelProductParisTick*);
bool marvel_product_late_save_tick(MarvelProductLateSaveWorker*,uint64_t,float);
bool marvel_product_late_save_request(void*,unsigned,const MarvelSourceSaveGame*);
bool marvel_product_late_save_missing(void*,unsigned,const MarvelSourceSaveGame*);
bool marvel_product_late_save_missing_global(void*,const MarvelSourceSaveGame*);
bool marvel_product_late_save_loading(void*,bool*);
bool marvel_product_late_save_saving(void*,const MarvelProductInitialSaveOwner*,bool*);
#endif
