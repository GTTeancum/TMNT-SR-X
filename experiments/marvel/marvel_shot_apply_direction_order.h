#ifndef MARVEL_SHOT_APPLY_DIRECTION_ORDER_H
#define MARVEL_SHOT_APPLY_DIRECTION_ORDER_H

#include "gametypes.h"
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SHOT_APPLY_DIRECTION_UNAVAILABLE = 0,
    MARVEL_SHOT_APPLY_DIRECTION_INCOMPLETE,
    MARVEL_SHOT_APPLY_DIRECTION_COMPLETE
} MarvelShotApplyDirectionResult;

typedef struct {
    void *ctx;
    /* Original typed directional clip visit and its eligible active-frame
     * draw using the real shared RNG. Keep exact branches and Animator
     * effects in the owner, not an always-draw or name fallback. */
    bool (*visit_original_directional_clip)(void *, uint64_t shot, Vec3 incoming);
    /* Actual original X flip, scene-dependent Y rule, conditional
     * rotation and flip operations as one original source visit. */
    bool (*visit_original_directional_orientation)(void *, uint64_t shot, Vec3 incoming);
    /* Real inherited Projectile.ApplyThrowDirection: commit raw incoming
     * direction and update trail. Never redispatch the Shot override. */
    bool (*call_original_projectile_apply_direction)(void *, uint64_t shot, Vec3 incoming);
} MarvelShotApplyDirectionOps;

/* Already admitted ordinary concrete ShotProjectile override only.
 * Preserve the same retained actor and original incoming value through
 * any inline effects. Do not reread a cached throw direction or derive
 * a replacement from current speed. True includes a genuine guarded
 * no-op inside a visit. False after any attempt is incomplete; no
 * replay, fallback, new geometry or inferred native calls. */
static inline MarvelShotApplyDirectionResult marvel_shot_apply_direction_order(
    const MarvelShotApplyDirectionOps *ops, uint64_t shot, Vec3 incoming)
{
    if (!ops || !shot || !ops->visit_original_directional_clip ||
        !ops->visit_original_directional_orientation ||
        !ops->call_original_projectile_apply_direction)
        return MARVEL_SHOT_APPLY_DIRECTION_UNAVAILABLE;

    if (!ops->visit_original_directional_clip(ops->ctx, shot, incoming) ||
        !ops->visit_original_directional_orientation(ops->ctx, shot, incoming) ||
        !ops->call_original_projectile_apply_direction(ops->ctx, shot, incoming))
        return MARVEL_SHOT_APPLY_DIRECTION_INCOMPLETE;

    return MARVEL_SHOT_APPLY_DIRECTION_COMPLETE;
}

#endif
