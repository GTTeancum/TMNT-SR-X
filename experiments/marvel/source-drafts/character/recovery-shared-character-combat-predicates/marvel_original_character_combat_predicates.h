#ifndef MARVEL_ORIGINAL_CHARACTER_COMBAT_PREDICATES_H
#define MARVEL_ORIGINAL_CHARACTER_COMBAT_PREDICATES_H
#include "marvel_original_character_grab_predicates.h"
typedef struct MarvelCombatObject MarvelCombatObject;
typedef struct MarvelCombatAttackIdentifier MarvelCombatAttackIdentifier;
typedef enum MarvelCombatPredicateMethod {
    MARVEL_COMBAT_STATIC_CAN_GRAB=4990,MARVEL_COMBAT_STATIC_CAN_BE_GRABBED=4991,MARVEL_COMBAT_STATIC_CAN_BE_KNOCKDOWN=4992,
    MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO=5213,MARVEL_COMBAT_CHARACTER_CURRENT_DAMAGE=5214,
    MARVEL_COMBAT_ENEMY_DAMAGE_DURING_KO=6944,MARVEL_COMBAT_ENEMY_CAN_EXPLODE_ON_DEATH=7125,
    MARVEL_COMBAT_BREAKABLE_CURRENT_DAMAGE=4915,MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE=6507
} MarvelCombatPredicateMethod;
typedef struct MarvelCombatPredicateOps {
    bool (*qualify_static)(void *,MarvelCombatObject *,MarvelCombatPredicateMethod);
    bool (*qualify_actor)(void *,MarvelArmorCharacter *,MarvelCombatPredicateMethod);
    bool (*isinst_character)(void *,MarvelCombatObject *,MarvelArmorCharacter **);
    bool (*isinst_breakable)(void *,MarvelCombatObject *,bool *);
    bool (*can_knockdown)(void *,MarvelArmorCharacter *,bool *);
    bool (*resolve_virtual_damage_during_ko)(void *,MarvelArmorCharacter *,MarvelCombatPredicateMethod *);
    bool (*death_explosion_attack)(void *,MarvelArmorCharacter *,const MarvelCombatAttackIdentifier **);
    bool (*attack_identifier_is_empty)(void *,const MarvelCombatAttackIdentifier *,bool *);
    bool (*is_thrown_by_opponent)(void *,MarvelArmorCharacter *,bool *);
    bool (*is_hand_attacking)(void *,MarvelArmorCharacter *,bool *);
} MarvelCombatPredicateOps;
MarvelGrabResult marvel_original_character_static_combat_predicate(const MarvelCombatPredicateOps *,const MarvelGrabOps *,void *,MarvelCombatObject *,MarvelCombatPredicateMethod);
MarvelGrabResult marvel_original_character_damage_readiness(const MarvelCombatPredicateOps *,const MarvelGrabOps *,void *,MarvelArmorCharacter *,MarvelCombatPredicateMethod);
#endif
