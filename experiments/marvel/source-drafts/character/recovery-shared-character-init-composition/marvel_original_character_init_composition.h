#ifndef MARVEL_ORIGINAL_CHARACTER_INIT_COMPOSITION_H
#define MARVEL_ORIGINAL_CHARACTER_INIT_COMPOSITION_H
#include "marvel_original_character_init_receipts.h"
#include "marvel_original_actor2d_lifecycle.h"
#include "marvel_original_character_overlay_registration.h"
#include "marvel_original_character_flash_init.h"
#include "marvel_original_character_animation_binding.h"
#include "marvel_original_character_combat_service_setup.h"
#include "marvel_original_character_shadow_lifecycle.h"
#include "marvel_original_character_post_shadow.h"
#include "marvel_original_character_component_foreach.h"
typedef enum MarvelCharacterInitCompositionResult { MARVEL_CHARACTER_INIT_NOT_STARTED,MARVEL_CHARACTER_INIT_INCOMPLETE,MARVEL_CHARACTER_INIT_SOURCE_RETURN } MarvelCharacterInitCompositionResult;
typedef struct MarvelCharacterInitCompositionOps {
 const MarvelOriginalActor2dLifecycleOps *base;
 const MarvelCharacterOverlayRegistrationOps *overlay_registration;
 const MarvelCharacterFlashInitOps *flash;
 const MarvelCharacterAnimationBindingOps *binding;
 const MarvelCharacterCombatServiceSetupOps *combat;
 const MarvelCharacterShadowOps *shadow;
 const MarvelCharacterPostShadowOps *post_shadow;
 const MarvelCharacterComponentForeachOps *foreach;
 bool (*owns_root_5363)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*admit_phase)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterInitPhase,unsigned,unsigned,uint64_t,MarvelCharacterInitAdmission *);
 bool (*seal_completed_phase)(void *,const MarvelCharacterInitAdmission *,MarvelCharacterInitCompletion *);
 bool (*owns_source_return)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,uint64_t);
} MarvelCharacterInitCompositionOps;
bool marvel_original_character_init_providers_ready(const MarvelCharacterInitCompositionOps *);
MarvelCharacterInitCompositionResult marvel_original_character_init_composition(const MarvelCharacterInitCompositionOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
