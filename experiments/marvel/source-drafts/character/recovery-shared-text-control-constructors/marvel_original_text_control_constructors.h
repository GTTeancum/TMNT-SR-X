#ifndef MARVEL_ORIGINAL_TEXT_CONTROL_CONSTRUCTORS_H
#define MARVEL_ORIGINAL_TEXT_CONTROL_CONSTRUCTORS_H
#include "marvel_original_menu_base_constructors.h"
#include "marvel_original_font_id_logical.h"
#include "marvel_original_indexed_id_ctor_entry.h"
#include "marvel_original_optional_color_id.h"
typedef enum MarvelFloatStringField {MARVEL_FLOATSTRING_VALUE,MARVEL_FLOATSTRING_FORMAT} MarvelFloatStringField;
typedef struct MarvelFloatStringCtorOps {
 void *ctx;
 bool (*owns_ctor)(void *,MarvelOriginalRepresentativeRef,unsigned);
 bool (*literal)(void *,MarvelOriginalRepresentativeRef,MarvelFloatStringField,MarvelOriginalRepresentativeRef *);
 bool (*store_string)(void *,MarvelOriginalRepresentativeRef,MarvelFloatStringField,MarvelOriginalRepresentativeRef);
 bool (*system_object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelFloatStringCtorOps;
MarvelOriginalRepresentativeResult marvel_original_float_string_ctor(const MarvelFloatStringCtorOps *,MarvelOriginalRepresentativeRef);
typedef enum MarvelTextCtorField {
 MARVEL_TEXT_DISPLAY_CACHE,MARVEL_TEXT_FONT,MARVEL_TEXT_COLOR,MARVEL_TEXT_GRADIENT,MARVEL_TEXT_OUTLINE,MARVEL_TEXT_LOC,MARVEL_TEXT_SHADOW,
 MARVEL_FLOAT_FORMAT_LOC,MARVEL_FLOAT_FORMAT,MARVEL_FLOAT_VALUE_STRING
} MarvelTextCtorField;
typedef struct MarvelTextControlCtorOps {
 const MarvelOriginalFontIdOps *font;
 const MarvelOriginalIndexedCtorEntryOps *indexed;
 const MarvelOriginalOptionalColorOps *color;
 const MarvelFloatStringCtorOps *float_string;
 const MarvelMenuBaseConstructorOps *menu;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
 bool (*interned_empty)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelTextCtorField,MarvelOriginalRepresentativeRef *);
 bool (*confirm_loc_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalCollectionValue *);
 bool (*new_child)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelTextCtorField,MarvelOriginalRepresentativeRef *);
 bool (*owns_child)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelTextCtorField,MarvelOriginalRepresentativeRef);
 bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelTextCtorField,MarvelOriginalRepresentativeRef);
 bool (*store_max_lines)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
 bool (*store_float_scale)(void *,const MarvelOriginalAnimatedObjectCall *,float);
} MarvelTextControlCtorOps;
bool marvel_original_menu_text_ctor_prefix(const MarvelTextControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_menu_text_ctor_through_base(const MarvelTextControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_float_text_ctor_prefix(const MarvelTextControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_float_text_ctor(const MarvelTextControlCtorOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
