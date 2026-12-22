#ifndef MARVEL_SHOT_NONBLINK_DEATH_TICK_ORDER_H
#define MARVEL_SHOT_NONBLINK_DEATH_TICK_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SHOT_DEATH_TICK_UNAVAILABLE = 0,
    MARVEL_SHOT_DEATH_TICK_INCOMPLETE,
    MARVEL_SHOT_DEATH_TICK_COMPLETE
} MarvelShotDeathTickOrderResult;

typedef struct {
    void *ctx;
    /* Real Shot transition visit while the inherited Death timer has
     * not yet advanced. The provider owns the actual old timer read,
     * clip/threshold and resulting post-death effects. */
    bool (*visit_original_shot_transition)(void *, uint64_t shot);
    /* Real inherited Projectile.StateDead Tick, including its one
     * original timer advance. Not an extra advance or a redispatch. */
    bool (*call_original_projectile_death_tick)(void *, uint64_t shot);
} MarvelShotDeathTickOrderOps;

/* Positive ordinary concrete ShotProjectile nonblink Death Tick only:
 * actual current typed Death clip, positive authored duration and
 * ongoing original transition. Binding that live phase belongs to the
 * caller; this function does not decide it. Retain the same shot across
 * synchronous effects. A genuine not-due visit can complete; missing
 * source observations cannot. Never replay a partial visit or run a
 * substitute native whole Tick. No clock, constructor or finalizer. */
static inline MarvelShotDeathTickOrderResult marvel_shot_nonblink_death_tick_order(
    const MarvelShotDeathTickOrderOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->visit_original_shot_transition ||
        !ops->call_original_projectile_death_tick)
        return MARVEL_SHOT_DEATH_TICK_UNAVAILABLE;

    if (!ops->visit_original_shot_transition(ops->ctx, shot) ||
        !ops->call_original_projectile_death_tick(ops->ctx, shot))
        return MARVEL_SHOT_DEATH_TICK_INCOMPLETE;

    return MARVEL_SHOT_DEATH_TICK_COMPLETE;
}

#endif
