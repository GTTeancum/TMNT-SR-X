#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_STYLE_SETTINGS_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_STYLE_SETTINGS_H
#include "marvel_original_button_display_style.h"

/* Original shared ButtonDisplay direct backing setters, no settings
 * mutation, render, layout invalidation or actual button interaction. */
typedef struct MarvelOriginalButtonDisplayStyleSetterOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*store_text_case)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*store_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor);
} MarvelOriginalButtonDisplayStyleSetterOps;
bool marvel_original_button_display_set_text_case(const MarvelOriginalButtonDisplayStyleSetterOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
bool marvel_original_button_display_set_style_color(const MarvelOriginalButtonDisplayStyleSetterOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorField,MarvelOriginalButtonStyleColor);

/* Original #14581 [00ec,0150), actual read-only EngineSettings and
 * OptionalColorID source callbacks. No actual settings or color lookup
 * implementation, no fabricated source result. */
typedef struct MarvelOriginalButtonDisplayCtorStyleSettingsOps {
    void *ctx;
    const MarvelOriginalButtonDisplayStyleSetterOps *setter;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_icons)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*engine_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*button_text_case)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*button_color_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorRef *);
    /* Actual #17335 on genuine returned typed OptionalColorID. No
     * generic substitute color, null receiver, or skipped source branch. */
    bool (*optional_color_get)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalButtonStyleColor *);
    bool (*setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalButtonDisplayCtorStyleSettingsOps;
bool marvel_original_button_display_constructor_style_settings(const MarvelOriginalButtonDisplayCtorStyleSettingsOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
