#ifndef MARVEL_ORIGINAL_ATTACK_BOX_RECORD_SELECTOR_H
#define MARVEL_ORIGINAL_ATTACK_BOX_RECORD_SELECTOR_H
#include "marvel_original_character_combat_predicates.h"
#include "marvel_original_damage_record_lifecycle.h"
#include "marvel_original_animator_query.h"
typedef enum MarvelAttackBoxSelectorMethod { MARVEL_ATTACK_BOX_CHARACTER_SELECTOR=5430,MARVEL_ATTACK_BOX_ENEMY_SELECTOR=7270 } MarvelAttackBoxSelectorMethod;
typedef enum MarvelAttackBoxRecordField { MARVEL_ATTACK_BOX_RECORD_ATTACK,MARVEL_ATTACK_BOX_RECORD_GRAB_DETECTION,MARVEL_ATTACK_BOX_RECORD_BODY } MarvelAttackBoxRecordField;
typedef struct MarvelAttackBoxSelectorOps {
    bool (*qualify)(void *,MarvelArmorCharacter *,MarvelAttackBoxSelectorMethod,int32_t);
    bool (*can_do_damage)(void *,MarvelArmorCharacter *,bool *);
    bool (*resolve_virtual_current_damage)(void *,MarvelArmorCharacter *,MarvelCombatPredicateMethod *);
    bool (*virtual_attack_box_info)(void *,MarvelArmorCharacter *,int32_t,MarvelOriginalAnimatorRef *);
    bool (*box_type)(void *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*damage_info_field)(void *,MarvelArmorCharacter *,MarvelAttackBoxRecordField,MarvelDamageRecord **);
    bool (*enemy_death_attack_uses_body_box)(void *,MarvelArmorCharacter *,bool *);
} MarvelAttackBoxSelectorOps;
MarvelDamageRecordStatus marvel_original_character_attack_box_damage_info(const MarvelAttackBoxSelectorOps *,const MarvelCombatPredicateOps *,const MarvelGrabOps *,void *,MarvelArmorCharacter *,MarvelAttackBoxSelectorMethod,int32_t,MarvelDamageRecord **);
#endif
