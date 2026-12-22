#ifndef MARVEL_TITLE_GAMEPLAY_GRID_ITEM_INIT_H
#define MARVEL_TITLE_GAMEPLAY_GRID_ITEM_INIT_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_GAMEPLAY_ITEM_UNAVAILABLE,
    MARVEL_TITLE_GAMEPLAY_ITEM_INCOMPLETE,
    MARVEL_TITLE_GAMEPLAY_ITEM_INIT_SPAN_COMPLETE
} MarvelTitleGameplayItemInitResult;

typedef struct {
    void *ctx;
    /* Genuine Position2D copy to the actual fresh item for this row. */
    bool (*copy_original_item_position)(void *, void *item, void *character_info);
    /* True fills the real selected ordinary gameplay lock observation in
     * this constructor path, through its actual local-host Save owner.
     * Do not recreate its policy or replace it by a cached panel latch. */
    bool (*observe_original_initial_gameplay_lock)(void *, void *character_info, bool *);
    /* Actual new shared SelectionItem.Disabled field, not Hidden or the
     * panel confirmation latch. Write the same observed bool unchanged. */
    bool (*set_original_item_disabled)(void *, void *item, bool disabled);
    /* Genuine concrete icon tag for this same item and actual row. */
    bool (*tag_original_item_icon)(void *, void *item, void *character_info);
} MarvelTitleGameplayItemInitOps;

/* Just the already qualified ordinary gameplay span of the mode-0
 * constructor on an actual fresh item. Preserve original Position2D
 * copy, actual gameplay lock observation and initial Disabled store,
 * then the concrete icon tag. Retain the actual item/row/owner across
 * calls. No allocation, per-panel insertion, alternate lock selection,
 * lock implementation, Hidden/CanAccept, later latch or icon logic.
 * Incomplete can follow actual mutations and must not be replayed. */
static inline MarvelTitleGameplayItemInitResult marvel_title_init_original_gameplay_grid_item(
    const MarvelTitleGameplayItemInitOps *ops, void *item, void *character_info)
{
    if (!ops || !item || !character_info || !ops->copy_original_item_position)
        return MARVEL_TITLE_GAMEPLAY_ITEM_UNAVAILABLE;

    bool locked;
    if (!ops->copy_original_item_position(ops->ctx, item, character_info) ||
        !ops->observe_original_initial_gameplay_lock ||
        !ops->observe_original_initial_gameplay_lock(ops->ctx, character_info, &locked) ||
        !ops->set_original_item_disabled ||
        !ops->set_original_item_disabled(ops->ctx, item, locked) ||
        !ops->tag_original_item_icon ||
        !ops->tag_original_item_icon(ops->ctx, item, character_info))
        return MARVEL_TITLE_GAMEPLAY_ITEM_INCOMPLETE;
    return MARVEL_TITLE_GAMEPLAY_ITEM_INIT_SPAN_COMPLETE;
}

#endif
