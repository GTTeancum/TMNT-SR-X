#ifndef MARVEL_PROJECTILE_OFFSCREEN_RETIRE_GATE_H
#define MARVEL_PROJECTILE_OFFSCREEN_RETIRE_GATE_H

#include <stdbool.h>

typedef struct {
    bool die_on_outside_scene_observed, die_on_outside_scene;
    /* The actual source camera-offscreen duration gate at this retirement
     * site. Use effective same-shot state, not total age or a default. */
    bool camera_offscreen_gate_observed, original_camera_offscreen_gate_passed;
} MarvelProjectileOffscreenRetireFacts;

typedef enum {
    MARVEL_PROJECTILE_OFFSCREEN_RETIRE_UNAVAILABLE = 0,
    MARVEL_PROJECTILE_OFFSCREEN_RETIRE_SKIP,
    MARVEL_PROJECTILE_OFFSCREEN_RETIRE_ELIGIBLE
} MarvelProjectileOffscreenRetireGate;

/* Actual already-qualified ordinary Projectile.Tick camera-offscreen
 * retirement site only. Use same-shot observations from the original
 * visit. This is a value predicate, not a claim of getter order, timer
 * reset/age, projection, camera geometry or completed despawn. Do not
 * use the outside-scene total-age rule or infer lifetime authority. */
static inline MarvelProjectileOffscreenRetireGate marvel_projectile_offscreen_retire_gate(
    const MarvelProjectileOffscreenRetireFacts *seen)
{
    if (!seen || !seen->die_on_outside_scene_observed)
        return MARVEL_PROJECTILE_OFFSCREEN_RETIRE_UNAVAILABLE;
    if (!seen->die_on_outside_scene)
        return MARVEL_PROJECTILE_OFFSCREEN_RETIRE_SKIP;
    if (!seen->camera_offscreen_gate_observed)
        return MARVEL_PROJECTILE_OFFSCREEN_RETIRE_UNAVAILABLE;
    return seen->original_camera_offscreen_gate_passed
        ? MARVEL_PROJECTILE_OFFSCREEN_RETIRE_ELIGIBLE : MARVEL_PROJECTILE_OFFSCREEN_RETIRE_SKIP;
}

#endif
