#include "marvel_original_button_display_constructor_defaults.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool literal_store(const MarvelOriginalButtonDisplayCtorDefaultsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonDisplayDefaultColorField f)
{
    MarvelOriginalButtonStyleColor c={0};
    return CALL(o,color_literal,a,l,&c) && CALL(o,store_color_field,a,f,c);
}
static bool rgb_store(const MarvelOriginalButtonDisplayCtorDefaultsOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t rgb,MarvelOriginalButtonDisplayDefaultColorField f)
{
    MarvelOriginalButtonStyleColor c={0};
    return CALL(o,color_ctor_rgb,a,rgb,rgb,rgb,&c) && CALL(o,store_color_field,a,f,c);
}
bool marvel_original_button_display_constructor_defaults(const MarvelOriginalButtonDisplayCtorDefaultsOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef settings=0;
    MarvelOriginalButtonStyleVec2 res={0},offset={0},origin={0};
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,14581) &&
        CALL(o,completed_constructor_prefix,a) &&
        CALL(o,engine_settings,a,&settings) && settings &&
        CALL(o,game_resolution,a,settings,&res) &&
        CALL(o,vector2_ctor,a,-9.0f,-9.0f,&offset) &&
        CALL(o,vector2_add,a,res,offset,&origin) &&
        CALL(o,store_origin_field,a,origin) &&
        literal_store(o,a,MARVEL_BUTTON_STYLE_WHITE,MARVEL_BUTTON_DISPLAY_DEFAULT_BUTTON_COLOR) &&
        literal_store(o,a,MARVEL_BUTTON_STYLE_WHITE,MARVEL_BUTTON_DISPLAY_DEFAULT_TEXT_COLOR) &&
        literal_store(o,a,MARVEL_BUTTON_STYLE_TRANSPARENT,MARVEL_BUTTON_DISPLAY_DEFAULT_GRADIENT_COLOR) &&
        literal_store(o,a,MARVEL_BUTTON_STYLE_TRANSPARENT,MARVEL_BUTTON_DISPLAY_DEFAULT_OUTLINE_COLOR) &&
        CALL(o,vector2_zero,a,&offset) && CALL(o,store_drop_shadow_offset_field,a,offset) &&
        rgb_store(o,a,208,MARVEL_BUTTON_DISPLAY_DEFAULT_HOVER_COLOR) &&
        rgb_store(o,a,172,MARVEL_BUTTON_DISPLAY_DEFAULT_FLASH_COLOR);
}
#undef CALL
