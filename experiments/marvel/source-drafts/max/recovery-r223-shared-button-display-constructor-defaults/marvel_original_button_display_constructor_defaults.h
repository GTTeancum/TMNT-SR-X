#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_DEFAULTS_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_DEFAULTS_H
#include "marvel_original_button_display_style.h"

/* Original #14581 [0045,00d4), constructor backing-field defaults.
 * Typed source colors and vectors, no actual renderer/input/settings
 * mutation or resource activity. */
typedef enum MarvelOriginalButtonDisplayDefaultColorField {
    MARVEL_BUTTON_DISPLAY_DEFAULT_BUTTON_COLOR,
    MARVEL_BUTTON_DISPLAY_DEFAULT_TEXT_COLOR,
    MARVEL_BUTTON_DISPLAY_DEFAULT_GRADIENT_COLOR,
    MARVEL_BUTTON_DISPLAY_DEFAULT_OUTLINE_COLOR,
    MARVEL_BUTTON_DISPLAY_DEFAULT_HOVER_COLOR,
    MARVEL_BUTTON_DISPLAY_DEFAULT_FLASH_COLOR
} MarvelOriginalButtonDisplayDefaultColorField;
typedef struct MarvelOriginalButtonDisplayCtorDefaultsOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*engine_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*game_resolution)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalButtonStyleVec2 *);
    bool (*vector2_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,float,float,MarvelOriginalButtonStyleVec2 *);
    bool (*vector2_add)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,MarvelOriginalButtonStyleVec2,MarvelOriginalButtonStyleVec2 *);
    bool (*store_origin_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
    bool (*color_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleColorLiteral,MarvelOriginalButtonStyleColor *);
    bool (*color_ctor_rgb)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t,int32_t,MarvelOriginalButtonStyleColor *);
    bool (*store_color_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayDefaultColorField,MarvelOriginalButtonStyleColor);
    bool (*vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 *);
    bool (*store_drop_shadow_offset_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
} MarvelOriginalButtonDisplayCtorDefaultsOps;
bool marvel_original_button_display_constructor_defaults(const MarvelOriginalButtonDisplayCtorDefaultsOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
