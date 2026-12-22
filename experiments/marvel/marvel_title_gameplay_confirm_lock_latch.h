#ifndef MARVEL_TITLE_GAMEPLAY_CONFIRM_LOCK_LATCH_H
#define MARVEL_TITLE_GAMEPLAY_CONFIRM_LOCK_LATCH_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_GAMEPLAY_LATCH_UNAVAILABLE,
    MARVEL_TITLE_GAMEPLAY_LATCH_INCOMPLETE,
    MARVEL_TITLE_GAMEPLAY_LATCH_ASSIGNED
} MarvelTitleGameplayLatchResult;

typedef struct {
    void *ctx;
    /* Actual selected CharacterInfo's result at the original
     * already-admitted ordinary gameplay Save branch of UpdateHeroIcons
     * for this retained panel. True fills the actual value. */
    bool (*observe_original_gameplay_lock)(void *, void *panel, bool *locked);
    /* Write the actual per-panel confirmation latch only. Not a
     * SelectionItem.Disabled flag, shared icon state, or save record. */
    bool (*assign_original_confirm_latch)(void *, void *panel, bool locked);
} MarvelTitleGameplayLatchOps;

/* The original mode-0 ordinary gameplay Save path's single confirmation
 * latch assignment, not UpdateHeroIcons in full. Keep the same panel
 * alive through its qualified result and actual field write. Do not
 * decide admission, substitute another hero, skip a real store because
 * a cached value matches, or execute confirmation. An attempted
 * incomplete has no permission to replay or use a fallback. */
static inline MarvelTitleGameplayLatchResult marvel_title_assign_gameplay_confirm_latch(
    const MarvelTitleGameplayLatchOps *ops, void *panel)
{
    if (!ops || !panel || !ops->observe_original_gameplay_lock ||
        !ops->assign_original_confirm_latch)
        return MARVEL_TITLE_GAMEPLAY_LATCH_UNAVAILABLE;

    bool locked;
    if (!ops->observe_original_gameplay_lock(ops->ctx, panel, &locked))
        return MARVEL_TITLE_GAMEPLAY_LATCH_INCOMPLETE;
    return ops->assign_original_confirm_latch(ops->ctx, panel, locked)
        ? MARVEL_TITLE_GAMEPLAY_LATCH_ASSIGNED : MARVEL_TITLE_GAMEPLAY_LATCH_INCOMPLETE;
}

#endif
