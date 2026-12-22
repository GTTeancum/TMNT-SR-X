#ifndef MARVEL_PLAYER_UNINIT_HEALTH_PREFIX_H
#define MARVEL_PLAYER_UNINIT_HEALTH_PREFIX_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_UNINIT_HEALTH_UNAVAILABLE,
    MARVEL_PLAYER_UNINIT_HEALTH_INCOMPLETE,
    MARVEL_PLAYER_UNINIT_HEALTH_CLEARED
} MarvelPlayerUninitHealthResult;

typedef struct {
    void *ctx;
    /* Actual inherited Character.Uninit of this retained Player. */
    bool (*uninit_original_character)(void *, MarvelHeroIdentity actor);
    /* Original DamageTaker.HealthStat=null operation. Resolve the actual
       owner at this phase, not a reference cached before inherited Uninit.
       The provider preserves the original retained-reference lifetime. */
    bool (*clear_original_health_stat)(void *, MarvelHeroIdentity actor);
} MarvelPlayerUninitHealthOps;

/* Actual ordinary Player.Uninit after original admission only: inherited
   Character.Uninit first, then clear this actor's HealthStat reference.
   CLEARED covers this prefix only, before the separate Player UI/target
   cleanup. Keep the same actor incarnation alive through both calls.
   No HeroInfo resource reset, scene/pool retirement, LoseFocus, or replay
   after a partial effect. Does not infer a later lifecycle completion. */
static inline MarvelPlayerUninitHealthResult marvel_player_uninit_health_prefix(
    const MarvelPlayerUninitHealthOps *ops, MarvelHeroIdentity actor)
{
    if (!ops || !actor || !ops->uninit_original_character || !ops->clear_original_health_stat)
        return MARVEL_PLAYER_UNINIT_HEALTH_UNAVAILABLE;
    if (!ops->uninit_original_character(ops->ctx, actor) ||
        !ops->clear_original_health_stat(ops->ctx, actor))
        return MARVEL_PLAYER_UNINIT_HEALTH_INCOMPLETE;
    return MARVEL_PLAYER_UNINIT_HEALTH_CLEARED;
}

#endif
