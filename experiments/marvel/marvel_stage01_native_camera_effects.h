#ifndef MARVEL_STAGE01_NATIVE_CAMERA_EFFECTS_H
#define MARVEL_STAGE01_NATIVE_CAMERA_EFFECTS_H
#include "camblock.h"
#include "marvel_scene_identity.h"
#include "stage01_boot.h"
/* One actual authored GameCamera2d native member, not a substitute camera.
 * Scene shake/fader fields are its renderer-visible storage in this
 * single-camera original room. Source context providers prove current
 * Scene and selected Camera identity, GameObject2d.Tick and HUD owner,
 * original Scene.SpeedRatio and RNG used in camera PostTick. */
typedef struct MarvelStage01NativeCameraEffects {
    Scene *scene;
    CameraObject *camera;
    const MarvelSceneIdentityOwner *ids;
    MarvelStage01Id scene_id,camera_id;
    void *ctx;
    bool (*active_scene_camera)(void *,MarvelStage01Id *scene,MarvelStage01Id *camera);
    bool (*read_speed_ratio)(void *,MarvelStage01Id,float *);
    bool (*read_disable_shake)(void *,MarvelStage01Id,bool *);
    bool (*read_start_faded_out)(void *,MarvelStage01Id,bool *);
    bool (*clear_start_faded_out)(void *,MarvelStage01Id);
    bool (*visit_base_tick)(void *,MarvelStage01Id,float);
    /* Reached original Camera.HUD null test and actual HUD.Tick if found;
     * never duplicate an existing visit of the same HUD in the frame. */
    bool (*visit_camera_hud_tick)(void *,MarvelStage01Id,float);
    bool (*random_inclusive)(void *,int32_t,int32_t,int32_t *);
    bool bound,reset,failed;
} MarvelStage01NativeCameraEffects;
bool marvel_stage01_native_camera_effects_arm(MarvelStage01NativeCameraEffects *);
bool marvel_stage01_native_camera_effects_reset(MarvelStage01NativeCameraEffects *);
bool marvel_stage01_native_camera_effects_ready(const MarvelStage01NativeCameraEffects *);
bool marvel_stage01_native_camera_effects_view(MarvelStage01NativeCameraEffects *,bool *,bool *,bool *,bool *);
bool marvel_stage01_native_camera_effects_shake(MarvelStage01NativeCameraEffects *,const float[2],float);
bool marvel_stage01_native_camera_effects_fade(MarvelStage01NativeCameraEffects *,bool,float,const uint8_t[4]);
#endif
