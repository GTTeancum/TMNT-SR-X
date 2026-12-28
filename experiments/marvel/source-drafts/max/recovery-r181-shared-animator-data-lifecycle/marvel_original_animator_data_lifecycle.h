#ifndef MARVEL_ORIGINAL_ANIMATOR_DATA_LIFECYCLE_H
#define MARVEL_ORIGINAL_ANIMATOR_DATA_LIFECYCLE_H
#include "marvel_original_animator_setters.h"

/* Logical original Animator data/reset lifecycle. Actual reference and
 * retained fields, not a renderer or playback implementation. */
typedef struct MarvelOriginalAnimatorDataLifecycleOps {
    void *ctx;
    const MarvelOriginalAnimatorSetterOps *setter;
    bool (*owns_body)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*store_animation_data)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*animation_texture_id_min)(void *,const MarvelOriginalAnimatorCall *,int32_t *);
    bool (*set_current_animation_texture_id)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*shader_palette_index_min)(void *,const MarvelOriginalAnimatorCall *,int32_t *);
    bool (*set_current_shader_palette_index)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*animation_data_changed)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef *);
    /* Actual captured event delegate with original sender=Animator and
     * event args=null. External actual provider, no dispatch here. */
    bool (*invoke_animation_data_changed)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*enable_animation_messages)(void *,const MarvelOriginalAnimatorCall *,bool *);
    bool (*set_enable_animation_messages)(void *,const MarvelOriginalAnimatorCall *,bool);
    /* Original Color.White value production + corresponding source setter.
     * Preserve source typed value inside qualified provider; no renderer. */
    bool (*set_anim_color_white)(void *,const MarvelOriginalAnimatorCall *);
    bool (*set_blink_color_white)(void *,const MarvelOriginalAnimatorCall *);
    bool (*set_blink_type)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*set_blink_texture)(void *,const MarvelOriginalAnimatorCall *,int32_t);
    bool (*set_blink_time)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*set_scale)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*set_horizontal_flipped)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_vertical_flipped)(void *,const MarvelOriginalAnimatorCall *,bool);
    bool (*set_rotation)(void *,const MarvelOriginalAnimatorCall *,float);
    bool (*store_string_message_handler)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
    bool (*store_custom_message_handler)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalAnimatorDataLifecycleOps;
bool marvel_original_animator_set_animation_data(const MarvelOriginalAnimatorDataLifecycleOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool);
bool marvel_original_animator_reset(const MarvelOriginalAnimatorDataLifecycleOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_clear_anim_message_handler(const MarvelOriginalAnimatorDataLifecycleOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_has_animation_by_name(const MarvelOriginalAnimatorDataLifecycleOps *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,bool *);
#endif
