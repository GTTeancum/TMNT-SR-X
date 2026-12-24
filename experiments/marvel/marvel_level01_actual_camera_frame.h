#ifndef MARVEL_LEVEL01_ACTUAL_CAMERA_FRAME_H
#define MARVEL_LEVEL01_ACTUAL_CAMERA_FRAME_H
#include "marvel_level01_class_renderer_lease.h"
#include "stage.h"
/* Actual original current source Camera.Reset viewport and source
 * black Fader. Raw world screenshot is presented only when explicitly
 * selected for diagnostic; final actual Fader composite remains black.
 * Not a full gameplay/Intro frame, HUD or source active roster. */
typedef struct {
    float x,y,width,height,zoom;
    uint32_t static_checksum,raw_checksum,without_hero_checksum,final_checksum;
    uint32_t raw_nonbackground,final_nonblack;
    bool source_camera,raw_changed,hero_compared,hero_pixels_changed,raw_presented,black_fader_composited;
} MarvelLevel01ActualCameraFrame;
bool marvel_level01_actual_camera_frame(MarvelLevel01ActualCameraFrame*,Stage*,const MarvelLevel01ClassRendererLease*,
    const Scene*,const StageActor*,size_t,const SceneObject*actual_hero,bool present_raw);
#endif
