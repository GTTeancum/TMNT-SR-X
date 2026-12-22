#ifndef MARVEL_ENEMY_INTERRUPT_SPAWN_H
#define MARVEL_ENEMY_INTERRUPT_SPAWN_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_INTERRUPT_SPAWN_UNAVAILABLE,
    MARVEL_ENEMY_INTERRUPT_SPAWN_INCOMPLETE,
    MARVEL_ENEMY_INTERRUPT_SPAWN_COMPLETE
} MarvelEnemyInterruptSpawnResult;

typedef struct {
    void *ctx;
    /* The original conditional Stop on the actual active spawn sequence.
     * The real owner handles genuine absence/inactive and any inline
     * callbacks. No forced action reset or synthesized exhaustion. */
    bool (*stop_original_if_active)(void *, uint64_t enemy);
    bool (*return_original_nested_motion_to_idle)(void *, uint64_t enemy);
    bool (*enter_original_combat)(void *, uint64_t enemy);
} MarvelEnemyInterruptSpawnOps;

/* The actual InterruptSpawnSequence method only. Retain the same Enemy
 * through ordered callbacks, including synchronous entry from an attack.
 * Caller already selected interruption, not natural exhaustion. Any
 * caller-side Exit work remains outside this method; don't coalesce or
 * duplicate its Stop/Idle operations here. No retry on partial effects. */
static inline MarvelEnemyInterruptSpawnResult marvel_enemy_interrupt_spawn_sequence(
    const MarvelEnemyInterruptSpawnOps *ops, uint64_t enemy)
{
    if (!ops || !enemy || !ops->stop_original_if_active ||
        !ops->return_original_nested_motion_to_idle || !ops->enter_original_combat)
        return MARVEL_ENEMY_INTERRUPT_SPAWN_UNAVAILABLE;
    if (!ops->stop_original_if_active(ops->ctx, enemy) ||
        !ops->return_original_nested_motion_to_idle(ops->ctx, enemy) ||
        !ops->enter_original_combat(ops->ctx, enemy))
        return MARVEL_ENEMY_INTERRUPT_SPAWN_INCOMPLETE;
    return MARVEL_ENEMY_INTERRUPT_SPAWN_COMPLETE;
}

#endif
