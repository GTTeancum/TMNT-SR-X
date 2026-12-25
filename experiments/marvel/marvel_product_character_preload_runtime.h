#ifndef MARVEL_PRODUCT_CHARACTER_PRELOAD_RUNTIME_H
#define MARVEL_PRODUCT_CHARACTER_PRELOAD_RUNTIME_H
#include "marvel_product_boot_worker_owner.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_stage01_product_hero_preload_session.h"
/* Actual normal Boot CharacterManagerPreload leaf. Same original worker,
 * global source singleton/catalog, native renderer/global dictionary.
 * No isolated diagnostic Manager, duplicated Setup, fake readiness. */
typedef struct MarvelProductCharacterPreloadRuntimeOps {
 void *ctx;
 bool (*read_original_game_info_difficulty)(void*,int32_t*);
 bool (*guid_exists_other_global)(void*,MarvelCookedGuid,bool*);
 bool (*attach_actual_rocket_owner)(void*,MarvelOriginalGlobalPoolRuntime*,MarvelRocketParticleOwner*);
 bool (*owns_reached_draw)(void*,const MarvelStage01BodyInput*,const AnimSet*,unsigned,unsigned);
 bool (*owns_admitted_rocket)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 bool (*prepare_actual_body_resources)(void*);
 bool (*unlink_global_original_messages)(void*,MarvelStage01DetachedBody*,bool ctor);
 void (*fault)(void*,const char*);
} MarvelProductCharacterPreloadRuntimeOps;
typedef struct MarvelProductCharacterPreloadRuntime {
 const MarvelProductCharacterPreloadRuntimeOps *ops;
 MarvelProductGlobalServices *globals; MarvelProductBootWorkerOwner *workers;
 MarvelProductBootRenderer *renderer; MarvelProductPreloadLeaves *leaves;
 MarvelStage01ProductCommonOwner *common; const MarvelProductCommonHooks *common_hooks;
 MarvelOriginalGlobalPoolRuntime *pools; MarvelProductHeroPreloadSession *session;
 MarvelProductHeroPreloadOps session_ops;
 MarvelStage01CommonRuntimeActor *common_rows;size_t common_capacity;
 MarvelProductCommonLink *links;size_t link_capacity,hero_capacity;
 SDL_threadID main_thread; uint64_t completion;
 bool prepared,started,completed,failed;
} MarvelProductCharacterPreloadRuntime;
bool marvel_product_character_preload_runtime_prepare(MarvelProductCharacterPreloadRuntime*,const MarvelProductCharacterPreloadRuntimeOps*,
 MarvelProductGlobalServices*,MarvelProductBootWorkerOwner*,MarvelProductBootRenderer*,MarvelProductPreloadLeaves*,
 MarvelStage01ProductCommonOwner*,const MarvelProductCommonHooks*,MarvelOriginalGlobalPoolRuntime*,MarvelProductHeroPreloadSession*,
 MarvelStage01CommonRuntimeActor*,size_t,MarvelProductCommonLink*,size_t,size_t hero_capacity);
bool marvel_product_character_preload_runtime_owns_current(void*);
bool marvel_product_character_preload_runtime_setup(void*,MarvelProductCharacterSetup*);
bool marvel_product_character_preload_runtime_complete(void*,MarvelProductCharacterSetup*,uint64_t*);
bool marvel_product_character_preload_runtime_owns_completed(void*,const MarvelProductCharacterSetup*,uint64_t);
/* Same actual original empty PlayerManager created by original Popup,
 * exact canonical catalog now bound, before first genuine AddPlayer. */
bool marvel_product_character_preload_runtime_attach_players(MarvelProductCharacterPreloadRuntime*,void*,
 bool(*owns_actual_ctor)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*));
#endif
