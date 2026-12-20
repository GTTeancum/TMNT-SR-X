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

typedef struct {
    void *ctx;
    bool (*read_target)(void *,const void *leased_door,MarvelRoomExitTarget *);
    bool (*read_entrance)(void *,const void *leased_door,MarvelRoomExitTarget *);
} MarvelRoomExitReadOps;

typedef struct {
    MarvelRoomExitTarget target, entrance;
} MarvelRoomExitFields;

/* Immediate issue and delay expiry share this fetch. Stage provides the
 * original typed door lease, valid through both calls and any subsequent
 * copy of the borrowed text. Read both getters in original order before
 * deciding whether the pending request can be replaced. A known null
 * entrance remains distinct from an unavailable observation. Neither
 * the delay slot nor the pending path is mutated here. */
static inline bool marvel_room_exit_read_fields(const MarvelRoomExitReadOps *ops,
    const void *leased_door, MarvelRoomExitFields *out)
{
    if (!ops || !leased_door || !out || !ops->read_target || !ops->read_entrance)
        return false;
    MarvelRoomExitFields fields={0};
    if (!ops->read_target(ops->ctx,leased_door,&fields.target) ||
        !ops->read_entrance(ops->ctx,leased_door,&fields.entrance))
        return false;
    if (marvel_room_exit_target_kind(fields.target)==MARVEL_ROOM_TARGET_UNAVAILABLE ||
        marvel_room_exit_target_kind(fields.entrance)==MARVEL_ROOM_TARGET_UNAVAILABLE)
        return false;
    *out=fields;
    return true;
}

#endif
