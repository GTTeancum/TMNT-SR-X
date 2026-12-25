#ifndef MARVEL_PRODUCT_PRELOAD_LEAVES_H
#define MARVEL_PRODUCT_PRELOAD_LEAVES_H
#include <stdatomic.h>
#include "marvel_stage01_source_preload_worker.h"
#include "marvel_product_source_reflection_cache.h"
#include "marvel_product_character_setup.h"
#include "marvel_gameinfo_hit_pool_owner.h"
#include "marvel_fallen_hero_pool_owner.h"
#include "marvel_native_spawn_sequence_owner.h"
typedef struct MarvelProductPreloadLeavesOps {
 void *ctx;
 bool (*owns_worker)(void*,const MarvelSourcePreloadWorker*);
 bool (*owns_globals)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 /* Actual global source ParisContentManager compressed-cache allocation. */
 bool (*bind_json_cache)(void*,const void *actual_empty_dictionary,uint64_t*);
 bool (*owns_json_cache)(void*,const void*,uint64_t);
 /* Actual original empty PreloadedGlobalAssets names dictionary and
  * DLCManager actual source Init/Reset owner. Context.Load is source empty. */
 bool (*owns_empty_global_names)(void*,uint64_t*);
 bool (*visit_dlc_load)(void*,uint64_t*);
 bool (*owns_dlc_load)(void*,uint64_t);
 /* Actual original AudioManager.Init full source event/property/backend
  * registry required, scalar playback/catalog alone cannot report done. */
 bool (*audio_init)(void*,uint64_t*);
 bool (*owns_audio_init)(void*,uint64_t);
 /* Prepare actual ordinary/hit/FallenHero source dependencies as needed
  * at actual AddPool occurrence, not preallocate native bodies. */
 bool (*ensure_gameinfo_dependencies)(void*,const MarvelGameInfoPreloadVisit*);
 bool (*begin_add_scope)(void*,const MarvelGameInfoPreloadVisit*);
 bool (*end_add_scope)(void*,const MarvelGameInfoPreloadVisit*);
 bool (*read_singleton)(void*,MarvelOriginalPreloadRole,bool*);
 /* Source worker Setup(false), not original global Load.Init. */
 bool (*attack_setup)(void*,uint64_t*);
 bool (*owns_attack_setup)(void*,uint64_t);
 /* Actual source CharacterManager.Setup owns complete global singleton
  * before creating its actual source palette/body class owner. */
 bool (*prepare_character_setup)(void*,MarvelProductCharacterSetup*);
 /* Concrete actual 60 source body receipt, after Setup.run exactly once.
  * Both callbacks supplied together by actual product HeroPreloadSession. */
 bool (*complete_character_setup)(void*,MarvelProductCharacterSetup*,uint64_t*);
 bool (*owns_character_setup_completion)(void*,const MarvelProductCharacterSetup*,uint64_t);
} MarvelProductPreloadLeavesOps;
typedef struct MarvelProductPreloadLeaves {
 const MarvelProductPreloadLeavesOps *ops;
 MarvelSourcePreloadOwner *workers;
 MarvelOriginalGlobalPoolRuntime *global;
 MarvelAttackFXRuntime *ordinary;
 MarvelGameInfoHitOwner *hits;
 MarvelFallenHeroPoolOwner *fallen;
 MarvelProductCharacterSetup *characters;
 MarvelNativeSpawnSequenceOwner *spawn;
 MarvelProductSourceReflectionCache *reflection;
 MarvelGameInfoPreloadPlan plan;
 MarvelGameInfoPreloadRuntime gameinfo;
 MarvelGameInfoPreloadOps gameinfo_ops;
 const MarvelSourcePreloadWorker *gameinfo_worker;
 struct {size_t count;uint64_t identity;} json_dictionary;
 uint64_t completion[MARVEL_PRELOAD_ROLE_COUNT],names_receipt,character_completion;
 volatile uint32_t *gameinfo_progress; /* stage, source ordinal, kind, current source state */
 bool ready;
 atomic_bool failed; /* sticky across actual source workers */
} MarvelProductPreloadLeaves;
/* Concrete actual SDL recursive source dictionary lock. Caller owns real
 * source GameObjectPoolManager ctor and actual source thread identity. */
typedef struct MarvelProductPoolLock {SDL_mutex *mutex;} MarvelProductPoolLock;
bool marvel_product_pool_lock_prepare(MarvelProductPoolLock*);
/* Actual global services identity allocator mutex can be shared with
 * pool source locks to serialize native lifetime IDs across workers. */
bool marvel_product_pool_lock_prepare_shared(MarvelProductPoolLock*,SDL_mutex *actual_identity_lock);
bool marvel_product_pool_lock_begin(void*);
bool marvel_product_pool_lock_end(void*);
bool marvel_product_preload_leaves_prepare(MarvelProductPreloadLeaves*,const MarvelProductPreloadLeavesOps*,MarvelSourcePreloadOwner*,
 MarvelOriginalGlobalPoolRuntime*,MarvelAttackFXRuntime*,MarvelGameInfoHitOwner*,MarvelFallenHeroPoolOwner*,MarvelProductCharacterSetup*,
 MarvelNativeSpawnSequenceOwner*,MarvelProductSourceReflectionCache*,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t);
bool marvel_product_preload_leaves_visit(void*,const MarvelSourcePreloadWorker*,size_t,MarvelOriginalPreloadResult*,uint64_t*);
bool marvel_product_preload_leaves_owns_result(void*,const MarvelSourcePreloadWorker*,size_t,MarvelOriginalPreloadResult,uint64_t);
bool marvel_product_preload_leaves_owns_completed(void*,const MarvelSourcePreloadWorker*,size_t,uint64_t);
bool marvel_product_preload_leaves_read_singleton(void*,MarvelOriginalPreloadRole,bool*);
#endif
