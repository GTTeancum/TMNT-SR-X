#ifndef MARVEL_TITLE_MISSION_SCOPED_MENU_MATCH_H
#define MARVEL_TITLE_MISSION_SCOPED_MENU_MATCH_H

#include "marvel_title_mission_exact_node_visit.h"

typedef enum {
    MARVEL_TITLE_MISSION_MENU_NEXT_UNKNOWN,
    MARVEL_TITLE_MISSION_MENU_NEXT_END,
    MARVEL_TITLE_MISSION_MENU_NEXT_OBJECT
} MarvelTitleMissionMenuNext;

typedef enum {
    MARVEL_TITLE_MISSION_MENU_MATCH_UNAVAILABLE,
    MARVEL_TITLE_MISSION_MENU_MATCH_INCOMPLETE,
    MARVEL_TITLE_MISSION_MENU_MATCH_NOT_FOUND,
    MARVEL_TITLE_MISSION_MENU_MATCH_BORROWED
} MarvelTitleMissionMenuMatchResult;

typedef struct {
    void *ctx;
    /* The actual original scoped sequence, in its genuine order.
     * OBJECT fills the retained real generic root or child; END is
     * the true end of this source scope, not a failed observation. */
    MarvelTitleMissionMenuNext (*next_original_scoped_object)(
        void *, void *actual_scope, void **actual_object);
    const MarvelTitleMissionExactNodeOps *visit;
} MarvelTitleMissionMenuMatchOps;

/* Original first exact generic match in one genuine already-reached
 * scoped GameMenu root or group-child traversal. The owner supplies
 * actual ordered visits and genuine descendants, not a new tree/search
 * schedule. Keep the opaque original name token, even zero. Type
 * qualification follows separately, never filtering the generic search.
 * A failed observation cannot advance to another object. Out is disjoint
 * from retained owner/provider/input
 * storage and filled only for a real borrowed object. No runtime caller. */
static inline MarvelTitleMissionMenuMatchResult marvel_title_mission_first_scoped_menu_match(
    const MarvelTitleMissionMenuMatchOps *ops, void *actual_scope,
    uint64_t actual_name_token, void **out_match)
{
    if (!ops || !actual_scope || !out_match || !ops->next_original_scoped_object)
        return MARVEL_TITLE_MISSION_MENU_MATCH_UNAVAILABLE;

    for (;;) {
        void *object = 0;
        const MarvelTitleMissionMenuNext next =
            ops->next_original_scoped_object(ops->ctx, actual_scope, &object);
        if (next == MARVEL_TITLE_MISSION_MENU_NEXT_END)
            return MARVEL_TITLE_MISSION_MENU_MATCH_NOT_FOUND;
        if (next != MARVEL_TITLE_MISSION_MENU_NEXT_OBJECT || !object)
            return MARVEL_TITLE_MISSION_MENU_MATCH_INCOMPLETE;

        void *match = 0;
        const MarvelTitleMissionExactNodeResult observed =
            marvel_title_mission_visit_exact_node(ops->visit, object,
                                                   actual_name_token, &match);
        if (observed == MARVEL_TITLE_MISSION_EXACT_NODE_NO_MATCH)
            continue;
        if (observed != MARVEL_TITLE_MISSION_EXACT_NODE_BORROWED || !match)
            return MARVEL_TITLE_MISSION_MENU_MATCH_INCOMPLETE;

        *out_match = match;
        return MARVEL_TITLE_MISSION_MENU_MATCH_BORROWED;
    }
}

#endif
