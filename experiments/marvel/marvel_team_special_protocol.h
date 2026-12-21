#ifndef MARVEL_TEAM_SPECIAL_PROTOCOL_H
#define MARVEL_TEAM_SPECIAL_PROTOCOL_H

#include "scene.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    MARVEL_TS_READY = 85, MARVEL_TS_SYNC_WAITING = 86, MARVEL_TS_CANCEL = 87,
    MARVEL_TS_REQUEST_EXECUTE = 88, MARVEL_TS_EXECUTE = 89
};
/* Byte PlayerID namespace bounds the admitted locally assembled readiness list. */
enum { MARVEL_TS_IDS_MAX = 256 };

typedef struct {
    uint8_t *bytes;             /* caller-owned capacity; separate waiting and activated storage */
    uint16_t count, capacity;   /* caller-owned state on the actual Player */
} MarvelTeamIDs;
typedef struct {
    SceneObject *object;
    const void *player_info;    /* exact opaque native GamePlayerInfo, valid during message */
    uint8_t player_id;
    bool is_network_player;
    bool is_local_host_info;    /* equality to the real local host GamePlayerInfo */
    bool network_uid_is_host;   /* nullable/unknown must be false, compare actual host UID */
} MarvelTeamIdentity;

typedef struct {
    uint8_t ids[MARVEL_TS_IDS_MAX];
    uint16_t count;
    int32_t random_value;
    const void *player_info;    /* request or successful solo cancellation only */
} MarvelTeamMsg;

typedef struct {
    Scene *scene;
    MarvelTeamIdentity self;
    bool network_connected;
    bool active, ko;            /* current dynamic owner/scene state at receipt */
    bool *held, *released, *ready;
    MarvelTeamIDs *waiting, *activated;
    void *actor;
} MarvelTeamOwner;

typedef struct {
    void *ctx;
    /* Borrow payload for synchronous scene dispatch; preserve send-over-network and reliable flags. */
    void (*send)(void *, Scene *, SceneObject *, int, const MarvelTeamMsg *, bool, bool);
    int32_t (*next_stock_random_int)(void *);
    void (*clear_special_release_buffer)(void *, void *actor);
    /* Completion is distinct from gameplay acceptance. False may follow
     * effects already emitted; it does not authorize cleanup or replay. */
    bool (*start_special)(void *, void *actor, bool team, bool *accepted);
    void (*stop_special_hold_without_cancel)(void *, void *actor);
    /* Initiator only: complete the authored cue, then read the actual live
     * activated list for VO. The packet supplies its random value, not that
     * list. True may mean a proven silent outcome; false must not be replayed. */
    bool (*accepted_team_activation)(void *, void *actor, int32_t packet_random);
} MarvelTeamOps;

typedef struct {
    void *ctx;
    /* Return false for unavailable evidence, not an observed up action. */
    bool (*read_action_level)(void *, bool *);
    bool (*read_in_special_state)(void *, bool *);
    bool (*read_release_duration)(void *, float *);
} MarvelSpecialReleaseOps;

/* Owned Special branch only: after Power in the admitted UpdateBackBuffers
 * visit. Caller already proved controller and authority and handled the
 * cutscene branch. These are the actor's effective input-history fields,
 * not the Team Special message's held flag. Read from the existing input
 * sample; no second poll. False may follow writes, and is not replayable.
 * The held fields, latch and the authored slot-2 timer must not alias. */
static inline bool marvel_ts_sample_special_release(const MarvelSpecialReleaseOps *ops,
    bool *was_held, bool *held, const bool *already_released, float *slot2)
{
    if (!ops || !ops->read_action_level || !ops->read_in_special_state ||
        !was_held || !held || !already_released || !slot2)
        return false;
    *was_held=*held;
    bool triggered=false;
    if (!ops->read_action_level(ops->ctx,&triggered)) return false;
    *held=triggered;
    bool in_special=false;
    if (!ops->read_in_special_state(ops->ctx,&in_special)) return false;
    if (in_special) *held=false;
    if (*was_held && !*held && !*already_released) {
        float duration;
        if (!ops->read_release_duration ||
            !ops->read_release_duration(ops->ctx,&duration))
            return false;
        *slot2=duration;
    }
    return true;
}

