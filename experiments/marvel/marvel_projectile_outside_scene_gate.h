#ifndef MARVEL_PROJECTILE_OUTSIDE_SCENE_GATE_H
#define MARVEL_PROJECTILE_OUTSIDE_SCENE_GATE_H

#include <stdbool.h>

typedef struct {
    bool authority_observed, has_authority;
    bool despawn_notification_observed, should_notify_despawn;
    bool die_on_outside_scene_observed, die_on_outside_scene;
    /* Result of original outside-scene age check on total lifetime and
     * actual MinimumTimeBeforeDestroyingOutside, not offscreen time. */
    bool total_age_gate_observed, original_total_age_gate_passed;
} MarvelProjectileOutsideSceneFacts;

typedef enum {
    MARVEL_PROJECTILE_OUTSIDE_UNAVAILABLE = 0,
    MARVEL_PROJECTILE_OUTSIDE_SKIP,
    MARVEL_PROJECTILE_OUTSIDE_ELIGIBLE
} MarvelProjectileOutsideSceneGate;

/* Value projection for the actual ordinary Projectile.OnMovedOutsideScene
 * visit, after real outside-state selection. Supplied observations must
 * refer to that same retained projectile and original source sites.
 * No claim about getter timing, comparison arithmetic or despawn effects.
 * ELIGIBLE is not a completed despawn or an offscreen-Tick decision. */
static inline MarvelProjectileOutsideSceneGate marvel_projectile_outside_scene_gate(
    const MarvelProjectileOutsideSceneFacts *seen)
{
    if (!seen || !seen->authority_observed)
        return MARVEL_PROJECTILE_OUTSIDE_UNAVAILABLE;
    if (!seen->has_authority) {
        if (!seen->despawn_notification_observed)
            return MARVEL_PROJECTILE_OUTSIDE_UNAVAILABLE;
        if (seen->should_notify_despawn)
            return MARVEL_PROJECTILE_OUTSIDE_SKIP;
    }
    if (!seen->die_on_outside_scene_observed)
        return MARVEL_PROJECTILE_OUTSIDE_UNAVAILABLE;
    if (!seen->die_on_outside_scene)
        return MARVEL_PROJECTILE_OUTSIDE_SKIP;
    if (!seen->total_age_gate_observed)
        return MARVEL_PROJECTILE_OUTSIDE_UNAVAILABLE;
    return seen->original_total_age_gate_passed
        ? MARVEL_PROJECTILE_OUTSIDE_ELIGIBLE : MARVEL_PROJECTILE_OUTSIDE_SKIP;
}

#endif
