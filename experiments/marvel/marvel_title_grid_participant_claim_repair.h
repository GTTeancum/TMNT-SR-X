#ifndef MARVEL_TITLE_GRID_PARTICIPANT_CLAIM_REPAIR_H
#define MARVEL_TITLE_GRID_PARTICIPANT_CLAIM_REPAIR_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_GRID_PARTICIPANT_UNQUALIFIED,
    MARVEL_TITLE_GRID_PARTICIPANT_ACTUAL_NULL,
    MARVEL_TITLE_GRID_PARTICIPANT_ACTUAL_PRESENT
} MarvelTitleGridParticipantObservation;

typedef enum {
    MARVEL_TITLE_GRID_CLAIM_REPAIR_UNAVAILABLE,
    MARVEL_TITLE_GRID_CLAIM_REPAIR_INCOMPLETE,
    MARVEL_TITLE_GRID_CLAIM_REPAIR_NO_PARTICIPANT,
    MARVEL_TITLE_GRID_CLAIM_REPAIR_COMPLETE
} MarvelTitleGridClaimRepairResult;

typedef struct {
    void *ctx;
    /* Genuine ordered claim visit on the existing shared Items. Its
     * original providers determine valid slots and own/foreign scope. */
    bool (*mark_original_occupied_claims)(void *, void *panel);
    /* Genuine current-selection validity repair. Its original
     * presentation update when changed is not a move notice or sound. */
    bool (*repair_original_selection_validity)(void *, void *panel);
} MarvelTitleGridClaimRepairOps;

/* Participant-dependent continuation of actual mode-0 grid Disabled
 * rebuild only. Pass the actual source observation, not a new getter,
 * after its authentic shared-flags prefix. Retain the same panel and
 * actual provider identities. A real null skips these two visits, not
 * the outer FSM. Completed original no-ops succeed; incomplete effects
 * are not replayed. Neither creates a participant nor locates an actor. */
static inline MarvelTitleGridClaimRepairResult marvel_title_grid_claim_repair(
    const MarvelTitleGridClaimRepairOps *ops, void *panel,
    MarvelTitleGridParticipantObservation participant)
{
    if (!panel)
        return MARVEL_TITLE_GRID_CLAIM_REPAIR_UNAVAILABLE;
    if (participant == MARVEL_TITLE_GRID_PARTICIPANT_ACTUAL_NULL)
        return MARVEL_TITLE_GRID_CLAIM_REPAIR_NO_PARTICIPANT;
    if (participant != MARVEL_TITLE_GRID_PARTICIPANT_ACTUAL_PRESENT ||
        !ops || !ops->mark_original_occupied_claims ||
        !ops->repair_original_selection_validity)
        return MARVEL_TITLE_GRID_CLAIM_REPAIR_UNAVAILABLE;

    if (!ops->mark_original_occupied_claims(ops->ctx, panel) ||
        !ops->repair_original_selection_validity(ops->ctx, panel))
        return MARVEL_TITLE_GRID_CLAIM_REPAIR_INCOMPLETE;
    return MARVEL_TITLE_GRID_CLAIM_REPAIR_COMPLETE;
}

#endif
