#ifndef MARVEL_ARCADE_STAGE_SWITCH_TAIL_H
#define MARVEL_ARCADE_STAGE_SWITCH_TAIL_H

#include <stdbool.h>
#include <stddef.h>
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

/* The original ordered LastStagePlayed visits of positive nonnull
 * Arcade StageList.SwitchToStage(stage,false,false), before its later
 * SaveDisabled/RequestSave effects. Supply the actual unique PlayerSave
 * order for this operation, not necessarily a SaveGame-only result list.
 * Keep real object identities and the immutable source view retained
 * throughout. No actual profile discovery, disk I/O, flag changes,
 * stage switch or retry after an incomplete original setter. */
static inline MarvelArcadeStageSavesResult marvel_arcade_mark_stage_played(
    const MarvelArcadeStageSavesOps *ops,uint64_t stage,
    const uint64_t *ordered_unique_saves,size_t count)
{
    if (!stage || (count&&(!ordered_unique_saves || !ops ||
                          !ops->set_original_last_stage_played)))
        return MARVEL_ARCADE_STAGE_SAVES_UNAVAILABLE;

    /* Verify only the supplied immutable identity view, not live owners. */
    for (size_t i=0;i<count;++i) {
        if (!ordered_unique_saves[i])
            return MARVEL_ARCADE_STAGE_SAVES_UNAVAILABLE;
        for (size_t j=0;j<i;++j)
            if (ordered_unique_saves[j]==ordered_unique_saves[i])
                return MARVEL_ARCADE_STAGE_SAVES_UNAVAILABLE;
    }

    for (size_t i=0;i<count;++i)
        if (!ops->set_original_last_stage_played(ops->ctx,ordered_unique_saves[i],stage))
            return MARVEL_ARCADE_STAGE_SAVES_INCOMPLETE;
    return MARVEL_ARCADE_STAGE_SAVES_MARKED;
}
#endif
