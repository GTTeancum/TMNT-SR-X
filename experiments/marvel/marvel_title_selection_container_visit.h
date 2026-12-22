#ifndef MARVEL_TITLE_SELECTION_CONTAINER_VISIT_H
#define MARVEL_TITLE_SELECTION_CONTAINER_VISIT_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_CONTAINER_UNAVAILABLE,
    MARVEL_TITLE_CONTAINER_INCOMPLETE,
    MARVEL_TITLE_CONTAINER_NOT_SYNCHED,
    MARVEL_TITLE_CONTAINER_COMPLETE
} MarvelTitleSelectionContainerResult;

typedef struct {
    void *ctx;
    /* Actual source PlayerManager.Synched result. True fills the value,
       including genuine false, not a synthetic participant flag. */
    bool (*observe_original_synched)(void *, void *container, bool *synched);
    /* Original duplicate validation visit. Completion is not a claim
       that no duplicates were encountered or repaired. */
    bool (*validate_original_duplicate_selections)(void *, void *container);
    /* One genuine sequential panel pass: actual indices ascending, with
       original lookup and side effects visible to subsequent panels.
       No frame-precomputed candidates, new loop bounds or owner list. */
    bool (*visit_original_ordered_panels)(void *, void *container);
    /* Original changed/denied queue tail, preserving its own order. */
    bool (*process_original_panel_queues)(void *, void *container);
} MarvelTitleSelectionContainerOps;

/* Actual CharacterSelectionContainer.Tick visit only. The enclosing
 * CharacterSelect context/base visit and correct state already belong to
 * the owner. Keep the genuine container retained throughout. A genuinely
 * unsynched visit does not run duplicate validation, panels or queues.
 * Incomplete may follow original effects; do not replay or roll back.
 * No scheduler, participant admission, network operations or stock call. */
static inline MarvelTitleSelectionContainerResult marvel_title_selection_container_visit(
    const MarvelTitleSelectionContainerOps *ops, void *container)
{
    if (!ops || !container || !ops->observe_original_synched)
        return MARVEL_TITLE_CONTAINER_UNAVAILABLE;

    bool synched;
    if (!ops->observe_original_synched(ops->ctx, container, &synched))
        return MARVEL_TITLE_CONTAINER_INCOMPLETE;
    if (!synched)
        return MARVEL_TITLE_CONTAINER_NOT_SYNCHED;
    if (!ops->validate_original_duplicate_selections || !ops->visit_original_ordered_panels ||
        !ops->process_original_panel_queues)
        return MARVEL_TITLE_CONTAINER_INCOMPLETE;

    if (!ops->validate_original_duplicate_selections(ops->ctx, container) ||
        !ops->visit_original_ordered_panels(ops->ctx, container) ||
        !ops->process_original_panel_queues(ops->ctx, container))
        return MARVEL_TITLE_CONTAINER_INCOMPLETE;
    return MARVEL_TITLE_CONTAINER_COMPLETE;
}

#endif
