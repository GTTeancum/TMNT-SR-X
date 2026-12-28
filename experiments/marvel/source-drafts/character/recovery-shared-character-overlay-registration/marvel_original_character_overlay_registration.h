#ifndef MARVEL_ORIGINAL_CHARACTER_OVERLAY_REGISTRATION_H
#define MARVEL_ORIGINAL_CHARACTER_OVERLAY_REGISTRATION_H
#include "marvel_original_character_component_lifecycle.h"
typedef enum MarvelCharacterOverlayPhase { MARVEL_CHAR_OVERLAY_INIT=5363,MARVEL_CHAR_OVERLAY_UNINIT=5364 } MarvelCharacterOverlayPhase;
typedef struct MarvelCharacterOverlayRegistrationOps {
 const MarvelComponentLifecycleOps *component;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterOverlayPhase);
 bool (*has_overlay_virtual)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
 bool (*new_overlay_1271)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*overlay_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*component_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalComponentCall *);
 bool (*owns_component_method)(void *,const MarvelOriginalComponentCall *,unsigned);
 bool (*store_name)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
 bool (*character_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*character_animator_path)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*overlay_animator)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
 bool (*animator_path_visit)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorCall *);
 bool (*set_animator_path_16842)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef);
 bool (*overlay_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*store_overlay_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*registration_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelComponentMethod,MarvelOriginalAnimatorRef,MarvelOriginalAnimatedObjectCall *);
} MarvelCharacterOverlayRegistrationOps;
MarvelComponentStatus marvel_original_component_set_name(const MarvelCharacterOverlayRegistrationOps *,void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_overlay_set_animation_path(const MarvelCharacterOverlayRegistrationOps *,void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_character_overlay_registration(const MarvelCharacterOverlayRegistrationOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterOverlayPhase);
#endif
