#ifndef MARVEL_STAGE01_PRODUCT_ROOM_SESSION_H
#define MARVEL_STAGE01_PRODUCT_ROOM_SESSION_H
#include "marvel_stage01_product_room_actors.h"
#include "marvel_stage01_product_room_phase_owner.h"
#include "marvel_stage01_product_story_launch_owner.h"
#include "marvel_stage01_product_actor_frame_router.h"
#include "marvel_stage01_logical_invalidation_owner.h"
typedef struct MarvelStage01ProductRoomSession MarvelStage01ProductRoomSession;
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
    const MarvelStage01OriginalStartingWaveOps *starting_wave;
    const MarvelStage01ProductRoomPhaseHooks *phase_source;
    const MarvelStage01ProductRoomSessionServices *services;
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
#endif
