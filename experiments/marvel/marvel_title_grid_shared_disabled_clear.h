#ifndef MARVEL_TITLE_GRID_SHARED_DISABLED_CLEAR_H
#define MARVEL_TITLE_GRID_SHARED_DISABLED_CLEAR_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_DISABLED_CLEAR_VISIT_INCOMPLETE,
    MARVEL_TITLE_DISABLED_CLEAR_VISIT_FIELD,
    MARVEL_TITLE_DISABLED_CLEAR_VISIT_END
} MarvelTitleSharedDisabledVisit;

typedef enum {
    MARVEL_TITLE_DISABLED_CLEAR_UNAVAILABLE,
    MARVEL_TITLE_DISABLED_CLEAR_INCOMPLETE,
    MARVEL_TITLE_DISABLED_CLEAR_COMPLETE
} MarvelTitleSharedDisabledClearResult;

typedef struct {
    void *ctx;
    /* Genuine next reached original writable shared Disabled field, or
     * positively observed original end. The owner controls original
     * traversal, exact field resolution, and writable lifetime. */
    MarvelTitleSharedDisabledVisit (*next_original_shared_disabled)(
        void *, void *panel, bool **actual_disabled);
} MarvelTitleSharedDisabledClearOps;

/* Only the actual reached ordinary mode-0 shared Items.Disabled clear.
 * Clear each real shared field in the provider's original finite visits;
 * no navigation snapshots, guessed count, particular loop mechanics,
 * clone/dedup or collecting all fields before writing. Keep each real
 * field pinned through its store. This is not Hidden/CanAccept, icon,
 * latch, occupancy, validation repair, or the rest of any method.
 * Genuine END completes; incomplete may follow real stores and must
 * never be treated as an empty list, retried, or rolled back here. */
static inline MarvelTitleSharedDisabledClearResult marvel_title_clear_original_shared_disabled(
    const MarvelTitleSharedDisabledClearOps *ops, void *panel)
{
    if (!ops || !panel || !ops->next_original_shared_disabled)
        return MARVEL_TITLE_DISABLED_CLEAR_UNAVAILABLE;

    for (;;) {
        bool *actual_disabled = 0;
        const MarvelTitleSharedDisabledVisit visit =
            ops->next_original_shared_disabled(ops->ctx, panel, &actual_disabled);
        if (visit == MARVEL_TITLE_DISABLED_CLEAR_VISIT_END)
            return MARVEL_TITLE_DISABLED_CLEAR_COMPLETE;
        if (visit != MARVEL_TITLE_DISABLED_CLEAR_VISIT_FIELD || !actual_disabled)
            return MARVEL_TITLE_DISABLED_CLEAR_INCOMPLETE;

        *actual_disabled = false;
    }
}

#endif
