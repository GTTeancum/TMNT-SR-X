#ifndef MARVEL_ORIGINAL_FONT_ID_LOGICAL_H
#define MARVEL_ORIGINAL_FONT_ID_LOGICAL_H
#include "marvel_original_collection_id.h" /* canonical R182 + Wave exact indexed patch */

/* Actual FontID class logical constructors and inherited ID methods.
 * No font index lookup, Renderer, asset access or actual menu. */
typedef struct MarvelOriginalFontIdOps {
    const MarvelOriginalCollectionStringOps *indexed;
    /* Genuine same retained FontID object/method and lifetime (actual
     * #16192/#16193 or inherited #9168/#9169). */
    bool (*owns_font_method)(void *,MarvelOriginalRepresentativeRef,unsigned);
} MarvelOriginalFontIdOps;
MarvelOriginalRepresentativeResult marvel_original_font_id_ctor(const MarvelOriginalFontIdOps *,MarvelOriginalRepresentativeRef);
MarvelOriginalRepresentativeResult marvel_original_font_id_ctor_string(const MarvelOriginalFontIdOps *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
MarvelOriginalRepresentativeResult marvel_original_font_id_get_id(const MarvelOriginalFontIdOps *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue *);
MarvelOriginalRepresentativeResult marvel_original_font_id_set_id(const MarvelOriginalFontIdOps *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
#endif
