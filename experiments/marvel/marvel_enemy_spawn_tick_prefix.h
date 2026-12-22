#ifndef MARVEL_ENEMY_SPAWN_TICK_PREFIX_H
#define MARVEL_ENEMY_SPAWN_TICK_PREFIX_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_TICK_PREFIX_UNAVAILABLE,
    MARVEL_ENEMY_TICK_PREFIX_INCOMPLETE,
    MARVEL_ENEMY_TICK_PREFIX_COMPLETE
} MarvelEnemyTickPrefixResult;

typedef struct {
    void *ctx;
    /* Genuine inherited Character.Tick using the original visit's args. */
    bool (*tick_original_character)(void *, uint64_t enemy);
    /* Immediate nested spawn-motion FSM tick; use the actual current
     * receiver at this phase after inherited state/animation effects. */
    bool (*tick_original_nested_spawn_motion)(void *, uint64_t enemy);
} MarvelEnemyTickPrefixOps;

/* Actual ordinary Enemy.Tick prefix only, preceding its later flight,
 * cooldown and Enemy-specific work. No new scheduler, main-FSM tick,
 * delta calculation, PostTick or absent-owner behavior. Retain the
 * same actor through both original calls; incomplete is not replayable. */
static inline MarvelEnemyTickPrefixResult marvel_enemy_run_spawn_tick_prefix(
    const MarvelEnemyTickPrefixOps *ops, uint64_t enemy)
{
    if (!ops || !enemy || !ops->tick_original_character ||
        !ops->tick_original_nested_spawn_motion)
        return MARVEL_ENEMY_TICK_PREFIX_UNAVAILABLE;
    if (!ops->tick_original_character(ops->ctx, enemy) ||
        !ops->tick_original_nested_spawn_motion(ops->ctx, enemy))
        return MARVEL_ENEMY_TICK_PREFIX_INCOMPLETE;
    return MARVEL_ENEMY_TICK_PREFIX_COMPLETE;
}

#endif
