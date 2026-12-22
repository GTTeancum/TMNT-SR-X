#ifndef MARVEL_PROJECTILE_POST_THROW_ORDER_H
#define MARVEL_PROJECTILE_POST_THROW_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_PROJECTILE_POST_THROW_UNAVAILABLE,
    MARVEL_PROJECTILE_POST_THROW_INCOMPLETE,
    MARVEL_PROJECTILE_POST_THROW_COMPLETE
} MarvelProjectilePostThrowResult;

typedef struct {
    void *ctx;
    /* Original admitted wall placement visit including its actual
     * applicability. A completed genuine skip isn't unavailable. */
    bool (*visit_original_wall_placement)(void *, uint64_t shot);
    /* Original damage-ID reuse visit with actual typed damage state,
     * not a reconstructed attack/frame ordinality ID. */
    bool (*visit_original_damage_reuse)(void *, uint64_t shot);
    /* The actual final shot effects/listeners with original context;
     * keep their original dispatch work inside the provider. */
    bool (*visit_original_final_shot)(void *, uint64_t shot);
} MarvelProjectilePostThrowOps;

/* Only after original Throw returned for the actual initialized and
 * admitted retained projectile. Pool selection, links, adoption and
 * Throw itself stay in their true owners. Actual effect guards remain
 * inside each visit; no invented variant, placement or damage reuse.
 * A partial callback or effect must never restart this continuation. */
static inline MarvelProjectilePostThrowResult marvel_projectile_post_throw(
    const MarvelProjectilePostThrowOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->visit_original_wall_placement ||
        !ops->visit_original_damage_reuse || !ops->visit_original_final_shot)
        return MARVEL_PROJECTILE_POST_THROW_UNAVAILABLE;
    if (!ops->visit_original_wall_placement(ops->ctx,shot) ||
        !ops->visit_original_damage_reuse(ops->ctx,shot) ||
        !ops->visit_original_final_shot(ops->ctx,shot))
        return MARVEL_PROJECTILE_POST_THROW_INCOMPLETE;
    return MARVEL_PROJECTILE_POST_THROW_COMPLETE;
}

#endif
