#ifndef MARVEL_PLAYER_BACK_BUFFER_CUTSCENE_H
#define MARVEL_PLAYER_BACK_BUFFER_CUTSCENE_H

#include "marvel_player_action_policy.h"

typedef enum {
    MARVEL_BACK_BUFFER_CUTSCENE_UNAVAILABLE,
    MARVEL_BACK_BUFFER_CUTSCENE_INCOMPLETE,
    MARVEL_BACK_BUFFER_CUTSCENE_CONTINUE,
    MARVEL_BACK_BUFFER_CUTSCENE_CLEARED_RETURN
} MarvelBackBufferCutsceneResult;

typedef struct {
    void *ctx;
    /* True fills the original observed decision for this actual Player,
     * not a stock HUD pause, input disable or scene-freeze observation. */
    bool (*observe_original_cutscene_branch)(void *, MarvelPlayerActionActor, bool *);
    /* Run the actual owner's clear of its existing back buffers. The
     * exact storage and clear implementation stay with that owner. */
    bool (*clear_original_back_buffers)(void *, MarvelPlayerActionActor);
} MarvelBackBufferCutsceneOps;

/* Only the original Player.UpdateBackBuffers cutscene branch. False
 * continues the ordinary visit; it says nothing about whether that
 * visit ages timers under scene freeze. Genuine true clears the retained
 * Player's actual buffers and returns from UpdateBackBuffers before
 * aging or publishing inputs, not from the surrounding Player Tick.
 * Same retained Player through both calls. Incomplete may follow an
 * actual observation or partial clear and must not replay or continue. */
static inline MarvelBackBufferCutsceneResult marvel_player_update_buffers_cutscene_branch(
    const MarvelBackBufferCutsceneOps *ops, MarvelPlayerActionActor player)
{
    if (!ops || !player.value || !ops->observe_original_cutscene_branch)
        return MARVEL_BACK_BUFFER_CUTSCENE_UNAVAILABLE;

    bool in_cutscene;
    if (!ops->observe_original_cutscene_branch(ops->ctx, player, &in_cutscene))
        return MARVEL_BACK_BUFFER_CUTSCENE_INCOMPLETE;
    if (!in_cutscene)
        return MARVEL_BACK_BUFFER_CUTSCENE_CONTINUE;

    if (!ops->clear_original_back_buffers ||
        !ops->clear_original_back_buffers(ops->ctx, player))
        return MARVEL_BACK_BUFFER_CUTSCENE_INCOMPLETE;
    return MARVEL_BACK_BUFFER_CUTSCENE_CLEARED_RETURN;
}

#endif
