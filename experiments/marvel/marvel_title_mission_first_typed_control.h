#ifndef MARVEL_TITLE_MISSION_FIRST_TYPED_CONTROL_H
#define MARVEL_TITLE_MISSION_FIRST_TYPED_CONTROL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_CONTROL_UNAVAILABLE,
    MARVEL_TITLE_MISSION_CONTROL_INCOMPLETE,
    MARVEL_TITLE_MISSION_CONTROL_NO_TYPED_MATCH,
    MARVEL_TITLE_MISSION_CONTROL_BORROWED
} MarvelTitleMissionFirstTypedControlResult;

typedef struct {
    void *ctx;
    /* Original scoped first exact-name child/subtree lookup. Success
     * fills first_match; zero only means a genuine original miss. */
    bool (*find_original_first_exact)(void *, uint64_t actual_group,
                                       uint64_t actual_name, uint64_t *first_match);
    /* Observe the original type qualification of that exact first
     * object. True fills its actual AnimatedObjectControl handle, or
     * zero on a genuine wrong type. Not a retry with a different object. */
    bool (*observe_original_animated_control)(void *, uint64_t first_match,
                                                uint64_t *actual_control);
} MarvelTitleMissionFirstTypedControlOps;

/* One actual already-reached MissionSelect Stages group lookup. Retain
 * the genuine group, exact authored name, real first result and typed
 * view through this span and any borrowed result's real consumption.
 * No new traversal/comparer, global name scan, later typed-match search,
 * constructed control, node insertion or active caller. Output is
 * disjoint from all retained input/owner storage and written only for
 * a real borrowed result. */
static inline MarvelTitleMissionFirstTypedControlResult marvel_title_mission_first_typed_control(
    const MarvelTitleMissionFirstTypedControlOps *ops, uint64_t actual_group,
    uint64_t actual_name, uint64_t *out_control)
{
    if (!ops || !actual_group || !actual_name || !out_control ||
        !ops->find_original_first_exact)
        return MARVEL_TITLE_MISSION_CONTROL_UNAVAILABLE;

    uint64_t first_match;
    if (!ops->find_original_first_exact(ops->ctx, actual_group, actual_name, &first_match))
        return MARVEL_TITLE_MISSION_CONTROL_INCOMPLETE;
    if (!first_match)
        return MARVEL_TITLE_MISSION_CONTROL_NO_TYPED_MATCH;

    uint64_t actual_control;
    if (!ops->observe_original_animated_control ||
        !ops->observe_original_animated_control(ops->ctx, first_match, &actual_control))
        return MARVEL_TITLE_MISSION_CONTROL_INCOMPLETE;
    if (!actual_control)
        return MARVEL_TITLE_MISSION_CONTROL_NO_TYPED_MATCH;

    *out_control = actual_control;
    return MARVEL_TITLE_MISSION_CONTROL_BORROWED;
}

#endif
