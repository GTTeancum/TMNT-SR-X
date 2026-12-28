#ifndef MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_DEFAULTS_H
#define MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_DEFAULTS_H
#include "marvel_original_character_component_lifecycle.h"
#include "marvel_original_animation_constructors.h"
#include "marvel_original_character_attack_antic_end.h"
typedef struct MarvelOriginalRangeValue {float min,max;} MarvelOriginalRangeValue;
typedef enum MarvelCharacterDefaultField {
 MARVEL_CHAR_DEF_SHAKE_HURT=0xbb4,MARVEL_CHAR_DEF_SHAKE_PARRY=0xbb5,MARVEL_CHAR_DEF_CAN_KNOCKDOWN=0xbbe,MARVEL_CHAR_DEF_KNOCKDOWN_THRESHOLD=0xbbf,MARVEL_CHAR_DEF_KNOCKDOWN_SCALE=0xbc0,MARVEL_CHAR_DEF_GRAB_OFFSET=0xbc4,MARVEL_CHAR_DEF_VULNERABILITY_DEPTH=0xbc5,MARVEL_CHAR_DEF_GROUND_HORIZONTAL=0xbc6,MARVEL_CHAR_DEF_GROUND_VERTICAL=0xbc7,MARVEL_CHAR_DEF_THROWN_HORIZONTAL=0xbc8,MARVEL_CHAR_DEF_THROWN_VERTICAL=0xbc9,MARVEL_CHAR_DEF_PUSHBACK_FACTOR=0xbcb,MARVEL_CHAR_DEF_HURT_FACTOR=0xbcc,MARVEL_CHAR_DEF_PREDEATH_PATH=0xbce,MARVEL_CHAR_DEF_DEATH_PATH=0xbd1,MARVEL_CHAR_DEF_SLOW_COLOR=0xbd3,MARVEL_CHAR_DEF_REGEN_COLOR=0xbd4,MARVEL_CHAR_DEF_STAGGER_COLOR=0xbd5,MARVEL_CHAR_DEF_IDLE=0xbd6,MARVEL_CHAR_DEF_RUN=0xbd7,MARVEL_CHAR_DEF_TURN=0xbd8,MARVEL_CHAR_DEF_JUMP_ANTIC=0xbd9,MARVEL_CHAR_DEF_JUMP_UP=0xbda,MARVEL_CHAR_DEF_JUMP_APEX=0xbdb,MARVEL_CHAR_DEF_JUMP_DOWN=0xbdc,MARVEL_CHAR_DEF_FALL_IDLE=0xbdd,MARVEL_CHAR_DEF_FALL_WALK=0xbde,MARVEL_CHAR_DEF_FALL_RUN=0xbdf,MARVEL_CHAR_DEF_LAND=0xbe0,MARVEL_CHAR_DEF_HITSTUN=0xbe1,MARVEL_CHAR_DEF_HITSTUN_FLYING=0xbe2,MARVEL_CHAR_DEF_STAGGER=0xbe3,MARVEL_CHAR_DEF_STAGGER_FX_PATH=0xbe4,MARVEL_CHAR_DEF_KNOCKDOWN_ASC=0xbe5,MARVEL_CHAR_DEF_KNOCKDOWN_DESC=0xbe6,MARVEL_CHAR_DEF_KNOCKDOWN_BOUNCE=0xbe7,MARVEL_CHAR_DEF_GET_UP=0xbe8,MARVEL_CHAR_DEF_DOWN=0xbe9,MARVEL_CHAR_DEF_KO=0xbea
} MarvelCharacterDefaultField;
typedef enum MarvelCharacterDefaultLiteral {MARVEL_CHAR_LITERAL_EMPTY,MARVEL_CHAR_LITERAL_IDLE,MARVEL_CHAR_LITERAL_HITSTUN,MARVEL_CHAR_LITERAL_STAGGER_FX,MARVEL_CHAR_LITERAL_DOWN} MarvelCharacterDefaultLiteral;
bool marvel_original_impulse_value_ctor(float,float,MarvelOriginalAttackImpulse *);
typedef struct MarvelCharacterConstructorDefaultsOps {
 const MarvelOriginalAnimationIDConstructorOps *id;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*completed_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*store_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,bool);
 bool (*store_int)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,int32_t);
 bool (*store_single)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,float);
 bool (*store_constructed_vector2)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,float,float);
 bool (*game_settings_singleton)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*default_vulnerability_depth)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalRangeValue *);
 bool (*store_range)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,MarvelOriginalRangeValue);
 bool (*store_impulse)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,MarvelOriginalAttackImpulse);
 bool (*literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultLiteral,MarvelOriginalAnimationIDRef *);
 bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,MarvelOriginalAnimatorRef);
 bool (*store_transparent)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField);
 bool (*reserve_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,MarvelOriginalAnimationIDCall *);
 bool (*owns_new_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterDefaultField,const MarvelOriginalAnimationIDCall *);
} MarvelCharacterConstructorDefaultsOps;
MarvelComponentStatus marvel_original_character_constructor_defaults(const MarvelCharacterConstructorDefaultsOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
