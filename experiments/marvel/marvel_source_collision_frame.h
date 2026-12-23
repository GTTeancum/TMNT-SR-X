#ifndef MARVEL_SOURCE_COLLISION_FRAME_H
#define MARVEL_SOURCE_COLLISION_FRAME_H
#include "marvel_stage01_common_runtime.h"
#include "marvel_source_flat_playfield.h"
typedef enum MarvelSourceBodyFramePhase {
    MARVEL_SOURCE_BODY_DISPLACE,MARVEL_SOURCE_BODY_CAMERA,MARVEL_SOURCE_BODY_PLAYFIELD,
    MARVEL_SOURCE_BODY_LINKS,MARVEL_SOURCE_BODY_FALLTHRU,MARVEL_SOURCE_BODY_LINK_OWNER_POSITION,
    MARVEL_SOURCE_BODY_POST
} MarvelSourceBodyFramePhase;
typedef struct MarvelSourceCollisionFrameOps {
    void *ctx;
    /* Actual source Scene2d.CurrentCamera + CameraCollisionsEnabled and
     * source GetCollisionBounds. false present is genuine source absence. */
    bool (*current_camera_bounds)(void *,const Scene *,bool *present_and_enabled,Rect *);
    /* Actual other source Actor2d class owner (Pickup etc). Must execute
     * corresponding reached original RigidBody phase. No stock fallback. */
    bool (*external_body_phase)(void *,const Scene *,const MarvelSourceCollisionBodyRef *,MarvelSourceBodyFramePhase,float,const Rect *);
    /* Exact remaining original full map solver if proved normal-flat
     * primitive refuses. No fake flat movement. */
    bool (*full_playfield)(void *,const Scene *,MarvelStage01CommonRuntimeActor *,float);
    bool (*linked_children)(void *,MarvelStage01CommonRuntimeActor *,float);
    /* Actual original source BodyCollisions, ordered need_test/type lists.
     * Required for actual nonempty potentially colliding body cache. */
    bool (*body_collisions)(void *,const Scene *,MarvelSourceCollisionCache *,float);
} MarvelSourceCollisionFrameOps;
bool marvel_source_collision_frame_tick(MarvelStage01CommonRuntime *,Scene *,uint64_t,float,
    const MarvelSourceCollisionFrameOps *);
#endif
