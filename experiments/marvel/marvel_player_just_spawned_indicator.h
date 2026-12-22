#ifndef MARVEL_PLAYER_JUST_SPAWNED_INDICATOR_H
#define MARVEL_PLAYER_JUST_SPAWNED_INDICATOR_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_JUST_SPAWNED_UNAVAILABLE,
    MARVEL_PLAYER_JUST_SPAWNED_INCOMPLETE,
    MARVEL_PLAYER_JUST_SPAWNED_COMPLETE
} MarvelPlayerJustSpawnedResult;

typedef struct {
    void *ctx;
    /* The real inherited JustSpawned, with its original receiver and
       operands. Not a second Init, Reset, or Player.SpawnIn. */
    bool (*call_inherited_just_spawned)(void *, MarvelHeroIdentity player);
    /* Original reset of this same Player's indicator timer only. The
       provider owns the timer and its reset value/operation. */
    bool (*reset_original_indicator_timer)(void *, MarvelHeroIdentity player);
} MarvelPlayerJustSpawnedOps;

/* Actual admitted ordinary Player.JustSpawned override only. Retain
   the same Player incarnation through inherited effects and the timer
   reset. No inserted animation, palette, other spawn setup, or later
   state selection. An incomplete visit may not be replayed. */
static inline MarvelPlayerJustSpawnedResult marvel_player_just_spawned_indicator(
    const MarvelPlayerJustSpawnedOps *ops, MarvelHeroIdentity player)
{
    if (!ops || !player || !ops->call_inherited_just_spawned ||
        !ops->reset_original_indicator_timer)
        return MARVEL_PLAYER_JUST_SPAWNED_UNAVAILABLE;
    if (!ops->call_inherited_just_spawned(ops->ctx, player) ||
        !ops->reset_original_indicator_timer(ops->ctx, player))
        return MARVEL_PLAYER_JUST_SPAWNED_INCOMPLETE;
    return MARVEL_PLAYER_JUST_SPAWNED_COMPLETE;
}

#endif
