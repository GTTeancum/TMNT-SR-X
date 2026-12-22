#ifndef MARVEL_TITLE_PRIMARY_CONFIRM_NAVIGATION_H
#define MARVEL_TITLE_PRIMARY_CONFIRM_NAVIGATION_H

#include <stdbool.h>

typedef struct {
    void *ctx;
    /* The real Right visit and its original unchanged decision, not
     * a cached direction or a new comparison of the cursor/HasChanged.
     * True fills the actual unchanged result, including false. */
    bool (*visit_original_right_and_observe_unchanged)(void *, void *panel, bool *unchanged);
    /* The real Down visit conditional on the original Right result. */
    bool (*visit_original_down)(void *, void *panel);
    /* Refresh actual selection for the second slot. */
    bool (*refresh_original_second_selection)(void *, void *panel);
} MarvelTitlePrimaryConfirmNavigationOps;

/* Only the actual mode-0 successful first-slot confirmation tail,
 * after the original character, presentation and sound work. Preserve
 * real Right, conditional Down, then the actual second selection
 * refresh without a second input sample or new state. Keep the same
 * panel owner retained through all synchronous calls. True denotes a
 * completed original visit, including a genuine no-op. False may
 * follow source mutations; do not replay, roll back, or substitute.
 * Not the second-slot confirmation, launch, or participant provider. */
static inline bool marvel_title_primary_confirm_navigation(
    const MarvelTitlePrimaryConfirmNavigationOps *ops, void *panel)
{
    bool unchanged;
    if (!ops || !panel || !ops->visit_original_right_and_observe_unchanged ||
        !ops->refresh_original_second_selection)
        return false;
    if (!ops->visit_original_right_and_observe_unchanged(ops->ctx, panel, &unchanged))
        return false;
    if (unchanged && (!ops->visit_original_down || !ops->visit_original_down(ops->ctx, panel)))
        return false;

    return ops->refresh_original_second_selection(ops->ctx, panel);
}

#endif
