#ifndef MARVEL_SCENE_FOCUS_HANDOFF_H
#define MARVEL_SCENE_FOCUS_HANDOFF_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SCENE_FOCUS_UNAVAILABLE,
    MARVEL_SCENE_FOCUS_INCOMPLETE,
    MARVEL_SCENE_FOCUS_COMPLETE
} MarvelSceneFocusHandoffResult;

typedef struct {
    void *ctx;
    /* Original LoseFocus on the actual retained old Scene. */
    bool (*lose_focus_on_original_scene)(void *, uint64_t old_scene);
    /* The actual source ActiveScene store, not a game-loop preparation
     * pointer, initial level selection, or source-room receipt cache. */
    bool (*store_original_active_scene)(void *, uint64_t new_scene);
    /* Original RegainFocus operation on that same retained destination. */
    bool (*regain_focus_on_destination)(void *, uint64_t new_scene);
} MarvelSceneFocusHandoffOps;

/* Positive already-admitted Scene2d.SwitchToScene focus interval,
 * with distinct genuine old and destination scenes. Keep both retained
 * through original synchronous callbacks. These are only ordered source
 * boundaries: the providers preserve any intervening original effects;
 * offsets do not prove adjacency or a complete SwitchToScene replacement.
 * No null/same-scene behavior,
 * target or entrance resolution, request/fade time, resource/Level
 * publication or actual product install. An incomplete return can follow
 * LoseFocus or an actual active-scene change; never rollback/replay here. */
static inline MarvelSceneFocusHandoffResult marvel_scene_commit_focus_handoff(
    const MarvelSceneFocusHandoffOps *ops, uint64_t old_scene, uint64_t new_scene)
{
    if (!ops || !old_scene || !new_scene || old_scene == new_scene ||
        !ops->lose_focus_on_original_scene || !ops->store_original_active_scene ||
        !ops->regain_focus_on_destination)
        return MARVEL_SCENE_FOCUS_UNAVAILABLE;
    if (!ops->lose_focus_on_original_scene(ops->ctx, old_scene) ||
        !ops->store_original_active_scene(ops->ctx, new_scene) ||
        !ops->regain_focus_on_destination(ops->ctx, new_scene))
        return MARVEL_SCENE_FOCUS_INCOMPLETE;
    return MARVEL_SCENE_FOCUS_COMPLETE;
}

#endif
