#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_TARGETS_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_TARGETS_H
#include "marvel_stage01_class_camera_targets.h"
#include "marvel_stage01_source_players.h"
#include "marvel_stage01_product_camera_owner.h"
/* Actual original product Camera.Targets list. Separate from CLASS_PROOF:
 * genuine actual RoomOwner/Scene2d.Active and normal selected PlayerManager
 * must exist; no class-only manager/diagnostic promotion. */
typedef struct MarvelStage01ProductCameraTargetSource {
    void *ctx;
    bool (*owns_players)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
    /* Current genuine source GameCamera2d.Reset generation, renderer
     * Size/Zoom, forced spawn position and source movement flags. */
    bool (*read_camera)(void*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelClassCameraState*);
    bool (*update_original_position)(void*,const MarvelStage01RoomOwner*,CameraObject*,float);
} MarvelStage01ProductCameraTargetSource;
typedef struct MarvelStage01ProductCameraTargets {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01ProductCommonOwner *common;
    MarvelSourcePlayerManager *players;
    const MarvelStage01ProductCameraTargetSource *source;
    CameraObject *camera;
    MarvelSceneIdentity camera_id;
    uint64_t room_generation,reset_generation,cleared_for_generation,reset_clear_visits;
    MarvelClassCameraTarget *rows;
    size_t capacity,count,add_visits,force_update_visits,last_cleared_targets;
    bool prepared,failed;
} MarvelStage01ProductCameraTargets;
/* Adapter for exact Mission genuine initial native product camera
 * receipt; does not grant later dynamic Camera state authority. */
bool marvel_stage01_product_camera_target_initial_state(void*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelClassCameraState*);
bool marvel_stage01_product_camera_targets_prepare(MarvelStage01ProductCameraTargets*,MarvelStage01RoomOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,MarvelSourcePlayerManager*,
    const MarvelStage01ProductCameraTargetSource*,MarvelClassCameraTarget*,size_t);
/* Actual original target List.Clear at reached repeated source Base
 * Reset; old target may already have been genuinely unspawned/removed
 * from native membership, but its persistent source allocation is live.
 * Rebind only AFTER completed actual new native Camera/queue Reset. */
bool marvel_stage01_product_camera_targets_clear_for_reset(MarvelStage01ProductCameraTargets*,const MarvelStage01RoomOwner*,CameraObject*,uint64_t prior_gen);
bool marvel_stage01_product_camera_targets_rebind_after_reset(MarvelStage01ProductCameraTargets*,const MarvelStage01RoomOwner*,CameraObject*,uint64_t prior_gen);
/* Product source Hero.Reset hook (actual source PlayerInfo may be absent
 * until original SpawnIn). Existing null/duplicate List.Add no-op. */
bool marvel_stage01_product_camera_add_target(void*,MarvelStage01DetachedBody*);
bool marvel_stage01_product_camera_remove_target(MarvelStage01ProductCameraTargets*,MarvelStage01DetachedBody*);
/* Exact original GetAverageTargetsPosition: midpoint of actual eligible
 * target bounds, not arithmetic mean, original empty CenterPos fallback. */
bool marvel_stage01_product_camera_average_targets(MarvelStage01ProductCameraTargets*,float*,float*,size_t*);
bool marvel_stage01_product_camera_visible_rect(void*,const Scene*,Rect,bool*);
bool marvel_stage01_product_camera_collision_bounds(void*,const Scene*,Rect*,Rect*,bool*,bool*);
#endif
