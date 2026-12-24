#ifndef MARVEL_STAGE01_CLASS_CAMERA_BASE_H
#define MARVEL_STAGE01_CLASS_CAMERA_BASE_H
#include "marvel_stage01_class_camera.h"
/* Actual first original GameCamera2d.Reset with a fresh, noneditor
 * BeatEmUp Camera and an already resolved real WaypointContainer.
 * No target exists at base Reset, before any original SpawnObject. */
typedef struct MarvelStage01ClassCameraBase {
    MarvelStage01ClassCamera *camera_class;
    void *renderer_ctx;
    bool (*owns_actual_renderer)(void*,const Scene*,const MarvelCookedBootEngineSettings*);
    uint64_t *serial,reset_generation,source_generation;
    Vec3 previous_position,dest_position,speed,forced_spawn_position;
    float dest_follow_x,dest_follow_y,current_follow_x,current_follow_y,follow_speed_x,follow_speed_y;
    float group_x,group_y,follow_adjust_timer,min_speed,max_speed,accel,follow_max,follow_accel,follow_adjust_delay;
    int32_t group_direction,horizontal_direction;
    Rect locked_zone;
    size_t targets,group_positions,group_far,group_near;
    bool start_faded_out,disable_auto_force_reset,follow_pause,use_last_vertical_delta,custom_deadzone;
    bool prepared,reset_done,failed;
} MarvelStage01ClassCameraBase;
bool marvel_stage01_class_camera_base_prepare(MarvelStage01ClassCameraBase*,MarvelStage01ClassCamera*,
    void*,bool(*)(void*,const Scene*,const MarvelCookedBootEngineSettings*),uint64_t*);
bool marvel_stage01_class_camera_base_reset(void*,CameraObject*,Scene*,MarvelStage01ClassCameraState*);
bool marvel_stage01_class_camera_base_owns(void*,const CameraObject*,const Scene*,const MarvelStage01ClassCameraState*);
#endif
