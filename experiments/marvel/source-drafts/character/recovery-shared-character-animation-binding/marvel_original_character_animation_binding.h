#ifndef MARVEL_ORIGINAL_CHARACTER_ANIMATION_BINDING_H
#define MARVEL_ORIGINAL_CHARACTER_ANIMATION_BINDING_H
#include "marvel_original_character_component_lifecycle.h"
#include "marvel_original_animated_object_init.h"
typedef struct MarvelCharacterAnimationBindingOps {
 const MarvelOriginalAnimatedObjectInitOps *animated;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*collection_getter)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,bool,MarvelOriginalAnimationIDRef *);
 bool (*equipment_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*equipment_animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalComponentCall *);
 bool (*equipment_animator)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
} MarvelCharacterAnimationBindingOps;
MarvelComponentStatus marvel_original_character_animation_binding(const MarvelCharacterAnimationBindingOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
