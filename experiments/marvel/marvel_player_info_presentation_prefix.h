#ifndef MARVEL_PLAYER_INFO_PRESENTATION_PREFIX_H
#define MARVEL_PLAYER_INFO_PRESENTATION_PREFIX_H

#include "marvel_player_info_cache.h"

typedef enum {
    MARVEL_PLAYER_INFO_PRESENTATION_UNAVAILABLE,
    MARVEL_PLAYER_INFO_PRESENTATION_INCOMPLETE,
    MARVEL_PLAYER_INFO_PRESENTATION_PREPARED
} MarvelPlayerInfoPresentationResult;

typedef struct {
    void *ctx;
    /* Original body and overlay palette phase, reading the actual
       cached references and using the true original null/override paths. */
    bool (*apply_original_palettes)(void *, MarvelSceneIdentity actor);
    /* Resolve and write the actual JustSwapped owner for this invocation;
       not an actor-local copy or the current active body's seat. */
    bool (*write_actual_just_swapped)(void *, MarvelSceneIdentity actor, bool);
    /* Genuine spawn-ID indicator animation with the true PlayerID and
       existing animator/argument semantics, not a fixed HUD slot name. */
    bool (*play_actual_spawn_indicator)(void *, MarvelSceneIdentity actor);
    /* Both old presentation observers, in their source-local store order;
       no mutation of the actual HeroInfo's Energy/Ammo/timer values. */
    bool (*write_old_energy_ammo_observers)(void *, MarvelSceneIdentity actor, int32_t sentinel);
} MarvelPlayerInfoPresentationOps;

/* Positive nonnull Player.SetPlayerInfo visit after actual fixed/partner
   cache publication, but before constructing the fixed health adapter.
   The caller must retain the same actual actor and continuation; a
   result from another visit does not qualify anything. This does not
   install health, set up attacks, activate or schedule any provider.
   INCOMPLETE may follow effects; no fallback or replay. */
static inline MarvelPlayerInfoPresentationResult marvel_player_info_prepare_presentation(
    const MarvelPlayerInfoPresentationOps *ops, MarvelSceneIdentity actor,
    MarvelPlayerInfoCacheResult completed_prefix)
{
    if (!ops || !actor || completed_prefix != MARVEL_PLAYER_INFO_CACHE_REFS_WRITTEN ||
        !ops->apply_original_palettes || !ops->write_actual_just_swapped ||
        !ops->play_actual_spawn_indicator || !ops->write_old_energy_ammo_observers)
        return MARVEL_PLAYER_INFO_PRESENTATION_UNAVAILABLE;
    if (!ops->apply_original_palettes(ops->ctx, actor) ||
        !ops->write_actual_just_swapped(ops->ctx, actor, false) ||
        !ops->play_actual_spawn_indicator(ops->ctx, actor) ||
        !ops->write_old_energy_ammo_observers(ops->ctx, actor, -1))
        return MARVEL_PLAYER_INFO_PRESENTATION_INCOMPLETE;
    return MARVEL_PLAYER_INFO_PRESENTATION_PREPARED;
}

#endif
