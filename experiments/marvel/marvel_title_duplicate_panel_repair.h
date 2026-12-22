#ifndef MARVEL_TITLE_DUPLICATE_PANEL_REPAIR_H
#define MARVEL_TITLE_DUPLICATE_PANEL_REPAIR_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_DUPLICATE_PANEL_REPAIR_UNAVAILABLE,
    MARVEL_DUPLICATE_PANEL_REPAIR_INCOMPLETE,
    MARVEL_DUPLICATE_PANEL_REPAIR_FORWARDED
} MarvelDuplicatePanelRepairResult;

typedef struct {
    void *ctx;
    /* Actual CharacterManager next-available selector for the affected
       real panel, with its own genuine Save and original remaining
       operands. The supplied direction is the original forward=true.
       On success fill original_result with the actual signed return;
       on unavailable return false, not a fallback selection. */
    bool (*next_original_available)(void *, MarvelHeroIdentity affected_panel,
                                     bool forward, int32_t *original_result);
    /* The original CurrentSelection setter for that same retained panel. */
    bool (*write_original_current_selection)(void *, MarvelHeroIdentity affected_panel,
                                              int32_t original_result);
} MarvelDuplicatePanelRepairOps;

/* One already-qualified other panel's live matching-index repair in
   ValidateCharacterChanges. The caller owns the actual dequeue, duplicate
   permit and panel scan; never repair the panel that queued the change.
   Preserve the genuine next result without a new sentinel/range policy.
   Forwarded does not claim the original setter changed selection.
   Failure after an attempted provider is incomplete and not replayable. */
static inline MarvelDuplicatePanelRepairResult marvel_title_repair_original_matching_panel(
    const MarvelDuplicatePanelRepairOps *ops, MarvelHeroIdentity affected_panel)
{
    if (!ops || !affected_panel || !ops->next_original_available ||
        !ops->write_original_current_selection)
        return MARVEL_DUPLICATE_PANEL_REPAIR_UNAVAILABLE;

    int32_t next = 0;
    if (!ops->next_original_available(ops->ctx, affected_panel, true, &next) ||
        !ops->write_original_current_selection(ops->ctx, affected_panel, next))
        return MARVEL_DUPLICATE_PANEL_REPAIR_INCOMPLETE;

    return MARVEL_DUPLICATE_PANEL_REPAIR_FORWARDED;
}

#endif
