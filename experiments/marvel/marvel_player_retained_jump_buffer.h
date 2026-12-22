#ifndef MARVEL_PLAYER_RETAINED_JUMP_BUFFER_H
#define MARVEL_PLAYER_RETAINED_JUMP_BUFFER_H

#include "marvel_player_action_policy.h"

typedef enum {
    MARVEL_JUMP_BUFFER_UNAVAILABLE,
    MARVEL_JUMP_BUFFER_INCOMPLETE,
    MARVEL_JUMP_BUFFER_INACTIVE,
    MARVEL_JUMP_BUFFER_ACTIVE
} MarvelRetainedJumpBufferResult;

typedef struct {
    void *ctx;
    /* Actual retained Jump time in this original Player visit.
     * Successful observation supplies its real value. */
    bool (*observe_original_jump_time)(void *, MarvelPlayerActionActor, float *);
    /* Actual original consuming continuation on that same Player.
     * Preserve original destination and effects, not a raw input clear. */
    bool (*consume_original_jump_buffer)(void *, MarvelPlayerActionActor);
} MarvelRetainedJumpBufferOps;

/* Real admitted IsBackBufferActive(Jump, consume) value/effect span.
 * Keep the same genuine Player and actual timer owner throughout.
 * Active means time was positive and any requested consume completed,
 * not a fresh sample afterward. Don't reuse this result as a new input
 * edge or held state. No native numeric slot, timer aging/refresh,
 * Flight decision, Toggle's separate clear, or actor/input wiring.
 * Incomplete may follow effects; do not replay or use a fallback. */
static inline MarvelRetainedJumpBufferResult marvel_player_visit_retained_jump_buffer(
    const MarvelRetainedJumpBufferOps *ops, MarvelPlayerActionActor player,
    bool original_consume)
{
    if (!ops || !player.value || !ops->observe_original_jump_time)
        return MARVEL_JUMP_BUFFER_UNAVAILABLE;
    float time;
    if (!ops->observe_original_jump_time(ops->ctx, player, &time))
        return MARVEL_JUMP_BUFFER_INCOMPLETE;
    if (!(time > 0.0f))
        return MARVEL_JUMP_BUFFER_INACTIVE;
    if (original_consume && (!ops->consume_original_jump_buffer ||
        !ops->consume_original_jump_buffer(ops->ctx, player)))
        return MARVEL_JUMP_BUFFER_INCOMPLETE;
    return MARVEL_JUMP_BUFFER_ACTIVE;
}

#endif
