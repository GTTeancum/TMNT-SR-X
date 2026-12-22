#ifndef MARVEL_PLAYER_BACK_BUFFER_SCENE_AGE_H
#define MARVEL_PLAYER_BACK_BUFFER_SCENE_AGE_H

#include "marvel_player_action_policy.h"

typedef enum {
    MARVEL_BACK_BUFFER_SCENE_AGE_UNAVAILABLE,
    MARVEL_BACK_BUFFER_SCENE_AGE_INCOMPLETE,
    MARVEL_BACK_BUFFER_SCENE_AGE_FROZEN_CONTINUE,
    MARVEL_BACK_BUFFER_SCENE_AGE_AGED_CONTINUE
} MarvelBackBufferSceneAgeResult;

typedef struct {
    void *ctx;
    /* True fills the genuine original Scene freeze decision for this
     * Player's buffer-aging branch. Neither a body pause nor a missing
     * Scene observation establishes a frozen result. */
    bool (*observe_original_scene_freeze_branch)(void *, MarvelPlayerActionActor, bool *);
    /* Perform exactly the originally reached buffer-aging visit. The
     * real owner supplies current storage, time, and its actual updates. */
    bool (*age_original_back_buffers)(void *, MarvelPlayerActionActor);
} MarvelBackBufferSceneAgeOps;

/* Only after original UpdateBackBuffers has admitted its non-cutscene
 * continuation. Genuine Scene freeze skips just aging; it does not
 * return from the updater or itself prevent later input publications.
 * Otherwise the original age visit completes before that continuation.
 * Both operations retain the same actual Player. Failed attempts can
 * have observed or changed state: no publication, fallback or replay
 * is justified by an incomplete result. No age arithmetic, clock,
 * storage, new poll, cutscene predicate or refresh sequence here. */
static inline MarvelBackBufferSceneAgeResult marvel_player_update_buffers_scene_age(
    const MarvelBackBufferSceneAgeOps *ops, MarvelPlayerActionActor player)
{
    if (!ops || !player.value || !ops->observe_original_scene_freeze_branch)
        return MARVEL_BACK_BUFFER_SCENE_AGE_UNAVAILABLE;

    bool scene_frozen;
    if (!ops->observe_original_scene_freeze_branch(ops->ctx, player, &scene_frozen))
        return MARVEL_BACK_BUFFER_SCENE_AGE_INCOMPLETE;
    if (scene_frozen)
        return MARVEL_BACK_BUFFER_SCENE_AGE_FROZEN_CONTINUE;

    if (!ops->age_original_back_buffers || !ops->age_original_back_buffers(ops->ctx, player))
        return MARVEL_BACK_BUFFER_SCENE_AGE_INCOMPLETE;
    return MARVEL_BACK_BUFFER_SCENE_AGE_AGED_CONTINUE;
}

#endif
