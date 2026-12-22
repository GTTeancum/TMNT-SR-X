#ifndef MARVEL_TITLE_MISSION_TYPED_NODE_ADMISSION_H
#define MARVEL_TITLE_MISSION_TYPED_NODE_ADMISSION_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_NODE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_NODE_INCOMPLETE,
    MARVEL_TITLE_MISSION_NODE_NO_TYPED_CONTROL,
    MARVEL_TITLE_MISSION_NODE_PUBLISHED
} MarvelTitleMissionTypedNodeResult;

typedef struct {
    void *ctx;
    /* Original exact-key authored AnimatedObjectControl observation for
     * this real StageData and owned menu group. True fills actual_control,
     * with zero only for a genuine no-typed-control result. False does
     * not fabricate absence, a key or a replacement control. */
    bool (*observe_original_typed_control)(void *, void *mission_select,
                                           uint64_t actual_stage, uint64_t *actual_control);
    /* The original node creation and dictionary publication on the same
     * owner, using the actual typed row and control. Key and duplicate
     * handling remain at their original sites. */
    bool (*publish_original_stage_node)(void *, void *mission_select,
                                         uint64_t actual_stage, uint64_t actual_control);
} MarvelTitleMissionTypedNodeOps;

/* One already-reached authored StageData visit in MissionSelect.Reset.
 * Retain the authentic stage/context and positive control through their
 * original visits. This does not impose key-evaluation order, traverse
 * the factory list, make a control, replace native activation, wire
 * forward/reverse edges, choose a cursor or publish a stage transition.
 * Incomplete may follow original effects and is not replayable. */
static inline MarvelTitleMissionTypedNodeResult marvel_title_mission_typed_node_admission(
    const MarvelTitleMissionTypedNodeOps *ops, void *mission_select, uint64_t actual_stage)
{
    if (!ops || !mission_select || !actual_stage || !ops->observe_original_typed_control)
        return MARVEL_TITLE_MISSION_NODE_UNAVAILABLE;

    uint64_t actual_control;
    if (!ops->observe_original_typed_control(ops->ctx, mission_select, actual_stage,
                                             &actual_control))
        return MARVEL_TITLE_MISSION_NODE_INCOMPLETE;
    if (!actual_control)
        return MARVEL_TITLE_MISSION_NODE_NO_TYPED_CONTROL;
    if (!ops->publish_original_stage_node ||
        !ops->publish_original_stage_node(ops->ctx, mission_select, actual_stage, actual_control))
        return MARVEL_TITLE_MISSION_NODE_INCOMPLETE;
    return MARVEL_TITLE_MISSION_NODE_PUBLISHED;
}

#endif
