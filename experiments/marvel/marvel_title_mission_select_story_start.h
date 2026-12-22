#ifndef MARVEL_TITLE_MISSION_SELECT_STORY_START_H
#define MARVEL_TITLE_MISSION_SELECT_STORY_START_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_SELECT_STORY_UNAVAILABLE,
    MARVEL_TITLE_MISSION_SELECT_STORY_INCOMPLETE,
    MARVEL_TITLE_MISSION_SELECT_STORY_COMPLETE
} MarvelTitleMissionSelectStoryResult;

typedef struct {
    void *ctx;
    /* Use the actual original CurrentStageData setter and its own
     * effects, not assignment to a private pointer or a numbered stage. */
    bool (*set_original_current_stage)(void *, void *mission_select, uint64_t actual_stage);
    /* Visit the existing original StartStage, with any actual operand
     * reads retained inside its owner; no substitute context or direct
     * scene launch. True means its actual visit returned normally. */
    bool (*visit_original_start_stage)(void *, void *mission_select);
} MarvelTitleMissionSelectStoryOps;

/* Only genuine already-admitted non-prologue Story MissionSelect.Launch.
 * The original chosen MissionSelectItem.Stage is the actual retained
 * typed nonnull operand. Keep it and the same MissionSelect context
 * alive through the ordered source visits. No inferred selection or
 * eligibility, reused cursor result, prologue/Arcade behavior, save or
 * packet work. Completion records this characters-first dispatch, not
 * a loaded stage, character choice or verified new context. Incomplete
 * may follow actual setter/start effects and must not be replayed. */
static inline MarvelTitleMissionSelectStoryResult marvel_title_mission_select_story_start(
    const MarvelTitleMissionSelectStoryOps *ops, void *mission_select,
    uint64_t actual_stage)
{
    if (!ops || !mission_select || !actual_stage || !ops->set_original_current_stage)
        return MARVEL_TITLE_MISSION_SELECT_STORY_UNAVAILABLE;

    if (!ops->set_original_current_stage(ops->ctx, mission_select, actual_stage) ||
        !ops->visit_original_start_stage ||
        !ops->visit_original_start_stage(ops->ctx, mission_select))
        return MARVEL_TITLE_MISSION_SELECT_STORY_INCOMPLETE;
    return MARVEL_TITLE_MISSION_SELECT_STORY_COMPLETE;
}

#endif
