#ifndef MARVEL_STAGE01_ACTOR_PARTICLE_SOURCES_H
#define MARVEL_STAGE01_ACTOR_PARTICLE_SOURCES_H
#include "marvel_stage01_dumpster_scene_owner.h"
#include "marvel_stage01_ordinary_fx_scene_owner.h"
typedef struct {
    MarvelStage01DumpsterSceneOwner *dumpster,*cube;
    MarvelStage01OrdinaryFXSceneOwner *ordinary;
    bool(*ordinary_pool_class)(void*,const ScenePool*,uint64_t);
    bool(*ordinary_guid_exists)(void*,MarvelCookedGuid,bool*);
    MarvelParticleChildLinks links;
    MarvelParticleChildLink link_rows[MARVEL_LOOSE_PARTICLE_POOL_SIZE];
    bool prepared;
} MarvelStage01ActorParticleSources;
bool marvel_stage01_actor_particle_sources_prepare(MarvelStage01ActorParticleSources*,MarvelStage01DumpsterSceneOwner*,MarvelStage01DumpsterSceneOwner*,
    MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,
    MarvelCookedBytes dumpster_actor,MarvelCookedBytes dumpster_project,MarvelCookedBytes cube_actor,MarvelCookedBytes cube_project,
    uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_actor_particle_sources_attach_ordinary(MarvelStage01ActorParticleSources*,MarvelStage01OrdinaryFXSceneOwner*,
    bool(*)(void*,const ScenePool*,uint64_t),bool(*)(void*,MarvelCookedGuid,bool*));
bool marvel_stage01_actor_particle_sources_guid(void*,MarvelCookedGuid,bool*);
bool marvel_stage01_actor_particle_sources_can(void*,const MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_actor_particle_sources_deliver(void*,MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_actor_particle_sources_verify_initial(const MarvelStage01ActorParticleSources*,size_t*,size_t*);
bool marvel_stage01_actor_particle_sources_prepare_product(MarvelStage01ActorParticleSources*,MarvelStage01DumpsterSceneOwner*,MarvelStage01DumpsterSceneOwner*,
    MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,void*,bool(*)(void*,const Scene*,Rect,bool*),
    MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,MarvelCookedBytes,
    MarvelCookedBytes,MarvelCookedBytes,MarvelCookedBytes,uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_actor_particle_sources_allocation(void*,const SceneObject*,uint64_t*,bool*);
bool marvel_stage01_actor_particle_sources_read_body(void*,const SceneObject*,const MarvelParticleFXNative**);
#endif
