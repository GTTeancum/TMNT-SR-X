#ifndef MARVEL_SHOT_PROJECTILE_LIFECYCLE_ORDER_H
#define MARVEL_SHOT_PROJECTILE_LIFECYCLE_ORDER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SHOT_LIFECYCLE_UNAVAILABLE,
    MARVEL_SHOT_LIFECYCLE_INCOMPLETE,
    MARVEL_SHOT_LIFECYCLE_COMPLETE
} MarvelShotLifecycleResult;

typedef struct {
    void *ctx;
    bool (*projectile_base_init)(void *, uint64_t shot);
    /* Actual typed ShotProjectile animation-ID bindings after base Init,
     * on its original Animator. No inferred clip names or attachment. */
    bool (*bind_original_animation_ids)(void *, uint64_t shot);
} MarvelShotInitOps;

static inline MarvelShotLifecycleResult marvel_shot_ordered_init(
    const MarvelShotInitOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->projectile_base_init || !ops->bind_original_animation_ids)
        return MARVEL_SHOT_LIFECYCLE_UNAVAILABLE;
    if (!ops->projectile_base_init(ops->ctx,shot) ||
        !ops->bind_original_animation_ids(ops->ctx,shot))
        return MARVEL_SHOT_LIFECYCLE_INCOMPLETE;
    return MARVEL_SHOT_LIFECYCLE_COMPLETE;
}

typedef struct {
    void *ctx;
    /* Includes any original base reset RNG and the selected behavior.
     * Not a shallow reinitialization or a static bounce preset. */
    bool (*projectile_base_reset)(void *, uint64_t shot);
    bool (*read_actual_has_shadow)(void *, uint64_t shot, bool *);
    bool (*reset_original_shadow)(void *, uint64_t shot);
} MarvelShotResetOps;

/* Original already selected exact ShotProjectile override only. Do
 * not pre-read HasShadow before Projectile.Reset. Keep the original
 * shot retained through source effects; INCOMPLETE never permits
 * replay or replacement. No pool/allocation or render-side action. */
static inline MarvelShotLifecycleResult marvel_shot_ordered_reset(
    const MarvelShotResetOps *ops, uint64_t shot)
{
    if (!ops || !shot || !ops->projectile_base_reset)
        return MARVEL_SHOT_LIFECYCLE_UNAVAILABLE;
    bool has_shadow;
    if (!ops->projectile_base_reset(ops->ctx,shot) ||
        !ops->read_actual_has_shadow ||
        !ops->read_actual_has_shadow(ops->ctx,shot,&has_shadow))
        return MARVEL_SHOT_LIFECYCLE_INCOMPLETE;
    if (has_shadow &&
        (!ops->reset_original_shadow || !ops->reset_original_shadow(ops->ctx,shot)))
        return MARVEL_SHOT_LIFECYCLE_INCOMPLETE;
    return MARVEL_SHOT_LIFECYCLE_COMPLETE;
}

#endif
