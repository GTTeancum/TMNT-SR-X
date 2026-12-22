#ifndef MARVEL_BREAKABLE_DEATH_MESSAGE_TAIL_H
#define MARVEL_BREAKABLE_DEATH_MESSAGE_TAIL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_BREAKABLE_DEATH_TAIL_UNAVAILABLE,
    MARVEL_BREAKABLE_DEATH_TAIL_INCOMPLETE,
    MARVEL_BREAKABLE_DEATH_TAIL_COMPLETE
} MarvelBreakableDeathTailResult;

typedef struct {
    void *ctx;
    /* Actual original death sound operation, on the retained Breakable.
     * A normal return doesn't require an audible sound. */
    bool (*play_death_sound)(void *, uint64_t);
    /* Genuine synchronous typed BreakableDeath publish with this original
     * sender, null payload, and the original two false flags. Preserve real
     * linked receiver and Context forwarding order. This is not
     * a direct challenge call, #18 despawn, or stock tossed-break event. */
    bool (*publish_breakable_death_local)(void *, uint64_t);
} MarvelBreakableDeathTailOps;

/* Exact original Breakable.StateDeath constructor tail only, following
 * its earlier pickup/animation/FX/physics work. The actor is still this
 * true Breakable even when the no-clip branch already despawned it. No
 * sender-active, attack, authority, host, Ready or one-shot filter here.
 * The owner retains the same actor incarnation across both operations;
 * INCOMPLETE may follow effects, so do not retry/fall back. */
static inline MarvelBreakableDeathTailResult marvel_breakable_finish_death_tail(
    const MarvelBreakableDeathTailOps *ops, uint64_t actual_breakable)
{
    if (!ops || !actual_breakable || !ops->play_death_sound ||
        !ops->publish_breakable_death_local)
        return MARVEL_BREAKABLE_DEATH_TAIL_UNAVAILABLE;
    if (!ops->play_death_sound(ops->ctx, actual_breakable) ||
        !ops->publish_breakable_death_local(ops->ctx, actual_breakable))
        return MARVEL_BREAKABLE_DEATH_TAIL_INCOMPLETE;
    return MARVEL_BREAKABLE_DEATH_TAIL_COMPLETE;
}

#endif
