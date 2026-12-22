#ifndef MARVEL_TITLE_SHARED_GRID_ITEM_INSERT_H
#define MARVEL_TITLE_SHARED_GRID_ITEM_INSERT_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_SHARED_VISIT_INCOMPLETE,
    MARVEL_TITLE_SHARED_VISIT_PANEL,
    MARVEL_TITLE_SHARED_VISIT_END
} MarvelTitleSharedItemPanelVisit;

typedef enum {
    MARVEL_TITLE_SHARED_INSERT_UNAVAILABLE,
    MARVEL_TITLE_SHARED_INSERT_INCOMPLETE,
    MARVEL_TITLE_SHARED_INSERT_COMPLETE
} MarvelTitleSharedItemInsertResult;

typedef struct {
    void *ctx;
    /* Genuine next original panel visit, or positively observed original
     * end. Keep actual source traversal and operand order with that
     * provider; PANEL supplies the matched retained actual panel. */
    MarvelTitleSharedItemPanelVisit (*next_original_panel)(
        void *, void *container, void **panel);
    /* Visit original append on this real panel's Items, with the very
     * same actual catalog row item, not an independent copy or proxy. */
    bool (*append_original_shared_item)(void *, void *panel, void *shared_item);
} MarvelTitleSharedItemInsertOps;

/* Only the reached mode-0 constructor insertion for one already prepared
 * actual shared SelectionItem. Use the original provider's finite real
 * panel visits in order, not a new count, list, sort or precomputed
 * snapshot. Pin the actual container, same shared item and each reached
 * panel through its append. Do not allocate, clone, deduplicate or edit
 * flag, icon, cursor or item fields. Complete only at genuine end after
 * each reached append; incomplete may follow applied prefix effects and
 * cannot be replayed or rolled back. */
static inline MarvelTitleSharedItemInsertResult marvel_title_insert_original_shared_grid_item(
    const MarvelTitleSharedItemInsertOps *ops, void *container, void *shared_item)
{
    if (!ops || !container || !shared_item || !ops->next_original_panel)
        return MARVEL_TITLE_SHARED_INSERT_UNAVAILABLE;

    for (;;) {
        void *panel = 0;
        const MarvelTitleSharedItemPanelVisit visit =
            ops->next_original_panel(ops->ctx, container, &panel);
        if (visit == MARVEL_TITLE_SHARED_VISIT_END)
            return MARVEL_TITLE_SHARED_INSERT_COMPLETE;
        if (visit != MARVEL_TITLE_SHARED_VISIT_PANEL || !panel ||
            !ops->append_original_shared_item ||
            !ops->append_original_shared_item(ops->ctx, panel, shared_item))
            return MARVEL_TITLE_SHARED_INSERT_INCOMPLETE;
    }
}

#endif
