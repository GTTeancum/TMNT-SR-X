#ifndef MARVEL_ORIGINAL_CHARACTER_POST_RESET_H
#define MARVEL_ORIGINAL_CHARACTER_POST_RESET_H
#include "marvel_original_game_object_lifecycle.h"
#include "marvel_original_character_component_foreach.h"
typedef struct MarvelCharacterPostResetOps {
 const MarvelOriginalGameObjectLifecycleOps *base;
 const MarvelCharacterComponentForeachOps *foreach;
 bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*base_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalGameObjectCall *);
 bool (*foreach_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
} MarvelCharacterPostResetOps;
MarvelComponentStatus marvel_original_character_post_reset(const MarvelCharacterPostResetOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
