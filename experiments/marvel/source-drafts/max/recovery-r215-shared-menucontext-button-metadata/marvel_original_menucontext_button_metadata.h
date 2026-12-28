#ifndef MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_METADATA_H
#define MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_METADATA_H
#include "marvel_original_animator_play_request.h"

/* Exact source ButtonDisplay retained layout metadata. No actual button
 * state, controller scan, render, asset/load or input. MenuButtons is
 * original Int32 flags; preserve supplied value without validation. */
typedef struct MarvelOriginalButtonDisplayMetadataOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*active_buttons_field)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*store_active_buttons)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*is_vertical_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*store_is_vertical)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*override_order_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*store_override_order)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*default_order_static_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*store_layout_dirty)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalButtonDisplayMetadataOps;
bool marvel_original_button_display_get_active_buttons(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
bool marvel_original_button_display_set_active_buttons(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_button_display_get_is_vertical(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_button_display_set_is_vertical(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool);
bool marvel_original_button_display_get_override_order(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_button_display_set_override_order(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
bool marvel_original_button_display_get_menu_buttons_order(const MarvelOriginalButtonDisplayMetadataOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);

typedef struct MarvelOriginalMenuContextButtonMetadataOps {
    void *ctx;
    const MarvelOriginalButtonDisplayMetadataOps *display;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*button_display_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual distinct child method source occurrence on same retained
     * ButtonDisplay, no synthetic input/controller or authored menu. */
    bool (*display_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatedObjectCall *);
    bool (*disable_input_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*store_disable_input)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*disable_button_flashing_field)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*store_disable_button_flashing)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalMenuContextButtonMetadataOps;
bool marvel_original_menu_context_get_active_buttons(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
bool marvel_original_menu_context_set_active_buttons(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_menu_context_get_button_display(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_menu_context_get_disable_input(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_context_set_disable_input(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool);
bool marvel_original_menu_context_get_disable_button_flashing(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_context_set_disable_button_flashing(const MarvelOriginalMenuContextButtonMetadataOps *,const MarvelOriginalAnimatedObjectCall *,bool);
#endif
