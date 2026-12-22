#ifndef MARVEL_TITLE_MISSION_EXACT_NODE_VISIT_H
#define MARVEL_TITLE_MISSION_EXACT_NODE_VISIT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_EXACT_NODE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_EXACT_NODE_INCOMPLETE,
    MARVEL_TITLE_MISSION_EXACT_NODE_NO_MATCH,
    MARVEL_TITLE_MISSION_EXACT_NODE_BORROWED
} MarvelTitleMissionExactNodeResult;

typedef struct {
    void *ctx;
    /* Actual original exact self-name comparison for this real visited
     * object. True fills its genuine result; no new string comparer. */
    bool (*observe_original_self_match)(void *, void *actual_node,
                                         uint64_t actual_name_token, bool *);
    /* The original scoped descendant search of this same real node.
     * True fills the genuine first result, or null for a real miss. */
    bool (*find_original_descendants)(void *, void *actual_node,
                                       uint64_t actual_name_token, void **);
} MarvelTitleMissionExactNodeOps;

/* One already-reached menu root/child candidate in the original
 * authored scope. Check self before descendants; a self match uses
 * the original generic object without any type filtering or later
 * retry. The actual retained name token is opaque, including zero.
 * Keep genuine objects alive through real consumption. Out is disjoint
 * from held owner/provider/input storage and changed only on a match.
 * No new recursion, traversal order, global search, typed admission
 * or runtime; failure is not a genuine subtree miss. */
static inline MarvelTitleMissionExactNodeResult marvel_title_mission_visit_exact_node(
    const MarvelTitleMissionExactNodeOps *ops, void *actual_node,
    uint64_t actual_name_token, void **out_match)
{
    if (!ops || !actual_node || !out_match || !ops->observe_original_self_match)
        return MARVEL_TITLE_MISSION_EXACT_NODE_UNAVAILABLE;

    bool matches;
    if (!ops->observe_original_self_match(ops->ctx, actual_node, actual_name_token, &matches))
        return MARVEL_TITLE_MISSION_EXACT_NODE_INCOMPLETE;
    if (matches) {
        *out_match = actual_node;
        return MARVEL_TITLE_MISSION_EXACT_NODE_BORROWED;
    }

    void *found;
    if (!ops->find_original_descendants ||
        !ops->find_original_descendants(ops->ctx, actual_node, actual_name_token, &found))
        return MARVEL_TITLE_MISSION_EXACT_NODE_INCOMPLETE;
    if (!found)
        return MARVEL_TITLE_MISSION_EXACT_NODE_NO_MATCH;

    *out_match = found;
    return MARVEL_TITLE_MISSION_EXACT_NODE_BORROWED;
}

#endif
