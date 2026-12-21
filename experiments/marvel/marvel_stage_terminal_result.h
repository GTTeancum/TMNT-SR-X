#ifndef MARVEL_STAGE_TERMINAL_RESULT_H
#define MARVEL_STAGE_TERMINAL_RESULT_H

#include "marvel_room_exit_request_policy.h"

typedef enum {
    MARVEL_STAGE_TERMINAL_NOT_THIS_PATH,
    MARVEL_STAGE_TERMINAL_UNAVAILABLE,
    MARVEL_STAGE_TERMINAL_INCOMPLETE,
    MARVEL_STAGE_TERMINAL_COMPLETE
} MarvelStageTerminalResult;

typedef struct {
    void *ctx;
    /* The Stage's actual GameInfo sender; must run its original result
     * assembly and synchronous dispatch. Not a null legacy message. */
    bool (*send_level_complete)(void *,bool mission_clear);
    /* The real Stage pending path receives null after the send, even if
     * a synchronous receiver has replaced that field in the meantime. */
    bool (*clear_pending_path)(void *);
} MarvelStageTerminalOps;

/* This leaf starts only at the admitted Stage.CompleteSceneSwitch phase,
 * after actual fade and transition delay. Target is the genuine typed
 * observation for that branch. Earlier DamageDisplay handling stays with its
 * original phase/owner. No scheduler, native ordinal sentinel, or
 * fallback switch. Retain the same Stage owner throughout. Incomplete can
 * follow an effect; never replay or turn it into a normal room switch. */
static inline MarvelStageTerminalResult marvel_stage_terminal_room_exit(
    MarvelRoomExitTarget target,const MarvelStageTerminalOps *ops)
{
    const MarvelRoomExitTargetKind kind=marvel_room_exit_target_kind(target);
    if (kind==MARVEL_ROOM_TARGET_UNAVAILABLE)
        return MARVEL_STAGE_TERMINAL_UNAVAILABLE;
    if (kind!=MARVEL_ROOM_TARGET_EMPTY)
        return MARVEL_STAGE_TERMINAL_NOT_THIS_PATH;
    if (!ops || !ops->send_level_complete || !ops->clear_pending_path)
        return MARVEL_STAGE_TERMINAL_UNAVAILABLE;
    if (!ops->send_level_complete(ops->ctx,true) ||
        !ops->clear_pending_path(ops->ctx))
        return MARVEL_STAGE_TERMINAL_INCOMPLETE;
    return MARVEL_STAGE_TERMINAL_COMPLETE;
}
#endif
