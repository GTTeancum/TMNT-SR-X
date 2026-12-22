#ifndef MARVEL_ARCADE_STAGE_SWITCH_TAIL_H
#define MARVEL_ARCADE_STAGE_SWITCH_TAIL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ARCADE_STAGE_TAIL_UNAVAILABLE,
    MARVEL_ARCADE_STAGE_TAIL_INCOMPLETE,
    MARVEL_ARCADE_STAGE_TAIL_REQUESTED
} MarvelArcadeStageTailResult;

typedef struct {
    void *ctx;
    /* Full actual CurrentStageData setter with its original teardown,
     * not a native pending room/index write. */
    bool (*set_current_stage)(void *,uint64_t);
    /* Actual existing no-intro stage-context request. Its owner handles
     * the real context and fade. Keep the same source StageList after
     * setter teardown; don't pass a fabricated Scene or assume
     * synchronous room load. */
    bool (*request_original_stage_context)(void *);
} MarvelArcadeStageTailOps;

/* Positive nonnull Arcade StageList.SwitchToStage(stage,false,false)
 * tail only, after the original ordered unique PlayerSave effects and
 * SaveDisabled/RequestSave writes. Retain the original stage argument and
 * receiving owner through the setter and request. Not a new reset, save
 * loop, watcher, or other owner. INCOMPLETE can follow real teardown
 * or the request attempt and must not be replayed. */
static inline MarvelArcadeStageTailResult marvel_arcade_switch_stage_tail(
    const MarvelArcadeStageTailOps *ops,uint64_t retained_stage)
{
    if (!ops || !retained_stage || !ops->set_current_stage ||
        !ops->request_original_stage_context)
        return MARVEL_ARCADE_STAGE_TAIL_UNAVAILABLE;
    if (!ops->set_current_stage(ops->ctx,retained_stage) ||
        !ops->request_original_stage_context(ops->ctx))
        return MARVEL_ARCADE_STAGE_TAIL_INCOMPLETE;
    return MARVEL_ARCADE_STAGE_TAIL_REQUESTED;
}

typedef enum {
    MARVEL_ARCADE_STAGE_SAVES_UNAVAILABLE,
    MARVEL_ARCADE_STAGE_SAVES_INCOMPLETE,
    MARVEL_ARCADE_STAGE_SAVES_MARKED
} MarvelArcadeStageSavesResult;

typedef struct {
    void *ctx;
    /* The actual in-memory PlayerSave SetLastStagePlayed operation for
     * this retained Save and actual stage. This isn't a disk/packet write. */
    bool (*set_original_last_stage_played)(void *,uint64_t save,uint64_t stage);
} MarvelArcadeStageSavesOps;

/* One genuine LastStagePlayed visit of positive nonnull Arcade
 * StageList.SwitchToStage(stage,false,false). The original owner controls
 * actual unique PlayerSave enumeration and any per-save flag effects.
 * Do not use a bulk pass that could move marks across SaveDisabled or
 * RequestSave writes. Retain this real save and stage for the original
 * in-memory setter; no lookup, persistence, or retry after a failure. */
static inline MarvelArcadeStageSavesResult marvel_arcade_mark_one_stage_played(
    const MarvelArcadeStageSavesOps *ops,uint64_t save,uint64_t stage)
{
    if (!ops || !save || !stage || !ops->set_original_last_stage_played)
        return MARVEL_ARCADE_STAGE_SAVES_UNAVAILABLE;
    return ops->set_original_last_stage_played(ops->ctx,save,stage) ?
        MARVEL_ARCADE_STAGE_SAVES_MARKED : MARVEL_ARCADE_STAGE_SAVES_INCOMPLETE;
}
#endif
