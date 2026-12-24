#ifndef MARVEL_LEVEL01_PRODUCT_FRAME_OWNER_H
#define MARVEL_LEVEL01_PRODUCT_FRAME_OWNER_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_stage01_product_camera_runtime.h"
#include <citro3d.h>
typedef struct {
    /* Actual source logical camera position and source shaker result.
     * Native object and Scene StageCamera must match the same current
     * original source owner; no initial-pose fallback after a source tick. */
    float x,y,width,height,zoom,shake_x,shake_y;
    uint64_t actual_reset_generation;
} MarvelLevel01ProductCameraFrame;
typedef struct {
    unsigned native_state; /* source ColorFadeFX state mapped to FADER_* */
    float intensity,duration,timer;
    uint8_t source_rgba[4];
    bool force_intensity_present;
} MarvelLevel01ProductFaderFrame;
typedef struct {
    void *ctx;
    bool (*owns_actual_render_visit)(void*,const MarvelStage01RoomOwner*,const GameRunProductLaunchView*,uint64_t);
    bool (*owns_actual_renderer)(void*,const MarvelStage01RoomOwner*,const C3D_RenderTarget*,const MarvelCookedBootEngineSettings*);
    bool (*read_actual_camera_frame)(void*,const MarvelStage01ProductCameraRuntime*,const MarvelStage01RoomOwner*,MarvelLevel01ProductCameraFrame*);
    bool (*draw_original_hud_and_cinematics)(void*,const MarvelStage01RoomOwner*,const GameRunProductLaunchView*,float,float,uint64_t);
    bool (*read_actual_fader)(void*,const MarvelStage01ProductCameraRuntime*,const MarvelStage01RoomOwner*,MarvelLevel01ProductFaderFrame*);
} MarvelLevel01ProductFrameOps;
typedef struct {
    MarvelStage01RoomOwner *room;
    MarvelStage01ProductCameraRuntime *camera;
    MarvelLevel01LiveDrawBridge *draw;
    C3D_RenderTarget *target;
    const MarvelLevel01ProductFrameOps *ops;
    const GameRunProductLaunchView *launch; /* actual visit only */
    MarvelLevel01ProductCameraFrame projection;
    uint64_t frame,last_completed;
    bool prepared,drawing,failed;
} MarvelLevel01ProductFrameOwner;
/* A normal source product render, separate from class raw proof. Exact
 * current camera/target identity, genuine world and HUD/cinematic draw,
 * then source ColorFadeFX overlay. No stock viewport or fake gameplay. */
bool marvel_level01_product_frame_prepare(MarvelLevel01ProductFrameOwner*,MarvelStage01RoomOwner*,MarvelStage01ProductCameraRuntime*,
    MarvelLevel01LiveDrawBridge*,C3D_RenderTarget*,const MarvelLevel01ProductFrameOps*);
bool marvel_level01_product_frame_render(MarvelLevel01ProductFrameOwner*,const GameRunProductLaunchView*,uint64_t absolute_source_frame);
#endif
