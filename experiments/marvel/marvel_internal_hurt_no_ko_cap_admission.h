#ifndef MARVEL_INTERNAL_HURT_NO_KO_CAP_ADMISSION_H
#define MARVEL_INTERNAL_HURT_NO_KO_CAP_ADMISSION_H

#include "marvel_attack_effect_facts.h"

typedef enum {
    MARVEL_NO_KO_FACT_UNKNOWN,
    MARVEL_NO_KO_FACT_FALSE,
    MARVEL_NO_KO_FACT_TRUE
} MarvelNoKoFact;

typedef enum {
    MARVEL_NO_KO_ATTACK_UNOBSERVED,
    MARVEL_NO_KO_ATTACK_ABSENT,
    MARVEL_NO_KO_ATTACK_PRESENT
} MarvelNoKoAttackObservation;

typedef enum {
    MARVEL_NO_KO_CAP_UNAVAILABLE,
    MARVEL_NO_KO_CAP_NOT_ADMITTED,
    MARVEL_NO_KO_CAP_ADMITTED
} MarvelNoKoCapAdmission;

typedef struct {
    int32_t current_hp;
    int32_t effective_damage;
} MarvelNoKoDamageOperands;

static inline bool marvel_no_ko_fact_valid(MarvelNoKoFact fact)
{
    return fact == MARVEL_NO_KO_FACT_UNKNOWN || fact == MARVEL_NO_KO_FACT_FALSE ||
           fact == MARVEL_NO_KO_FACT_TRUE;
}

/* One already-reached original Character.InternalHurt cap decision.
 * These are authentic facts observed for this exact victim and selected
 * effective damage in the original path, not instructions to read them
 * early. Only the victim's actual CurrentAttack may supply the typed
 * NoKO contribution. Passing null operands means not observed, never
 * zero health or damage. No reaction-armor latch or reinforced HP
 * participates here. This classifies only the cap predicate; no damage
 * clone arithmetic, mutation, Hurt/HP handling or native installation. */
static inline MarvelNoKoCapAdmission marvel_internal_hurt_no_ko_cap_admission(
    MarvelNoKoFact actual_actor_no_ko, MarvelNoKoAttackObservation current_attack,
    const MarvelAttackEffectFacts *actual_current_effect, MarvelNoKoFact actual_can_be_armored,
    const MarvelNoKoDamageOperands *actual_damage)
{
    if (!marvel_no_ko_fact_valid(actual_actor_no_ko) ||
        !marvel_no_ko_fact_valid(actual_can_be_armored) ||
        (current_attack != MARVEL_NO_KO_ATTACK_UNOBSERVED &&
         current_attack != MARVEL_NO_KO_ATTACK_ABSENT &&
         current_attack != MARVEL_NO_KO_ATTACK_PRESENT) ||
        (actual_current_effect && current_attack != MARVEL_NO_KO_ATTACK_PRESENT))
        return MARVEL_NO_KO_CAP_UNAVAILABLE;

    const bool attack_observed = current_attack == MARVEL_NO_KO_ATTACK_ABSENT ||
                                 actual_current_effect != 0;
    const bool attack_gives_cap = actual_current_effect &&
                                  actual_current_effect->gives_attack_no_ko_cap;
    if (actual_can_be_armored == MARVEL_NO_KO_FACT_FALSE ||
        (actual_actor_no_ko == MARVEL_NO_KO_FACT_FALSE && attack_observed && !attack_gives_cap) ||
        (actual_damage && actual_damage->current_hp > actual_damage->effective_damage))
        return MARVEL_NO_KO_CAP_NOT_ADMITTED;

    if ((actual_actor_no_ko == MARVEL_NO_KO_FACT_TRUE || attack_gives_cap) &&
        actual_can_be_armored == MARVEL_NO_KO_FACT_TRUE && actual_damage)
        return MARVEL_NO_KO_CAP_ADMITTED;
    return MARVEL_NO_KO_CAP_UNAVAILABLE;
}

#endif
