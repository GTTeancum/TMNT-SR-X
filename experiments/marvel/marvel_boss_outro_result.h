#ifndef MARVEL_BOSS_OUTRO_RESULT_H
#define MARVEL_BOSS_OUTRO_RESULT_H

#include <stdbool.h>

typedef enum {
    MARVEL_BOSS_OUTRO_RESULT_UNAVAILABLE,
    MARVEL_BOSS_OUTRO_RESULT_ALREADY_SENT,
    MARVEL_BOSS_OUTRO_RESULT_WAITING,
    MARVEL_BOSS_OUTRO_RESULT_INCOMPLETE,
    MARVEL_BOSS_OUTRO_RESULT_LATCHED
} MarvelBossOutroResult;

typedef struct {
    void *ctx;
    bool (*read_sent_completion_request)(void *,bool *);
    /* Resolve the owner's genuine authored outro as the source does.
     * True output means the actual active typed CutscenePlayer is unfinished.
     * Known absent, wrong type, inactive or finished are nonwaiting;
     * an unproved resolution is callback failure, not nonwaiting. */
    bool (*read_outro_waiting)(void *,bool *);
    bool (*read_has_authority)(void *,bool *);
    /* True on normal return from the real GameInfo sender, including
     * its synchronous effect, not from a legacy HUD or KO notification. */
    bool (*send_level_complete)(void *,bool mission_clear);
    bool (*latch_completion_request)(void *);
} MarvelBossOutroResultOps;

/* Selected authored Boss.StateOutro result branch only. Retain the same
 * state owner through all callbacks. This does not start or tick the outro
 * or route result transport. Incomplete can follow attempted effects;
 * do not retry this leaf or fall back to a stock completion event. */
static inline MarvelBossOutroResult marvel_boss_outro_completion(
    const MarvelBossOutroResultOps *ops)
{
    bool value;
    if (!ops || !ops->read_sent_completion_request ||
        !ops->read_sent_completion_request(ops->ctx,&value))
        return MARVEL_BOSS_OUTRO_RESULT_UNAVAILABLE;
    if (value)
        return MARVEL_BOSS_OUTRO_RESULT_ALREADY_SENT;
    if (!ops->read_outro_waiting || !ops->read_outro_waiting(ops->ctx,&value))
        return MARVEL_BOSS_OUTRO_RESULT_UNAVAILABLE;
    if (value)
        return MARVEL_BOSS_OUTRO_RESULT_WAITING;
    if (!ops->read_has_authority || !ops->read_has_authority(ops->ctx,&value) ||
        !ops->latch_completion_request || (value && !ops->send_level_complete))
        return MARVEL_BOSS_OUTRO_RESULT_UNAVAILABLE;
    if (value && !ops->send_level_complete(ops->ctx,true))
        return MARVEL_BOSS_OUTRO_RESULT_INCOMPLETE;
    return ops->latch_completion_request(ops->ctx) ? MARVEL_BOSS_OUTRO_RESULT_LATCHED :
                                                     MARVEL_BOSS_OUTRO_RESULT_INCOMPLETE;
}
#endif
