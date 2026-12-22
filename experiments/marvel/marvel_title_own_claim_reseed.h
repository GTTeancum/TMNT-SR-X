#ifndef MARVEL_TITLE_OWN_CLAIM_RESEED_H
#define MARVEL_TITLE_OWN_CLAIM_RESEED_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_OWN_RESEED_UNAVAILABLE,
    MARVEL_TITLE_OWN_RESEED_INCOMPLETE,
    MARVEL_TITLE_OWN_RESEED_COMPLETE
} MarvelTitleOwnReseedResult;

typedef struct {
    void *ctx;
    /* Genuine clear of the actual shared item Disabled flags at the
     * original UpdateEnabledCharacters site, not a cursor or Hidden edit. */
    bool (*clear_original_shared_disabled)(void *, void *panel);
    /* The original visit marking this panel's own actual occupied slots.
     * Its provider owns source lookups after the delegate's effects,
     * including any source-proven no-op; do not reuse old claims. */
    bool (*mark_original_own_occupied_claims)(void *, void *panel);
} MarvelTitleOwnReseedOps;

/* Only an already-reached ordinary mode-0 UpdateEnabledCharacters
 * re-seed after the genuine synchronous owner delegate returns. It is
 * not the next full DisableSelectedHeroes visit: no Locked icon pass,
 * foreign claims, validity repair, presentation, or independent rule for
 * whether the delegate succeeded. Retain the same actual panel across
 * both operations. Reached failure can follow the clear and must not be
 * replayed, rolled back or reported as completed. */
static inline MarvelTitleOwnReseedResult marvel_title_reseed_original_own_claims(
    const MarvelTitleOwnReseedOps *ops, void *panel)
{
    if (!ops || !panel || !ops->clear_original_shared_disabled)
        return MARVEL_TITLE_OWN_RESEED_UNAVAILABLE;

    if (!ops->clear_original_shared_disabled(ops->ctx, panel) ||
        !ops->mark_original_own_occupied_claims ||
        !ops->mark_original_own_occupied_claims(ops->ctx, panel))
        return MARVEL_TITLE_OWN_RESEED_INCOMPLETE;
    return MARVEL_TITLE_OWN_RESEED_COMPLETE;
}

#endif
