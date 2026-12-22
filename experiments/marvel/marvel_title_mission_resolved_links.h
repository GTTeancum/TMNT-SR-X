#ifndef MARVEL_TITLE_MISSION_RESOLVED_LINKS_H
#define MARVEL_TITLE_MISSION_RESOLVED_LINKS_H

#include "marvel_title_mission_reverse_edge.h"

typedef enum {
    MARVEL_TITLE_MISSION_LINKS_UNAVAILABLE,
    MARVEL_TITLE_MISSION_LINKS_INCOMPLETE,
    MARVEL_TITLE_MISSION_LINKS_RETURNED
} MarvelTitleMissionResolvedLinksResult;

typedef struct {
    void *ctx;
    /* Append this authentic target to the real source node's original
     * NextStages. One reached source visit, no added deduplication. */
    bool (*append_original_next)(void *, uint64_t source, uint64_t target);
} MarvelTitleMissionForwardLinkOps;

/* One actual existing-key NextStageIDs visit of MissionSelect.Reset.
 * The genuine source and resolved target nodes and lists stay pinned
 * through the original forward append and target's subsequent reverse
 * predecessor check. Do not perform a key lookup, infer enumeration
 * order, normalize a stage, deduplicate the forward edge, or issue a
 * cursor/graph/launch receipt. Late unavailable is incomplete after
 * possible original effects, not permission to repeat the forward append. */
static inline MarvelTitleMissionResolvedLinksResult marvel_title_mission_visit_resolved_links(
    const MarvelTitleMissionForwardLinkOps *forward_ops,
    const MarvelTitleMissionReverseEdgeOps *previous_ops,
    uint64_t actual_source, uint64_t actual_target)
{
    if (!forward_ops || !actual_source || !actual_target || !forward_ops->append_original_next)
        return MARVEL_TITLE_MISSION_LINKS_UNAVAILABLE;

    if (!forward_ops->append_original_next(forward_ops->ctx, actual_source, actual_target))
        return MARVEL_TITLE_MISSION_LINKS_INCOMPLETE;

    const MarvelTitleMissionReverseEdgeResult prev =
        marvel_title_mission_append_original_previous(previous_ops, actual_target, actual_source);
    if (prev != MARVEL_TITLE_MISSION_REVERSE_ALREADY_PRESENT &&
        prev != MARVEL_TITLE_MISSION_REVERSE_APPENDED)
        return MARVEL_TITLE_MISSION_LINKS_INCOMPLETE;

    return MARVEL_TITLE_MISSION_LINKS_RETURNED;
}

#endif
