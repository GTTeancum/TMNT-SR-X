#ifndef MARVEL_ENEMY_SPAWN_ENTER_POLICY_H
#define MARVEL_ENEMY_SPAWN_ENTER_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWN_ENTER_UNAVAILABLE,
    MARVEL_SPAWN_ENTER_INCOMPLETE,
    MARVEL_SPAWN_ENTER_COMPLETE
} MarvelSpawnEnterResult;

typedef struct {
    void *ctx;
    /* Genuine already-pre-spawning observation at this entry, not an
     * inference from action/cursor count or visibility. */
    bool (*read_actual_is_in_pre_spawn)(void *, uint64_t enemy, bool *);
    bool (*start_original_pre_spawn)(void *, uint64_t enemy);
    bool (*start_original_post_spawn)(void *, uint64_t enemy);
} MarvelSpawnEnterOps;

/* Selected actual Enemy.StateSpawning Enter with its genuine sequence
 * owner. Preserve original live provider reads and receiver semantics.
 * Not already pre: original StartPreSpawn, then StartPostSpawn after
 * normal return. Already pre: only original StartPostSpawn. No admission
 * re-check, Reset, new clock or extra action Tick. Incomplete may follow
 * an attempted source effect; do not replay the visit. */
static inline MarvelSpawnEnterResult marvel_enemy_spawn_enter_sequence(
    const MarvelSpawnEnterOps *ops, uint64_t enemy)
{
    bool is_in_pre_spawn;
    if (!ops || !enemy || !ops->read_actual_is_in_pre_spawn ||
        !ops->start_original_post_spawn ||
        !ops->read_actual_is_in_pre_spawn(ops->ctx, enemy, &is_in_pre_spawn))
        return MARVEL_SPAWN_ENTER_UNAVAILABLE;
    if (!is_in_pre_spawn) {
        if (!ops->start_original_pre_spawn)
            return MARVEL_SPAWN_ENTER_UNAVAILABLE;
        if (!ops->start_original_pre_spawn(ops->ctx, enemy))
            return MARVEL_SPAWN_ENTER_INCOMPLETE;
    }
    return ops->start_original_post_spawn(ops->ctx, enemy)
        ? MARVEL_SPAWN_ENTER_COMPLETE : MARVEL_SPAWN_ENTER_INCOMPLETE;
}

#endif
