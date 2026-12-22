#ifndef MARVEL_TITLE_ORDINARY_ACCEPT_READINESS_H
#define MARVEL_TITLE_ORDINARY_ACCEPT_READINESS_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_ACCEPT_NOT_OBSERVED,
    MARVEL_TITLE_ACCEPT_ACTUAL_FALSE,
    MARVEL_TITLE_ACCEPT_ACTUAL_TRUE
} MarvelTitleAcceptReadinessObservation;

typedef struct {
    MarvelTitleAcceptReadinessObservation registered_roster_ready;
    MarvelTitleAcceptReadinessObservation occupied_panels_ready;
    MarvelTitleAcceptReadinessObservation network_is_host;
} MarvelTitleAcceptReadiness;

static inline bool marvel_title_accept_observation_known_kind(
    MarvelTitleAcceptReadinessObservation observed)
{
    return observed == MARVEL_TITLE_ACCEPT_NOT_OBSERVED ||
           observed == MARVEL_TITLE_ACCEPT_ACTUAL_FALSE ||
           observed == MARVEL_TITLE_ACCEPT_ACTUAL_TRUE;
}

/* Value-only for the already-admitted ordinary CharacterSelect.Accept
 * readiness branch. Supply only authentic facts reached at the original
 * sites for this visit. One observed false rules out readiness; otherwise
 * all three must actually be true. Unknown is not false and cannot admit
 * readiness. This function does not say which source read was reached,
 * how to obtain actual host or participant identity, or whether an earlier
 * guard passed. Neither selects a route nor invokes any stage action.
 * Invalid or insufficient observations leave the output unchanged. */
static inline bool marvel_title_observed_accept_readiness(
    const MarvelTitleAcceptReadiness *facts, bool *out_ready)
{
    if (!facts || !out_ready ||
        !marvel_title_accept_observation_known_kind(facts->registered_roster_ready) ||
        !marvel_title_accept_observation_known_kind(facts->occupied_panels_ready) ||
        !marvel_title_accept_observation_known_kind(facts->network_is_host))
        return false;

    if (facts->registered_roster_ready == MARVEL_TITLE_ACCEPT_ACTUAL_FALSE ||
        facts->occupied_panels_ready == MARVEL_TITLE_ACCEPT_ACTUAL_FALSE ||
        facts->network_is_host == MARVEL_TITLE_ACCEPT_ACTUAL_FALSE) {
        *out_ready = false;
        return true;
    }
    if (facts->registered_roster_ready != MARVEL_TITLE_ACCEPT_ACTUAL_TRUE ||
        facts->occupied_panels_ready != MARVEL_TITLE_ACCEPT_ACTUAL_TRUE ||
        facts->network_is_host != MARVEL_TITLE_ACCEPT_ACTUAL_TRUE)
        return false;

    *out_ready = true;
    return true;
}

#endif
