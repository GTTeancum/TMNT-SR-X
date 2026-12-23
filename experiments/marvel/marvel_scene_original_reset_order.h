#ifndef MARVEL_SCENE_ORIGINAL_RESET_ORDER_H
#define MARVEL_SCENE_ORIGINAL_RESET_ORDER_H

#include <stdbool.h>

typedef struct MarvelOriginalResetScene2d MarvelOriginalResetScene2d;

typedef struct MarvelSceneOriginalResetOps {
    void *context;
    bool (*clear_actual_registry)(void *, MarvelOriginalResetScene2d *);
    bool (*reattach_original_current_wrappers)(void *, MarvelOriginalResetScene2d *);
    bool (*repopulate_actual_group_info)(void *, MarvelOriginalResetScene2d *);
    bool (*reset_actual_playfield)(void *, MarvelOriginalResetScene2d *);
} MarvelSceneOriginalResetOps;

typedef enum MarvelSceneOriginalResetStatus {
    MARVEL_SCENE_ORIGINAL_RESET_UNAVAILABLE,
    MARVEL_SCENE_ORIGINAL_RESET_INCOMPLETE,
    MARVEL_SCENE_ORIGINAL_RESET_COMPLETE
} MarvelSceneOriginalResetStatus;

/*
 * Only the already-reached original Scene2d.Reset span: clear the actual
 * registry, finish the original reattach pass over the same current wrappers,
 * rebuild groups, then reset the actual Playfield. The retained Scene and
 * immutable ops must remain valid throughout. True means a visit completed
 * normally, including an authentic empty wrapper pass. The provider owns the
 * live traversal, attachment/registration and resulting IDs, group data and
 * Playfield's own lifecycle. This is not Init, focus handoff, or proof that any
 * registry receipt survives Reset. Incomplete may have effects; do not replay.
 */
static inline MarvelSceneOriginalResetStatus
marvel_scene_visit_original_reset_order(
    MarvelOriginalResetScene2d *actual_scene, const MarvelSceneOriginalResetOps *ops)
{
    if (!actual_scene || !ops || !ops->clear_actual_registry)
        return MARVEL_SCENE_ORIGINAL_RESET_UNAVAILABLE;

    if (!ops->clear_actual_registry(ops->context, actual_scene) ||
        !ops->reattach_original_current_wrappers ||
        !ops->reattach_original_current_wrappers(ops->context, actual_scene) ||
        !ops->repopulate_actual_group_info ||
        !ops->repopulate_actual_group_info(ops->context, actual_scene) ||
        !ops->reset_actual_playfield ||
        !ops->reset_actual_playfield(ops->context, actual_scene))
        return MARVEL_SCENE_ORIGINAL_RESET_INCOMPLETE;

    return MARVEL_SCENE_ORIGINAL_RESET_COMPLETE;
}

#endif
