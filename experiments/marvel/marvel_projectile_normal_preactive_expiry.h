#ifndef MARVEL_PROJECTILE_NORMAL_PREACTIVE_EXPIRY_H
#define MARVEL_PROJECTILE_NORMAL_PREACTIVE_EXPIRY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_PROJECTILE_PREACTIVE_UNAVAILABLE = 0,
    MARVEL_PROJECTILE_PREACTIVE_AGED,
    MARVEL_PROJECTILE_PREACTIVE_EXPIRED,
    MARVEL_PROJECTILE_PREACTIVE_INCOMPLETE
} MarvelProjectilePreactiveResult;

typedef struct {
    void *ctx;
    /* Actual original virtual ApplyThrowDirection at the due site.
     * Own the genuine direction acquisition and possible inline effects. */
    bool (*apply_original_throw_direction)(void *, uint64_t projectile);
} MarvelProjectilePreactiveOps;

/* Only the already-reached positive-counter arm of original Normal
 * Projectile.StateIdle Tick. Use the same retained actor's real float
 * counter and that visit's actual elapsed value, not a frame clock.
 * This does not admit Idle, pick a variant or infer the direction.
 * Keep ordinary ordered float comparison and the raw store, without
 * clamping. The virtual operation can change the counter; do not write
 * it again or replay after an incomplete attempt. */
static inline MarvelProjectilePreactiveResult marvel_projectile_normal_preactive_expiry(
    uint64_t projectile, float *live_counter, float actual_elapsed,
    const MarvelProjectilePreactiveOps *ops)
{
    if (!projectile || !live_counter)
        return MARVEL_PROJECTILE_PREACTIVE_UNAVAILABLE;
    const float before = *live_counter;
    if (!(before > 0.0f))
        return MARVEL_PROJECTILE_PREACTIVE_UNAVAILABLE;

    const float remaining = before - actual_elapsed;
    *live_counter = remaining;
    if (!(*live_counter <= 0.0f))
        return MARVEL_PROJECTILE_PREACTIVE_AGED;

    if (!ops || !ops->apply_original_throw_direction ||
        !ops->apply_original_throw_direction(ops->ctx, projectile))
        return MARVEL_PROJECTILE_PREACTIVE_INCOMPLETE;
    return MARVEL_PROJECTILE_PREACTIVE_EXPIRED;
}

#endif
