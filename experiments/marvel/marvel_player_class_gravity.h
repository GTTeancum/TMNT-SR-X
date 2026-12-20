#ifndef MARVEL_PLAYER_CLASS_GRAVITY_H
#define MARVEL_PLAYER_CLASS_GRAVITY_H
#include "character.h"
#include "cooked_game_settings.h"

/* Ordinary Marvel player class construction only. The product must supply
 * the current accepted GameSettings owner, not a loose-file probe or an
 * uninitialized globals view. Apply before a Character borrows the class.
 * If the effective settings change, the owner must rebuild the projection
 * before its next use. Does not change global TMNT gravity or replace
 * live per-body modifiers, air-grab behavior, or stock special-move logic. */
static inline bool marvel_player_class_project_gravity(
    const MarvelCookedStage01Globals *current_settings, CharClass *detached_class)
{
    if (!current_settings || !detached_class)
        return false;
    detached_class->gravityAcceleration = current_settings->gravity_acceleration;
    detached_class->gravityMaxSpeed = current_settings->gravity_max_speed;
    detached_class->jumpGravityAcceleration = current_settings->jump_gravity_acceleration;
    /* Native routing only: use the retained Marvel singleton values in
     * the three shared getters, not TMNT's Survival override. */
    detached_class->ownGravity = true;
    return true;
}
#endif
