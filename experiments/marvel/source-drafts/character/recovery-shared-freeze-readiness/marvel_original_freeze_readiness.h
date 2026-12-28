#ifndef MARVEL_ORIGINAL_FREEZE_READINESS_H
#define MARVEL_ORIGINAL_FREEZE_READINESS_H
#include "marvel_original_character_armor.h"
typedef struct MarvelOriginalFreezable MarvelOriginalFreezable;
typedef struct MarvelFreezeDamageCreatorReference MarvelFreezeDamageCreatorReference;
typedef enum MarvelFreezeReadinessMethod {
    MARVEL_FREEZABLE_IS_FROZEN=20153,MARVEL_FREEZABLE_JUST_STARTED=20154,
    MARVEL_FREEZE_CHARACTER_IS_FROZEN=5343,MARVEL_FREEZE_CHARACTER_CAN_HIT=5293,
    MARVEL_FREEZE_QUEEN_CAN_HIT=4383,MARVEL_FREEZE_BREAKABLE_CAN_HIT=4918,
    MARVEL_FREEZE_RUSHER_CAN_HIT=7931,MARVEL_FREEZE_TROOPER_SHIELD_CAN_HIT=8554,
    MARVEL_FREEZE_CHARACTER_WEAK_FIRE=5314,MARVEL_FREEZE_ENEMY_WEAK_FIRE=7237
} MarvelFreezeReadinessMethod;
typedef enum MarvelFreezeReadinessResult { MARVEL_FREEZE_UNAVAILABLE=-1,MARVEL_FREEZE_FALSE=0,MARVEL_FREEZE_TRUE=1 } MarvelFreezeReadinessResult;
typedef struct MarvelFreezeReadinessOps {
    bool (*qualify_freezable)(void *,MarvelOriginalFreezable *,MarvelFreezeReadinessMethod);
    bool (*qualify_actor)(void *,MarvelArmorCharacter *,MarvelFreezeReadinessMethod);
    bool (*freezable_field)(void *,MarvelArmorCharacter *,MarvelOriginalFreezable **);
    bool (*freeze_timer_field)(void *,MarvelOriginalFreezable *,float *);
    bool (*just_started_field)(void *,MarvelOriginalFreezable *,bool *);
    bool (*queen_is_red)(void *,MarvelArmorCharacter *,bool *);
    bool (*damage_creator_on_ko_field)(void *,MarvelArmorCharacter *,MarvelFreezeReadinessMethod,const MarvelFreezeDamageCreatorReference **);
    bool (*character_is_ko)(void *,MarvelArmorCharacter *,bool *);
    bool (*enemy_elemental_weakness)(void *,MarvelArmorCharacter *,uint32_t *);
} MarvelFreezeReadinessOps;
MarvelFreezeReadinessResult marvel_original_freezable_readiness(const MarvelFreezeReadinessOps *,void *,MarvelOriginalFreezable *,MarvelFreezeReadinessMethod);
MarvelFreezeReadinessResult marvel_original_character_freeze_readiness(const MarvelFreezeReadinessOps *,void *,MarvelArmorCharacter *,MarvelFreezeReadinessMethod);
#endif
