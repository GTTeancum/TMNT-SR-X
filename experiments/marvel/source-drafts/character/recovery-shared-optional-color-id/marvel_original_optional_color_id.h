#ifndef MARVEL_ORIGINAL_OPTIONAL_COLOR_ID_H
#define MARVEL_ORIGINAL_OPTIONAL_COLOR_ID_H
#include "marvel_original_collection_id.h"
#include "marvel_original_player_init_flash_definitions.h"
typedef MarvelOriginalPlayerFlashColor MarvelOriginalOptionalColorValue;
typedef struct MarvelOriginalColorIdOps {
 const MarvelOriginalCollectionStringOps *indexed;
 bool (*owns_color_id)(void *,MarvelOriginalRepresentativeRef,unsigned);
} MarvelOriginalColorIdOps;
MarvelOriginalRepresentativeResult marvel_original_color_id_ctor(const MarvelOriginalColorIdOps *,MarvelOriginalRepresentativeRef,bool,MarvelOriginalCollectionValue);
typedef struct MarvelOriginalOptionalColorOps {
 void *ctx;
 const MarvelOriginalColorIdOps *color_id;
 const MarvelOriginalCollectionIdEmptyOps *empty;
 bool (*owns_method)(void *,MarvelOriginalRepresentativeRef,unsigned);
 bool (*new_color_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
 bool (*named_color_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
 bool (*store_named_color)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
 bool (*color_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue *);
 bool (*store_color_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue);
 bool (*color_white)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue *);
 bool (*system_object_ctor)(void *,MarvelOriginalRepresentativeRef);
 bool (*color_id_get_color)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue *);
} MarvelOriginalOptionalColorOps;
MarvelOriginalRepresentativeResult marvel_original_optional_color_ctor(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef);
MarvelOriginalRepresentativeResult marvel_original_optional_color_get_named(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
MarvelOriginalRepresentativeResult marvel_original_optional_color_set_named(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
MarvelOriginalRepresentativeResult marvel_original_optional_color_get_fallback(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue *);
MarvelOriginalRepresentativeResult marvel_original_optional_color_set_fallback(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue);
MarvelOriginalRepresentativeResult marvel_original_optional_color_get_color(const MarvelOriginalOptionalColorOps *,MarvelOriginalRepresentativeRef,MarvelOriginalOptionalColorValue *);
#endif