static inline bool marvel_ts_list_valid(const MarvelTeamIDs *list)
{
    return list && list->bytes && list->capacity <= MARVEL_TS_IDS_MAX &&
           list->count <= list->capacity;
}
static inline bool marvel_ts_owner_valid(const MarvelTeamOwner *o)
{
    return o && o->scene && o->self.object && o->self.player_info && o->actor &&
           o->held && o->released && o->ready &&
           marvel_ts_list_valid(o->waiting) && marvel_ts_list_valid(o->activated) &&
           o->waiting != o->activated && o->waiting->bytes != o->activated->bytes;
}
static inline int marvel_ts_find(const MarvelTeamIDs *list, uint8_t id)
{
    for (uint16_t i = 0; i < list->count; ++i)
        if (list->bytes[i] == id) return (int)i;
    return -1;
}
/* Local actor RequestSpecialActivationFreeze, separate from the team
 * message receipt. The bonus is the actual receiver's live bonus flag.
 * On the true branch sample the receiver's activated-list reference before
 * obtaining its fresh PlayerInfo.PlayerID; read that same retained list's
 * contents only after the ID read. Do not use the packet/ready seat snapshot.
 * No non-match clears an existing request. The caller owns the actor request
 * byte, and pins the actual actor/request storage and the captured list
 * with its backing through the ID read and membership test. A genuine
 * empty list still uses the existing valid list storage. Unavailable is not
 * proof of nonmembership. This is not the scene timer claim or frame pause. */
typedef struct {
    void *ctx;
    bool (*read_activated_reference)(void *, const MarvelTeamIDs **);
    bool (*read_live_player_id)(void *, uint8_t *);
} MarvelTeamFreezeRequestOps;

static inline bool marvel_ts_request_activation_freeze(bool team_bonus,
    const MarvelTeamFreezeRequestOps *ops, bool *requested)
{
    if (!team_bonus)
        return true;
    if (!ops || !ops->read_activated_reference || !ops->read_live_player_id)
        return false;

    const MarvelTeamIDs *activated = NULL;
    uint8_t id;
    if (!ops->read_activated_reference(ops->ctx, &activated) ||
        !ops->read_live_player_id(ops->ctx, &id) || !marvel_ts_list_valid(activated))
        return false;
    if (marvel_ts_find(activated, id) < 0)
        return true;
    if (!requested)
        return false;
    *requested = true;
    return true;
}

static inline void marvel_ts_send(const MarvelTeamOwner *o, const MarvelTeamOps *ops,
    int message, const MarvelTeamMsg *data, bool send_over_network, bool reliable)
{
    ops->send(ops->ctx, o->scene, o->self.object, message, data, send_over_network, reliable);
}
static inline bool marvel_ts_announce_after_valid_hold(MarvelTeamOwner *o, const MarvelTeamOps *ops)
{
    if (!marvel_ts_owner_valid(o) || !ops || !ops->send || *o->released) return false;
    if (*o->ready && marvel_ts_find(o->waiting, o->self.player_id) >= 0) return true;
    marvel_ts_send(o, ops, MARVEL_TS_READY, NULL, true, true);
    *o->ready = true;    /* after synchronous 85 fanout, exactly like UpdateSpecialHold */
    return true;
}
/* Only after the real pre-release gates and one successful slot-2 consume
 * for this same actor and invocation. Never rerun the latch check or replay.
 * True means completed: requested_or_started is false for a genuine solo
 * decline, true for a sent request or a completed start. */
