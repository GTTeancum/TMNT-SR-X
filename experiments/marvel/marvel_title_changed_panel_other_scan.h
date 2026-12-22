#ifndef MARVEL_TITLE_CHANGED_PANEL_OTHER_SCAN_H
#define MARVEL_TITLE_CHANGED_PANEL_OTHER_SCAN_H

#include "marvel_title_duplicate_panel_repair.h"

typedef enum {
    MARVEL_CHANGED_PANEL_SCAN_UNAVAILABLE,
    MARVEL_CHANGED_PANEL_SCAN_INCOMPLETE,
    MARVEL_CHANGED_PANEL_SCAN_COMPLETE
} MarvelChangedPanelScanResult;

typedef enum {
    MARVEL_CHANGED_PANEL_SCAN_NEXT_UNAVAILABLE,
    MARVEL_CHANGED_PANEL_SCAN_NEXT_END,
    MARVEL_CHANGED_PANEL_SCAN_NEXT_PANEL
} MarvelChangedPanelScanNext;

typedef struct {
    void *ctx;
    /* The actual current scan's next panel in original array order, or
       its actual end. PANEL fills a genuine live panel identity.
       Keep the container, changed panel, and returned candidate alive
       for their respective uses, including across repair callbacks. */
    MarvelChangedPanelScanNext (*next_original_panel)(void *, MarvelHeroIdentity container,
                                                       MarvelHeroIdentity *panel);
    /* Supply both actual signed operands for this original live
       comparison in their source evaluation/lifetime. No extra reads
       or cached snapshots of live selection on behalf of this leaf. */
    bool (*read_original_index_pair)(void *, MarvelHeroIdentity changed_panel,
                                      MarvelHeroIdentity other_panel, int32_t *, int32_t *);
    const MarvelDuplicatePanelRepairOps *repair;
} MarvelChangedPanelScanOps;

/* Actual positively reached disallowed branch for an already-dequeued
   changed panel. The provider owns the actual traversal and its end;
   this does not manufacture array membership, null policy or bounds.
   Do not re-read permit, compare/repair the changed panel with itself,
   deduplicate candidate occurrences, or precompute later comparisons.
   INCOMPLETE is nonreplayable, and no result authorizes another pop. */
static inline MarvelChangedPanelScanResult marvel_title_scan_original_other_panels(
    const MarvelChangedPanelScanOps *ops, MarvelHeroIdentity container,
    MarvelHeroIdentity changed_panel)
{
    if (!ops || !container || !changed_panel || !ops->next_original_panel)
        return MARVEL_CHANGED_PANEL_SCAN_UNAVAILABLE;

    for (;;) {
        MarvelHeroIdentity other_panel = 0;
        const MarvelChangedPanelScanNext next =
            ops->next_original_panel(ops->ctx, container, &other_panel);
        if (next == MARVEL_CHANGED_PANEL_SCAN_NEXT_END)
            return MARVEL_CHANGED_PANEL_SCAN_COMPLETE;
        if (next != MARVEL_CHANGED_PANEL_SCAN_NEXT_PANEL || !other_panel)
            return MARVEL_CHANGED_PANEL_SCAN_INCOMPLETE;
        if (other_panel == changed_panel)
            continue;

        int32_t changed_index = 0, other_index = 0;
        if (!ops->read_original_index_pair ||
            !ops->read_original_index_pair(ops->ctx, changed_panel, other_panel,
                                           &changed_index, &other_index))
            return MARVEL_CHANGED_PANEL_SCAN_INCOMPLETE;
        if (changed_index == other_index &&
            marvel_title_repair_original_matching_panel(ops->repair, other_panel) !=
                MARVEL_DUPLICATE_PANEL_REPAIR_FORWARDED)
            return MARVEL_CHANGED_PANEL_SCAN_INCOMPLETE;
    }
}

#endif
