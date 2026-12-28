#ifndef MARVEL_ORIGINAL_ANIMATED_OBJECT_RESET_H
#define MARVEL_ORIGINAL_ANIMATED_OBJECT_RESET_H
#include "marvel_original_animated_object_init.h"

typedef struct MarvelOriginalAnimatedResetVec3 {float x,y,z;} MarvelOriginalAnimatedResetVec3;
typedef struct MarvelOriginalAnimatedResetVec2 {float x,y;} MarvelOriginalAnimatedResetVec2;
/* Exact original object reset method source owners; no actual actor,
 * rendering, animation playback, audio or random generation here. */
typedef struct MarvelOriginalAnimatedObjectResetOps {
    void *ctx;
    const MarvelOriginalAnimatedObjectInitOps *identity; /* R185 */
    const MarvelOriginalAnimatorDataLifecycleOps *animator; /* R181/R178/R176 */
    bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*base_game_object_reset)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*enable_animation_messages_on_start)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*set_master_visibility)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*set_invisible_from_blinking)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*face_right_on_start)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*set_object_horizontal_flipped)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*position)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedResetVec3 *);
    bool (*animation_offset)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedResetVec3 *);
    bool (*set_animator_position2d)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatedResetVec2);
    /* Actual source object _animColor field typed getter/Animator setter
     * occurrence on given retained Animator; no rendered color. */
    bool (*apply_retained_anim_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_animation_offset_zero)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*store_fade_duration)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_fade_state)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*start_active)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*start_visible)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*context_manager)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*editor_mode)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*animation_id_is_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*has_indexed_shader)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*shader_palette_index)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*initial_frame)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*horizontal_flip)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*vertical_flip)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*rotation_degrees)(void *,const MarvelOriginalAnimatedObjectCall *,float *);
    bool (*use_random_frame)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    /* Original ParisMath.GetRandom(min,max) external source RNG owner.
     * No local random generation or invented chosen frame. */
    bool (*random_frame)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t,int32_t *);
} MarvelOriginalAnimatedObjectResetOps;
bool marvel_original_animated_object_reset(const MarvelOriginalAnimatedObjectResetOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_basic_animated_object_reset(const MarvelOriginalAnimatedObjectResetOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_basic_animated_object_apply_shader_palette_index(const MarvelOriginalAnimatedObjectResetOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
