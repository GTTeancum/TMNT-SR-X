#ifndef MARVEL_ENEMY_SPAWN_EXIT_BRANCH_H
#define MARVEL_ENEMY_SPAWN_EXIT_BRANCH_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ENEMY_SPAWN_EXIT_UNOBSERVED,
    MARVEL_ENEMY_SPAWN_EXIT_ACTUAL_EXHAUSTED,
    MARVEL_ENEMY_SPAWN_EXIT_ACTUAL_NOT_EXHAUSTED
} MarvelEnemySpawnExitObservation;

typedef enum {
    MARVEL_ENEMY_SPAWN_EXIT_UNAVAILABLE,
    MARVEL_ENEMY_SPAWN_EXIT_INCOMPLETE,
    MARVEL_ENEMY_SPAWN_EXIT_BRANCH_RETURNED
} MarvelEnemySpawnExitResult;

typedef struct {
    void *ctx;
    /* Original EnterCombat on natural exit for this real Enemy. */
    bool (*enter_original_combat)(void *, uint64_t enemy);
    /* Original InterruptSpawnSequence, with its own effects intact. */
    bool (*interrupt_original_spawn_sequence)(void *, uint64_t enemy);
} MarvelEnemySpawnExitOps;

/* Original StateSpawning.Exit branch with an actual live sequence
   owner. Use only a genuine completed exhaustion observation for
   this actor at this decision. Not-found action, unset cursor or
   failed owner lookup do not establish exhaustion. The selected
   original branch retains its callbacks and synchronous effects.
   This is not subsequent common cleanup or a new stop/idle scheduler.
   Keep the same Enemy retained throughout, no replay of the exit. */
static inline MarvelEnemySpawnExitResult marvel_enemy_spawn_exit_branch(
    const MarvelEnemySpawnExitOps *ops, uint64_t enemy,
    MarvelEnemySpawnExitObservation observed)
{
    if (!ops || !enemy)
        return MARVEL_ENEMY_SPAWN_EXIT_UNAVAILABLE;

    bool (*visit)(void *, uint64_t);
    if (observed == MARVEL_ENEMY_SPAWN_EXIT_ACTUAL_EXHAUSTED)
        visit = ops->enter_original_combat;
    else if (observed == MARVEL_ENEMY_SPAWN_EXIT_ACTUAL_NOT_EXHAUSTED)
        visit = ops->interrupt_original_spawn_sequence;
    else
        return MARVEL_ENEMY_SPAWN_EXIT_UNAVAILABLE;

    if (!visit)
        return MARVEL_ENEMY_SPAWN_EXIT_UNAVAILABLE;
    return visit(ops->ctx, enemy)
        ? MARVEL_ENEMY_SPAWN_EXIT_BRANCH_RETURNED : MARVEL_ENEMY_SPAWN_EXIT_INCOMPLETE;
}

#endif
