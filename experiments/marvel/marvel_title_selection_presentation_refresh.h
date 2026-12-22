#ifndef MARVEL_TITLE_SELECTION_PRESENTATION_REFRESH_H
#define MARVEL_TITLE_SELECTION_PRESENTATION_REFRESH_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_SELECTION_REFRESH_UNAVAILABLE,
    MARVEL_TITLE_SELECTION_REFRESH_INCOMPLETE,
    MARVEL_TITLE_SELECTION_REFRESH_RETAINED,
    MARVEL_TITLE_SELECTION_REFRESH_COMPLETE
} MarvelTitleSelectionRefreshResult;

typedef struct {
    void *ctx;
    /* True fills the actual UpdateCharacterSelection early-retention
     * decision. The real target and original validity checks belong
     * to this provider, not another slot, cursor, or guessed default. */
    bool (*observe_original_selection_retention)(void *, void *panel, bool *);
    /* Preserve the original selected CharacterInfo binding and that
     * path's local target-slot palette assignment, including its actual
     * owner/lifetime details. Do not synthesize a selected character. */
    bool (*bind_original_selection_and_palette)(void *, void *panel);
    bool (*visit_original_update_character_info)(void *, void *panel);
    bool (*visit_original_update_hero_icons)(void *, void *panel);
} MarvelTitleSelectionRefreshOps;

/* Qualified ordinary mode-0 UpdateCharacterSelection only. The actual
 * valid-slot retention path returns without the later palette, info or
 * icon visits. On genuine nonretention, run the original binding then
 * information update and hero icons in order with the same retained
 * panel. No new slot test, owner resolution, confirmation latch policy,
 * cursor move, notification, sound, caller or other branch. Incomplete
 * may follow prior real effects and cannot be replayed or treated as
 * successful retention. */
static inline MarvelTitleSelectionRefreshResult marvel_title_refresh_original_selection(
    const MarvelTitleSelectionRefreshOps *ops, void *panel)
{
    if (!ops || !panel || !ops->observe_original_selection_retention)
        return MARVEL_TITLE_SELECTION_REFRESH_UNAVAILABLE;

    bool retain;
    if (!ops->observe_original_selection_retention(ops->ctx, panel, &retain))
        return MARVEL_TITLE_SELECTION_REFRESH_INCOMPLETE;
    if (retain)
        return MARVEL_TITLE_SELECTION_REFRESH_RETAINED;

    if (!ops->bind_original_selection_and_palette ||
        !ops->bind_original_selection_and_palette(ops->ctx, panel) ||
        !ops->visit_original_update_character_info ||
        !ops->visit_original_update_character_info(ops->ctx, panel) ||
        !ops->visit_original_update_hero_icons ||
        !ops->visit_original_update_hero_icons(ops->ctx, panel))
        return MARVEL_TITLE_SELECTION_REFRESH_INCOMPLETE;
    return MARVEL_TITLE_SELECTION_REFRESH_COMPLETE;
}

#endif
