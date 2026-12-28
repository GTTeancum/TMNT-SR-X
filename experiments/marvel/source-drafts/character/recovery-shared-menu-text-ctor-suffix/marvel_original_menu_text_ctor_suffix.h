#ifndef MARVEL_ORIGINAL_MENU_TEXT_CTOR_SUFFIX_H
#define MARVEL_ORIGINAL_MENU_TEXT_CTOR_SUFFIX_H
#include "marvel_original_text_control_constructors.h"
#include "marvel_original_text_control_metadata.h"
typedef enum MarvelMenuTextColorLiteral {MARVEL_MENUTEXT_TRANSPARENT,MARVEL_MENUTEXT_WHITE,MARVEL_MENUTEXT_BLACK} MarvelMenuTextColorLiteral;
typedef struct MarvelMenuTextCtorSuffixOps {
 const MarvelTextControlCtorOps *prefix;
 const MarvelTextControlMetadataOps *text;
 const MarvelOriginalOptionalColorOps *optional;
 bool (*owns_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*completed_through_base)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*text_visit)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
 bool (*color_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelMenuTextColorLiteral,MarvelOriginalOptionalColorValue *);
 bool (*color_set_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef,unsigned *,MarvelOriginalRepresentativeRef *);
 bool (*vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalVector2 *);
 bool (*interned_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef *);
} MarvelMenuTextCtorSuffixOps;
bool marvel_original_menu_text_ctor_suffix(const MarvelMenuTextCtorSuffixOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_menu_text_ctor(const MarvelMenuTextCtorSuffixOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
