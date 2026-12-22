#ifndef MARVEL_SHOT_ATTACK_BOX_SUPPRESSION_H
#define MARVEL_SHOT_ATTACK_BOX_SUPPRESSION_H

#include <stdbool.h>

typedef enum {
    MARVEL_SHOT_ATTACK_BOX_UNAVAILABLE = 0,
    MARVEL_SHOT_ATTACK_BOX_CONTINUE,
    MARVEL_SHOT_ATTACK_BOX_SUPPRESS
} MarvelShotAttackBoxSuppression;

typedef struct {
    bool remove_flag_observed, remove_attack_box_when_grounded;
    bool vertical_speed_observed;
    float vertical_speed;
    /* Genuine typed relation: current resolved clip is the non-empty
     * PostDeathAnimation. A cached number or name alone cannot prove it. */
    bool post_death_match_observed, current_is_nonempty_post_death;
} MarvelShotAttackBoxObservations;

/* Pure gate for the already-authenticated ordinary ShotProjectile
 * GetAttackBox overloads / GetAttackBoxCount. The caller owns original
 * observation timing on that same live shot. CONTINUE means only this
 * override does not suppress; no geometry, damage or arming decision.
 * Use ordinary ordered floating-point equality (both signed zeros
 * compare equal; NaN does not). Never substitute IsOnGround. */
static inline MarvelShotAttackBoxSuppression marvel_shot_attack_box_suppression(
    const MarvelShotAttackBoxObservations *seen)
{
    if (!seen || !seen->remove_flag_observed)
        return MARVEL_SHOT_ATTACK_BOX_UNAVAILABLE;
    if (!seen->remove_attack_box_when_grounded)
        return MARVEL_SHOT_ATTACK_BOX_CONTINUE;
    if (!seen->vertical_speed_observed)
        return MARVEL_SHOT_ATTACK_BOX_UNAVAILABLE;
    if (!(seen->vertical_speed == 0.0f))
        return MARVEL_SHOT_ATTACK_BOX_CONTINUE;
    if (!seen->post_death_match_observed)
        return MARVEL_SHOT_ATTACK_BOX_UNAVAILABLE;
    return seen->current_is_nonempty_post_death
        ? MARVEL_SHOT_ATTACK_BOX_CONTINUE : MARVEL_SHOT_ATTACK_BOX_SUPPRESS;
}

#endif
