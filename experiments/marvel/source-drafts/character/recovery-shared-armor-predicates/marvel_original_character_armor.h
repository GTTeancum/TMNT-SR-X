#ifndef MARVEL_ORIGINAL_CHARACTER_ARMOR_H
#define MARVEL_ORIGINAL_CHARACTER_ARMOR_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelArmorCharacter MarvelArmorCharacter;
typedef struct MarvelArmorAttackStats MarvelArmorAttackStats;
typedef enum MarvelArmorResult { MARVEL_ARMOR_UNAVAILABLE=-1, MARVEL_ARMOR_FALSE=0, MARVEL_ARMOR_TRUE=1 } MarvelArmorResult;
typedef enum MarvelArmorMethod {
    MARVEL_ARMOR_CHARACTER_CAN=5299,
    MARVEL_ARMOR_CHARACTER_CURRENT=5300,
    MARVEL_ARMOR_ENEMY_CURRENT=7223,
    MARVEL_ARMOR_PLAYER_CURRENT=9457,
    MARVEL_ARMOR_VENOM_BOSS_CURRENT=6705,
    MARVEL_ARMOR_TASKMASTER_CURRENT=6822
} MarvelArmorMethod;
typedef struct MarvelArmorOps {
    bool (*qualify)(void *, MarvelArmorCharacter *, MarvelArmorMethod);
    bool (*current_attack_phase)(void *, MarvelArmorCharacter *, int32_t *);
    bool (*isinst_player)(void *, MarvelArmorCharacter *, bool *);
    bool (*current_attack)(void *, MarvelArmorCharacter *, const MarvelArmorAttackStats **);
    bool (*attack_is_armor)(void *, const MarvelArmorAttackStats *, bool *);
    bool (*permanent_armor)(void *, MarvelArmorCharacter *, bool *);
    bool (*has_armor)(void *, MarvelArmorCharacter *, bool *);
    bool (*has_armor_no_ko)(void *, MarvelArmorCharacter *, bool *);
    bool (*virtual_reinforced_armor_hp)(void *, MarvelArmorCharacter *, int32_t *);
    bool (*attack_armor_active)(void *, MarvelArmorCharacter *, bool *);
    bool (*virtual_grudge_available)(void *, MarvelArmorCharacter *, bool *);
    bool (*virtual_block_counter_available)(void *, MarvelArmorCharacter *, bool *);
    bool (*virtual_is_active_player)(void *, MarvelArmorCharacter *, bool *);
    bool (*fsm_is_in_state)(void *, MarvelArmorCharacter *, int32_t, bool *);
    bool (*taskmaster_has_dropped_shield)(void *, MarvelArmorCharacter *, bool *);
    bool (*taskmaster_recover_shield_armor_timer)(void *, MarvelArmorCharacter *, float *);
} MarvelArmorOps;
/* Qualify actual receiver and exact source method, not a roster selector. */
MarvelArmorResult marvel_original_character_armor(const MarvelArmorOps *, void *, MarvelArmorCharacter *, MarvelArmorMethod);
#endif
