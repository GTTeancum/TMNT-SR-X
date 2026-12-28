#ifndef MARVEL_ORIGINAL_CHARACTER_GRAB_PREDICATES_H
#define MARVEL_ORIGINAL_CHARACTER_GRAB_PREDICATES_H
#include "marvel_original_character_armor.h"
typedef struct MarvelGrabReference MarvelGrabReference;
typedef struct MarvelGrabFSM MarvelGrabFSM;
typedef enum MarvelGrabResult { MARVEL_GRAB_UNAVAILABLE=-1,MARVEL_GRAB_FALSE=0,MARVEL_GRAB_TRUE=1 } MarvelGrabResult;
typedef enum MarvelGrabMethod {
    MARVEL_GRAB_CHARACTER_BE_GRABBED=5212,MARVEL_GRAB_CHARACTER_CAN_GRAB=5215,
    MARVEL_GRAB_HELA_BE_GRABBED=5845,MARVEL_GRAB_KLAW_BE_GRABBED=5938,
    MARVEL_GRAB_TASKMASTER_BE_GRABBED=6819,MARVEL_GRAB_WORM_BE_GRABBED=8589,
    MARVEL_GRAB_PLAYER_BE_GRABBED=9517
} MarvelGrabMethod;
typedef struct MarvelGrabOps {
    bool (*qualify)(void *,MarvelArmorCharacter *,MarvelGrabMethod);
    bool (*virtual_active)(void *,MarvelArmorCharacter *,bool *);
    bool (*can_be_grabbed)(void *,MarvelArmorCharacter *,bool *);
    bool (*can_grab)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_on_ground)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_jumping)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_in_hurt)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_in_knockdown)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_in_thrown)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_in_ko)(void *,MarvelArmorCharacter *,bool *);
    bool (*is_invulnerable)(void *,MarvelArmorCharacter *,bool *);
    bool (*virtual_attack_invincible)(void *,const MarvelArmorAttackStats *,bool *);
    bool (*virtual_attack_no_grab)(void *,const MarvelArmorAttackStats *,bool *);
    bool (*grab_instigator)(void *,MarvelArmorCharacter *,const MarvelGrabReference **);
    bool (*hela_is_spinning)(void *,MarvelArmorCharacter *,bool *);
    bool (*klaw_is_vulnerable)(void *,MarvelArmorCharacter *,bool *);
    bool (*taskmaster_is_shield_protected)(void *,MarvelArmorCharacter *,bool *);
    bool (*worm_is_out_of_ground)(void *,MarvelArmorCharacter *,bool *);
    bool (*player_fsm_field)(void *,MarvelArmorCharacter *,MarvelGrabFSM **);
    bool (*virtual_special_attack_state)(void *,MarvelArmorCharacter *,int32_t *);
    bool (*fsm_is_in_state)(void *,MarvelGrabFSM *,int32_t,bool *);
    bool (*grab_recovery)(void *,MarvelArmorCharacter *,bool *);
    bool (*is_dead)(void *,MarvelArmorCharacter *,bool *);
} MarvelGrabOps;
MarvelGrabResult marvel_original_character_grab_predicate(const MarvelGrabOps *,const MarvelArmorOps *,void *,MarvelArmorCharacter *,MarvelGrabMethod);
#endif
