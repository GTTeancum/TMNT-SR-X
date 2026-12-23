#ifndef MARVEL_NEWSPAPER_PARTICLE_OWNER_H
#define MARVEL_NEWSPAPER_PARTICLE_OWNER_H
#include "marvel_particle_fx_native.h"
#include "marvel_retained_anim_owner.h"
enum { MARVEL_NEWSPAPER_POOL_SIZE=5 };
typedef struct MarvelNewspaperParticleOwner MarvelNewspaperParticleOwner;
typedef struct MarvelNewspaperParticleSourceOps {
 void *ctx;
 bool (*owns_asset)(void*,MarvelCookedBytes original_key,MarvelCookedBytes actual_decoded,uint64_t generation);
 /* Real original global GameObjectPoolManager/Scene owner registration,
  * not an internal fake pointer. The scene source registry owns admission. */
 /* Exact original per-physical-member source identity immediately after
  * actual detached shell construction, before virtual Init. */
 bool (*prepare_member_identity)(void*,MarvelParticleFXNative*,size_t);
 /* Source DisposedTime set at reached source SetDisposed(true), before
  * the subsequent Active=false assignment. */
 bool (*record_disposed_transition)(void*,SceneObject*);
 bool (*register_pool)(void*,ScenePool*,uint64_t pool_generation);
 bool (*owns_pool)(void*,const ScenePool*,uint64_t pool_generation);
 bool (*read_disposed_time)(void*,const SceneObject*,uint64_t *);
} MarvelNewspaperParticleSourceOps;
struct MarvelNewspaperParticleOwner {
 MarvelRetainedAnimOwner *animations;
 const MarvelNewspaperParticleSourceOps *source_ops;
 MarvelParticleNativeProject project;
 MarvelParticleFXSource actor;
 MarvelParticleNativeProjectOps project_ops;
 MarvelParticleFXOwnerOps actor_ops;
 MarvelParticleFXNative pool[MARVEL_NEWSPAPER_POOL_SIZE];
 SceneObject *members[MARVEL_NEWSPAPER_POOL_SIZE];
 ScenePool native_pool;
 uint64_t generation,project_resource,project_lease,pool_generation,*serial;
 bool prepared,registered,failed;
};
bool marvel_newspaper_particle_prepare(MarvelNewspaperParticleOwner*,MarvelRetainedAnimOwner*,const MarvelNewspaperParticleSourceOps*,MarvelCookedBytes actual_actor,MarvelCookedBytes actual_project,uint64_t generation,uint64_t *durable_serial);
/* Actual missing source pool AddPoolInternal path size5 persistent at reached
 * custom Spawn. Eager class Init only; no scene admission or actual spawn. */
bool marvel_newspaper_particle_add_pool(MarvelNewspaperParticleOwner*,MarvelCookedBytes original_key,int32_t size,bool persistent);
bool marvel_newspaper_particle_owns_pool(const MarvelNewspaperParticleOwner*);
MarvelParticleFXNative *marvel_newspaper_particle_pick_disposed(MarvelNewspaperParticleOwner*);
bool marvel_newspaper_particle_owns_member(const MarvelNewspaperParticleOwner*,const MarvelParticleFXNative*);
/* Actual source Scene owner must first perform original admission/SetScene/
 * Disposed=false/InitialPosition/StartActive/Creator=null before this
 * native class Reset. Reached PostReset/Load/JustSpawned remain Scene owner. */
bool marvel_newspaper_particle_reset_admitted(MarvelNewspaperParticleOwner*,MarvelParticleFXNative*,Scene*,Vec3 source_initial);
bool marvel_newspaper_particle_release_detached(MarvelNewspaperParticleOwner*);
#endif
