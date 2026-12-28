#ifndef MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_TAIL_H
#define MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_TAIL_H
#include "marvel_original_character_component_lifecycle.h"
typedef enum MarvelCharacterCtorTailField {
 MARVEL_CHAR_TAIL_WALK_SPEED=0xbeb,MARVEL_CHAR_TAIL_WALK_ACCEL=0xbec,MARVEL_CHAR_TAIL_CAMERA_COLLISION=0xbed,MARVEL_CHAR_TAIL_RUN_SPEED=0xbee,MARVEL_CHAR_TAIL_RUN_ACCEL=0xbef,MARVEL_CHAR_TAIL_HURT_SOUND=0xbf0,MARVEL_CHAR_TAIL_KNOCKDOWN_SOUND=0xbf1,MARVEL_CHAR_TAIL_BOUNCE_SOUND=0xbf2,MARVEL_CHAR_TAIL_DEATH_SOUND=0xbf3,MARVEL_CHAR_TAIL_BLOCK_SOUND=0xbf4,MARVEL_CHAR_TAIL_PARRY_SOUND=0xbf5,MARVEL_CHAR_TAIL_ARMORED_SOUND=0xbf6,MARVEL_CHAR_TAIL_REINFORCEMENT_SOUND=0xbf7,MARVEL_CHAR_TAIL_EQUIPMENT_PAIRS=0xbf8,MARVEL_CHAR_TAIL_REGEN_AMOUNT=0xbfa,MARVEL_CHAR_TAIL_REGEN_INTERVAL=0xbfb,MARVEL_CHAR_TAIL_REGEN_PATH=0xbfc,MARVEL_CHAR_TAIL_REGEN_OFFSET=0xbfd,MARVEL_CHAR_TAIL_CAN_DO_DAMAGE=0xc02,MARVEL_CHAR_TAIL_STAGGER_PIVOT=0xc05,MARVEL_CHAR_TAIL_HURT_THROWN_BOUNCE=0xc06,MARVEL_CHAR_TAIL_EQUIPMENT_VULNERABLE=0xc1b
} MarvelCharacterCtorTailField;
typedef struct MarvelCharacterConstructorTailOps {
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*completed_defaults)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*store_single)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,float);
 bool (*store_bool)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,bool);
 bool (*store_int)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,int32_t);
 bool (*new_sound_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,MarvelOriginalAnimatorRef *);
 bool (*new_equipment_pairs)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*owns_new_child)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,MarvelOriginalAnimatorRef);
 bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,MarvelOriginalAnimatorRef);
 bool (*health_regen_path_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*store_constructed_vector3)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField,float,float,float);
 bool (*store_vector3_zero)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorTailField);
} MarvelCharacterConstructorTailOps;
MarvelComponentStatus marvel_original_character_constructor_tail(const MarvelCharacterConstructorTailOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
