#ifndef MARVEL_ORIGINAL_ANIMATOR_SETTERS_H
#define MARVEL_ORIGINAL_ANIMATOR_SETTERS_H
#include "marvel_original_animator_play_request.h"

/* Source lifecycle only. Actual retained Animator, actual source fields,
 * typed animation/frame list and source diagnostics via callbacks. */
typedef struct MarvelOriginalAnimatorSetterOps {
    void *ctx;
    const MarvelOriginalAnimatorPlayOps *play; /* R177, embeds R176 */
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*store_current_animation_id)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*store_looped_once)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*store_looping_sound)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*time_to_current_frame)(void *,const MarvelOriginalAnimatorCall *,float *);
    bool (*cycle_on_last_frame)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*freeze_on_allowed_frames)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*loop_frame)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*set_cycle_on_last_frame)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_freeze_on_allowed_frames)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_loop_frame)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*animation_set_path)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*folder_safe)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*log_invalid_negative_id)(void *,const MarvelOriginalAnimatorCall *,int32_t,MarvelOriginalAnimatorRef);
    bool (*log_invalid_upper_id)(void *,const MarvelOriginalAnimatorCall *,int32_t,MarvelOriginalAnimatorRef,int32_t);
    bool (*debug_settings)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*log_output)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*game_object_log)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*debug_enabled)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*animation_debug_enabled)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*log_animation_change)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef);
} MarvelOriginalAnimatorSetterOps;
bool marvel_original_animator_get_current_animation_frame_count(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,int32_t *);
bool marvel_original_animator_get_current_frame(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_animator_set_current_frame_id(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,int32_t);
bool marvel_original_animator_set_current_animation_id(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,int32_t);
#endif
