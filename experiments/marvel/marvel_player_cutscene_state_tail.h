#ifndef MARVEL_PLAYER_CUTSCENE_STATE_TAIL_H
#define MARVEL_PLAYER_CUTSCENE_STATE_TAIL_H

#include "stage01_live.h"

typedef enum MarvelStage01PlayerCutsceneLockFact {
    MARVEL_NY_PLAYER_CUTSCENE_LOCK_UNOBSERVED,
    MARVEL_NY_PLAYER_CUTSCENE_LOCK_ABSENT,
    MARVEL_NY_PLAYER_CUTSCENE_LOCK_PRESENT
} MarvelStage01PlayerCutsceneLockFact;

typedef enum MarvelStage01PlayerCutsceneTickResult {
    MARVEL_NY_PLAYER_CUTSCENE_TICK_UNAVAILABLE,
    MARVEL_NY_PLAYER_CUTSCENE_TIMER_VISITED,
    MARVEL_NY_PLAYER_CUTSCENE_TICK_INCOMPLETE,
    MARVEL_NY_PLAYER_CUTSCENE_SOURCE_STATE5_RETURNED
} MarvelStage01PlayerCutsceneTickResult;

/* Bound by the original Marvel FSM provider to that same actual Player's
 * true source state-5 request. A normal return is not a claim of state
 * installation or control. It receives no numeric native state operand. */
typedef bool (*MarvelStage01RequestSourceState5)(void *, MarvelStage01Id);

/* Only at the reached timer tail of the actual Player.StateCutscene.Tick.
 * The ordinary actor scheduler owns the real dt and earlier body/state
 * effects. The observed current lock and local timer are from this same
 * actor and visit; no outer cutscene/visibility/camera fact supplies them.
 * Caller retains the same actor, current state context and actual timer
 * storage (not scratch to be committed later). Absence means the actual
 * lock was observed null, not that the provider failed or was skipped.
 *
 * Run instead of the original timer tail, not alongside another timer
 * or regular native state Tick for the same visit. Do not equate Marvel
 * state 5 to native PLAYER_STATE_LAND or choose native Idle here. Missing
 * or failed reached transition after the real store is incomplete and
 * never a request to replay this actor's Tick. */
static inline MarvelStage01PlayerCutsceneTickResult
marvel_stage01_player_cutscene_state_tail(
    MarvelStage01Id actual_player, MarvelStage01PlayerCutsceneLockFact lock,
    float actual_actor_dt, float *actual_local_timer,
    void *ctx, MarvelStage01RequestSourceState5 request_original_state5)
{
    if (!actual_player || !actual_local_timer ||
        (lock != MARVEL_NY_PLAYER_CUTSCENE_LOCK_ABSENT &&
         lock != MARVEL_NY_PLAYER_CUTSCENE_LOCK_PRESENT))
        return MARVEL_NY_PLAYER_CUTSCENE_TICK_UNAVAILABLE;

    if (!marvel_stage01_player_unlock_tick(
            lock == MARVEL_NY_PLAYER_CUTSCENE_LOCK_PRESENT,
            actual_actor_dt, actual_local_timer))
        return MARVEL_NY_PLAYER_CUTSCENE_TIMER_VISITED;
    if (!request_original_state5 || !request_original_state5(ctx, actual_player))
        return MARVEL_NY_PLAYER_CUTSCENE_TICK_INCOMPLETE;
    return MARVEL_NY_PLAYER_CUTSCENE_SOURCE_STATE5_RETURNED;
}

#endif
