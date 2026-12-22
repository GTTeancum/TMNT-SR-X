#ifndef MARVEL_ARCADE_RESULT_CONTINUE_H
#define MARVEL_ARCADE_RESULT_CONTINUE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ARCADE_RESULT_CONTINUE_UNAVAILABLE,
    MARVEL_ARCADE_RESULT_CONTINUE_INCOMPLETE,
    MARVEL_ARCADE_RESULT_CONTINUE_COMPLETE
} MarvelArcadeResultContinueResult;

typedef struct {
    void *ctx;
    /* These are the GameInfo session's actual virtual continues
     * accessors, including its authored Freeplay behavior. */
    bool (*read_continues)(void *,int32_t *);
    bool (*set_continues)(void *,int32_t);
    /* The original same-stage SwitchToStage call. Resolve its actual
     * CurrentStageData in the real owner, never through a guessed name
     * or prior fresh-session enum. True means normal return, which does
     * not promise a stage was loaded or even had a nonnull argument. */
    bool (*switch_current_stage)(void *,bool play_intro,bool reset_arcade);
} MarvelArcadeResultContinueOps;

/* Only during the already admitted EndResultHUD action 0 for a genuine
 * failed Arcade result. No duplicated result/menu gating or fresh-session
 * reset; no controller or body creation. Retain the actual session across
 * both effects. An incomplete visit may already have spent a credit. */
static inline MarvelArcadeResultContinueResult marvel_arcade_result_continue(
    const MarvelArcadeResultContinueOps *ops)
{
    if (!ops || !ops->read_continues || !ops->set_continues ||
        !ops->switch_current_stage)
        return MARVEL_ARCADE_RESULT_CONTINUE_UNAVAILABLE;

    /* The earlier offer is not a substitute for this live value.
     * INT32_MIN is an unsupported subtraction in this source leaf. */
    int32_t count;
    if (!ops->read_continues(ops->ctx,&count) || count==INT32_MIN)
        return MARVEL_ARCADE_RESULT_CONTINUE_UNAVAILABLE;
    if (!ops->set_continues(ops->ctx,count-1) ||
        !ops->switch_current_stage(ops->ctx,true,true))
        return MARVEL_ARCADE_RESULT_CONTINUE_INCOMPLETE;
    return MARVEL_ARCADE_RESULT_CONTINUE_COMPLETE;
}
#endif
