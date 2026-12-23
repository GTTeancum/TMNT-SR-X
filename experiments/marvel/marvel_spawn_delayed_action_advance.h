#ifndef MARVEL_SPAWN_DELAYED_ACTION_ADVANCE_H
#define MARVEL_SPAWN_DELAYED_ACTION_ADVANCE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWN_DELAYED_ADVANCE_UNAVAILABLE,
    MARVEL_SPAWN_DELAYED_ADVANCE_INCOMPLETE,
    MARVEL_SPAWN_DELAYED_ADVANCE_RETURNED
} MarvelSpawnDelayedAdvanceResult;

typedef struct {
    void *ctx;
    /* The actual original cursor advance on delayed completion for
       this same real sequence player. No synthetic exhaustion. */
    bool (*advance_original_cursor)(void *, uint64_t sequence_player);
    /* Actual original continuation from the now-advanced cursor.
       The provider keeps the genuine next-action behavior and any
       synchronous callbacks; no action is invented if none remains. */
    bool (*continue_original_actions)(void *, uint64_t sequence_player);
} MarvelSpawnDelayedAdvanceOps;

/* Only after the actual ordinary delayed Tick observed Done and reached
   its original advance. Keep the same original sequence player retained.
   Advance first, then visit the original next-actions continuation.
   Do not import the separate immediate Start+Done order or insert Stop.
   This does not reevaluate Done, choose cursor values, change timers, or
   add a scheduler. Incomplete after either attempt is not replayable. */
static inline MarvelSpawnDelayedAdvanceResult marvel_spawn_delayed_action_advance(
    const MarvelSpawnDelayedAdvanceOps *ops, uint64_t sequence_player)
{
    if (!ops || !sequence_player || !ops->advance_original_cursor)
        return MARVEL_SPAWN_DELAYED_ADVANCE_UNAVAILABLE;

    if (!ops->advance_original_cursor(ops->ctx, sequence_player) ||
        !ops->continue_original_actions ||
        !ops->continue_original_actions(ops->ctx, sequence_player))
        return MARVEL_SPAWN_DELAYED_ADVANCE_INCOMPLETE;
    return MARVEL_SPAWN_DELAYED_ADVANCE_RETURNED;
}

#endif
