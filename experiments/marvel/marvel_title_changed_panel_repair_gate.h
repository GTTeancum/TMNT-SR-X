#ifndef MARVEL_TITLE_CHANGED_PANEL_REPAIR_GATE_H
#define MARVEL_TITLE_CHANGED_PANEL_REPAIR_GATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHANGED_PANEL_REPAIR_UNAVAILABLE,
    MARVEL_CHANGED_PANEL_REPAIR_INCOMPLETE,
    MARVEL_CHANGED_PANEL_REPAIR_PERMITTED_SKIP,
    MARVEL_CHANGED_PANEL_REPAIR_VISIT_RETURNED
} MarvelChangedPanelRepairGateResult;

typedef struct {
    void *ctx;
    /* Actual live AllowSameCharacterPicks observation for this entry's
       original container. True success writes the genuine permit value. */
    bool (*read_original_duplicate_permit)(void *, MarvelHeroIdentity container, bool *);
    /* Original ordered visit of other panels for this true changed
       entry, including their real match/repair policy. It must not
       revisit the changed panel or re-read permit for every target. */
    bool (*visit_original_other_panels)(void *, MarvelHeroIdentity container,
                                         MarvelHeroIdentity changed_panel);
} MarvelChangedPanelRepairGateOps;

/* Actual ValidateCharacterChanges phase for one genuinely dequeued
   entry. Read permit once now, not in advance or per other panel.
   Genuine true skips repair for this entry only. False goes through
   the original same-container other-panel visit. Retain the real
   dequeued panel and container across callbacks. No outcome permits
   retrying the already completed queue pop; this has no queue loop,
   removal, deduplication, selector, actual UI or scheduling. */
static inline MarvelChangedPanelRepairGateResult marvel_title_gate_dequeued_panel_repair(
    const MarvelChangedPanelRepairGateOps *ops, MarvelHeroIdentity container,
    MarvelHeroIdentity actual_dequeued_panel)
{
    if (!ops || !container || !actual_dequeued_panel || !ops->read_original_duplicate_permit)
        return MARVEL_CHANGED_PANEL_REPAIR_UNAVAILABLE;

    bool allow_duplicates = false;
    if (!ops->read_original_duplicate_permit(ops->ctx, container, &allow_duplicates))
        return MARVEL_CHANGED_PANEL_REPAIR_INCOMPLETE;
    if (allow_duplicates)
        return MARVEL_CHANGED_PANEL_REPAIR_PERMITTED_SKIP;

    if (!ops->visit_original_other_panels ||
        !ops->visit_original_other_panels(ops->ctx, container, actual_dequeued_panel))
        return MARVEL_CHANGED_PANEL_REPAIR_INCOMPLETE;
    return MARVEL_CHANGED_PANEL_REPAIR_VISIT_RETURNED;
}

#endif
