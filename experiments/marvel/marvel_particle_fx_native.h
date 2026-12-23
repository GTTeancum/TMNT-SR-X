#ifndef MARVEL_PARTICLE_FX_NATIVE_H
#define MARVEL_PARTICLE_FX_NATIVE_H
#include "marvel_particle_project_native.h"
#include "cooked_stage01_roles.h"
typedef struct MarvelParticleFXDefinition {
 MarvelCookedBytes project_key;
 float delay,time_limit;
} MarvelParticleFXDefinition;
typedef struct MarvelParticleFXSource {
 MarvelCookedObjectPrefix prefix;
 MarvelCookedReader tail;
 MarvelCookedBytes complete_source; /* nonempty for actual loose actor */
 MarvelParticleFXDefinition defs[PARTICLEFX_MAX_SYSTEMS];
 size_t count;
 float time_limit;
 bool start_auto_scroll;
 uint64_t source_generation,source_owner;
} MarvelParticleFXSource;
/* Actual typed flat loose object or same original Scene row bound tail. */
bool marvel_particle_fx_source_read(const MarvelCookedObjectPrefix *,MarvelCookedReader,
    uint64_t source_generation,uint64_t source_owner,MarvelParticleFXSource *);
bool marvel_particle_fx_loose_read(MarvelCookedBytes,uint64_t source_generation,uint64_t source_owner,
    MarvelParticleFXSource *);

typedef struct MarvelParticleProjectView {
 MarvelCookedBytes actual_key;
 MarvelParticleNativeProject *project;
 uint64_t resource,lease,generation;
} MarvelParticleProjectView;
typedef struct MarvelParticleFXOwnerOps {
 void *ctx;
 bool (*owns_source)(void *,const MarvelParticleFXSource *);
 bool (*load_original_project)(void *,const MarvelParticleFXSource *,size_t,
                                MarvelCookedBytes,MarvelParticleProjectView *);
 bool (*owns_original_project)(void *,const MarvelParticleFXSource *,size_t,const MarvelParticleProjectView *);
 /* Original repeated ParticleSystem.Init/LoadAnimations over exactly
  * this source pattern list and actual retained data. No fake bool. */
 bool (*init_original_project_data)(void *,const MarvelParticleProjectView *);
} MarvelParticleFXOwnerOps;
typedef struct MarvelParticleFXNative {
 const MarvelParticleFXSource *source;
 const MarvelParticleFXOwnerOps *ops;
 MarvelParticleProjectView projects[PARTICLEFX_MAX_SYSTEMS];
 LvlParticleFX data;
 LvlObject object;
 ParticleFX native;
 bool shell_prepared,initialized;
} MarvelParticleFXNative;
/* Exact original physical class shell admitted inactive/not Initialized
 * before source virtual Init. No project load, no native systems. */
bool marvel_particle_fx_native_prepare_shell(MarvelParticleFXNative *,const MarvelParticleFXSource *,
    const MarvelParticleFXOwnerOps *,bool pooled,const char *name);
/* Actual detached native ParticleFX carrier + original two ordered
 * project Init visits, then actual Reset pending with zero emitters.
 * Does not append Scene, spawn particles, render, or claim stock Tick.
 * Caller owns exact pooled identity/name and actual source/Scene owner. */
bool marvel_particle_fx_native_init(MarvelParticleFXNative *,const MarvelParticleFXSource *,
    const MarvelParticleFXOwnerOps *,bool pooled,const char *name,Scene *);
bool marvel_particle_fx_native_is_live(const MarvelParticleFXNative *);
#endif
