#ifndef MARVEL_MISSION_GAME_INFO_RESULT_H
#define MARVEL_MISSION_GAME_INFO_RESULT_H

#include "marvel_mission_result_publish.h"
#include "marvel_result_xp.h"

typedef enum {
    MARVEL_GAME_INFO_RESULT_UNAVAILABLE,
    MARVEL_GAME_INFO_RESULT_INCOMPLETE,
    MARVEL_GAME_INFO_RESULT_COMPLETE
} MarvelGameInfoResult;

typedef struct {
    void *ctx;
    /* Store the actual typed LevelCompletionInfo on the receiving GameInfo. */
    bool (*store_level_completion)(void *,MarvelMissionResultSnapshot *);
    /* Read the same real result's ordered XP row view after the store.
     * This admitted scope requires real typed payload rows that stay
     * unchanged and retained through both traversals. Report legitimate
     * empty distinctly from unavailable. No actor tallies. */
    bool (*borrow_xp_rows)(void *,MarvelMissionResultSnapshot *,
        const MarvelXpResultRow **,size_t *);
    /* Full existing XP binding is required, even for a real empty row view. */
    const MarvelResultXpOps *xp;
} MarvelGameInfoResultOps;

/* Actual #82 GameInfo listener interval only, after its base processing
 * and the already-completed linked/Context delivery. Preserve the same
 * receiving GameInfo and result. No extra MissionClear, clock, mode,
 * scene eligibility, or achievement pass. INCOMPLETE cannot be replayed:
 * the result and earlier grants may already have been committed. */
static inline MarvelGameInfoResult marvel_game_info_store_and_apply_result(
    const MarvelGameInfoResultOps *ops,MarvelMissionResultSnapshot *result)
{
    if (!ops || !result || !ops->store_level_completion ||
        !ops->borrow_xp_rows || !ops->xp)
        return MARVEL_GAME_INFO_RESULT_UNAVAILABLE;
    const MarvelXpResultRow *rows=0;
    size_t count=0;
    if (!ops->store_level_completion(ops->ctx,result) ||
        !ops->borrow_xp_rows(ops->ctx,result,&rows,&count) ||
        (count && !rows) || !marvel_result_apply_xp(ops->xp,rows,count))
        return MARVEL_GAME_INFO_RESULT_INCOMPLETE;
    return MARVEL_GAME_INFO_RESULT_COMPLETE;
}
#endif
