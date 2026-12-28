#ifndef MARVEL_ORIGINAL_CHARACTER_COMBAT_SERVICE_SETUP_H
#define MARVEL_ORIGINAL_CHARACTER_COMBAT_SERVICE_SETUP_H
#include "marvel_original_damage_state.h"
#include "marvel_original_freeze_readiness.h"
#include "marvel_original_actor2d_lifecycle.h"
#include "marvel_original_character_component_lifecycle.h"
typedef struct MarvelDamageTakerSetupCall{MarvelDamageStateTaker *taker;uint64_t source_visit;} MarvelDamageTakerSetupCall;
typedef struct MarvelFreezableSetupCall{MarvelOriginalFreezable *freezable;uint64_t source_visit;} MarvelFreezableSetupCall;
typedef struct MarvelCombatServiceCall{MarvelOriginalAnimatorRef service;uint64_t source_visit;} MarvelCombatServiceCall;
typedef enum MarvelCombatServiceMethod{MARVEL_PUSHBACK_SETUP=20219,MARVEL_SHAKABLE_SETUP=20228} MarvelCombatServiceMethod;
typedef struct MarvelCombatServiceSetupOps{
 bool (*owns_taker_setup)(void *,const MarvelDamageTakerSetupCall *);
 bool (*taker_store_owner)(void *,const MarvelDamageTakerSetupCall *,MarvelOriginalAnimatorRef);
 bool (*owns_freezable_setup)(void *,const MarvelFreezableSetupCall *);
 bool (*freezable_store_owner)(void *,const MarvelFreezableSetupCall *,MarvelOriginalAnimatorRef);
 bool (*freezable_store_body)(void *,const MarvelFreezableSetupCall *,MarvelOriginalAnimatorRef);
 bool (*owns_service_setup)(void *,const MarvelCombatServiceCall *,MarvelCombatServiceMethod);
 bool (*service_store_owner)(void *,const MarvelCombatServiceCall *,MarvelCombatServiceMethod,MarvelOriginalAnimatorRef);
 bool (*pushback_store_speed_factor)(void *,const MarvelCombatServiceCall *,float);
} MarvelCombatServiceSetupOps;
MarvelComponentStatus marvel_original_damage_taker_setup(const MarvelCombatServiceSetupOps *,void *,const MarvelDamageTakerSetupCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_freezable_setup(const MarvelCombatServiceSetupOps *,void *,const MarvelFreezableSetupCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_pushback_setup(const MarvelCombatServiceSetupOps *,void *,const MarvelCombatServiceCall *,MarvelOriginalAnimatorRef,float);
MarvelComponentStatus marvel_original_shakable_setup(const MarvelCombatServiceSetupOps *,void *,const MarvelCombatServiceCall *,MarvelOriginalAnimatorRef);
typedef struct MarvelCharacterCombatServiceSetupOps{
 const MarvelCombatServiceSetupOps *service;
 const MarvelOriginalActor2dLifecycleOps *actor2d;
 bool (*owns_init_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*taker_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateTaker **);
 bool (*taker_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateTaker *,MarvelDamageTakerSetupCall *);
 bool (*freezable_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalFreezable **);
 bool (*freezable_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalFreezable *,MarvelFreezableSetupCall *);
 bool (*setup_pushback_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
 bool (*owns_setup_pushback)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*pushback_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*pushback_speed_factor)(void *,const MarvelOriginalAnimatedObjectCall *,float *);
 bool (*shakable_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*service_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelCombatServiceMethod,MarvelCombatServiceCall *);
} MarvelCharacterCombatServiceSetupOps;
MarvelComponentStatus marvel_original_character_setup_pushback(const MarvelCharacterCombatServiceSetupOps *,void *,const MarvelOriginalAnimatedObjectCall *);
MarvelComponentStatus marvel_original_character_combat_service_setup(const MarvelCharacterCombatServiceSetupOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
