#ifndef MARVEL_PLAYER_POST_TICK_SWAP_LATCH_PREFIX_H
#define MARVEL_PLAYER_POST_TICK_SWAP_LATCH_PREFIX_H

#include "marvel_player_action_policy.h"

typedef enum {
    MARVEL_PLAYER_POST_TICK_PREFIX_UNAVAILABLE,
    MARVEL_PLAYER_POST_TICK_PREFIX_INCOMPLETE,
    MARVEL_PLAYER_POST_TICK_PREFIX_FROZEN_RETURN,
    MARVEL_PLAYER_POST_TICK_PREFIX_CONTINUE
} MarvelPlayerPostTickPrefixResult;

typedef struct {
    void *ctx;
    bool (*visit_inherited_character_post_tick)(void *, MarvelPlayerActionActor);
    /* Fill the genuine original positive Scene FreezeFrameDuration gate
     * at this post-base site. Not an actor pause or a prior-frame sample. */
    bool (*observe_original_scene_freeze_gate)(void *, MarvelPlayerActionActor, bool *);
    /* Visit the actual owner's JustSwapped clear on the admitted non-frozen
     * continuation. Preserve original nullable/delegation behavior there. */
    bool (*visit_original_set_just_swapped_false)(void *, MarvelPlayerActionActor);
} MarvelPlayerPostTickPrefixOps;

/* Early original Player.PostTick, starting at its inherited Character
 * visit. True original Scene gate returns from Player.PostTick, not
 * merely from the latch helper; otherwise finish the original latch
 * visit before later Player post work. All operations retain the same
 * actual Player and its original owners. No getter internals, time,
 * scheduling, energy, or later Player work. Incomplete can follow base
 * or partial effects; do not replay or continue as a fallback. */
static inline MarvelPlayerPostTickPrefixResult marvel_player_post_tick_swap_latch_prefix(
    const MarvelPlayerPostTickPrefixOps *ops, MarvelPlayerActionActor player)
{
    if (!ops || !player.value || !ops->visit_inherited_character_post_tick)
        return MARVEL_PLAYER_POST_TICK_PREFIX_UNAVAILABLE;

    bool scene_frozen;
    if (!ops->visit_inherited_character_post_tick(ops->ctx, player) ||
        !ops->observe_original_scene_freeze_gate ||
        !ops->observe_original_scene_freeze_gate(ops->ctx, player, &scene_frozen))
        return MARVEL_PLAYER_POST_TICK_PREFIX_INCOMPLETE;
    if (scene_frozen)
        return MARVEL_PLAYER_POST_TICK_PREFIX_FROZEN_RETURN;

    if (!ops->visit_original_set_just_swapped_false ||
        !ops->visit_original_set_just_swapped_false(ops->ctx, player))
        return MARVEL_PLAYER_POST_TICK_PREFIX_INCOMPLETE;
    return MARVEL_PLAYER_POST_TICK_PREFIX_CONTINUE;
}

#endif
