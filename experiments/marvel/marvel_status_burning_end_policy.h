#ifndef MARVEL_STATUS_BURNING_END_POLICY_H
#define MARVEL_STATUS_BURNING_END_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_BURNING_END_UNAVAILABLE,
    MARVEL_BURNING_END_INCOMPLETE,
    MARVEL_BURNING_END_COMPLETE
} MarvelBurningEndResult;

typedef struct {
    void *ctx;
    /* Original active Burning FX condition and Stop. True includes a
     * genuine absent/inactive effect; unavailable is not inactive. */
    bool (*stop_active_burning_fx)(void *, uint64_t actor);
    /* The actual original cleanup suffix for this actor's FX, instigator
     * and residual. Their individual storage types/order are not
     * reconstructed here. No disposal or explicit child/parent unlink. */
    bool (*clear_original_burning_state)(void *, uint64_t actor);
} MarvelBurningEndOps;

/* Base Character.OnEnded Burning branch only. Retain the real actor
 * across Stop and any synchronous callbacks. This does not remove the
 * status from its list. INCOMPLETE may follow an effect; never replay. */
static inline MarvelBurningEndResult marvel_status_end_burning(
    const MarvelBurningEndOps *ops, uint64_t actor)
{
    if (!ops || !actor || !ops->stop_active_burning_fx ||
        !ops->clear_original_burning_state)
        return MARVEL_BURNING_END_UNAVAILABLE;
    if (!ops->stop_active_burning_fx(ops->ctx, actor) ||
        !ops->clear_original_burning_state(ops->ctx, actor))
        return MARVEL_BURNING_END_INCOMPLETE;
    return MARVEL_BURNING_END_COMPLETE;
}

typedef struct {
    void *ctx;
    /* Original Enemy matching-flash test and conditional stop, not an
     * unconditional stop or replay of the base Character effect Stop. */
    bool (*stop_original_matching_flash)(void *, uint64_t enemy);
    bool (*base_character_on_ended)(void *, uint64_t enemy, uint64_t row);
} MarvelEnemyBurningEndOps;

/* Only the actual Enemy.OnEnded Burning branch. Keep its actual row
 * and actor alive through both effects; never fetch a substitute row
 * by Type after the matching-flash operation. */
static inline MarvelBurningEndResult marvel_enemy_end_burning(
    const MarvelEnemyBurningEndOps *ops, uint64_t enemy, uint64_t row)
{
    if (!ops || !enemy || !row || !ops->stop_original_matching_flash ||
        !ops->base_character_on_ended)
        return MARVEL_BURNING_END_UNAVAILABLE;
    if (!ops->stop_original_matching_flash(ops->ctx, enemy) ||
        !ops->base_character_on_ended(ops->ctx, enemy, row))
        return MARVEL_BURNING_END_INCOMPLETE;
    return MARVEL_BURNING_END_COMPLETE;
}

#endif