static inline bool marvel_ts_dispatch_accepted_release(MarvelTeamOwner *o,
    const MarvelTeamOps *ops, bool *requested_or_started)
{
    if (!requested_or_started || !marvel_ts_owner_valid(o) || !ops)
        return false;
    if (*o->ready && o->waiting->count > 1) {
        if (!ops->send) return false;
        const MarvelTeamMsg msg = {.player_info = o->self.player_info};
        marvel_ts_send(o, ops, MARVEL_TS_REQUEST_EXECUTE, &msg, true, true);
        *requested_or_started=true; /* request, not confirmed start */
        return true;
    }
    bool accepted=false;
    if (!ops->start_special || !ops->start_special(ops->ctx, o->actor, false, &accepted))
        return false;
    *requested_or_started=accepted;
    return true;
}
static inline bool marvel_ts_send_cancel(MarvelTeamOwner *o, const MarvelTeamOps *ops, bool solo_start)
{
    if (!marvel_ts_owner_valid(o) || !ops || !ops->send) return false;
    if (solo_start) {
        const MarvelTeamMsg msg = {.player_info = o->self.player_info};
        marvel_ts_send(o, ops, MARVEL_TS_CANCEL, &msg, true, true);
    } else if (*o->ready) {
        marvel_ts_send(o, ops, MARVEL_TS_CANCEL, NULL, false, false);
    }
    return true;
}

typedef enum {
    MARVEL_TS_EVENT_UNHANDLED,
    MARVEL_TS_EVENT_COMPLETE,
    MARVEL_TS_EVENT_INCOMPLETE
} MarvelTeamEventResult;

/* Call only on the admitted typed message path. Only UNHANDLED permits
 * native fallback; INCOMPLETE may have emitted effects and is not replayable. */
