#ifndef MARVEL_TITLE_STORY_CONTINUE_ROUTE_H
#define MARVEL_TITLE_STORY_CONTINUE_ROUTE_H

#include "marvel_story_continue.h"

typedef enum {
    MARVEL_TITLE_STORY_ROUTE_UNAVAILABLE,
    MARVEL_TITLE_STORY_ROUTE_INCOMPLETE,
    MARVEL_TITLE_STORY_ROUTE_NOT_PROGRESSED,
    MARVEL_TITLE_STORY_ROUTE_RETURNED
} MarvelTitleStoryContinueRouteResult;

typedef struct {
    void *ctx;
    /* The real current MainMenu.Accept HasStoryProgression result, not
     * a cached menu item's Disabled value or a stale title observation. */
    MarvelStoryContinueGate (*observe_original_continue_gate)(void *, void *main_menu);
    /* Real source mode setter. Zero here is the original Story mode,
     * not a numeric alias for a native mode or stage selector. */
    bool (*set_original_game_mode)(void *, void *main_menu, int32_t source_mode);
    /* Visit the genuine original MissionSelect context transition. */
    bool (*visit_original_mission_select)(void *, void *main_menu);
} MarvelTitleStoryContinueRouteOps;

/* Only the reached original Story Continue branch of MainMenu.Accept.
 * Preserve the genuine MainMenu and original owner operations throughout.
 * Genuine not progressed leaves the distinct original prompt path to
 * its owner; it is not whole Accept completion or a synthetic prompt.
 * Genuine progressed sets mode before the MissionSelect visit.
 * Incomplete after attempted effects does not authorize replay.
 * No new context owner, stage lookup/load, save, or active caller. */
static inline MarvelTitleStoryContinueRouteResult marvel_title_story_continue_route(
    const MarvelTitleStoryContinueRouteOps *ops, void *main_menu)
{
    if (!ops || !main_menu || !ops->observe_original_continue_gate)
        return MARVEL_TITLE_STORY_ROUTE_UNAVAILABLE;

    const MarvelStoryContinueGate gate =
        ops->observe_original_continue_gate(ops->ctx, main_menu);
    if (gate == MARVEL_STORY_CONTINUE_DISABLED)
        return MARVEL_TITLE_STORY_ROUTE_NOT_PROGRESSED;
    if (gate != MARVEL_STORY_CONTINUE_ENABLED ||
        !ops->set_original_game_mode ||
        !ops->set_original_game_mode(ops->ctx, main_menu, 0) ||
        !ops->visit_original_mission_select ||
        !ops->visit_original_mission_select(ops->ctx, main_menu))
        return MARVEL_TITLE_STORY_ROUTE_INCOMPLETE;
    return MARVEL_TITLE_STORY_ROUTE_RETURNED;
}

#endif
