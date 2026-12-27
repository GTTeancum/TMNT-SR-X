#ifndef MARVEL_STAGE01_PRODUCT_ROOM_SESSION_H
#define MARVEL_STAGE01_PRODUCT_ROOM_SESSION_H
#include "marvel_stage01_product_room_actors.h"
#include "marvel_stage01_product_room_phase_owner.h"
#include "marvel_stage01_product_story_launch_owner.h"
#include "marvel_stage01_product_actor_frame_router.h"
#include "marvel_stage01_logical_invalidation_owner.h"
typedef struct MarvelStage01ProductRoomSession MarvelStage01ProductRoomSession;
struct MarvelStage01ProductStageInfoOwner;
typedef struct MarvelStage01ProductRepeatResetReceipt MarvelStage01ProductRepeatResetReceipt;
typedef struct MarvelStage01ProductRoomRepeatSource {
    void*ctx;
    bool(*owns_outer_stage_reset)(void*,const MarvelStage01RoomOwner*,unsigned);
    bool(*owns_layer_base_reset)(void*,const MarvelStage01RoomOwner*);
    bool(*read_saveable)(void*,const MarvelStage01RoomOwner*,const MarvelStage01SourceRegistryRow*,bool*);
    bool(*unspawn_pooled)(void*,MarvelStage01RoomOwner*,const MarvelStage01SourceRegistryRow*);
    bool(*uninit_nonpooled)(void*,MarvelStage01RoomOwner*,const MarvelStage01SourceRegistryRow*);
    bool(*finish_transient_removal)(void*,MarvelStage01RoomOwner*);
    bool(*read_overlay_visits)(void*,const MarvelStage01RoomOwner*,uint64_t,size_t*,size_t*,size_t*);
    const MarvelStage01RepeatRegistryOps *registry_ops;
    MarvelStage01SourceRegistryRow *registry_scratch;size_t registry_capacity;
} MarvelStage01ProductRoomRepeatSource;
typedef struct MarvelStage01ProductRoomSessionServices {
    void*ctx;
    /* Actual selected source Scene instance identity, not Active store. */
    bool(*read_scene_identity)(void*,MarvelStage01RoomOwner*,MarvelStage01Id*);
    /* Retain actual original resource/class/pool owners; their exact
       shell/phase/frame registrations are proven by this composite. */
    bool(*prepare_original_resources)(void*,MarvelStage01ProductRoomSession*,MarvelStage01RoomOwner*);
    bool(*bind_visual)(void*,MarvelStage01RoomOwner*,size_t,const LvlObject*,SceneObject*);
    bool(*finish_draw)(void*,MarvelStage01RoomOwner*);
    /* Actual Max cast/effects/bus, original programs and their source
       dependencies after genuine physical shells exist, before Init. */
    bool(*prepare_cinematic_backing)(void*,MarvelStage01ProductCinematicOwner*,MarvelStage01RoomOwner*);
    /* Stage.Init tail and Stage.Reset focus, after actual Scene lifecycle
       and before any real frame authority/publication. */
    bool(*finish_original_stage)(void*,MarvelStage01RoomOwner*);
    bool(*publish_original_context)(void*,MarvelStage01RoomOwner*);
    void(*revoke_original_context)(void*,MarvelStage01RoomOwner*);
} MarvelStage01ProductRoomSessionServices;
struct MarvelStage01ProductRoomSession {
    MarvelStage01RoomOwner room;
    MarvelStage01RoomOps room_ops;
    MarvelStage01ProductStoryLaunchOwner *launch;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01ProductRoomActors *actors;
    MarvelStage01ProductRoomPhaseOwner phases;
    MarvelStage01OriginalRoomLifecycle original;
    MarvelStage01OriginalRoomLifecycleOps lifecycle_ops;
    MarvelStage01OriginalWaveOwner *wave;
    MarvelStage01OriginalFrameOwner *frame;
    MarvelStage01ProductActorFrameRouter *frame_router;
    MarvelStage01LogicalInvalidationOwner *invalidation;
    MarvelStage01ProductCollisionSession *collision;
    MarvelStage01ProductSceneInfoOwner *scene_info;
    struct MarvelStage01ProductStageInfoOwner *stage_room_info;
    MarvelStage01ProductGlobalData *scene_info_global;
    MarvelProductOriginalTypeRegistry *scene_info_types;
    MarvelStage01ProductSceneInfoSource scene_info_source;
    uint64_t *scene_info_serial;
    const MarvelStage01OriginalStartingWaveOps *starting_wave;
    const MarvelStage01ProductRoomPhaseHooks *phase_source;
    const MarvelStage01ProductRoomSessionServices *services;
    const MarvelStage01ProductRoomRepeatSource *repeat_source;
    size_t repeated_unspawns,repeated_uninits;
    bool repeat_done;
    MarvelClassCameraTarget *target_rows;
    size_t target_capacity;
    bool configured,resources_bound,typed_bound,lifecycle_done,published,revoked,failed;
};
/* Call with original source selected Stage package owner, not class proof.
 * Actual native Level/Scene allocations only occur through launch.run. */
bool marvel_stage01_product_room_session_configure(MarvelStage01ProductRoomSession*,const MarvelStage01RoomPlan*,
    const MarvelStage01RoomStorage*,MarvelStage01ProductStoryLaunchOwner*,MarvelStage01ProductCommonOwner*,MarvelStage01ProductRoomActors*,
    MarvelStage01OriginalWaveOwner*,MarvelStage01OriginalFrameOwner*,MarvelStage01ProductActorFrameRouter*,MarvelStage01LogicalInvalidationOwner*,
    const MarvelStage01OriginalStartingWaveOps*,const MarvelStage01ProductRoomPhaseHooks*,const MarvelStage01ProductRoomSessionServices*,
    MarvelClassCameraTarget*,size_t);
/* Register the one actual collision owner after configure, before launch.run. */
bool marvel_stage01_product_room_session_bind_collision(MarvelStage01ProductRoomSession*,MarvelStage01ProductCollisionSession*);
bool marvel_stage01_product_room_session_bind_scene_info(MarvelStage01ProductRoomSession*,MarvelStage01ProductSceneInfoOwner*,
    MarvelStage01ProductGlobalData*,MarvelProductOriginalTypeRegistry*,uint64_t*);
/* Actual selected Stage path: same StageRoom SceneInfo property prepared
 * with StageContext and attached by its source step before Scene.Init. */
bool marvel_stage01_product_room_session_bind_stage_room_info(MarvelStage01ProductRoomSession*,MarvelStage01ProductSceneInfoOwner*,
    struct MarvelStage01ProductStageInfoOwner*,MarvelStage01ProductGlobalData*);
/* Root StageInfoOps callback: actual same RoomSession Reset/Init
 * occurrence; focus visits use independent StageContext source tails. */
bool marvel_stage01_product_room_session_owns_stage_room_visit(void*,const MarvelStage01RoomOwner*,unsigned,unsigned);
bool marvel_stage01_product_room_session_bind_repeat(MarvelStage01ProductRoomSession*,const MarvelStage01ProductRoomRepeatSource*);
bool marvel_stage01_product_room_session_repeat_context_reset(void*,MarvelStage01RoomOwner*,MarvelStage01ProductRepeatResetReceipt*);
bool marvel_stage01_product_room_session_verify_repeat(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductRepeatResetReceipt*);
#endif
