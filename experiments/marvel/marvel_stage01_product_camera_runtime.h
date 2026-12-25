#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_RUNTIME_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_RUNTIME_H
#include "marvel_stage01_product_camera_lifecycle.h"
#include "marvel_stage01_product_camera_base.h"
#include "marvel_stage01_product_camera_messages.h"
#include "marvel_stage01_product_camera_targets.h"
#include "marvel_stage01_product_cinematic_owner.h"
#include "marvel_stage01_eager_session.h"
/* Actual source Camera/CamBlock, sole Max typed CP program owner and
 * selected source PlayerManager. Independent source services must be
 * live; no CLASS_PROOF roster/authority or synthetic scene id. */
typedef struct MarvelStage01ProductCameraRuntimeHooks {
    void*ctx;
    bool(*owns_selected_players)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
    bool(*read_custom_wave_value)(void*,const MarvelStage01RoomOwner*,int32_t*);
    bool(*read_current_camera_state)(void*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelClassCameraState*);
    bool(*update_original_position)(void*,const MarvelStage01RoomOwner*,CameraObject*,float);
} MarvelStage01ProductCameraRuntimeHooks;
typedef struct MarvelStage01ProductCameraRuntime {
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelStage01EagerSession*eager;
    MarvelStage01ProductCinematicOwner*cinematics;
    MarvelSourcePlayerManager*players;
    const MarvelStage01ProductCameraRuntimeHooks*hooks;
    const MarvelStage01ProductCameraBaseSource*base_source;
    MarvelStage01ProductCameraBaseSource actual_base_ops;
    uint64_t*serial;
    MarvelStage01ClassCamBlocks blocks;
    MarvelStage01ProductCameraOwner camera;
    MarvelStage01ProductCameraBase base;
    MarvelStage01ProductCameraMessages messages;
    MarvelStage01ProductCameraTargets targets;
    MarvelStage01ProductCameraLifecycle lifecycle;
    MarvelStage01ClassCamBlockOps block_ops;
    MarvelStage01ClassCameraOps camera_ops;
    MarvelStage01ProductCameraTargetSource target_ops;
    const SceneObject*post_reset_block;
    size_t post_reset_ordinal,post_reset_blocks,active_writes,message35_visits,starting_permission_visits;
    size_t first_post_reset_blocks,first_active_writes,first_message35_visits;
    bool prepared,factory_bound,targets_bound,failed;
} MarvelStage01ProductCameraRuntime;
/* Actual RoomOwner STAGED, before any physical shell. */
bool marvel_stage01_product_camera_runtime_prepare(MarvelStage01ProductCameraRuntime*,MarvelStage01RoomOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,MarvelStage01EagerSession*,MarvelStage01ProductCinematicOwner*,
    MarvelSourcePlayerManager*,const MarvelStage01ProductCameraBaseSource*,const MarvelStage01ProductCameraRuntimeHooks*,uint64_t*);
/* Actual source table candidate and native shell dispatch. */
bool marvel_stage01_product_camera_runtime_construct(MarvelStage01ProductCameraRuntime*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,SceneObject**,bool*handled);
bool marvel_stage01_product_camera_runtime_qualify(MarvelStage01ProductCameraRuntime*,const MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const SceneObject*,bool*handled);
/* After actual complete factory admission; before original source Init. */
bool marvel_stage01_product_camera_runtime_bind(MarvelStage01ProductCameraRuntime*);
bool marvel_stage01_product_camera_runtime_init(MarvelStage01ProductCameraRuntime*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,bool*handled);
bool marvel_stage01_product_camera_runtime_visit(MarvelStage01ProductCameraRuntime*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,MarvelStage01SourceActorVisit,bool*handled);
bool marvel_stage01_product_camera_runtime_begin_repeat(MarvelStage01ProductCameraRuntime*,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_product_camera_runtime_reset(void*,MarvelStage01RoomOwner*,CameraObject*);
bool marvel_stage01_product_camera_runtime_verify(MarvelStage01ProductCameraRuntime*);
bool marvel_stage01_product_camera_runtime_rebind_targets(MarvelStage01ProductCameraRuntime*);
bool marvel_stage01_product_camera_runtime_targets(MarvelStage01ProductCameraRuntime*,MarvelClassCameraTarget*,size_t);
bool marvel_stage01_product_camera_runtime_visible(void*,const Scene*,Rect,bool*);
#endif
