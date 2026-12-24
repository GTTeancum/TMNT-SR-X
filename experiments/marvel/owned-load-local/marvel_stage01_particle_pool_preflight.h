#ifndef MARVEL_STAGE01_PARTICLE_POOL_PREFLIGHT_H
#define MARVEL_STAGE01_PARTICLE_POOL_PREFLIGHT_H
#include "marvel_particle_runtime_owner.h"
#include "marvel_stage01_source_admission.h"
typedef struct {
    MarvelParticleRuntimeOwner *owner;
    MarvelCookedBytes receipt,projects[3],animators[3],spawn_bin;
    uint8_t project_storage[3][32768],animator_storage[3][8192],spawn_storage[8192];
    uint32_t step,decoded_projects,loaded_animators,bound_projects,typed_fields,patterns,
        bound_pattern_resources,detached_bodies,disposed_instances,add_visits;
    uint64_t source_generation;
    bool pool_live;
    const void *scene_authority;
    bool (*owns_scene_source)(const void *,const MarvelParticleFXSource *);
} MarvelStage01ParticlePoolPreflight;
/* Real exact original projectile/garbage ParticleFX project resources and
 * actual detached source SpawnBin pool5 Init + pooled Dispose (instance list cleared). The other projects are
 * separately bound for readiness only; no fake direct Scene actors, no
 * Tick/particles emitted or Character.Init. */
bool marvel_stage01_particle_pool_preflight(MarvelStage01ParticlePoolPreflight *,
    const MarvelStage01SourceAdmission *,uint64_t *serial,uint8_t *stream,size_t window,
    char *path,size_t path_capacity);
#endif
