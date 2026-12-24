#ifndef MARVEL_STAGE01_CLASS_CAMERA_TARGETS_H
#define MARVEL_STAGE01_CLASS_CAMERA_TARGETS_H
#include "marvel_stage01_class_hero_session.h"
#include "marvel_stage01_camera_source_bounds.h"
#include "marvel_stage01_class_camera.h"
/* Source GameCamera2d.Targets is an actual ordered mutable list,
 * not the stock Scene.players view. The retained original camera
 * owner authenticates every read of its dynamic source properties. */
typedef struct MarvelClassCameraState {
    Vec3 forced_spawn_position;
    float width,height,zoom;
    bool disable_auto_force_reset,movement_taken_over;
    uint64_t actual_reset_generation;
} MarvelClassCameraState;
typedef struct MarvelClassCameraTargetOps {
    void*ctx;
    bool (*read_actual_camera)(void*,const MarvelStage01ClassLocalScope*,const CameraObject*,MarvelClassCameraState*);
    /* Required only if exact original AddTarget reaches the real
     * virtual UpdatePosition(0) and movement is not taken over. */
    bool (*update_original_position)(void*,const MarvelStage01ClassLocalScope*,CameraObject*,float);
} MarvelClassCameraTargetOps;
typedef struct MarvelClassCameraTarget {
    MarvelStage01DetachedBody *body;
    MarvelSceneIdentity member;
    uint64_t allocation,incarnation;
} MarvelClassCameraTarget;
typedef struct MarvelStage01ClassCameraTargets {
    MarvelStage01ClassLocalScope *scope;
    const MarvelClassCameraTargetOps *source;
    CameraObject *camera;
    MarvelSceneIdentity camera_id;
    uint64_t reset_generation,room_generation;
    MarvelClassCameraTarget *targets;
    size_t count,capacity,add_visits,force_update_visits;
    MarvelClassHeroActualCameraOps hero;
    bool prepared,failed;
} MarvelStage01ClassCameraTargets;
/* Call only after actual source Camera Reset owns its cleared list.
 * Same actual scope/source camera, never pre-Reset seed. */
/* Direct exact Mission source completed camera owner adapter.
 * ctx must be that same actual MarvelStage01ClassCamera. */
bool marvel_class_camera_target_state_read(void*,const MarvelStage01ClassLocalScope*,const CameraObject*,MarvelClassCameraState*);
bool marvel_class_camera_targets_prepare(MarvelStage01ClassCameraTargets*,MarvelStage01ClassLocalScope*,
    const MarvelClassCameraTargetOps*,MarvelClassCameraTarget*,size_t);
/* Called during original Player.Reset even with absent PlayerInfo.
 * Registration is not source IsActiveHero eligibility. */
bool marvel_class_camera_add_target(void*,const MarvelStage01ClassLocalScope*,MarvelStage01DetachedBody*);
/* Original RemoveTarget null/missing no-op; called before actual body retirement. */
bool marvel_class_camera_remove_target(MarvelStage01ClassCameraTargets*,MarvelStage01DetachedBody*);
bool marvel_class_camera_visible_rect(void*,const Scene*,Rect,bool*);
bool marvel_class_camera_average_targets(MarvelStage01ClassCameraTargets*,float*,float*,size_t*);
#endif
