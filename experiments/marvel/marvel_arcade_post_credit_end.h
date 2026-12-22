#ifndef MARVEL_ARCADE_POST_CREDIT_END_H
#define MARVEL_ARCADE_POST_CREDIT_END_H

#include <stdbool.h>

typedef enum {
    MARVEL_ARCADE_POST_CREDIT_UNAVAILABLE,
    MARVEL_ARCADE_POST_CREDIT_INCOMPLETE,
    MARVEL_ARCADE_POST_CREDIT_COMPLETE
} MarvelArcadePostCreditResult;

typedef struct {
    void *ctx;
    /* Original post-credit context request from this same actual state.
     * No fabricated packet, destination, local echo or remote receiver. */
    bool (*request_original_end_context)(void *);
    /* Existing actual GameInfo OnEndStage; not result/XP replay. */
    bool (*on_end_stage)(void *);
} MarvelArcadePostCreditOps;

/* The already admitted local host, not-yet-sent StatePostCreditCutscene
 * edge only, after genuine EndResultHUD and authored cutscene handling.
 * Neither request nor OnEndStage runs on a new synthetic tick. Retain
 * the same original state and its existing sent latch across both calls.
 * No short-circuit based on reentry afterward; original last store is
 * after both synchronous operations, and partial work is not replayable. */
static inline MarvelArcadePostCreditResult marvel_arcade_post_credit_finish(
    const MarvelArcadePostCreditOps *ops,bool *sent)
{
    if (!ops || !sent || !ops->request_original_end_context || !ops->on_end_stage)
        return MARVEL_ARCADE_POST_CREDIT_UNAVAILABLE;
    if (!ops->request_original_end_context(ops->ctx) || !ops->on_end_stage(ops->ctx))
        return MARVEL_ARCADE_POST_CREDIT_INCOMPLETE;
    *sent=true;
    return MARVEL_ARCADE_POST_CREDIT_COMPLETE;
}
#endif
