#ifndef MARVEL_ORIGINAL_MENUHELPER_DEFAULT_TEXT_SELECTION_STYLE_H
#define MARVEL_ORIGINAL_MENUHELPER_DEFAULT_TEXT_SELECTION_STYLE_H
#include "marvel_original_button_style_font_composition.h"
/* Actual original static #13867. TextSelectionStyle #15111 and its
 * setters are separate shared owners; bound exact source callbacks
 * required, no duplication or fabricated constructor receipt. */
typedef struct MarvelOriginalMenuHelperDefaultTextStyleOps {
    void *ctx;
    const MarvelOriginalFontIdOps *font;
    bool (*owns_static_method)(void *,uint64_t,unsigned);
    bool (*default_style_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef *);
    bool (*new_completed_style)(void *,uint64_t,MarvelOriginalAnimatedObjectCall *,MarvelOriginalStyleFontChild *);
    bool (*owns_completed_style)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalStyleFontChild *);
    bool (*groundhog_literal)(void *,uint64_t,MarvelOriginalCollectionValue *);
    bool (*reserve_named_font)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStyleFontChild *);
    bool (*owns_named_font_ctor)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalStyleFontChild *,const MarvelOriginalFontIdOps *);
    bool (*setter_visit)(void *,uint64_t,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
    bool (*set_font)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*color_ctor_rgba)(void *,uint64_t,int32_t,int32_t,int32_t,int32_t,MarvelOriginalButtonStyleColor *);
    bool (*color_black)(void *,uint64_t,MarvelOriginalButtonStyleColor *);
    bool (*set_color)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalButtonStyleColor);
    bool (*vector2_ctor)(void *,uint64_t,float,float,MarvelOriginalButtonStyleVec2 *);
    bool (*set_offset)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalButtonStyleVec2);
    bool (*set_case)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*store_default_style_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuHelperDefaultTextStyleOps;
bool marvel_original_menu_helper_get_default_text_selection_style(const MarvelOriginalMenuHelperDefaultTextStyleOps *,uint64_t,MarvelOriginalAnimatorRef *);
#endif