static inline MarvelTeamEventResult marvel_ts_handle_player_event(MarvelTeamOwner *o, const MarvelTeamOps *ops,
    int message, const MarvelTeamIdentity *sender, const MarvelTeamMsg *msg)
{
    if (message < MARVEL_TS_READY || message > MARVEL_TS_EXECUTE)
        return MARVEL_TS_EVENT_UNHANDLED;
    if (!marvel_ts_owner_valid(o) || !ops) return MARVEL_TS_EVENT_INCOMPLETE;
    /* A non-null sender here means an actual admitted Player in same scene. 86 does
     * not require a Player sender in stock; its typed payload is independently validated. */
    const bool same_object = sender && sender->object == o->self.object;
    switch (message) {
    case MARVEL_TS_READY: {
        if (!sender || !sender->object || !sender->player_info) return MARVEL_TS_EVENT_INCOMPLETE;
        const bool coordinator = !o->network_connected ? o->self.is_local_host_info :
            (o->self.is_network_player && o->self.network_uid_is_host);
        const int found = marvel_ts_find(o->waiting, sender->player_id);
        if ((coordinator && !ops->send) ||
            (found < 0 && o->waiting->count == o->waiting->capacity)) return MARVEL_TS_EVENT_INCOMPLETE;
        if (found < 0) o->waiting->bytes[o->waiting->count++] = sender->player_id;
        if (same_object) *o->held = true;
        if (coordinator) {
            MarvelTeamMsg response = {.count = o->waiting->count};
            memcpy(response.ids, o->waiting->bytes, response.count);
            marvel_ts_send(o, ops, MARVEL_TS_SYNC_WAITING, &response, true, true);
        }
        return MARVEL_TS_EVENT_COMPLETE;
    }
    case MARVEL_TS_SYNC_WAITING:
        if (!msg || msg->count > o->waiting->capacity) return MARVEL_TS_EVENT_INCOMPLETE;
        o->waiting->count = 0;                  /* Clear then AddRange, preserve order */
        memcpy(o->waiting->bytes, msg->ids, msg->count);
        o->waiting->count = msg->count;
        return MARVEL_TS_EVENT_COMPLETE;
    case MARVEL_TS_CANCEL: {
        if (!sender || !sender->object || !sender->player_info ||
            !ops->clear_special_release_buffer) return MARVEL_TS_EVENT_INCOMPLETE;
        ops->clear_special_release_buffer(ops->ctx, o->actor);
        *o->released = true;
        *o->ready = false;
        const int found = marvel_ts_find(o->waiting, sender->player_id);
        if (found >= 0) {
            const uint16_t idx = (uint16_t)found;
            memmove(o->waiting->bytes + idx, o->waiting->bytes + idx + 1u,
                    (size_t)(o->waiting->count - idx - 1u));
            --o->waiting->count;
        }
        if (same_object) *o->held = false;
        return MARVEL_TS_EVENT_COMPLETE;
    }
    case MARVEL_TS_REQUEST_EXECUTE: {
        if (!sender || !sender->object) return MARVEL_TS_EVENT_INCOMPLETE;
        const bool coordinator = o->self.is_local_host_info &&
            (!o->network_connected || !o->self.is_network_player || o->self.network_uid_is_host);
        if (!coordinator || !o->active) return MARVEL_TS_EVENT_COMPLETE;
        if (!ops->send || !ops->next_stock_random_int) return MARVEL_TS_EVENT_INCOMPLETE;
        const int32_t rng = ops->next_stock_random_int(ops->ctx);
        MarvelTeamMsg response = {.count = o->waiting->count, .random_value = rng};
        memcpy(response.ids, o->waiting->bytes, response.count);
        marvel_ts_send(o, ops, MARVEL_TS_EXECUTE, &response, true, true);
        return MARVEL_TS_EVENT_COMPLETE;
    }
    case MARVEL_TS_EXECUTE: {
        if (!sender || !sender->object || !msg ||
            msg->count > o->activated->capacity) return MARVEL_TS_EVENT_INCOMPLETE;
        /* Retail clears/replaces these BEFORE filtering sender or release latch. */
        o->waiting->count = 0;
        o->activated->count = 0;
        memcpy(o->activated->bytes, msg->ids, msg->count);
        o->activated->count = msg->count;
        /* Provider must attest this post-list observation from live identities.
         * Offline and connected-local callers both require local host PlayerInfo. */
        const bool sender_ok = o->network_connected && sender->is_network_player ?
            sender->network_uid_is_host : sender->is_local_host_info;
        if (!sender_ok || *o->released) return MARVEL_TS_EVENT_COMPLETE;
        if (!ops->clear_special_release_buffer) return MARVEL_TS_EVENT_INCOMPLETE;
        ops->clear_special_release_buffer(ops->ctx, o->actor);
        *o->released = true;
        if (!*o->ready || o->ko || marvel_ts_find(o->activated, o->self.player_id) < 0) {
            if (!ops->stop_special_hold_without_cancel) return MARVEL_TS_EVENT_INCOMPLETE;
            ops->stop_special_hold_without_cancel(ops->ctx, o->actor);
            return MARVEL_TS_EVENT_COMPLETE;
        }
        const bool team = o->activated->count > 1;
        bool accepted=false;
        if (!ops->start_special ||
            !ops->start_special(ops->ctx, o->actor, team, &accepted))
            return MARVEL_TS_EVENT_INCOMPLETE;
        if (!accepted) {
            if (!ops->stop_special_hold_without_cancel) return MARVEL_TS_EVENT_INCOMPLETE;
            ops->stop_special_hold_without_cancel(ops->ctx, o->actor);
            return MARVEL_TS_EVENT_COMPLETE;
        }
        if (team && same_object &&
            (!ops->accepted_team_activation ||
             !ops->accepted_team_activation(ops->ctx, o->actor, msg->random_value)))
            return MARVEL_TS_EVENT_INCOMPLETE;
        *o->ready = false;
        return MARVEL_TS_EVENT_COMPLETE;
    }
    default:
        return MARVEL_TS_EVENT_UNHANDLED;
    }
}
#endif
