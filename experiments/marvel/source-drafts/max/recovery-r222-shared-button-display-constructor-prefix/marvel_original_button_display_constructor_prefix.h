#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_PREFIX_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_PREFIX_H
#include "marvel_original_button_style_font_composition.h"

/* Original ButtonDisplay ctor #14581 [0000,0045), logical retained
 * child/field construction before settings. No actual font or menu. */
typedef enum MarvelOriginalButtonDisplayCtorVectorField {
    MARVEL_BUTTON_DISPLAY_START_POS,MARVEL_BUTTON_DISPLAY_SIZE
} MarvelOriginalButtonDisplayCtorVectorField;
typedef enum MarvelOriginalButtonDisplayCtorIndexField {
    MARVEL_BUTTON_DISPLAY_HOVER_INDEX,MARVEL_BUTTON_DISPLAY_FLASH_INDEX
} MarvelOriginalButtonDisplayCtorIndexField;
typedef struct MarvelOriginalButtonDisplayCtorPrefixOps {
    void *ctx;
    const MarvelOriginalFontIdOps *font;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 *);
    bool (*store_vector)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayCtorVectorField,MarvelOriginalButtonStyleVec2);
    bool (*reserve_font_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalStyleFontChild *);
    bool (*owns_font_occurrence)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalStyleFontChild *,const MarvelOriginalFontIdOps *,unsigned);
    bool (*store_font)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_index)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayCtorIndexField,int32_t);
    /* Actual completed managed typed constructors, distinct child refs.
     * StringBuilder::.ctor and List<Int32>::.ctor, not fake buffers. */
    bool (*new_string_builder)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    bool (*store_string_builder)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*new_temp_int32_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    bool (*store_temp_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalButtonDisplayCtorPrefixOps;
bool marvel_original_button_display_constructor_prefix(const MarvelOriginalButtonDisplayCtorPrefixOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
