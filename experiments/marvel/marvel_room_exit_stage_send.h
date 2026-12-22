#ifndef MARVEL_ROOM_EXIT_STAGE_SEND_H
#define MARVEL_ROOM_EXIT_STAGE_SEND_H

#include "marvel_room_exit_delays.h"

typedef enum {
    MARVEL_ROOM_EXIT_STAGE_SEND_UNAVAILABLE,
    MARVEL_ROOM_EXIT_STAGE_SEND_INCOMPLETE,
    MARVEL_ROOM_EXIT_STAGE_SEND_COMPLETE
} MarvelRoomExitStageSendResult;

typedef struct {
    void *ctx;
    /* One real draw from the original sender's shared gameplay RNG, at the
     * original GeneratePlayerDelays entry; not a new private seed. */
    bool (*draw_original_seed)(void *,int32_t *);
    bool (*read_live_max_players)(void *,int32_t *);
    /* Publish these exact generated values on the actual exit payload:
     * its owner copies the values or retains the same storage through
     * the payload's true lifetime. Then synchronously deliver the original
     * local room-exit message using its genuine receiver order/eligibility. */
    bool (*send_with_delays)(void *,const void *door,const float *,size_t);
    bool (*set_actual_door_active)(void *,const void *door,bool);
} MarvelRoomExitStageSendOps;

/* This is the already authorized Stage-backed sender phase only, after
 * original Trigger notification/once/active/authority handling, with an
 * authenticated payload owner context, not necessarily a completed payload.
 * No movement-delay gate, alternative sender, stock seat loop, network
 * transport or new RNG. The exact door survives the synchronous callbacks.
 * Delay storage is disjoint from the ops and door and must remain valid
 * and undisturbed through the real payload ownership step. A true send
 * means the original call returned normally. Incomplete may
 * follow the real draw or dispatch; don't retry or fall back. */
static inline MarvelRoomExitStageSendResult marvel_room_exit_stage_send(
    const MarvelRoomExitStageSendOps *ops,const void *retained_door,
    float *delay_storage,size_t capacity)
{
    if (!ops || !retained_door || !delay_storage || !capacity ||
        !ops->draw_original_seed || !ops->read_live_max_players ||
        !ops->send_with_delays || !ops->set_actual_door_active)
        return MARVEL_ROOM_EXIT_STAGE_SEND_UNAVAILABLE;

    int32_t seed,max_players;
    size_t written;
    if (!ops->draw_original_seed(ops->ctx,&seed) ||
        !ops->read_live_max_players(ops->ctx,&max_players) ||
        !marvel_room_exit_delay_array(seed,max_players,delay_storage,capacity,&written) ||
        !ops->send_with_delays(ops->ctx,retained_door,delay_storage,written) ||
        !ops->set_actual_door_active(ops->ctx,retained_door,false))
        return MARVEL_ROOM_EXIT_STAGE_SEND_INCOMPLETE;
    return MARVEL_ROOM_EXIT_STAGE_SEND_COMPLETE;
}
#endif
