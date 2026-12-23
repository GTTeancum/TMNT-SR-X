#ifndef MARVEL_PARTICLE_RUNTIME_OWNER_H
#define MARVEL_PARTICLE_RUNTIME_OWNER_H
#include "marvel_particle_assets.h"
#include "marvel_particle_fx_native.h"
typedef struct MarvelParticleRuntimeProject {
 MarvelParticleNativeProject native;
 MarvelCookedBytes key;
 uint64_t resource,lease,generation;
} MarvelParticleRuntimeProject;
typedef struct MarvelParticleRuntimeOwner {
 MarvelParticleAssets assets;
 MarvelParticleRuntimeProject projects[3];
 MarvelParticleNativeProjectOps project_ops;
 MarvelParticleFXOwnerOps actor_ops;
 MarvelParticleFXSource spawn_bin;
 MarvelParticleFXNative pool[5];
 SceneObject *members[5];
 ScenePool registered_pool;
 uint64_t source_generation,next_id,pool_generation;
 bool prepared,has_spawn_bin;
 size_t add_visits,direct_count;
 const void* scene_source_owner;
 bool (*owns_scene_source)(const void *,const MarvelParticleFXSource *);
} MarvelParticleRuntimeOwner;
/* Actual source/native project resource owner. The independent original
 * caller must read exact source keys, hold decoded source spans alive,
 * and verify direct Scene row ownership. Detached SpawnBin has its own
 * actual typed loose source identity. */
bool marvel_particle_runtime_prepare(MarvelParticleRuntimeOwner *,MarvelCookedBytes asset_receipt,
    uint64_t actual_source_generation,const void *scene_owner,
    bool (*owns_scene_source)(const void *,const MarvelParticleFXSource *));
bool marvel_particle_runtime_load_animator(MarvelParticleRuntimeOwner *,MarvelCookedBytes original_key,MarvelCookedBytes decoded);
bool marvel_particle_runtime_load_project(MarvelParticleRuntimeOwner *,MarvelCookedBytes original_key,MarvelCookedBytes decoded);
bool marvel_particle_runtime_load_spawnbin(MarvelParticleRuntimeOwner *,MarvelCookedBytes actual_actor);
bool marvel_particle_runtime_prepare_direct_shell(MarvelParticleRuntimeOwner *,const MarvelParticleFXSource *,
    const char *name,MarvelParticleFXNative *);
bool marvel_particle_runtime_init_direct(MarvelParticleRuntimeOwner *,const MarvelParticleFXSource *,
    const char*name,Scene *,MarvelParticleFXNative *);
bool marvel_particle_runtime_add_spawnbin(MarvelParticleRuntimeOwner *,MarvelCookedBytes key,int32_t size,bool persistent);
bool marvel_particle_runtime_owns_spawnbin(MarvelParticleRuntimeOwner *,MarvelCookedBytes key,int32_t size,bool persistent);
bool marvel_particle_runtime_release_direct_detached(MarvelParticleRuntimeOwner *,MarvelParticleFXNative *);
bool marvel_particle_runtime_release_detached(MarvelParticleRuntimeOwner *);
#endif
