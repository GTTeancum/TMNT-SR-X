#ifndef MARVEL_ROOM_EXIT_REQUEST_POLICY_H
#define MARVEL_ROOM_EXIT_REQUEST_POLICY_H

#include "marvel_objective_record_view.h"
#include <stdbool.h>

typedef struct {
    bool available; /* real typed observation at this phase */
    bool present;   /* non-null, including a present empty string */
    MarvelExtBytes text;
} MarvelRoomExitTarget;

typedef enum {
    MARVEL_ROOM_TARGET_UNAVAILABLE,
    MARVEL_ROOM_TARGET_NULL,
    MARVEL_ROOM_TARGET_EMPTY,
    MARVEL_ROOM_TARGET_PATH
} MarvelRoomExitTargetKind;

static inline MarvelRoomExitTargetKind marvel_room_exit_target_kind(MarvelRoomExitTarget target)
{
    if (!target.available) return MARVEL_ROOM_TARGET_UNAVAILABLE;
    if (!target.present) {
        /* A null source string cannot carry a nonempty byte extent. */
        return target.text.size ? MARVEL_ROOM_TARGET_UNAVAILABLE : MARVEL_ROOM_TARGET_NULL;
    }
    if (!target.text.size) return MARVEL_ROOM_TARGET_EMPTY;
    return target.text.data ? MARVEL_ROOM_TARGET_PATH : MARVEL_ROOM_TARGET_UNAVAILABLE;
}

typedef enum {
    MARVEL_ROOM_REQUEST_UNAVAILABLE, MARVEL_ROOM_REQUEST_BLOCKED, MARVEL_ROOM_REQUEST_REPLACE
} MarvelRoomExitRequestDecision;

/* This answers only the original pending-path guard. The active Stage
 * owns replacing the captured request and starting its actual fade/delay.
 * Caller has completed both typed exit getters, including the entrance. */
static inline MarvelRoomExitRequestDecision marvel_room_exit_request_decision(
    MarvelRoomExitTarget pending, MarvelRoomExitTarget incoming)
{
    const MarvelRoomExitTargetKind existing=marvel_room_exit_target_kind(pending);
    if (existing==MARVEL_ROOM_TARGET_UNAVAILABLE ||
        marvel_room_exit_target_kind(incoming)==MARVEL_ROOM_TARGET_UNAVAILABLE)
        return MARVEL_ROOM_REQUEST_UNAVAILABLE;
    return existing==MARVEL_ROOM_TARGET_PATH ?
        MARVEL_ROOM_REQUEST_BLOCKED : MARVEL_ROOM_REQUEST_REPLACE;
}
#endif
