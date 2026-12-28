#ifndef MARVEL_ORIGINAL_ANIMATOR_TIMELINE_H
#define MARVEL_ORIGINAL_ANIMATOR_TIMELINE_H
#include "marvel_original_animator_setters.h"

/* Exact logical original Animator2d time/frame metadata methods.
 * Reuse retained actual R176/R177/R178 source owners; no playback/tick. */
bool marvel_original_animator_get_current_animation_duration(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,float *);
bool marvel_original_animator_get_current_anim_time_ratio(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,float *);
bool marvel_original_animator_get_frame_id_at_time(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,float,int32_t,int32_t *);
bool marvel_original_animator_get_exact_time(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,float *,int32_t *,float *);
bool marvel_original_animator_set_exact_time(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,float,int32_t,float);
bool marvel_original_animator_set_current_animation_name(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
#endif
