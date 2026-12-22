#ifndef MARVEL_CAMBLOCK_REGISTERED_POST_RESET_H
#define MARVEL_CAMBLOCK_REGISTERED_POST_RESET_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_REGISTERED_POST_RESET_UNAVAILABLE,
    MARVEL_REGISTERED_POST_RESET_INCOMPLETE,
    MARVEL_REGISTERED_POST_RESET_COMPLETE
} MarvelRegisteredPostResetResult;

typedef struct {
    void *ctx;
    /* Actual post-reset operation on the original queued member. */
    bool (*post_reset_original_member)(void *, uint64_t member);
    /* Original symbolic #36 delivery on this exact member, retaining
     * real sender/arguments. Not a numeric TMNT mapping or a broadcast. */
    bool (*send_original_wave_member_start)(void *, uint64_t member);
} MarvelRegisteredPostResetOps;

/* Positive actually enqueued registered member only. The enclosing source
 * finished the full first pass and the true live wave and actor StartActive
 * recheck actually permitted this member's PostReset. On normal return,
 * send to the same retained member before the next visit. No suppressed
 * branch, instanced route, new flag read, or original list mutation here.
 * INCOMPLETE may follow effects and cannot be replayed. */
static inline MarvelRegisteredPostResetResult marvel_camblock_post_reset_registered_member(
    const MarvelRegisteredPostResetOps *ops, uint64_t member)
{
    if (!ops || !member || !ops->post_reset_original_member ||
        !ops->send_original_wave_member_start)
        return MARVEL_REGISTERED_POST_RESET_UNAVAILABLE;
    if (!ops->post_reset_original_member(ops->ctx, member) ||
        !ops->send_original_wave_member_start(ops->ctx, member))
        return MARVEL_REGISTERED_POST_RESET_INCOMPLETE;
    return MARVEL_REGISTERED_POST_RESET_COMPLETE;
}

#endif
