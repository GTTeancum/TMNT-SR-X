#ifndef MARVEL_PLAYER_JUMP_BUFFER_REFRESH_H
#define MARVEL_PLAYER_JUMP_BUFFER_REFRESH_H

#include "marvel_player_action_policy.h"

typedef enum {
    MARVEL_JUMP_BUFFER_REFRESH_UNAVAILABLE,
    MARVEL_JUMP_BUFFER_REFRESH_INCOMPLETE,
    MARVEL_JUMP_BUFFER_REFRESH_NO_WRITE,
    MARVEL_JUMP_BUFFER_REFRESH_WRITTEN
} MarvelJumpBufferRefreshResult;

typedef struct {
    void *ctx;
    /* Original Player.IsJustTriggered with this Player's actual
     * controller JumpAction. Success supplies the genuine result,
     * not a raw button edge, held latch, or new poll. */
    bool (*observe_original_jump_just_triggered)(void *, MarvelPlayerActionActor, bool *);
    /* Original Jump buffer assignment with the real authored
     * InputBackBufferDuration. Preserve the actual destination and
     * settings evaluation; no copied clock, extra clamp or default. */
    bool (*write_original_jump_buffer_duration)(void *, MarvelPlayerActionActor);
} MarvelJumpBufferRefreshOps;

/* Only the already-admitted Jump publication site of Player's original
 * UpdateBackBuffers. Real nontriggered completes without this write; true
 * visits the actual authored assignment once. Retain the same Player
 * through the original operations. No time aging, scene scheduling,
 * other action, Flight effect or retained-buffer consumption here.
 * Incomplete may follow actual effects and must not be replayed. */
static inline MarvelJumpBufferRefreshResult marvel_player_refresh_original_jump_buffer(
    const MarvelJumpBufferRefreshOps *ops, MarvelPlayerActionActor player)
{
    if (!ops || !player.value || !ops->observe_original_jump_just_triggered)
        return MARVEL_JUMP_BUFFER_REFRESH_UNAVAILABLE;

    bool triggered;
    if (!ops->observe_original_jump_just_triggered(ops->ctx, player, &triggered))
        return MARVEL_JUMP_BUFFER_REFRESH_INCOMPLETE;
    if (!triggered)
        return MARVEL_JUMP_BUFFER_REFRESH_NO_WRITE;
    if (!ops->write_original_jump_buffer_duration ||
        !ops->write_original_jump_buffer_duration(ops->ctx, player))
        return MARVEL_JUMP_BUFFER_REFRESH_INCOMPLETE;
    return MARVEL_JUMP_BUFFER_REFRESH_WRITTEN;
}

#endif
