#ifndef MARVEL_SHOT_IDLE_TICK_ORDER_H
#define MARVEL_SHOT_IDLE_TICK_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SHOT_IDLE_TICK_UNAVAILABLE = 0,
    MARVEL_SHOT_IDLE_TICK_INCOMPLETE,
    MARVEL_SHOT_IDLE_TICK_COMPLETE
} MarvelShotIdleTickResult;

typedef struct {
    void *ctx;
    /* Actual derived Idle Tick presentation visit: dynamic selection
     * and bounce clip recovery as appropriate to the original branch.
     * True includes a genuine guarded no-op, not an unknown outcome. */
    bool (*visit_original_shot_idle_presentation)(void *, uint64_t shot);
    /* Actual inherited Projectile.StateIdle Tick. The owner keeps its
     * original call arguments, time reads, pre-active counter and
     * virtual ApplyThrowDirection. Do not redispatch the derived Tick. */
    bool (*call_original_projectile_idle_tick)(void *, uint64_t shot);
} MarvelShotIdleTickOps;

/* Positively admitted concrete ordinary ShotProjectile Idle Tick with
 * Normal movement only. Keep the same shot incarnation through both
 * visits; providers own ordinary synchronous effects and predicates.
 * This is not a scheduler, animation update or second timer.
 * Incomplete can follow mutations: do not replay or use stock fallback. */
static inline MarvelShotIdleTickResult marvel_shot_idle_tick_order(
    const MarvelShotIdleTickOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->visit_original_shot_idle_presentation ||
        !ops->call_original_projectile_idle_tick)
        return MARVEL_SHOT_IDLE_TICK_UNAVAILABLE;

    if (!ops->visit_original_shot_idle_presentation(ops->ctx, shot) ||
        !ops->call_original_projectile_idle_tick(ops->ctx, shot))
        return MARVEL_SHOT_IDLE_TICK_INCOMPLETE;

    return MARVEL_SHOT_IDLE_TICK_COMPLETE;
}

#endif
