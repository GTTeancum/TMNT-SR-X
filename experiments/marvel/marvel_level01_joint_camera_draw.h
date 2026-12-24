#ifndef MARVEL_LEVEL01_JOINT_CAMERA_DRAW_H
#define MARVEL_LEVEL01_JOINT_CAMERA_DRAW_H
#include "marvel_stage01_joint_camera_cinematic_scope.h"
/* Actual reset-only source camera raw world diagnostic. The authored black
 * Fader is still rendered on the separate final offscreen target. */
bool marvel_level01_joint_camera_collect(void*,const MarvelStage01ClassLocalScope*,const SceneObject*,StageActor*,size_t,size_t*);
bool marvel_level01_joint_camera_draw_enable(MarvelStage01JointCameraCinematicScope*,bool present_raw);
#endif
