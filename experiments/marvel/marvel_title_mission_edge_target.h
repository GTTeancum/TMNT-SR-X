#ifndef MARVEL_TITLE_MISSION_EDGE_TARGET_H
#define MARVEL_TITLE_MISSION_EDGE_TARGET_H

#include "marvel_title_mission_resolved_links.h"

typedef enum {
    MARVEL_TITLE_MISSION_TARGET_LOOKUP_UNAVAILABLE,
    MARVEL_TITLE_MISSION_TARGET_LOOKUP_MISS,
    MARVEL_TITLE_MISSION_TARGET_LOOKUP_FOUND
} MarvelTitleMissionTargetObservation;

typedef enum {
    MARVEL_TITLE_MISSION_EDGE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_EDGE_INCOMPLETE,
    MARVEL_TITLE_MISSION_EDGE_TARGET_ABSENT,
    MARVEL_TITLE_MISSION_EDGE_RETURNED
} MarvelTitleMissionEdgeResult;

typedef struct {
    void *ctx;
    /* Actual original StageID.ID exact-key lookup in this owner's node
     * dictionary. Genuine MISS is not provider failure. FOUND supplies
     * a live nonzero node handle for the existing resolved-link source. */
    MarvelTitleMissionTargetObservation (*find_original_edge_target)(
        void *, void *mission_select, uint64_t actual_next_id, uint64_t *target_node);
} MarvelTitleMissionEdgeTargetOps;

/* One already-reached real NextStageIDs visit in MissionSelect.Reset.
 * The original StageID token is opaque including numeric zero; this
 * wrapper does not classify it or substitute a stage/index/name. Hold
 * the actual source/target nodes, dictionary and provider identities
 * through the authentic lookup and any resolved link. Genuine miss
 * skips only this edge. Late incomplete is not permission to replay;
 * no own traversal, comparer, graph building, cursor or runtime caller. */
static inline MarvelTitleMissionEdgeResult marvel_title_mission_visit_edge_target(
    const MarvelTitleMissionEdgeTargetOps *ops, void *mission_select,
    uint64_t actual_source_node, uint64_t actual_next_id,
    const MarvelTitleMissionForwardLinkOps *forward_ops,
    const MarvelTitleMissionReverseEdgeOps *previous_ops)
{
    if (!ops || !mission_select || !actual_source_node || !ops->find_original_edge_target)
        return MARVEL_TITLE_MISSION_EDGE_UNAVAILABLE;

    uint64_t target_node = 0;
    const MarvelTitleMissionTargetObservation observed =
        ops->find_original_edge_target(ops->ctx, mission_select, actual_next_id, &target_node);
    if (observed == MARVEL_TITLE_MISSION_TARGET_LOOKUP_MISS)
        return MARVEL_TITLE_MISSION_EDGE_TARGET_ABSENT;
    if (observed != MARVEL_TITLE_MISSION_TARGET_LOOKUP_FOUND || !target_node)
        return MARVEL_TITLE_MISSION_EDGE_INCOMPLETE;

    if (marvel_title_mission_visit_resolved_links(forward_ops, previous_ops,
                                                 actual_source_node, target_node) !=
        MARVEL_TITLE_MISSION_LINKS_RETURNED)
        return MARVEL_TITLE_MISSION_EDGE_INCOMPLETE;
    return MARVEL_TITLE_MISSION_EDGE_RETURNED;
}

#endif
