#ifndef MARVEL_STAGE01_ACTOR_PARTICLE_SOURCES_H
#define MARVEL_STAGE01_ACTOR_PARTICLE_SOURCES_H
#include "marvel_stage01_dumpster_scene_owner.h"
typedef struct {
    MarvelStage01DumpsterSceneOwner *dumpster,*cube;
    MarvelParticleChildLinks links;
    MarvelParticleChildLink link_rows[MARVEL_LOOSE_PARTICLE_POOL_SIZE];
    void *ordinary_ctx;
    bool (*ordinary_pool_class)(void*,const ScenePool*,uint64_t);
    bool (*ordinary_guid)(void*,MarvelCookedGuid,bool*);
    bool prepared;
} MarvelStage01ActorParticleSources;
bool marvel_stage01_actor_particle_sources_prepare(MarvelStage01ActorParticleSources*,MarvelStage01DumpsterSceneOwner*,MarvelStage01DumpsterSceneOwner*,
    MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,
    MarvelCookedBytes dumpster_actor,MarvelCookedBytes dumpster_project,MarvelCookedBytes cube_actor,MarvelCookedBytes cube_project,
    uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_actor_particle_sources_guid(void*,MarvelCookedGuid,bool*);
bool marvel_stage01_actor_particle_sources_can(void*,const MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_actor_particle_sources_deliver(void*,MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_actor_particle_sources_verify_initial(const MarvelStage01ActorParticleSources*,size_t*,size_t*);
bool marvel_stage01_actor_particle_sources_attach_ordinary(MarvelStage01ActorParticleSources*,void*,bool(*)(void*,const ScenePool*,uint64_t),bool(*)(void*,MarvelCookedGuid,bool*));
#endif
