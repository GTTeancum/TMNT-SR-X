#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_BASE_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_BASE_H
#include "marvel_stage01_product_camera_owner.h"
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_class_camera_base.h"
/* Fresh actual first product GameCamera2d constructor + source Reset
 * backing, sharing Mission's real native CameraObject; not class proof. */
typedef struct MarvelStage01ProductCameraBaseSource {
    void *ctx;
    bool (*read_renderer)(void*,const Scene*,const MarvelCookedBootEngineSettings*,float*,float*);
    /* Actual retained Scene2d process ForcedSpawnPos field; original first
     * Stage01 expects zero, but never infer from authored marker/default. */
    bool (*read_forced_spawn_position)(void*,const MarvelStage01RoomOwner*,Vec3*);
    /* Original actual same retained Target List.Clear, immediately after
     * GameObject2d.Reset. Required for each repeat. Callback must retain
     * real pooled physical allocation authority through previous Unspawn. */
    bool (*clear_original_targets)(void*,const MarvelStage01RoomOwner*,CameraObject*,uint64_t prior_reset_generation);
} MarvelStage01ProductCameraBaseSource;
typedef struct MarvelStage01ProductCameraBase {
    MarvelStage01ProductCameraOwner *owner;
    MarvelStage01ProductCommonOwner *common;
    const MarvelStage01ProductCameraBaseSource *source;
    uint64_t *serial,reset_generation,source_generation,reset_visits;
    Vec3 forced_spawn_position,previous_position,dest_position,speed;
    float dest_follow_x,dest_follow_y,current_follow_x,current_follow_y,follow_speed_x,follow_speed_y;
    float group_x,group_y,follow_adjust_timer,min_speed,max_speed,accel,follow_max,follow_accel,follow_adjust_delay;
    int32_t group_direction,horizontal_direction;
    Rect locked_zone;
    size_t targets,group_positions,group_far,group_near;
    bool start_faded_out,disable_auto_force_reset,follow_pause,use_last_vertical_delta,custom_deadzone;
    bool source_fade_state_changed,source_fade_intensity_override_present;
    bool prepared,reset_done,failed;
} MarvelStage01ProductCameraBase;
bool marvel_stage01_product_camera_base_prepare(MarvelStage01ProductCameraBase*,MarvelStage01ProductCameraOwner*,
    MarvelStage01ProductCommonOwner*,const MarvelStage01ProductCameraBaseSource*,uint64_t*);
bool marvel_stage01_product_camera_base_reset(void*,CameraObject*,Scene*,MarvelStage01ClassCameraState*);
bool marvel_stage01_product_camera_base_owns(void*,const CameraObject*,const Scene*,const MarvelStage01ClassCameraState*);
bool marvel_stage01_product_camera_base_fader(const MarvelStage01ProductCameraBase*,const Scene*,MarvelStage01ClassCameraFaderReceipt*);
#endif
