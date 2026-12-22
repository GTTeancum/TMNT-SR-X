#ifndef MARVEL_ARCADE_READY_PANEL_H
#define MARVEL_ARCADE_READY_PANEL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_ARCADE_READY_CONTINUE,
    MARVEL_ARCADE_READY_GAME_OVER
} MarvelArcadeReadyDestination;

typedef enum {
    MARVEL_ARCADE_READY_UNAVAILABLE,
    MARVEL_ARCADE_READY_INCOMPLETE,
    MARVEL_ARCADE_READY_TRANSITIONED
} MarvelArcadeReadyResult;

typedef struct {
    void *ctx;
    /* Actual GameInfo shared credits getter, including its Freeplay
     * behavior. Do not read per-player lives or raw hidden storage. */
    bool (*read_actual_continues)(void *,int32_t *);
    /* Change this same retained panel's actual authored state. The
     * destination is semantic, not a reusable native FSM number. */
    bool (*change_panel_state)(void *,MarvelArcadeReadyDestination);
} MarvelArcadeReadyOps;

/* Only the actual StateReady Arcade+FullyDead branch, after its
 * original live mode, roster and panel guards. Read the real credit
 * once, then choose one actual state. No spend, input, clock or
 * global result. An incomplete state transition must not be replayed. */
static inline MarvelArcadeReadyResult marvel_arcade_ready_enter_terminal_panel(
    const MarvelArcadeReadyOps *ops)
{
    if (!ops || !ops->read_actual_continues || !ops->change_panel_state)
        return MARVEL_ARCADE_READY_UNAVAILABLE;
    int32_t count;
    if (!ops->read_actual_continues(ops->ctx,&count))
        return MARVEL_ARCADE_READY_UNAVAILABLE;
    const MarvelArcadeReadyDestination dest =
        count>0 ? MARVEL_ARCADE_READY_CONTINUE : MARVEL_ARCADE_READY_GAME_OVER;
    return ops->change_panel_state(ops->ctx,dest) ? MARVEL_ARCADE_READY_TRANSITIONED :
                                                  MARVEL_ARCADE_READY_INCOMPLETE;
}
#endif
