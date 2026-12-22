#ifndef MARVEL_PLAYER_RAW_FLIGHT_CLEAR_H
#define MARVEL_PLAYER_RAW_FLIGHT_CLEAR_H

#include <stdbool.h>

typedef enum {
    MARVEL_RAW_FLIGHT_RESET,
    MARVEL_RAW_FLIGHT_DEACTIVATE,
    MARVEL_RAW_FLIGHT_KNOCKDOWN_FALL_ENTER,
    MARVEL_RAW_FLIGHT_THROWN_ENTER,
    MARVEL_RAW_FLIGHT_AIR_ATTACK_ENTER
} MarvelPlayerRawFlightVisit;

typedef struct {
    bool (*read_actual_flight)(void *, bool *);
    /* Raw IsFlying field setter for false, never ToggleFlying. */
    bool (*write_raw_false)(void *);
} MarvelPlayerRawFlightOps;

/* Visit only the positively identified ordinary Player source field
 * operation at its original position. Reset, Deactivate, KnockdownFall
 * and Thrown clear unconditionally; AirAttack first tests actual
 * IsFlying and clears only when true. Keep the same actual body through
 * the visit. No Jump-buffer or speed/gravity/setup effect; surrounding
 * Reset fields, state/attack work and different subtype/packet/Swap
 * operations are not part of this policy. Failure does not admit a
 * substitute turn or replay an attempted source effect. */
static inline bool marvel_player_raw_flight_clear(
    const MarvelPlayerRawFlightOps *ops, void *actual_player, MarvelPlayerRawFlightVisit visit)
{
    if (!ops || !actual_player)
        return false;

    switch (visit) {
    case MARVEL_RAW_FLIGHT_RESET:
    case MARVEL_RAW_FLIGHT_DEACTIVATE:
    case MARVEL_RAW_FLIGHT_KNOCKDOWN_FALL_ENTER:
    case MARVEL_RAW_FLIGHT_THROWN_ENTER:
        break;
    case MARVEL_RAW_FLIGHT_AIR_ATTACK_ENTER: {
        bool flying;
        if (!ops->read_actual_flight || !ops->read_actual_flight(actual_player, &flying))
            return false;
        if (!flying)
            return true;
        break;
    }
    default:
        return false;
    }

    return ops->write_raw_false && ops->write_raw_false(actual_player);
}

#endif
