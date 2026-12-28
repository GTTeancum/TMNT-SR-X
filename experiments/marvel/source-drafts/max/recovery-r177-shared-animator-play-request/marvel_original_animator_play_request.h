#ifndef MARVEL_ORIGINAL_ANIMATOR_PLAY_REQUEST_H
#define MARVEL_ORIGINAL_ANIMATOR_PLAY_REQUEST_H
#include "marvel_original_animator_query.h"

/* Abstract source-only actual original Animator request lifecycle. These
 * bodies invoke qualified actual callbacks, not playback or Tick. */
typedef struct MarvelOriginalAnimatorPlayOps {
    void *ctx;
    const MarvelOriginalAnimatorQueryOps *query; /* R176 */
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    /* Exact source String.Format missing-animation diagnostic, actual name
     * and context; actual warning only via external logger callbacks. */
    bool (*format_missing_animation)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*context_manager)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*editor_mode)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*warn_missing_animation)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*current_frame_id)(void *,const MarvelOriginalAnimatorCall *,int32_t *);
    bool (*delay)(void *,const MarvelOriginalAnimatorCall *,float *);
    bool (*set_current_animation_id)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*set_current_frame_id)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*set_delay)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*set_play_speed)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*current_frame)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    bool (*store_play_reversed)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*play_reversed)(void *,const MarvelOriginalAnimatorCall *,bool *);
    bool (*current_animation_frame_count)(void *,const MarvelOriginalAnimatorCall *,int32_t *);
    bool (*store_current_frame)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*set_has_just_changed_frame)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_time_to_current_frame)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*set_visible)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_paused)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_finished)(void *,const MarvelOriginalAnimatorCall *,bool);
} MarvelOriginalAnimatorPlayOps;
bool marvel_original_animator_get_animation_by_name(const MarvelOriginalAnimatorPlayOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,int32_t *);
bool marvel_original_animator_replay_request(const MarvelOriginalAnimatorPlayOps *,const MarvelOriginalAnimatorCall *,bool);
bool marvel_original_animator_play_request(const MarvelOriginalAnimatorPlayOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool,float,MarvelOriginalAnimatorRef);

/* Distinct actual AnimatedGameObject/BasicAnimatedGameObject source
 * receiver and method. No guessed derived override selection. */
typedef struct MarvelOriginalAnimatedObjectCall {
    MarvelOriginalAnimatorRef object;
    uint64_t source_visit;
} MarvelOriginalAnimatedObjectCall;
typedef struct MarvelOriginalAnimatedObjectPlayOps {
    void *ctx;
    const MarvelOriginalAnimatorPlayOps *play;
    bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*reenable_animation_messages)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*enable_animation_messages)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*set_enable_animation_messages)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool);
    bool (*name)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*interned_empty_string)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Genuine reached Animator source occurrence corresponding to
     * original object request, not the object receiver substituted. */
    bool (*animator_play_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorCall *);
} MarvelOriginalAnimatedObjectPlayOps;
bool marvel_original_animated_object_play_request(const MarvelOriginalAnimatedObjectPlayOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool,float);
bool marvel_original_basic_animated_object_play_request(const MarvelOriginalAnimatedObjectPlayOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool,float);
#endif
