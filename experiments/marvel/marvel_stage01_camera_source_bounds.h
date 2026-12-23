#ifndef MARVEL_STAGE01_CAMERA_SOURCE_BOUNDS_H
#define MARVEL_STAGE01_CAMERA_SOURCE_BOUNDS_H
#include "marvel_stage01_source_registry.h"
typedef struct {
    const MarvelStage01SourceRegistry*registry;
    void*ctx;
    /* Actual current GameCamera2d.Size and Zoom from same retained native
     * source camera owner; no guessed 480x270 or unverified dynamic zoom. */
    bool (*read_current_size_zoom)(void*,const CameraObject*,float*,float*,float*);
} MarvelStage01CameraBoundsOwner;
bool marvel_stage01_camera_source_bounds(void*,const Scene*,Rect*screen,Rect*collision,bool*permit,bool*force_reset);
bool marvel_stage01_camera_source_visible_rect(void*,const Scene*,Rect,bool*);
#endif
