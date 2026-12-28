#ifndef MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_PREFIX_H
#define MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_PREFIX_H
#include "marvel_original_character_child_constructors.h"
typedef enum MarvelCharacterCtorField {
 MARVEL_CHAR_CTOR_PUSHBACK=0xb62,MARVEL_CHAR_CTOR_SHAKABLE=0xb64,MARVEL_CHAR_CTOR_HOMING_TARGET=0xb75,MARVEL_CHAR_CTOR_HOMING_SPEED_X=0xb76,MARVEL_CHAR_CTOR_HOMING_SPEED_Y=0xb77,MARVEL_CHAR_CTOR_HOMING_TIMER=0xb78,MARVEL_CHAR_CTOR_EQUIPMENT_SET=0xb7b,MARVEL_CHAR_CTOR_HAS_SHADOW=0xb7e,MARVEL_CHAR_CTOR_PREVIOUSLY_GROUND=0xb85,MARVEL_CHAR_CTOR_PALETTE=0xb87,MARVEL_CHAR_CTOR_KNOCKDOWN_DIRECTION=0xb8c,MARVEL_CHAR_CTOR_FOLLOW_GRAB=0xb95,MARVEL_CHAR_CTOR_ATTACK_ANIM=0xb97,MARVEL_CHAR_CTOR_ATTACK_LOOP=0xb98,MARVEL_CHAR_CTOR_ATTACK_RECOVERY=0xb99,MARVEL_CHAR_CTOR_SHADOW=0xb9a,MARVEL_CHAR_CTOR_PROCESS_KILL=0xba1,MARVEL_CHAR_CTOR_DELAYED_MESSAGES=0xba3,MARVEL_CHAR_CTOR_COMPONENTS=0xba4
} MarvelCharacterCtorField;
typedef struct MarvelCharacterConstructorPrefixOps {
 const MarvelCharacterChildCtorOps *child;
 const MarvelOriginalAnimationIDConstructorOps *id;
 const MarvelShadowCtorOps *shadow;
 bool (*owns_prefix)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*reserve_taker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageTakerSetupCall *);
 bool (*store_taker)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateTaker *);
 bool (*reserve_freezable)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelFreezableSetupCall *);
 bool (*store_freezable)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalFreezable *);
 bool (*reserve_service)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCombatServiceCtorMethod,MarvelCombatServiceCall *);
 bool (*store_ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,MarvelOriginalAnimatorRef);
 bool (*new_array)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,int32_t,MarvelOriginalAnimatorRef *);
 bool (*empty_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*store_bool_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,bool);
 bool (*store_int_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,int32_t);
 bool (*store_vector2_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField);
 bool (*reserve_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,MarvelOriginalAnimationIDCall *);
 bool (*reserve_shadow)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalShadowCall *);
 bool (*new_collection)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorField,MarvelOriginalAnimatorRef *);
} MarvelCharacterConstructorPrefixOps;
MarvelComponentStatus marvel_original_character_constructor_prefix(const MarvelCharacterConstructorPrefixOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
