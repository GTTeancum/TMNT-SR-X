#ifndef MARVEL_PLAYER_ACTIVE_LIVING_QUERY_H
#define MARVEL_PLAYER_ACTIVE_LIVING_QUERY_H

#include "marvel_player_action_policy.h"

typedef struct {
    void *ctx;
    bool (*read_actual_active_hero)(void *, MarvelPlayerActionActor, bool *);
    bool (*read_actual_actor_hp)(void *, MarvelPlayerActionActor, int32_t *);
} MarvelPlayerActiveLivingOps;

/* Base Player.IsActivePlayerObject only, for the admitted executing body.
 * The first callback evaluates that body's actual IsActiveHero property
 * in its own source order; it is not raw Active/HasControl or a cached
 * representative. Keep the original body live through the call and the
 * optional subsequent signed HP observation. Use actual actor HP, never
 * a substituted selected-hero or partner record. Success callbacks fill
 * their results. False return means unavailable and leaves out alone,
 * not a genuine inactive answer; query effects are not replayable. */
static inline bool marvel_player_read_base_active_living(
    const MarvelPlayerActiveLivingOps *ops, MarvelPlayerActionActor actor, bool *out)
{
    bool active;
    if (!ops || !actor.value || !out || !ops->read_actual_active_hero ||
        !ops->read_actual_active_hero(ops->ctx, actor, &active))
        return false;
    if (!active) {
        *out=false;
        return true;
    }

    int32_t hp;
    if (!ops->read_actual_actor_hp ||
        !ops->read_actual_actor_hp(ops->ctx, actor, &hp))
        return false;
    *out=hp>0;
    return true;
}

#endif
