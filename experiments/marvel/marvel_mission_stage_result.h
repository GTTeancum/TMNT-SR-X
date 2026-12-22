#ifndef MARVEL_MISSION_STAGE_RESULT_H
#define MARVEL_MISSION_STAGE_RESULT_H

#include "marvel_mission_result_publish.h"

typedef enum {
    MARVEL_MISSION_STAGE_RESULT_UNAVAILABLE,
    MARVEL_MISSION_STAGE_RESULT_INCOMPLETE,
    MARVEL_MISSION_STAGE_RESULT_COMPLETE
} MarvelMissionStageResult;

typedef struct {
    void *ctx;
    /* Original StageData listener on the Stage's genuine typed data,
     * including its own authored challenge visitation and gates. */
    bool (*process_stage_data)(void *,MarvelMissionResultSnapshot *);
    /* Use the Stage's actual active-Scene forwarding operation here,
     * after StageData has returned; don't pass an earlier Scene sample or
     * select a different global Context. */
    bool (*process_active_scene)(void *,MarvelMissionResultSnapshot *);
} MarvelMissionStageResultOps;

/* Typed #82 Stage-context forwarding interval only, after the real
 * linked listeners. The context retains the same scoped Stage and actual
 * result/null-sender envelope through both callbacks. Do not
 * issue a new message: this is not the outer bus, HUD, GameInfo/XP tail
 * or proof that an absent StageData/Scene should be treated as a no-op.
 * Incomplete may follow a listener's effects; don't retry or fall back. */
static inline MarvelMissionStageResult marvel_mission_forward_stage_result(
    const MarvelMissionStageResultOps *ops,MarvelMissionResultSnapshot *result)
{
    if (!ops || !result || !ops->process_stage_data || !ops->process_active_scene)
        return MARVEL_MISSION_STAGE_RESULT_UNAVAILABLE;
    if (!ops->process_stage_data(ops->ctx,result) ||
        !ops->process_active_scene(ops->ctx,result))
        return MARVEL_MISSION_STAGE_RESULT_INCOMPLETE;
    return MARVEL_MISSION_STAGE_RESULT_COMPLETE;
}
#endif
