#ifndef MARVEL_PLAYER_IDLE_INPUTS_H
#define MARVEL_PLAYER_IDLE_INPUTS_H
#include <stdbool.h>

typedef enum MarvelIdleAction {
    MARVEL_IDLE_SWAP,MARVEL_IDLE_DODGE_BLOCK,MARVEL_IDLE_RISE,MARVEL_IDLE_LAUNCH,
    MARVEL_IDLE_FALL,MARVEL_IDLE_JUMP,MARVEL_IDLE_LIGHT,MARVEL_IDLE_POWER,
    MARVEL_IDLE_SPECIAL,MARVEL_IDLE_CHECK_HEAVY,MARVEL_IDLE_SHOULD_HEAVY
} MarvelIdleAction;

typedef enum MarvelIdleLightReply {
    MARVEL_IDLE_LIGHT_ERROR,MARVEL_IDLE_LIGHT_DECLINED,MARVEL_IDLE_LIGHT_STARTED
} MarvelIdleLightReply;

typedef struct MarvelIdleInputsOps {
    /* Actions match current game observations. For Swap/Power/Special and
     * CheckHeavy this callback may dispatch that actual action as part of
     * setting taken=true. Return false for an unsupported source query,
     * distinct from returning true with taken=false. Fall means
     * !frozen && !IsOnGround. */
    bool (*try_action)(void *,MarvelIdleAction,bool *taken);
    /* Original Marvel FSM ID. Do not pass the number as a native state. */
    bool (*enter_state)(void *,unsigned);
    bool (*dispatch_dodge_or_block)(void *);
    /* Resolve live standard index, call TryStartAttack, and only on success
     * clear the index before entering attack. On rejection go to movement,
     * not to Power/Special. */
    MarvelIdleLightReply (*dispatch_light)(void *);
    bool (*fsm_has_changed)(void *,bool *changed);
    bool (*select_movement)(void *,float,bool);
} MarvelIdleInputsOps;

/* Existing reached input-dispatch span of the real Player.Idle owner.
 * Keep its operations stable during the visit; only try_action is needed
 * at entry, and each other capability is required only if truly reached.
 * True is a completed branch visit, not automatic gameplay readiness or
 * proof of a loaded level. False can follow prior real queries or effects;
 * never treat it as an untaken action, default branch or replay request. */
bool marvel_player_idle_inputs_dispatch(const MarvelIdleInputsOps *ops,void *ctx,
                                         float dt,bool movement_flag);
#endif
