#ifndef MARVEL_PLAYER_FLIGHT_QUERIES_H
#define MARVEL_PLAYER_FLIGHT_QUERIES_H

#include <stdbool.h>

typedef enum MarvelPlayerFlightQuery {
    MARVEL_PLAYER_FLIGHT_QUERY_UNBOUND,
    MARVEL_PLAYER_FLIGHT_QUERY_IS_ON_GROUND,
    MARVEL_PLAYER_FLIGHT_QUERY_CAN_APPLY_GRAVITY_MODIFIER
} MarvelPlayerFlightQuery;

/* Invoke only at matching product Player virtual dispatch. Base answer is
 * Actor2d.IsOnGround or GameObject2d.CanApplyGravityModifier respectively.
 * Do not mount logical ground onto physical body/landing queries.
 * The short-circuit paths intentionally never sample flight. */
static inline bool marvel_player_flight_query(MarvelPlayerFlightQuery query,
    bool base_answer,void *already_registered_player,
    bool (*read_is_flying)(void *,bool *),bool *out)
{
    if(!already_registered_player || !out) return false;
    switch(query) {
    case MARVEL_PLAYER_FLIGHT_QUERY_IS_ON_GROUND:
        if(base_answer) {
            *out=true;
            return true;
        }
        break;
    case MARVEL_PLAYER_FLIGHT_QUERY_CAN_APPLY_GRAVITY_MODIFIER:
        if(!base_answer) {
            *out=false;
            return true;
        }
        break;
    default:
        return false;
    }
    bool flying;
    if(!read_is_flying || !read_is_flying(already_registered_player,&flying))
        return false;
    *out=query==MARVEL_PLAYER_FLIGHT_QUERY_IS_ON_GROUND ? flying : !flying;
    return true;
}


typedef struct {
    bool (*read_actor_info_present)(void *, bool *);
    bool (*read_actual_can_double_jump)(void *, bool *);
} MarvelPlayerBaseQuickFlightOps;

/* Base CanQuickToggleToFlightHero only, when the actual Player dispatch
 * has selected it. A genuine missing actor-bound CharacterInfo returns
 * true here without reading CanDoubleJump. The separate Jump/Fall caller
 * still rejects missing info; this predicate is not flight admission.
 * The positive path uses the original provider's actual receiver
 * resolution and CanDoubleJump observation, not the seat's selected
 * hero or an assumed reuse/reread. Unavailable leaves out unchanged. */
static inline bool marvel_player_flight_read_base_can_quick_toggle(
    const MarvelPlayerBaseQuickFlightOps *ops, void *already_registered_player, bool *out)
{
    bool present;
    if (!ops || !already_registered_player || !out || !ops->read_actor_info_present ||
        !ops->read_actor_info_present(already_registered_player, &present))
        return false;
    if (!present) {
        *out=true;
        return true;
    }

    bool can_double_jump;
    if (!ops->read_actual_can_double_jump ||
        !ops->read_actual_can_double_jump(already_registered_player, &can_double_jump))
        return false;
    *out=!can_double_jump;
    return true;
}

#endif
