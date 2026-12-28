#ifndef MARVEL_ORIGINAL_TRY_START_ATTACK_H
#define MARVEL_ORIGINAL_TRY_START_ATTACK_H

#include "marvel_original_player_energy.h"
#include "marvel_original_standard_attack.h"

/* Original Player.TryStartAttack #9725. R161 actual source energy owner
 * is shared, including the source's separate repeated authority/drop-in
 * check inside #9722. This layer supplies no input or attack row. */
typedef struct MarvelOriginalTryStartAttackOps {
    void *ctx;
    const MarvelOriginalPlayerEnergyOps *energy;
    /* Actual nonnull typed PlayerAttackStats argument, from a reached
     * original typed row provider (not a global fallback/default row). */
    bool (*owns_typed_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef);
    bool (*attack_energy_cost)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef,int32_t *);
} MarvelOriginalTryStartAttackOps;

typedef enum MarvelOriginalAttackStartStatus {
    MARVEL_ORIGINAL_ATTACK_UNAVAILABLE=0,
    MARVEL_ORIGINAL_ATTACK_NO_AUTHORITY,
    MARVEL_ORIGINAL_ATTACK_NULL_ROW,
    MARVEL_ORIGINAL_ATTACK_DROPPING_IN,
    MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED,
    MARVEL_ORIGINAL_ATTACK_ACCEPTED
} MarvelOriginalAttackStartStatus;
typedef struct MarvelOriginalAttackStartResult {
    MarvelOriginalAttackStartStatus status;
    /* R161 exact outcome if #9722 was reached/completed. */
    MarvelOriginalPlayerEnergyResult energy;
} MarvelOriginalAttackStartResult;

/* C true = original source method completed; only ACCEPTED means
 * source true. C false = unavailable/failed, never source refusal. */
bool marvel_original_player_try_start_attack(const MarvelOriginalTryStartAttackOps *,
    const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef attack,bool old_school_allowed,
    MarvelOriginalAttackStartResult *);

/* Exact original CheckIdleInputs #9678 attack-decision subsection
 * (009a..010c). Earlier source predicates must have genuinely declined;
 * this helper owns just the reached virtual ShouldAttack decision and
 * positive standard branch, not the full Idle/Walk/Sprint controller. */
typedef struct MarvelOriginalIdleAttackOps {
    void *ctx;
    const MarvelOriginalStandardAttackOps *standard;
    const MarvelOriginalTryStartAttackOps *start;
    bool (*owns_idle_attack_occurrence)(void *,const MarvelOriginalPlayerEnergyCall *,float,bool);
    /* Actual resolved original ShouldAttack: includes source buffer
     * consumption/authority/control/etc. Do not synthesize a positive. */
    bool (*should_attack)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*read_current_attack_step)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    bool (*write_current_attack_step)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t);
    bool (*read_fsm)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    /* Invoke the genuinely owned actual source FSM.ChangeState; state11
     * constructor/provider must already qualify. No direct enum write. */
    bool (*change_state)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t);
    /* Actual original virtual SelectMovementState #9670, using the same
     * original dt and bool argument, only after genuine TryStart false. */
    bool (*select_movement_state)(void *,const MarvelOriginalPlayerEnergyCall *,float,bool);
} MarvelOriginalIdleAttackOps;
typedef enum MarvelOriginalIdleAttackResult {
    MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE=0,
    MARVEL_ORIGINAL_IDLE_ATTACK_NOT_REQUESTED, /* continue original nonattack branches */
    MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT, /* actual false -> SelectMovementState */
    MARVEL_ORIGINAL_IDLE_ATTACK_STARTED /* actual true -> reset step and request source state11 */
} MarvelOriginalIdleAttackResult;

/* This transport uses the actual shared #9660 / #9097 virtual owner and
 * #9725 / #9722 resource owner. Returns false on unavailable callbacks, no
 * fallback branch or success claim. Partial source side effects are not
 * automatically rolled back or retried by the caller. */
bool marvel_original_player_check_idle_attack(const MarvelOriginalIdleAttackOps *,
    const MarvelOriginalPlayerEnergyCall *,float dt,bool select_idle_if_still,MarvelOriginalIdleAttackResult *);

#endif
