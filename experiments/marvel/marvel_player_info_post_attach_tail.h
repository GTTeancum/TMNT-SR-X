#ifndef MARVEL_PLAYER_INFO_POST_ATTACH_TAIL_H
#define MARVEL_PLAYER_INFO_POST_ATTACH_TAIL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_INFO_POST_ATTACH_UNAVAILABLE,
    MARVEL_PLAYER_INFO_POST_ATTACH_INCOMPLETE,
    MARVEL_PLAYER_INFO_POST_ATTACH_RETURNED
} MarvelPlayerInfoPostAttachResult;

typedef struct {
    void *ctx;
    /* Real original SetupAttacks on this Player, including its own
       authored lookup and effects; no extra setup or earlier call. */
    bool (*setup_original_attacks)(void *, MarvelHeroIdentity player);
    /* Real Activate visit reached from this original method, with
       its genuine operands. Not a generic active flag or SpawnIn. */
    bool (*activate_original_player)(void *, MarvelHeroIdentity player);
} MarvelPlayerInfoPostAttachOps;

/* Only the reached ordinary base Player.SetPlayerInfo nonnull path
   after successfully installing its genuine fixed HealthStat in this
   same visit. Keep the same actual Player retained across these
   calls. This does not lookup, install, replace or undo the stat.
   Success says both original operations returned, not that any
   subclass tail or initial spawn state has run. No result
   permits replaying SetPlayerInfo or rolling back the installed stat. */
static inline MarvelPlayerInfoPostAttachResult marvel_player_info_post_attach_tail(
    const MarvelPlayerInfoPostAttachOps *ops, MarvelHeroIdentity player)
{
    if (!ops || !player || !ops->setup_original_attacks)
        return MARVEL_PLAYER_INFO_POST_ATTACH_UNAVAILABLE;
    if (!ops->setup_original_attacks(ops->ctx, player) ||
        !ops->activate_original_player ||
        !ops->activate_original_player(ops->ctx, player))
        return MARVEL_PLAYER_INFO_POST_ATTACH_INCOMPLETE;
    return MARVEL_PLAYER_INFO_POST_ATTACH_RETURNED;
}

#endif
