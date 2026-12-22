#ifndef MARVEL_TITLE_DUPLICATE_VALIDATION_GATE_H
#define MARVEL_TITLE_DUPLICATE_VALIDATION_GATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_TITLE_DUPLICATE_VALIDATION_UNAVAILABLE,
    MARVEL_TITLE_DUPLICATE_VALIDATION_INCOMPLETE,
    MARVEL_TITLE_DUPLICATE_VALIDATION_MODE_SKIP,
    MARVEL_TITLE_DUPLICATE_VALIDATION_PERMITTED_SKIP,
    MARVEL_TITLE_DUPLICATE_VALIDATION_PASS_RETURNED
} MarvelTitleDuplicateValidationResult;

typedef struct {
    void *ctx;
    /* Actual GameInfo mode read at this original validator entry.
       True fills the genuine original mode value. */
    bool (*read_original_mode)(void *, MarvelHeroIdentity container, int32_t *);
    /* Actual AllowSameCharacterPicks visit on this same container.
       True fills the genuine permit, including known false. */
    bool (*read_original_permit)(void *, MarvelHeroIdentity container, bool *);
    /* Genuine original cross-participant duplicate pass, not the later
       changed-panel queue or an independent substitute list. */
    bool (*visit_original_cross_participant_pass)(void *, MarvelHeroIdentity container);
} MarvelTitleDuplicateValidationOps;

/* Original ValidateSelection pre-panel gate. The actual retained
   container and its entry must already be reached. Mode 0 alone reads
   the fresh permit; false alone visits the original pass. Operations
   not reached are not required. Neither skip reports whether there
   are duplicates. INCOMPLETE cannot authorize rerunning the entry.
   No synchronization, profile policy, candidate traversal or wiring. */
static inline MarvelTitleDuplicateValidationResult marvel_title_gate_original_duplicate_validation(
    const MarvelTitleDuplicateValidationOps *ops, MarvelHeroIdentity container)
{
    if (!ops || !container || !ops->read_original_mode)
        return MARVEL_TITLE_DUPLICATE_VALIDATION_UNAVAILABLE;

    int32_t mode = 0;
    if (!ops->read_original_mode(ops->ctx, container, &mode))
        return MARVEL_TITLE_DUPLICATE_VALIDATION_INCOMPLETE;
    if (mode != 0)
        return MARVEL_TITLE_DUPLICATE_VALIDATION_MODE_SKIP;

    bool permitted = false;
    if (!ops->read_original_permit ||
        !ops->read_original_permit(ops->ctx, container, &permitted))
        return MARVEL_TITLE_DUPLICATE_VALIDATION_INCOMPLETE;
    if (permitted)
        return MARVEL_TITLE_DUPLICATE_VALIDATION_PERMITTED_SKIP;

    if (!ops->visit_original_cross_participant_pass ||
        !ops->visit_original_cross_participant_pass(ops->ctx, container))
        return MARVEL_TITLE_DUPLICATE_VALIDATION_INCOMPLETE;
    return MARVEL_TITLE_DUPLICATE_VALIDATION_PASS_RETURNED;
}

#endif
