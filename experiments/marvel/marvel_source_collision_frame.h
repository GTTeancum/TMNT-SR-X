#ifndef MARVEL_SOURCE_COLLISION_FRAME_H
#define MARVEL_SOURCE_COLLISION_FRAME_H
#include "marvel_stage01_common_runtime.h"
#include "marvel_source_flat_playfield.h"
#include "marvel_source_body_collisions.h"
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
    bool (*external_body_pose)(void *,const Scene *,const MarvelSourceCollisionBodyRef *,MarvelSourceBodyCollisionPose *);
    bool (*external_body_commit)(void *,const Scene *,const MarvelSourceCollisionBodyRef *,Vec3);
    bool (*source_on_collision)(void *,const Scene *,const MarvelSourceCollisionBodyRef *,const MarvelSourceCollisionBodyRef *,bool *);
    bool (*source_solve_collision)(void *,const Scene *,const MarvelSourceCollisionBodyRef *,const MarvelSourceCollisionBodyRef *,
        Vec3 *,Vec3,bool,bool *,Vec3 *,uint32_t *);
    MarvelSourceBodyCollisionStats *body_stats;
    /* Readback-only reached original body phase; never gate/mutate. */
    void (*observe_body_phase)(void*,MarvelSourceBodyFramePhase,const MarvelSourceCollisionBodyRef*);
} MarvelSourceCollisionFrameOps;
/* Original CollisionManager.Reset, after actual Playfield.Reset and
 * DamageDisplay.Reset. Clears source body/list/timing state and, outside
 * original Editor mode, performs UpdateBodiesCache and actual contact
 * TestBodyCollisions. Never a displacement/body Tick. */
bool marvel_source_collision_frame_reset(MarvelStage01CommonRuntime*,Scene*,uint64_t,
    const MarvelSourceCollisionFrameOps*);
bool marvel_source_collision_frame_tick(MarvelStage01CommonRuntime *,Scene *,uint64_t,float,
    const MarvelSourceCollisionFrameOps *);
#endif
