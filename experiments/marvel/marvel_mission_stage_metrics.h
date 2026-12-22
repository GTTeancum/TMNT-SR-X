#ifndef MARVEL_MISSION_STAGE_METRICS_H
#define MARVEL_MISSION_STAGE_METRICS_H

#include "marvel_mission_result_publish.h"
#include <stdint.h>

typedef enum {
    MARVEL_MISSION_METRICS_UNAVAILABLE,
    MARVEL_MISSION_METRICS_INCOMPLETE,
    MARVEL_MISSION_METRICS_COMPLETE
} MarvelMissionMetricsResult;

typedef struct {
    void *ctx;
    bool (*read_live_stage_time)(void *,float *);
    bool (*write_time_in_stage)(void *,MarvelMissionResultSnapshot *,float);
    bool (*write_enemies_defeated)(void *,MarvelMissionResultSnapshot *,int32_t);
} MarvelMissionStageMetricsOps;

/* Original CreateLevelCompleteInfo prefix on the actual newly created
 * typed result, before the registered players. The real GameInfo total
 * stays live through the time read/store and is sampled only afterward.
 * Retain that actual GameInfo and snapshot through the callbacks. Never
 * supply a partial count, an old TMNT HUD snapshot or later clock.
 * Incomplete can follow a store; don't publish it as a valid snapshot. */
static inline MarvelMissionMetricsResult marvel_mission_capture_stage_metrics(
    const MarvelMissionStageMetricsOps *ops,MarvelMissionResultSnapshot *result,
    const int32_t *live_game_info_count)
{
    if (!ops || !result || !live_game_info_count || !ops->read_live_stage_time ||
        !ops->write_time_in_stage || !ops->write_enemies_defeated)
        return MARVEL_MISSION_METRICS_UNAVAILABLE;
    float time;
    if (!ops->read_live_stage_time(ops->ctx,&time))
        return MARVEL_MISSION_METRICS_UNAVAILABLE;
    if (!ops->write_time_in_stage(ops->ctx,result,time) ||
        !ops->write_enemies_defeated(ops->ctx,result,*live_game_info_count))
        return MARVEL_MISSION_METRICS_INCOMPLETE;
    return MARVEL_MISSION_METRICS_COMPLETE;
}

/* Only the identified UpdateGoArrow latch phase, with the same complete
 * live GameInfo count and the actual retained HUD Bool. Both cell pointers
 * must be valid and nonnull. This is not the whole arrow policy. */
static inline void marvel_mission_update_killed_one(bool *killed_one_enemy,
    const int32_t *live_game_info_count)
{
    if (!*killed_one_enemy && *live_game_info_count>0)
        *killed_one_enemy=true;
}
#endif
