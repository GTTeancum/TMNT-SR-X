#ifndef MARVEL_STAGE01_ORDINARY_FX_SCENE_OWNER_H
#define MARVEL_STAGE01_ORDINARY_FX_SCENE_OWNER_H
#include "marvel_stage01_loose_scene_attachment.h"
#include "marvel_loose_fx_pool_owner.h"
#include "marvel_original_actor_spawn.h"
#include "marvel_original_global_pool_runtime.h"
typedef struct {
    MarvelLooseFXBody *fx;
    MarvelCookedGuid guid;
    MarvelSceneIdentity member,creator_member;
    Scene *source_scene;
    SceneObject *creator;
    uint64_t allocation,disposed_time;
    MarvelStage01LooseSceneBody attach_body;
    MarvelStage01LooseSceneAttachment attachment;
    MarvelProductExternalReceiver receiver;
    bool identity,disposed_time_valid,pending,linked18,lifecycle,creator_set,animation_set,flip_set,complete;
} MarvelStage01OrdinaryFXMember;
typedef struct {
    MarvelStage01ClassLocalScope *scope;
    MarvelOriginalGlobalPoolRuntime *global;
    MarvelSourceNewGuidOwner *guid_owner;
    MarvelProductPoolScope add_scope;
    MarvelLooseFXPoolOwner pool;
    MarvelLooseFXSourceOps pool_ops;
    MarvelOriginalActorSpawnOps spawn_ops;
    MarvelStage01OrdinaryFXMember members[MARVEL_LOOSE_FX_POOL_SIZE];
    void *asset_ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool prepared,failed;
    size_t delivered;
} MarvelStage01OrdinaryFXSceneOwner;
/* Actual original CubePickupSparks ordinary FX dynamic body. Source
 * actor/animation dependency prepared independently; actual pool created
 * only on real source frame3 event. Caller owns exact NativeAnimatedOps. */
bool marvel_stage01_ordinary_fx_scene_prepare(MarvelStage01OrdinaryFXSceneOwner*,MarvelStage01ClassLocalScope*,
    MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,MarvelRetainedAnimOwner*,const MarvelStage01NativeAnimatedOps*,
    MarvelCookedBytes actor,uint64_t*,void*,bool(*)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
/* Independent actual physical/source hooks for detached AnimatedBase and
 * global pool class proof. Never recurse through registry member. */
bool marvel_stage01_ordinary_fx_allocation(void*,const MarvelLooseFXBody*,bool attached,uint64_t);
bool marvel_stage01_ordinary_fx_read_scene(void*,const MarvelLooseFXBody*,const Scene**);
bool marvel_stage01_ordinary_fx_read_guid(void*,const MarvelLooseFXBody*,MarvelCookedGuid*);
bool marvel_stage01_ordinary_fx_link18(void*,MarvelLooseFXBody*);
bool marvel_stage01_ordinary_fx_pool_class(void*,const ScenePool*,uint64_t);
bool marvel_stage01_ordinary_fx_guid_exists(void*,MarvelCookedGuid,bool*);
bool marvel_stage01_ordinary_fx_pickup_can(void*,const MarvelStage01LivePickup*,uint64_t,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_stage01_ordinary_fx_pickup_deliver(void*,MarvelStage01LivePickup*,uint64_t,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
/* Original reached unlinked FX source Unspawn + layer removal. Actual
 * source pool retained and next source SpawnObject can reuse member. */
bool marvel_stage01_ordinary_fx_unspawn(MarvelStage01OrdinaryFXSceneOwner*,SceneObject*);
#endif
