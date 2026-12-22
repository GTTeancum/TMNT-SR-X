#ifndef MARVEL_TITLE_GRID_DISABLE_PREFIX_H
#define MARVEL_TITLE_GRID_DISABLE_PREFIX_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_GRID_DISABLE_UNAVAILABLE,
    MARVEL_TITLE_GRID_DISABLE_INCOMPLETE,
    MARVEL_TITLE_GRID_DISABLE_PREFIX_COMPLETE
} MarvelTitleGridDisablePrefixResult;

typedef struct {
    void *ctx;
    /* Clear real shared mode-0 Items.Disabled through the original
     * traversal. Do not reset Hidden, per-panel cursor or lock latch. */
    bool (*clear_original_shared_disabled)(void *, void *panel);
    /* Mark real disabled flags from the original tagged icon's live
     * Locked clip. Preserve source discovery and any authentic no-op;
     * this is not a fresh CharacterInfo.IsLocked or Save/DLC query. */
    bool (*mark_original_tagged_locked_icons)(void *, void *panel);
} MarvelTitleGridDisablePrefixOps;

/* Actual mode-0 DisableSelectedHeroes prefix only, on the retained panel
 * before the participant-dependent continuation and before FSM input.
 * The real shared Items remain shared across panels. Providers retain the
 * original receivers and conditional iteration order; no snapshots or
 * claims policy here. A completed prefix does not prove participant
 * presence or authorize validity repair. Incomplete may follow real
 * writes and must not be replayed or treated as an empty grid. */
static inline MarvelTitleGridDisablePrefixResult marvel_title_grid_disable_prefix(
    const MarvelTitleGridDisablePrefixOps *ops, void *panel)
{
    if (!ops || !panel || !ops->clear_original_shared_disabled ||
        !ops->mark_original_tagged_locked_icons)
        return MARVEL_TITLE_GRID_DISABLE_UNAVAILABLE;
    if (!ops->clear_original_shared_disabled(ops->ctx, panel) ||
        !ops->mark_original_tagged_locked_icons(ops->ctx, panel))
        return MARVEL_TITLE_GRID_DISABLE_INCOMPLETE;
    return MARVEL_TITLE_GRID_DISABLE_PREFIX_COMPLETE;
}

#endif
