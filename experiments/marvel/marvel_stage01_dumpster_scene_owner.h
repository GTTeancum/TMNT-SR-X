#ifndef MARVEL_STAGE01_DUMPSTER_SCENE_OWNER_H
#define MARVEL_STAGE01_DUMPSTER_SCENE_OWNER_H
#include "marvel_stage01_loose_scene_attachment.h"
#include "marvel_loose_particle_pool_owner.h"
#include "marvel_original_actor_spawn.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_stage01_particle_child_links.h"
typedef struct {
    MarvelParticleFXNative *particle;
    MarvelCookedGuid guid;
    MarvelSceneIdentity member,creator_member;
    SceneObject *creator;
    Scene *source_scene;
    uint64_t allocation,disposed_time,spawn_visits,unspawn_visits;
    MarvelStage01LooseSceneBody attach_body;
    MarvelStage01LooseSceneAttachment attachment;
    MarvelProductExternalReceiver receiver;
    size_t source_ordinal;
    bool identity,disposed_time_valid,pending,has_focus,linked18,visible_proved,audible;
    bool lifecycle,creator_set,flip_set,complete,link_type_set,link_offset_set,source_linked;
} MarvelStage01DumpsterMember;
typedef struct {
    MarvelStage01ClassLocalScope *scope; /* NULL for genuine product */
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01ProductCommonOwner *common;
    void *camera_owner;
    bool(*visible_rect)(void*,const Scene*,Rect,bool*);
    MarvelOriginalGlobalPoolRuntime *global;
    MarvelSourceNewGuidOwner *guid_owner;
    MarvelProductPoolScope add_scope;
    MarvelLooseParticlePoolOwner pool;
    MarvelLooseParticlePoolSourceOps pool_ops;
    MarvelOriginalActorSpawnOps spawn_ops;
    MarvelParticleChildLinks *child_links;
    const char *actor_key,*project_key;
    bool cube_sparks;
    MarvelStage01DumpsterMember members[MARVEL_LOOSE_PARTICLE_POOL_SIZE];
    void *asset_ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    size_t delivered,collisions,total_delivered,total_collisions,unspawn_visits;
    unsigned reset_pass;
    volatile uint32_t *progress;
    bool prepared,failed;
} MarvelStage01DumpsterSceneOwner;
/* Authenticated actual four ordinal Breakable frame0 SpawnDumpster events
 * in source reverse Reset only. Native generic pooled source ownership
 * and source registration semantics are reusable; no source linked,
 * growing pool, subsequent Tick or later CubeSpark claim. */
bool marvel_stage01_dumpster_scene_prepare(MarvelStage01DumpsterSceneOwner*,MarvelStage01ClassLocalScope*,
    MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,
    MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_dumpster_scene_guid(void*,MarvelCookedGuid,bool*);
bool marvel_stage01_dumpster_scene_verify(const MarvelStage01DumpsterSceneOwner*,size_t*members,size_t*links);
bool marvel_stage01_dumpster_animation_can(void*,const MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_dumpster_animation_deliver(void*,MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
/* Actual second original loose actor/project source: CubeBreakable future
 * linked Spark. Prepare both owners before any registration, then attach
 * one shared authoritative global dictionary multiplexer. */
bool marvel_stage01_actor_particle_scene_prepare(MarvelStage01DumpsterSceneOwner*,MarvelStage01ClassLocalScope*,
    MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,
    MarvelParticleChildLinks*,bool cube_sparks,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*,void*,
    bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_actor_particle_pool_class(void*,const ScenePool*,uint64_t);
bool marvel_stage01_actor_particle_child(void*,const MarvelParticleFXNative*,MarvelSceneIdentity,uint64_t);
bool marvel_stage01_actor_particle_scene_prepare_product(MarvelStage01DumpsterSceneOwner*,MarvelStage01RoomOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,void*,bool(*)(void*,const Scene*,Rect,bool*),
    MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelParticleRuntimeOwner*,MarvelRetainedAnimOwner*,MarvelParticleChildLinks*,
    bool cube_sparks,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
bool marvel_stage01_actor_particle_read_allocation(const MarvelStage01DumpsterSceneOwner*,const SceneObject*,uint64_t*,bool*);
bool marvel_stage01_actor_particle_read_body(const MarvelStage01DumpsterSceneOwner*,const SceneObject*,const MarvelParticleFXNative**);
/* Actual repeated source registry SetScene and later Layer.Reset Unspawn.
 * Same persistent pool/member allocation and current source GUID retained. */
bool marvel_stage01_dumpster_scene_rebind_current(MarvelStage01DumpsterSceneOwner*,const MarvelStage01SourceRegistryRow*);
bool marvel_stage01_dumpster_scene_unspawn(MarvelStage01DumpsterSceneOwner*,SceneObject*);
bool marvel_stage01_dumpster_scene_begin_repeat(MarvelStage01DumpsterSceneOwner*);
#endif
