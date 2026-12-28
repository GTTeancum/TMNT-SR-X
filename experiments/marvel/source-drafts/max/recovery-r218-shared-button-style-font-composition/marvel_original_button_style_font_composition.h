#ifndef MARVEL_ORIGINAL_BUTTON_STYLE_FONT_COMPOSITION_H
#define MARVEL_ORIGINAL_BUTTON_STYLE_FONT_COMPOSITION_H
#include "marvel_original_button_display_style.h"
#include "marvel_original_font_id_logical.h"

/* Existing two source reference contracts must designate same actual
 * FontID allocation and lifetime. No integer-pointer cast or duplicate
 * source owner. Reserved/source-visited child has actual occurrence. */
typedef struct MarvelOriginalStyleFontChild {
    MarvelOriginalAnimatorRef ref;
    MarvelOriginalRepresentativeRef id;
    uint64_t source_visit;
} MarvelOriginalStyleFontChild;
typedef struct MarvelOriginalButtonStyleFontCompositionOps {
    void *ctx;
    const MarvelOriginalButtonDisplayStyleOps *style;
    const MarvelOriginalButtonDisplaySetupStyleOps *display;
    const MarvelOriginalFontIdOps *font;
    bool (*reserve_font_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStyleFontChild *);
    bool (*map_font_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalStyleFontChild *);
    bool (*owns_font_occurrence)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalStyleFontChild *,const MarvelOriginalFontIdOps *,unsigned);
    /* Typed original String value including genuine null mapped to
     * existing numeric source reference for R216 transport. The actual
     * captured typed value itself is passed unchanged to R217 setter. */
    bool (*string_ref_from_value)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCollectionValue,MarvelOriginalAnimatorRef *);
} MarvelOriginalButtonStyleFontCompositionOps;
bool marvel_original_button_display_style_ctor_with_font(const MarvelOriginalButtonStyleFontCompositionOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_button_display_setup_style_with_font(const MarvelOriginalButtonStyleFontCompositionOps *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalAnimatedObjectCall *);
#endif
