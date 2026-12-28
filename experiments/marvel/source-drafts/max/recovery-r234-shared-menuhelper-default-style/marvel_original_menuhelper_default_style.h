#ifndef MARVEL_ORIGINAL_MENUHELPER_DEFAULT_STYLE_H
#define MARVEL_ORIGINAL_MENUHELPER_DEFAULT_STYLE_H
#include "marvel_original_button_style_font_composition.h"

/* Original static MenuHelper.GetButtonDisplayStyle #13868. Genuine
 * logical instance/typed value callbacks only, no actual resource/UI. */
typedef struct MarvelOriginalMenuHelperDefaultStyleOps {
    void *ctx;
    const MarvelOriginalButtonStyleFontCompositionOps *style;
    bool (*owns_static_method)(void *,uint64_t,unsigned);
    bool (*default_style_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef *);
    bool (*reserve_style)(void *,uint64_t,MarvelOriginalAnimatedObjectCall *);
    bool (*owns_style_constructor)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalButtonStyleFontCompositionOps *);
    /* Actual source managed string literal PommeTilt, no font load. */
    bool (*font_name_literal)(void *,uint64_t,MarvelOriginalCollectionValue *);
    bool (*reserve_named_font)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStyleFontChild *);
    bool (*owns_named_font_constructor)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalStyleFontChild *,const MarvelOriginalStyleFontChild *,const MarvelOriginalFontIdOps *);
    bool (*style_setter_visit)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
    bool (*color_literal)(void *,uint64_t,MarvelOriginalButtonStyleColorLiteral,MarvelOriginalButtonStyleColor *);
    bool (*vector2_ctor)(void *,uint64_t,float,float,MarvelOriginalButtonStyleVec2 *);
    bool (*store_default_style_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuHelperDefaultStyleOps;
bool marvel_original_menu_helper_get_button_display_style(const MarvelOriginalMenuHelperDefaultStyleOps *,uint64_t,MarvelOriginalAnimatorRef *);
#endif
