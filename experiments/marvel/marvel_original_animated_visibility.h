#ifndef MARVEL_ORIGINAL_ANIMATED_VISIBILITY_H
#define MARVEL_ORIGINAL_ANIMATED_VISIBILITY_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_native_animated_base.h"
/* Exact source Animator2d.GetCurrentFrameRect(true) unit scale, zero
 * rotation branch. Actual source physical projection and flips supplied;
 * no stock 400x240 camera/visibility query or synthetic missing asset. */
bool marvel_original_visibility_frame_rect(const Animator*,Vec3 actual_animator_position,bool hflip,bool vflip,float scale,float rotation,Rect*);
bool marvel_original_animated_visibility(MarvelStage01ClassLocalScope*,const MarvelStage01NativeAnimatedBase*,
    float actual_scale,float actual_rotation,bool actual_vertical_flip,bool*visible,bool*audible);
/* Original GameObject2d default empty visibility + nullable absent
 * audibility. Use only exact inherited source class, not AnimatedFX. */
bool marvel_original_default_visibility(MarvelStage01ClassLocalScope*,SceneObject*,bool*,bool*);
#endif
