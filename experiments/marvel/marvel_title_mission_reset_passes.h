#ifndef MARVEL_TITLE_MISSION_RESET_PASSES_H
#define MARVEL_TITLE_MISSION_RESET_PASSES_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_MISSION_RESET_UNAVAILABLE,
    MARVEL_TITLE_MISSION_RESET_INCOMPLETE,
    MARVEL_TITLE_MISSION_RESET_PASSES_RETURNED
} MarvelTitleMissionResetPassResult;

typedef struct {
    void *ctx;
    /* Genuine owned node dictionary clear, not a replacement table. */
    bool (*clear_original_nodes)(void *, void *mission_select);
    /* Real original StageList/menu-control path and node visits. */
    bool (*visit_original_node_pass)(void *, void *mission_select);
    /* Real original node dictionary/NextStageIDs edge pass. */
    bool (*visit_original_link_pass)(void *, void *mission_select);
    /* Original UpdateStageSetup visit after both genuine passes. */
    bool (*visit_original_stage_setup)(void *, void *mission_select);
} MarvelTitleMissionResetPassOps;

/* Already-reached MissionSelect.Reset span only. Keep the same
 * actual owner and real objects across the original passes. Each
 * provider keeps its authentic internal order, observations, and
 * guarded no-ops; no snapshot, key/iteration policy, fake graph or
 * prematurely bound host/profile. This is not all of Reset or a
 * cursor/loaded-stage receipt. Failure can follow any earlier
 * original effect, does not authorize ordinary continuation or replay. */
static inline MarvelTitleMissionResetPassResult marvel_title_mission_reset_passes(
    const MarvelTitleMissionResetPassOps *ops, void *mission_select)
{
    if (!ops || !mission_select || !ops->clear_original_nodes)
        return MARVEL_TITLE_MISSION_RESET_UNAVAILABLE;

    if (!ops->clear_original_nodes(ops->ctx, mission_select) ||
        !ops->visit_original_node_pass ||
        !ops->visit_original_node_pass(ops->ctx, mission_select) ||
        !ops->visit_original_link_pass ||
        !ops->visit_original_link_pass(ops->ctx, mission_select) ||
        !ops->visit_original_stage_setup ||
        !ops->visit_original_stage_setup(ops->ctx, mission_select))
        return MARVEL_TITLE_MISSION_RESET_INCOMPLETE;
    return MARVEL_TITLE_MISSION_RESET_PASSES_RETURNED;
}

#endif
