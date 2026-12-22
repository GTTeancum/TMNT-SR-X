#ifndef MARVEL_OBJECTIVE_COMPLETED_SAVE_VISIT_H
#define MARVEL_OBJECTIVE_COMPLETED_SAVE_VISIT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_OBJECTIVE_COMPLETED_SAVE_UNAVAILABLE,
    MARVEL_OBJECTIVE_COMPLETED_SAVE_INCOMPLETE,
    MARVEL_OBJECTIVE_COMPLETED_SAVE_APPLIED
} MarvelObjectiveCompletedSaveResult;

typedef struct {
    void *ctx;
    /* Records the authored objective GUID in this actual save's stage-keyed
     * record under the genuine CurrentStageData.Name. Not a stage-clear
     * count, StageID, or display text. */
    bool (*record_objective)(void *, uint64_t save, uint64_t stage,
                              uint64_t objective);
    /* Actual typed reward lookup/application; a normal no-grant return
     * does not stop the original RequestSave write. */
    bool (*unlock_reward_cube)(void *, uint64_t save, uint64_t objective);
    bool (*request_save)(void *, uint64_t save);
} MarvelObjectiveCompletedSaveOps;

/* One already admitted typed local-save visit from OnChallengeCompleted,
 * not the Scene.Ready/Story admission, participant enumeration, silent
 * restore or later #45. Actual identity/lifetimes and original key reads
 * stay with this owner. No native score grant, new save format, file I/O
 * or proof of persistence. An attempted effect may occur on INCOMPLETE. */
static inline MarvelObjectiveCompletedSaveResult
marvel_objective_apply_completed_save_visit(
    const MarvelObjectiveCompletedSaveOps *ops, uint64_t save,
    uint64_t stage, uint64_t objective)
{
    if (!ops || !save || !stage || !objective || !ops->record_objective ||
        !ops->unlock_reward_cube || !ops->request_save)
        return MARVEL_OBJECTIVE_COMPLETED_SAVE_UNAVAILABLE;
    if (!ops->record_objective(ops->ctx, save, stage, objective) ||
        !ops->unlock_reward_cube(ops->ctx, save, objective) ||
        !ops->request_save(ops->ctx, save))
        return MARVEL_OBJECTIVE_COMPLETED_SAVE_INCOMPLETE;
    return MARVEL_OBJECTIVE_COMPLETED_SAVE_APPLIED;
}

#endif
