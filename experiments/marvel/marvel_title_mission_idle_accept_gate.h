#ifndef MARVEL_TITLE_MISSION_IDLE_ACCEPT_GATE_H
#define MARVEL_TITLE_MISSION_IDLE_ACCEPT_GATE_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_MISSION_ACCEPT_UNKNOWN,
    MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_FALSE,
    MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_TRUE
} MarvelTitleMissionAcceptFact;

typedef struct {
    MarvelTitleMissionAcceptFact actual_current_present;
    MarvelTitleMissionAcceptFact actual_current_locked;
    MarvelTitleMissionAcceptFact actual_role_host;
} MarvelTitleMissionAcceptFacts;

typedef enum {
    MARVEL_TITLE_MISSION_IDLE_ACCEPT_UNAVAILABLE,
    MARVEL_TITLE_MISSION_IDLE_ACCEPT_NOT_ELIGIBLE,
    MARVEL_TITLE_MISSION_IDLE_ACCEPT_ELIGIBLE
} MarvelTitleMissionIdleAcceptGate;

static inline bool marvel_title_mission_accept_fact_valid(MarvelTitleMissionAcceptFact v)
{
    return v == MARVEL_TITLE_MISSION_ACCEPT_UNKNOWN ||
           v == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_FALSE ||
           v == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_TRUE;
}

/* Value of this already-reached ordinary idle MissionSelect.Accept
 * condition only. Supply genuine stable observations for the same
 * authentic current node and actual role, not a profile, cursor
 * visibility, local Story roster or guessed host. Rejected condition
 * may be known without all facts; unknown is never a permission.
 * This neither orders or issues reads nor grants access, changes a
 * lock, launches a stage, or completes the original Accept method. */
static inline MarvelTitleMissionIdleAcceptGate marvel_title_mission_idle_accept_gate(
    const MarvelTitleMissionAcceptFacts *facts)
{
    if (!facts ||
        !marvel_title_mission_accept_fact_valid(facts->actual_current_present) ||
        !marvel_title_mission_accept_fact_valid(facts->actual_current_locked) ||
        !marvel_title_mission_accept_fact_valid(facts->actual_role_host))
        return MARVEL_TITLE_MISSION_IDLE_ACCEPT_UNAVAILABLE;

    if (facts->actual_current_present == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_FALSE ||
        facts->actual_current_locked == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_TRUE ||
        facts->actual_role_host == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_FALSE)
        return MARVEL_TITLE_MISSION_IDLE_ACCEPT_NOT_ELIGIBLE;

    if (facts->actual_current_present == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_TRUE &&
        facts->actual_current_locked == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_FALSE &&
        facts->actual_role_host == MARVEL_TITLE_MISSION_ACCEPT_OBSERVED_TRUE)
        return MARVEL_TITLE_MISSION_IDLE_ACCEPT_ELIGIBLE;

    return MARVEL_TITLE_MISSION_IDLE_ACCEPT_UNAVAILABLE;
}

#endif
