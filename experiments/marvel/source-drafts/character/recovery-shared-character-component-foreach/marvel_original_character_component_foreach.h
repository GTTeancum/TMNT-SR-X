#ifndef MARVEL_ORIGINAL_CHARACTER_COMPONENT_FOREACH_H
#define MARVEL_ORIGINAL_CHARACTER_COMPONENT_FOREACH_H
#include "marvel_original_overlay_lifecycle.h"
typedef enum MarvelCharacterComponentForeachMethod { MARVEL_CHAR_INIT_FOREACH=5363,MARVEL_CHAR_RESET_FOREACH=5379,MARVEL_CHAR_UNINIT_FOREACH=5364 } MarvelCharacterComponentForeachMethod;
typedef struct MarvelCharacterComponentForeachOps {
    const MarvelComponentLifecycleOps *component;
    const MarvelOverlayLifecycleOps *overlay;
    bool (*owns_foreach)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterComponentForeachMethod,unsigned,unsigned);
    bool (*get_enumerator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*move_next)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,bool *);
    bool (*current)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*dispose)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*resolve_virtual_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelComponentMethod,unsigned *,MarvelOriginalComponentCall *);
} MarvelCharacterComponentForeachOps;
MarvelComponentStatus marvel_original_character_component_foreach(const MarvelCharacterComponentForeachOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterComponentForeachMethod);
#endif
