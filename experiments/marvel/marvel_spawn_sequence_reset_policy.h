#ifndef MARVEL_SPAWN_SEQUENCE_RESET_POLICY_H
#define MARVEL_SPAWN_SEQUENCE_RESET_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWN_SEQUENCE_RESET_UNAVAILABLE,
    MARVEL_SPAWN_SEQUENCE_RESET_INCOMPLETE,
    MARVEL_SPAWN_SEQUENCE_RESET_COMPLETE
} MarvelSpawnSequenceResetResult;

typedef struct {
    void *ctx;
    /* Original current/previous Timer zeroing on this retained player. */
    bool (*zero_actual_timers)(void *, uint64_t sequence_player);
    /* Actual Stop, while the existing nullable index still belongs to
     * this sequence player. Neither generic FSM exit nor exhaustion. */
    bool (*stop_at_original_cursor)(void *, uint64_t sequence_player);
    /* Original cursor-null and IsInPreSpawn=false reset after Stop; its
     * real paired write order stays with the original provider. */
    bool (*clear_actual_index_and_pre_spawn)(void *, uint64_t sequence_player);
} MarvelSpawnSequenceResetOps;

/* Actual SpawnSequencePlayer.Reset only. No new action tick, synthetic
 * end index, Init, owner rebind, or mutable global sequence. Keep the
 * same actual player retained across Stop and use its current reset
 * fields afterward, even if the original callbacks ran inline.
 * Incomplete may follow a real effect and cannot be replayed. */
static inline MarvelSpawnSequenceResetResult marvel_spawn_sequence_reset(
    const MarvelSpawnSequenceResetOps *ops, uint64_t player)
{
    if (!ops || !player || !ops->zero_actual_timers ||
        !ops->stop_at_original_cursor || !ops->clear_actual_index_and_pre_spawn)
        return MARVEL_SPAWN_SEQUENCE_RESET_UNAVAILABLE;
    if (!ops->zero_actual_timers(ops->ctx, player) ||
        !ops->stop_at_original_cursor(ops->ctx, player) ||
        !ops->clear_actual_index_and_pre_spawn(ops->ctx, player))
        return MARVEL_SPAWN_SEQUENCE_RESET_INCOMPLETE;
    return MARVEL_SPAWN_SEQUENCE_RESET_COMPLETE;
}

#endif
