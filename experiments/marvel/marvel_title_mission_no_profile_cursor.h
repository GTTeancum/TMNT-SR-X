#ifndef MARVEL_TITLE_MISSION_NO_PROFILE_CURSOR_H
#define MARVEL_TITLE_MISSION_NO_PROFILE_CURSOR_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_MISSION_PROFILE_UNOBSERVED,
    MARVEL_TITLE_MISSION_PROFILE_KNOWN_ABSENT,
    MARVEL_TITLE_MISSION_PROFILE_KNOWN_PRESENT
} MarvelTitleMissionProfileObservation;

typedef enum {
    MARVEL_TITLE_MISSION_NO_PROFILE_UNAVAILABLE,
    MARVEL_TITLE_MISSION_NO_PROFILE_NOT_REACHED,
    MARVEL_TITLE_MISSION_NO_PROFILE_INCOMPLETE,
    MARVEL_TITLE_MISSION_NO_PROFILE_CURSOR_HIDE_RETURNED
} MarvelTitleMissionNoProfileResult;

typedef struct {
    void *ctx;
    /* Hide the actual existing owned mission cursor at the original site.
     * Do not clear the old selection or write new stage identity. */
    bool (*hide_original_cursor)(void *, void *mission_select);
} MarvelTitleMissionNoProfileOps;

/* Only the actual no-Save cursor span of MissionSelect.UpdateStageSetup.
 * Observation belongs to that same retained MissionSelect's executed
 * networked-host Save acquisition, not first-local title data or a
 * missing observation. Known present skips the span, never checks the
 * hide capability. Known absent permits only the original hide visit.
 * No new lookup, assertion about earlier bindings, selection clear,
 * whole Setup return, I/O, runtime caller or retry after attempted hide. */
static inline MarvelTitleMissionNoProfileResult marvel_title_mission_no_profile_cursor(
    const MarvelTitleMissionNoProfileOps *ops, void *mission_select,
    MarvelTitleMissionProfileObservation source_profile)
{
    if (!mission_select)
        return MARVEL_TITLE_MISSION_NO_PROFILE_UNAVAILABLE;
    if (source_profile == MARVEL_TITLE_MISSION_PROFILE_KNOWN_PRESENT)
        return MARVEL_TITLE_MISSION_NO_PROFILE_NOT_REACHED;
    if (source_profile != MARVEL_TITLE_MISSION_PROFILE_KNOWN_ABSENT ||
        !ops || !ops->hide_original_cursor)
        return MARVEL_TITLE_MISSION_NO_PROFILE_UNAVAILABLE;

    return ops->hide_original_cursor(ops->ctx, mission_select)
        ? MARVEL_TITLE_MISSION_NO_PROFILE_CURSOR_HIDE_RETURNED
        : MARVEL_TITLE_MISSION_NO_PROFILE_INCOMPLETE;
}

#endif
