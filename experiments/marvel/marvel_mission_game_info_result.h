#ifndef MARVEL_MISSION_GAME_INFO_RESULT_H
#define MARVEL_MISSION_GAME_INFO_RESULT_H

#include "marvel_global_ko_count.h"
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
typedef bool (*MarvelGameInfoClearResult)(void *);

/* Original GameInfo OnBeforeResetStage after the actual base call:
 * zero the same persistent counter (including Arcade), then clear this
 * same GameInfo's actual result. Keep its context and counter cell valid
 * through clear. Caller runs the optional Story/typed
 * StageData branch later. Never use for a mere room/focus reset. */
static inline MarvelGameInfoResult marvel_game_info_reset_mission_result(
    int32_t *live_game_info_count,void *game_info_ctx,MarvelGameInfoClearResult clear_result)
{
    if (!live_game_info_count || !clear_result)
        return MARVEL_GAME_INFO_RESULT_UNAVAILABLE;
    marvel_global_ko_stage_reset(live_game_info_count);
    return clear_result(game_info_ctx) ? MARVEL_GAME_INFO_RESULT_COMPLETE :
                                        MARVEL_GAME_INFO_RESULT_INCOMPLETE;
}

#endif
