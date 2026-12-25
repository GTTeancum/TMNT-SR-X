#ifndef MARVEL_GAMEINFO_HIT_POOL_OWNER_H
#define MARVEL_GAMEINFO_HIT_POOL_OWNER_H
#include "marvel_gameinfo_preload_plan.h"
#include "marvel_loose_particle_pool_owner.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_source_identity_time.h"
typedef struct MarvelGameInfoHitInput {MarvelCookedBytes actor_key,actor,project_key,project;} MarvelGameInfoHitInput;
typedef struct MarvelGameInfoHitMember {const MarvelParticleFXNative *particle;MarvelCookedGuid authored_guid;uint64_t allocation,disposed_time;bool prepared,disposed_recorded;} MarvelGameInfoHitMember;
typedef struct MarvelGameInfoHitOwner {
 MarvelLooseParticlePoolOwner pool[4];
 MarvelLooseParticlePoolSourceOps source_ops;
 MarvelGameInfoHitMember member[4][MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE];
 MarvelOriginalGlobalPoolRuntime *global;
 MarvelRetainedAnimOwner *animations;
 MarvelSourceNewGuidOwner *guid;
 const MarvelGameInfoPreloadPlan *plan;
 void *source_ctx;
 bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 bool (*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 uint64_t generation,*serial;
 bool prepared,failed,per_visit;
} MarvelGameInfoHitOwner;
/* Prepare exact four authored source ParticleFX projects and shared real
 * native art owner; no pool body allocated before actual worker AddPool. */
bool marvel_gameinfo_hit_owner_prepare(MarvelGameInfoHitOwner*,const MarvelGameInfoPreloadPlan*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,uint64_t *serial,MarvelRetainedAnimOwner*,const MarvelGameInfoHitInput[4],void*,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*));
/* Product source GameInfo worker: reserve exact four typed visit slots,
 * no original asset reads or native art loads. Reached per-visit prepare
 * accepts only the corresponding original actor/project source and actual
 * shared native art (caller must acquire exact source key at this visit). */
bool marvel_gameinfo_hit_owner_reserve(MarvelGameInfoHitOwner*,const MarvelGameInfoPreloadPlan*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,uint64_t*,MarvelRetainedAnimOwner*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*));
bool marvel_gameinfo_hit_owner_prepare_one(MarvelGameInfoHitOwner*,const MarvelGameInfoPreloadVisit*,const MarvelGameInfoHitInput*);
/* Register in actual global dictionary while caller owns original source lock. */
bool marvel_gameinfo_hit_owner_add(MarvelGameInfoHitOwner*,const MarvelGameInfoPreloadVisit*);
bool marvel_gameinfo_hit_owner_owns(MarvelGameInfoHitOwner*,const MarvelGameInfoPreloadVisit*);
/* Nonrecursive class proof for global dictionary's real source aggregator. */
bool marvel_gameinfo_hit_owner_class(void*,const ScenePool*,uint64_t);
bool marvel_gameinfo_hit_owner_guid_exists(void*,MarvelCookedGuid,bool*);
#endif
