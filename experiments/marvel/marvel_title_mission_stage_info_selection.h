#ifndef MARVEL_TITLE_MISSION_STAGE_INFO_SELECTION_H
#define MARVEL_TITLE_MISSION_STAGE_INFO_SELECTION_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_MISSION_STAGE_INFO_UNAVAILABLE,
    MARVEL_TITLE_MISSION_STAGE_INFO_INCOMPLETE,
    MARVEL_TITLE_MISSION_STAGE_INFO_SELECTION_RETURNED
} MarvelTitleMissionStageInfoSelectionResult;

typedef struct {
    void *ctx;
    /* Actual original Selected=false prepass over the real live nodes.
     * Keep its order and real setters, including their own effects. */
    bool (*clear_original_live_selection)(void *, void *mission_select);
    /* The genuine current node's own Selected=true setter. The original
     * provider resolves the actual receiver at this site; no early read,
     * stale rendered node, or direct flag-storage substitution. */
    bool (*mark_original_current_selected)(void *, void *mission_select);
} MarvelTitleMissionStageInfoSelectionOps;

/* Positively admitted current-selection path of UpdateStageInfo only.
 * The real same MissionSelect owns the original live clear and current
 * receiver, including animation consequences. Do not invent the source
 * no-current path, label refresh, detail/profile lookup, IsCompleted,
 * cursor assignment or runtime call schedule. Incomplete may follow
 * the genuine clear or attempted setter and is not replayable. */
static inline MarvelTitleMissionStageInfoSelectionResult marvel_title_mission_stage_info_select(
    const MarvelTitleMissionStageInfoSelectionOps *ops, void *mission_select)
{
    if (!ops || !mission_select || !ops->clear_original_live_selection)
        return MARVEL_TITLE_MISSION_STAGE_INFO_UNAVAILABLE;

    if (!ops->clear_original_live_selection(ops->ctx, mission_select) ||
        !ops->mark_original_current_selected ||
        !ops->mark_original_current_selected(ops->ctx, mission_select))
        return MARVEL_TITLE_MISSION_STAGE_INFO_INCOMPLETE;
    return MARVEL_TITLE_MISSION_STAGE_INFO_SELECTION_RETURNED;
}

#endif
