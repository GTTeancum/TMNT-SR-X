#ifndef MARVEL_SPAWN_COMPLETE_PARTICIPANT_NOTICE_H
#define MARVEL_SPAWN_COMPLETE_PARTICIPANT_NOTICE_H

#include "marvel_scene_participants.h"

typedef enum {
    MARVEL_SPAWN_NOTICE_NOT_OBSERVED,
    MARVEL_SPAWN_NOTICE_NOT_COMPLETE,
    MARVEL_SPAWN_NOTICE_GENUINELY_COMPLETE
} MarvelSpawnNoticeObservation;

typedef enum {
    MARVEL_SPAWN_NOTICE_UNAVAILABLE,
    MARVEL_SPAWN_NOTICE_SKIPPED,
    MARVEL_SPAWN_NOTICE_INCOMPLETE,
    MARVEL_SPAWN_NOTICE_RETURNED
} MarvelSpawnNoticeResult;

typedef struct {
    void *ctx;
    /* Original Scene2d.SpawnPlayer semantic notice on the same source
       receiver. Payload is the original PlayerInfo, not a Player body.
       This contract does not specify a native message ID or transport. */
    bool (*visit_original_spawn_notice)(void *, MarvelSceneIdentity scene,
                                         MarvelSceneIdentity participant,
                                         bool send_over_network, bool reliable);
} MarvelSpawnNoticeOps;

/* One genuine outer SpawnPlayer completion visit, after the original
   inner spawn and live final Active pass. Supply actual status evidence
   from this visit, not a zero-initialized status or body count.
   A known incomplete or refused visit does not send this notice.
   Keep this original Scene and participant retained for the call.
   Returned isn't proof of any receiver effect. There is no per-body
   event, network implementation, rollback or replay of the spawn. */
static inline MarvelSpawnNoticeResult marvel_spawn_complete_participant_notice(
    const MarvelSpawnNoticeOps *ops, MarvelSceneIdentity original_scene,
    MarvelSceneIdentity participant, MarvelSpawnNoticeObservation observed)
{
    if (!original_scene || !participant)
        return MARVEL_SPAWN_NOTICE_UNAVAILABLE;
    if (observed == MARVEL_SPAWN_NOTICE_NOT_COMPLETE)
        return MARVEL_SPAWN_NOTICE_SKIPPED;
    if (observed != MARVEL_SPAWN_NOTICE_GENUINELY_COMPLETE ||
        !ops || !ops->visit_original_spawn_notice)
        return MARVEL_SPAWN_NOTICE_UNAVAILABLE;

    return ops->visit_original_spawn_notice(ops->ctx, original_scene, participant, false, false)
        ? MARVEL_SPAWN_NOTICE_RETURNED : MARVEL_SPAWN_NOTICE_INCOMPLETE;
}

#endif
