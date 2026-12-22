#ifndef MARVEL_TITLE_GRID_OCCUPIED_CLAIM_WRITE_H
#define MARVEL_TITLE_GRID_OCCUPIED_CLAIM_WRITE_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_CLAIM_WRITE_UNAVAILABLE,
    MARVEL_TITLE_CLAIM_WRITE_INCOMPLETE,
    MARVEL_TITLE_CLAIM_WRITE_APPLIED
} MarvelTitleOccupiedClaimWriteResult;

typedef struct {
    void *ctx;
    /* Borrow the actual writable shared SelectionItem.Disabled field
     * for the item already resolved at this precise original visit.
     * No view/snapshot, foreign occupant check, other field or latch. */
    bool (*borrow_original_shared_disabled)(void *, void *actual_item, bool **);
} MarvelTitleOccupiedClaimWriteOps;

/* One already-admitted original occupied-hero claim in ordinary mode-0.
 * Source caller has already taken the real own/foreign/occupancy/validity
 * checks and resolved the genuine shared item. Keep that actual item and
 * writable field live through the store; provider owns that lifetime and
 * authorization. Set its Disabled field true even if already true.
 * Do not read it, clear other flags, select a row, change Hidden or the
 * panel latch, or promise complete claims/repair. An incomplete attempt
 * must not replay or substitute a fresh item. */
static inline MarvelTitleOccupiedClaimWriteResult marvel_title_apply_original_occupied_claim(
    const MarvelTitleOccupiedClaimWriteOps *ops, void *actual_item)
{
    if (!ops || !actual_item || !ops->borrow_original_shared_disabled)
        return MARVEL_TITLE_CLAIM_WRITE_UNAVAILABLE;

    bool *disabled = 0;
    if (!ops->borrow_original_shared_disabled(ops->ctx, actual_item, &disabled) || !disabled)
        return MARVEL_TITLE_CLAIM_WRITE_INCOMPLETE;
    *disabled = true;
    return MARVEL_TITLE_CLAIM_WRITE_APPLIED;
}

#endif
