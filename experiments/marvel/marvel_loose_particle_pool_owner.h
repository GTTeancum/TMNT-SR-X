#ifndef MARVEL_LOOSE_PARTICLE_POOL_OWNER_H
#define MARVEL_LOOSE_PARTICLE_POOL_OWNER_H
#include "marvel_particle_runtime_owner.h"
#include "marvel_retained_anim_owner.h"
enum {MARVEL_LOOSE_PARTICLE_POOL_SIZE=5, MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE=20, MARVEL_ROCKET_PARTICLE_POOL_SIZE=8};
typedef struct MarvelLooseParticlePoolOwner MarvelLooseParticlePoolOwner;
/* Original Scene/global dictionary owns physical member identity, source
 * authored Guid, actual DisposedTime transitions, registration/collision
 * policy, and source Scene/Creator attachment. Asset owner never invents
 * a unique authored Guid before actual source Register. */
typedef struct MarvelLooseParticlePoolSourceOps {
 void *ctx;
 bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 bool (*prepare_member_identity)(void*,MarvelLooseParticlePoolOwner*,MarvelParticleFXNative*,size_t);
 bool (*record_disposed_transition)(void*,MarvelLooseParticlePoolOwner*,SceneObject*);
 bool (*register_pool)(void*,MarvelLooseParticlePoolOwner*,ScenePool*,uint64_t,bool persistent);
 bool (*owns_pool)(void*,const MarvelLooseParticlePoolOwner*,const ScenePool*,uint64_t,bool persistent);
 bool (*read_disposed_time)(void*,const MarvelLooseParticlePoolOwner*,const SceneObject*,uint64_t*);
 bool (*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
} MarvelLooseParticlePoolSourceOps;
struct MarvelLooseParticlePoolOwner {
 MarvelParticleRuntimeOwner *shared_particles; /* original existing MPAB master(s) */
 MarvelRetainedAnimOwner *extra_animations;    /* exact additional canonical master(s), no duplicates */
 const MarvelLooseParticlePoolSourceOps *source_ops;
 MarvelParticleNativeProject project;
 MarvelParticleFXSource actor;
 MarvelParticleNativeProjectOps project_ops;
 MarvelParticleFXOwnerOps actor_ops;
 char actor_key[128];
 MarvelCookedBytes project_key;
 /* Exact actual AddPool allocation, stable until genuine retirement.
  * Default dynamic room source count remains five; global ParticleHit is20. */
 MarvelParticleFXNative *pool;
 SceneObject **members;
 size_t configured_count;
 ScenePool native_pool;
 uint64_t generation,source_owner,project_resource,project_lease,pool_generation,*serial;
 size_t actual_add_visits;
 volatile uint32_t *guest_progress;
 bool prepared,registered,failed;
};
/* Exact source actor and exact one typed project. Borrow genuine existing
 * source/native shared MPAB art or independently retained extra art.
 * No source pool constructed until reached original AddPoolInternal. */
bool marvel_loose_particle_pool_prepare(MarvelLooseParticlePoolOwner *,
 MarvelParticleRuntimeOwner *shared_particles,MarvelRetainedAnimOwner *extra_animations,
 const MarvelLooseParticlePoolSourceOps *,MarvelCookedBytes actor_key,MarvelCookedBytes actual_actor,
 MarvelCookedBytes original_project_key,MarvelCookedBytes actual_project,uint64_t generation,uint64_t *serial);
/* Original GameInfoPreloadables four source ParticleHit requests use20.
 * Size is a reached original request contract, not a default increase.
 * No physical members allocated before AddPool; existing wrapper uses5. */
bool marvel_loose_particle_pool_prepare_sized(MarvelLooseParticlePoolOwner *,
 MarvelParticleRuntimeOwner *,MarvelRetainedAnimOwner *,const MarvelLooseParticlePoolSourceOps *,
 MarvelCookedBytes actor_key,MarvelCookedBytes actual_actor,
 MarvelCookedBytes original_project_key,MarvelCookedBytes actual_project,uint64_t generation,uint64_t *serial,size_t exact_count);
/* Exact original source actor/project and all actual retained native
 * pattern assets, without creating a physical pool or original Init visit. */
bool marvel_loose_particle_pool_source_ready(MarvelLooseParticlePoolOwner *);
bool marvel_loose_particle_pool_add(MarvelLooseParticlePoolOwner *,MarvelCookedBytes exact_key,int32_t size,bool persistent);
bool marvel_loose_particle_pool_owns(const MarvelLooseParticlePoolOwner *);
bool marvel_loose_particle_pool_owns_member(const MarvelLooseParticlePoolOwner *,const MarvelParticleFXNative *);
MarvelParticleFXNative *marvel_loose_particle_pool_pick_disposed(MarvelLooseParticlePoolOwner *);
bool marvel_loose_particle_pool_reset_admitted(MarvelLooseParticlePoolOwner *,MarvelParticleFXNative *,Scene *,Vec3 actual_initial);
typedef struct MarvelLooseParticleFrameObservation {
 float time_alive,initial_x,initial_y,initial_z,system_x,system_y,system_z;
 int emitters,particles;
 bool pending_start,source_fault,finished,active,flipped;
} MarvelLooseParticleFrameObservation;
bool marvel_loose_particle_pool_frame_read(const MarvelLooseParticlePoolOwner *,const MarvelParticleFXNative *,const Scene *,MarvelLooseParticleFrameObservation *);
/* Actual source scope dictionary deregistered and all physical members
 * removed from real source Scene/registry before native project free.
 * Callback independently proves that exact owner and no remaining users. */
bool marvel_loose_particle_pool_retire(MarvelLooseParticlePoolOwner *,void *,
 bool (*owns_retired)(void *,const MarvelLooseParticlePoolOwner *));
#endif
