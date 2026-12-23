#ifndef MARVEL_COSMIC_GHOST_RIDER_PLAYER_INFO_TAIL_H
#define MARVEL_COSMIC_GHOST_RIDER_PLAYER_INFO_TAIL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CGR_PLAYER_INFO_UNAVAILABLE,
    MARVEL_CGR_PLAYER_INFO_INCOMPLETE,
    MARVEL_CGR_PLAYER_INFO_RETURNED
} MarvelCgrPlayerInfoResult;

typedef struct {
    void *ctx;
    /* Actual inherited Player.SetPlayerInfo on the genuine CGR actor,
       with the same positively qualified original participant. */
    bool (*call_original_inherited)(void *, MarvelHeroIdentity actor,
                                     MarvelHeroIdentity participant);
    /* Original CGR-specific authored MaxAmmo read/write continuation.
       The provider owns the exact operands, destination and operation. */
    bool (*visit_original_authored_ammo_tail)(void *, MarvelHeroIdentity actor);
} MarvelCgrPlayerInfoOps;

/* Only a positively qualified ordinary nonnull visit of the original
   CosmicGhostRider.SetPlayerInfo override. Keep the actual actor and
   participant retained throughout. Do not infer its null/type path,
   choose a raw field or virtual setter, synthesize ammo, repeat base
   SetupAttacks/Activate, or schedule a spawn. Once inherited has been
   attempted, an incomplete visit cannot authorize replay or rollback. */
static inline MarvelCgrPlayerInfoResult marvel_cgr_player_info_tail(
    const MarvelCgrPlayerInfoOps *ops, MarvelHeroIdentity actor,
    MarvelHeroIdentity original_participant)
{
    if (!ops || !actor || !original_participant || !ops->call_original_inherited)
        return MARVEL_CGR_PLAYER_INFO_UNAVAILABLE;
    if (!ops->call_original_inherited(ops->ctx, actor, original_participant) ||
        !ops->visit_original_authored_ammo_tail ||
        !ops->visit_original_authored_ammo_tail(ops->ctx, actor))
        return MARVEL_CGR_PLAYER_INFO_INCOMPLETE;
    return MARVEL_CGR_PLAYER_INFO_RETURNED;
}

#endif
