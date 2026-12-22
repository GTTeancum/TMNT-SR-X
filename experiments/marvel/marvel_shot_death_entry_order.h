#ifndef MARVEL_SHOT_DEATH_ENTRY_ORDER_H
#define MARVEL_SHOT_DEATH_ENTRY_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SHOT_DEATH_ENTRY_UNAVAILABLE = 0,
    MARVEL_SHOT_DEATH_ENTRY_INCOMPLETE,
    MARVEL_SHOT_DEATH_ENTRY_COMPLETE
} MarvelShotDeathEntryResult;

typedef struct {
    void *ctx;
    /* Visit genuine derived Death/grounded Death choice and the original
     * typed animation and visibility operations, not raw clip numbers. */
    bool (*apply_original_death_presentation)(void *, uint64_t shot);
    /* Visit the actual shadow-removal phase on that same retained shot.
     * True includes a genuine original no-op when removal doesn't apply. */
    bool (*visit_original_shadow_removal)(void *, uint64_t shot);
    /* Invoke actual inherited Projectile.StateDead constructor work with
     * its original arguments; not virtual Shot.StateDead redispatch. */
    bool (*call_original_projectile_death_entry)(void *, uint64_t shot);
} MarvelShotDeathEntryOps;

/* Only the already-admitted ordinary ShotProjectile Dead constructor
 * interval. It does not model the owner's clip/shadow predicates or
 * inner operand order; use the real operations. Keep the same actor
 * incarnation alive through synchronous effects. This is not a Dead
 * Tick or timer change. If a visit fails, effects may already have
 * occurred: never replay this interval or substitute a stock entry. */
static inline MarvelShotDeathEntryResult marvel_shot_death_entry_order(
    const MarvelShotDeathEntryOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->apply_original_death_presentation ||
        !ops->visit_original_shadow_removal ||
        !ops->call_original_projectile_death_entry)
        return MARVEL_SHOT_DEATH_ENTRY_UNAVAILABLE;

    if (!ops->apply_original_death_presentation(ops->ctx, shot) ||
        !ops->visit_original_shadow_removal(ops->ctx, shot) ||
        !ops->call_original_projectile_death_entry(ops->ctx, shot))
        return MARVEL_SHOT_DEATH_ENTRY_INCOMPLETE;

    return MARVEL_SHOT_DEATH_ENTRY_COMPLETE;
}

#endif
