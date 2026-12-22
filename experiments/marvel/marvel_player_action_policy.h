#ifndef MARVEL_PLAYER_ACTION_POLICY_H
#define MARVEL_PLAYER_ACTION_POLICY_H

#include <stdbool.h>
#include "marvel_gameplay_controller_refs.h"

typedef struct { uint64_t value; } MarvelPlayerActionActor;

typedef enum {
    MARVEL_PLAYER_ACTION_HELD,
    MARVEL_PLAYER_ACTION_JUST_PRESSED,
    MARVEL_PLAYER_ACTION_JUST_RELEASED,
    MARVEL_PLAYER_ACTION_RELEASED
} MarvelPlayerActionQuery;

typedef struct {
    void *ctx;
    /* Read this actual actor's controller through its backing PlayerInfo.
     * True with zero is known null, not an unavailable product binding. */
    bool (*read_controller)(void *, MarvelPlayerActionActor, MarvelGameplayController *);
    bool (*read_active_player_object)(void *, MarvelPlayerActionActor, bool *);
    /* Observe the original MainHUD type gate (including derived HUDs).
     * A genuine null result of that cast means unpaused without reading
     * Paused; a missing Scene, HUD observation, or provider does not by
     * itself establish that cast result. On a real MainHUD, the provider
     * must preserve the source receiver resolution and actual Paused
     * read, without assuming a captured or refreshed receiver here. */
    bool (*read_main_hud_paused)(void *, MarvelPlayerActionActor, bool *paused);
    /* Call the real controller on this exact already-selected action ref
     * with its original query. Own/pin receiver and ref for the call.
     * Do not use stock mapped input, a raw trigger, or !held as a fallback. */
    bool (*query_controller)(void *, MarvelGameplayController, MarvelGameplayActionRef,
                             MarvelPlayerActionQuery, bool *);
} MarvelPlayerActionOps;

/* The caller preserves the actual actor and the already selected action
 * ref across the entire query.
 * This is Player's admission/order only, not action selection or a new poll.
 * Successful false is an observed quiet/gated result. Unavailable is false
 * from this function with out unchanged. */
bool marvel_player_query_action(const MarvelPlayerActionOps *, MarvelPlayerActionActor,
                                MarvelGameplayActionRef, MarvelPlayerActionQuery, bool *);

#endif
