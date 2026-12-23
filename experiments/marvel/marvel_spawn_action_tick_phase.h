#ifndef MARVEL_SPAWN_ACTION_TICK_PHASE_H
#define MARVEL_SPAWN_ACTION_TICK_PHASE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWN_ACTION_TICK_UNAVAILABLE,
    MARVEL_SPAWN_ACTION_TICK_INCOMPLETE,
    MARVEL_SPAWN_ACTION_TICK_NOT_DONE,
    MARVEL_SPAWN_ACTION_TICK_DONE_OBSERVED
} MarvelSpawnActionTickResult;

typedef struct {
    void *ctx;
    /* Original action Update with the original visit's operands. */
    bool (*update_original_action)(void *, uint64_t sequence_player);
    /* Original copy from the current action timer to the previous
       timer, at this reached phase and after Update has returned. */
    bool (*copy_original_previous_timer)(void *, uint64_t sequence_player);
    /* Original add of this frame's dt to the current timer. */
    bool (*add_original_action_time)(void *, uint64_t sequence_player, float dt);
    /* Genuine original Done observation after the timer update.
       True supplies the returned predicate, not a completion effect. */
    bool (*observe_original_action_done)(void *, uint64_t sequence_player, bool *);
} MarvelSpawnActionTickOps;

/* Already reached ordinary SpawnSequencePlayer.Tick action phase.
   Keep the actual sequence player and genuine original operands
   retained through inline callbacks. Do not cache a prior action,
   clock, or Done result on its behalf. The source provider owns the
   actual member visits and the delta, without a new time accumulator.
   This does not advance a cursor, call Stop/Start or schedule an
   action. Incomplete may follow original effects and isn't replayable. */
static inline MarvelSpawnActionTickResult marvel_spawn_action_tick_phase(
    const MarvelSpawnActionTickOps *ops, uint64_t sequence_player, float original_dt)
{
    if (!ops || !sequence_player || !ops->update_original_action)
        return MARVEL_SPAWN_ACTION_TICK_UNAVAILABLE;

    bool done = false;
    if (!ops->update_original_action(ops->ctx, sequence_player) ||
        !ops->copy_original_previous_timer ||
        !ops->copy_original_previous_timer(ops->ctx, sequence_player) ||
        !ops->add_original_action_time ||
        !ops->add_original_action_time(ops->ctx, sequence_player, original_dt) ||
        !ops->observe_original_action_done ||
        !ops->observe_original_action_done(ops->ctx, sequence_player, &done))
        return MARVEL_SPAWN_ACTION_TICK_INCOMPLETE;

    return done ? MARVEL_SPAWN_ACTION_TICK_DONE_OBSERVED : MARVEL_SPAWN_ACTION_TICK_NOT_DONE;
}

#endif
