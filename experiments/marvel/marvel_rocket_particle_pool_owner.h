#ifndef MARVEL_ROCKET_PARTICLE_POOL_OWNER_H
#define MARVEL_ROCKET_PARTICLE_POOL_OWNER_H
#include "marvel_stage01_body_template_input.h"
#include "marvel_loose_particle_pool_owner.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_source_identity_time.h"
typedef struct MarvelRocketParticleInput {MarvelCookedBytes actor_key,actor,project_key,project;} MarvelRocketParticleInput;
typedef struct MarvelRocketParticleMember {const MarvelParticleFXNative *particle;MarvelCookedGuid authored_guid;uint64_t allocation,disposed_time;bool prepared,disposed_recorded;} MarvelRocketParticleMember;
typedef struct MarvelRocketParticleOwner {
 MarvelLooseParticlePoolOwner pool[2];
 MarvelLooseParticlePoolSourceOps source_ops;
 MarvelRocketParticleMember member[2][MARVEL_ROCKET_PARTICLE_POOL_SIZE];
 MarvelOriginalGlobalPoolRuntime *global;
 MarvelSourceNewGuidOwner *guid;
 void *source_ctx;
 bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
 bool (*owns_body_input)(void*,const MarvelStage01BodyInput*);
 bool (*owns_reached_add)(void*,const MarvelStage01BodyInput*,MarvelCookedBytes);
 bool (*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 uint64_t generation,*serial;
 bool prepared,failed;
} MarvelRocketParticleOwner;
/* Actual original Rocket source actor/project + real retained strict native
 * small Rocket/Fumes art, actual same product source global dictionary.
 * No member allocated before original RocketRacoon.Init AddPool8. */
bool marvel_rocket_particle_owner_prepare(MarvelRocketParticleOwner*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,uint64_t *serial,MarvelRetainedAnimOwner*,const MarvelRocketParticleInput[2],void*,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_body_input)(void*,const MarvelStage01BodyInput*),bool(*owns_reached_add)(void*,const MarvelStage01BodyInput*,MarvelCookedBytes),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*));
/* Independent actual source class resource proof before native Player Init. */
bool marvel_rocket_particle_owner_owns_body_resources(void*,const MarvelStage01BodyInput*);
/* Actual original class source AddPool8 under same real source lock. */
bool marvel_rocket_particle_owner_add(MarvelRocketParticleOwner*,const MarvelStage01BodyInput*,MarvelCookedBytes,int32_t,bool);
bool marvel_rocket_particle_owner_owns(MarvelRocketParticleOwner*,const MarvelStage01BodyInput*,MarvelCookedBytes,int32_t,bool);
bool marvel_rocket_particle_owner_class(void*,const ScenePool*,uint64_t);
bool marvel_rocket_particle_owner_guid_exists(void*,MarvelCookedGuid,bool*);
#endif
