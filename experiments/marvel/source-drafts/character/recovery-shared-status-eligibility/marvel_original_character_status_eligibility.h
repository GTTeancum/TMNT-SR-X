#ifndef MARVEL_ORIGINAL_CHARACTER_STATUS_ELIGIBILITY_H
#define MARVEL_ORIGINAL_CHARACTER_STATUS_ELIGIBILITY_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelStatusCharacter MarvelStatusCharacter;
typedef struct MarvelStatusEffect MarvelStatusEffect;
typedef enum MarvelStatusEligibilityResult {
    MARVEL_STATUS_ELIGIBILITY_UNAVAILABLE=-1,
    MARVEL_STATUS_ELIGIBILITY_FALSE=0,
    MARVEL_STATUS_ELIGIBILITY_TRUE=1
} MarvelStatusEligibilityResult;
typedef enum MarvelStatusEligibilityMethod {
    MARVEL_STATUS_CHARACTER_SONIC=5302,
    MARVEL_STATUS_CHARACTER_COSMIC=5303,
    MARVEL_STATUS_CHARACTER_UPDATE=5525,
    MARVEL_STATUS_ENEMY_SONIC=6968,
    MARVEL_STATUS_ENEMY_COSMIC=6969,
    MARVEL_STATUS_BOSS_SONIC=7597,
    MARVEL_STATUS_PLAYER_UPDATE=9712
} MarvelStatusEligibilityMethod;
typedef struct MarvelStatusEligibilityOps {
    bool (*qualify)(void *, MarvelStatusCharacter *, MarvelStatusEligibilityMethod);
    bool (*is_ko)(void *, MarvelStatusCharacter *, bool *);
    bool (*virtual_can_be_hurt)(void *, MarvelStatusCharacter *, bool *);
    bool (*virtual_is_currently_armored)(void *, MarvelStatusCharacter *, bool *);
    bool (*enemy_elemental_resistance)(void *, MarvelStatusCharacter *, uint32_t *);
    bool (*virtual_reinforced_armor_hp)(void *, MarvelStatusCharacter *, int32_t *);
    bool (*player_fsm_is_in_state)(void *, MarvelStatusCharacter *, int32_t, bool *);
    bool (*virtual_status_effect_type)(void *, const MarvelStatusEffect *, int32_t *);
} MarvelStatusEligibilityOps;
/* Effect may be null on a source branch which never dereferences it. */
MarvelStatusEligibilityResult marvel_original_character_status_eligibility(const MarvelStatusEligibilityOps *, void *, MarvelStatusCharacter *, MarvelStatusEligibilityMethod, const MarvelStatusEffect *);
#endif
