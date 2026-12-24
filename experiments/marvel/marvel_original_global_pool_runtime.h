#ifndef MARVEL_ORIGINAL_GLOBAL_POOL_RUNTIME_H
#define MARVEL_ORIGINAL_GLOBAL_POOL_RUNTIME_H
#include "marvel_original_global_pool_owner.h"
#include "marvel_attack_fx_runtime.h"
#include "marvel_particle_runtime_owner.h"
#include "marvel_newspaper_particle_owner.h"
/* Concrete product session global pool manager composing actual retained
 * class owners. Source Scene/coordinator owns thread identity and any later
 * independently materialized non-FX class pool extension. */
typedef struct MarvelOriginalGlobalPoolRuntime {
 MarvelOriginalGlobalPoolOwner dictionary;
 MarvelOriginalGlobalPoolOps ops;
 MarvelAttackFXRuntime *ordinary;
 MarvelParticleRuntimeOwner *particle;
 MarvelNewspaperParticleOwner *newspapers;
 void *source_ctx;
 bool (*read_current_game_thread)(void*,uint64_t*);
 bool (*owns_other_source_pool)(void*,const ScenePool*,uint64_t);
 void *instance_ctx;
 bool (*owns_instance_source_pool)(void*,const ScenePool*,uint64_t);
 void *hero_ctx;
 bool (*owns_hero_source_pool)(void*,const ScenePool*,uint64_t);
 /* Actual additional loose original ParticleFX owner (e.g. reached
  * SpawnDumpster). Independent physical class proof must not invoke
  * this dictionary recursively. GUID scan is separate exact source
  * member/typed owner proof, not a native array-index guess. */
 void *loose_particle_ctx;
 bool (*owns_loose_particle_source_pool)(void*,const ScenePool*,uint64_t);
 bool (*read_loose_particle_guid)(void*,MarvelCookedGuid,bool*);
 bool prepared;
} MarvelOriginalGlobalPoolRuntime;
bool marvel_original_global_pool_runtime_prepare(MarvelOriginalGlobalPoolRuntime*,MarvelAttackFXRuntime*,MarvelParticleRuntimeOwner*,uint64_t generation,void *source_ctx,
 bool(*read_current_game_thread)(void*,uint64_t*),bool(*owns_other_source_pool)(void*,const ScenePool*,uint64_t));
/* Attach actual distinct Newspaper class owner before first reached source
 * dynamic missing-pool registration. Does not create pool early. */
bool marvel_original_global_pool_runtime_attach_newspapers(MarvelOriginalGlobalPoolRuntime*,MarvelNewspaperParticleOwner*);
/* Actual source instance pool owner is a separate scene-lifetime class
 * owner and must provide nonrecursive class proof. */
bool marvel_original_global_pool_runtime_attach_instances(MarvelOriginalGlobalPoolRuntime*,void*,bool(*)(void*,const ScenePool*,uint64_t));
bool marvel_original_global_pool_runtime_attach_heroes(MarvelOriginalGlobalPoolRuntime*,void*,bool(*)(void*,const ScenePool*,uint64_t));
bool marvel_original_global_pool_runtime_attach_loose_particles(MarvelOriginalGlobalPoolRuntime*,void*,
 bool(*)(void*,const ScenePool*,uint64_t),bool(*)(void*,MarvelCookedGuid,bool*));
bool marvel_original_global_pool_runtime_register_mode(void*,ScenePool*,uint64_t,bool persistent);
bool marvel_original_global_pool_runtime_adopt_current(MarvelOriginalGlobalPoolRuntime*);
bool marvel_original_global_pool_runtime_begin(void*);
bool marvel_original_global_pool_runtime_end(void*);
bool marvel_original_global_pool_runtime_register(void*,ScenePool*,uint64_t);
bool marvel_original_global_pool_runtime_owns(void*,const ScenePool*,uint64_t);
#endif
