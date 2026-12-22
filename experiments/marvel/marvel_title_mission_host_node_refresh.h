#ifndef MARVEL_TITLE_MISSION_HOST_NODE_REFRESH_H
#define MARVEL_TITLE_MISSION_HOST_NODE_REFRESH_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_HOST_REFRESH_UNAVAILABLE,
    MARVEL_TITLE_MISSION_HOST_REFRESH_INCOMPLETE,
    MARVEL_TITLE_MISSION_HOST_REFRESH_NOT_HOST,
    MARVEL_TITLE_MISSION_HOST_REFRESH_RETURNED
} MarvelTitleMissionHostRefreshResult;

typedef struct {
    void *ctx;
    /* Actual original host admission for this visit, no new getter or
     * inferred host from a connected participant's profile. A successful
     * observation fills the original decision. */
    bool (*observe_original_host_admission)(void *, void *mission_select, bool *);
    /* Visit the existing real nodes' Locked/IsCompleted refresh through
     * their original owner, order and actual bound SaveGame reference. */
    bool (*visit_original_node_refresh)(void *, void *mission_select, uint64_t actual_bound_save);
} MarvelTitleMissionHostRefreshOps;

/* Positive already-bound MissionSelect.UpdateStageSetup profile only.
 * Keep the actual MissionSelect and same nonnull typed SaveGame pinned
 * through these original observations. Authentic nonhost skips only
 * this host-owned refresh, not the remaining source setup, cursor or
 * replicated-state behavior. Missing admission is not observed nonhost;
 * attempted/partial refresh may have effects and must not be replayed.
 * No host resolution, row iteration policy, Save I/O or active caller. */
static inline MarvelTitleMissionHostRefreshResult marvel_title_mission_host_node_refresh(
    const MarvelTitleMissionHostRefreshOps *ops, void *mission_select,
    uint64_t actual_bound_save)
{
    if (!ops || !mission_select || !actual_bound_save || !ops->observe_original_host_admission)
        return MARVEL_TITLE_MISSION_HOST_REFRESH_UNAVAILABLE;

    bool is_host;
    if (!ops->observe_original_host_admission(ops->ctx, mission_select, &is_host))
        return MARVEL_TITLE_MISSION_HOST_REFRESH_INCOMPLETE;
    if (!is_host)
        return MARVEL_TITLE_MISSION_HOST_REFRESH_NOT_HOST;
    if (!ops->visit_original_node_refresh ||
        !ops->visit_original_node_refresh(ops->ctx, mission_select, actual_bound_save))
        return MARVEL_TITLE_MISSION_HOST_REFRESH_INCOMPLETE;
    return MARVEL_TITLE_MISSION_HOST_REFRESH_RETURNED;
}

#endif
