#ifndef MARVEL_TITLE_MISSION_REVERSE_EDGE_H
#define MARVEL_TITLE_MISSION_REVERSE_EDGE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_REVERSE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_REVERSE_INCOMPLETE,
    MARVEL_TITLE_MISSION_REVERSE_ALREADY_PRESENT,
    MARVEL_TITLE_MISSION_REVERSE_APPENDED
} MarvelTitleMissionReverseEdgeResult;

typedef struct {
    void *ctx;
    /* Ask the actual target node's existing PreviousStages list whether
     * it already contains this exact predecessor. Preserve its original
     * membership semantics; a successful observation fills the output. */
    bool (*contains_original_previous)(void *, uint64_t target, uint64_t predecessor, bool *);
    /* Append to the same real list at this reached original visit. */
    bool (*append_original_previous)(void *, uint64_t target, uint64_t predecessor);
} MarvelTitleMissionReverseEdgeOps;

/* Only one already-reached MissionSelect.Reset reverse edge after the
 * actual authored NextStageIDs entry resolved to an existing real node.
 * The caller retains the actual target and its source predecessor, same
 * list and original visit sequence through both operations. Never sort,
 * infer equality from StageID or name, invent an edge, append a forward
 * edge or treat failed observation as absence. A missing/unavailable
 * authentic visit does not complete the graph; no cursor, selection,
 * setup, or active runtime. Incomplete after an attempt is not replayable. */
static inline MarvelTitleMissionReverseEdgeResult marvel_title_mission_append_original_previous(
    const MarvelTitleMissionReverseEdgeOps *ops, uint64_t actual_target,
    uint64_t actual_predecessor)
{
    if (!ops || !actual_target || !actual_predecessor || !ops->contains_original_previous)
        return MARVEL_TITLE_MISSION_REVERSE_UNAVAILABLE;

    bool already_present;
    if (!ops->contains_original_previous(ops->ctx, actual_target,
                                          actual_predecessor, &already_present))
        return MARVEL_TITLE_MISSION_REVERSE_INCOMPLETE;
    if (already_present)
        return MARVEL_TITLE_MISSION_REVERSE_ALREADY_PRESENT;
    if (!ops->append_original_previous ||
        !ops->append_original_previous(ops->ctx, actual_target, actual_predecessor))
        return MARVEL_TITLE_MISSION_REVERSE_INCOMPLETE;
    return MARVEL_TITLE_MISSION_REVERSE_APPENDED;
}

#endif
