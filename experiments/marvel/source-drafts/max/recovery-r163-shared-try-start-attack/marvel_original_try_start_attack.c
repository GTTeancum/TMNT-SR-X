#include "marvel_original_try_start_attack.h"
#include <math.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

/* Verify source occurrence, not an original method getter. The R161
 * shared method independently qualifies its own reached occurrence. */
static bool qualified(const MarvelOriginalTryStartAttackOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    return o && o->energy && c && c->actor && c->fixed_hero && c->player_info && c->source_visit &&
        o->energy->owns_call && o->energy->owns_call(o->energy->ctx,c);
}

bool marvel_original_player_try_start_attack(const MarvelOriginalTryStartAttackOps *o,
    const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalStandardAttackRef attack,bool old_school_allowed,
    MarvelOriginalAttackStartResult *result)
{
    if (!result) return false;
    *result=(MarvelOriginalAttackStartResult){MARVEL_ORIGINAL_ATTACK_UNAVAILABLE,MARVEL_ORIGINAL_ENERGY_UNAVAILABLE};
    /* #9725 authority, nonnull argument, then actor drop-in; short
     * circuits exactly before cost and the separate #9722 call. */
    bool yes;
    if (!qualified(o,c) || !CALL(o->energy,authority,c,&yes)) return false;
    if (!yes) {
        result->status=MARVEL_ORIGINAL_ATTACK_NO_AUTHORITY;
        return true;
    }
    if (!attack) {
        result->status=MARVEL_ORIGINAL_ATTACK_NULL_ROW;
        return true;
    }
    if (!CALL(o->energy,spawn_dropping_in,c,&yes)) return false;
    if (yes) {
        result->status=MARVEL_ORIGINAL_ATTACK_DROPPING_IN;
        return true;
    }
    int32_t cost;
    if (!CALL(o,owns_typed_attack,c,attack) || !CALL(o,attack_energy_cost,c,attack,&cost)) return false;
    MarvelOriginalPlayerEnergyResult energy;
    if (!marvel_original_player_try_consume_energy(o->energy,c,cost,old_school_allowed,&energy)) return false;
    switch (energy) {
    case MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY:
    case MARVEL_ORIGINAL_ENERGY_DROPPING_IN:
    case MARVEL_ORIGINAL_ENERGY_INSUFFICIENT:
        result->status=MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED;
        break;
    case MARVEL_ORIGINAL_ENERGY_INFINITE:
    case MARVEL_ORIGINAL_ENERGY_CONSUMED:
    case MARVEL_ORIGINAL_ENERGY_HP_CONSUMED:
        result->status=MARVEL_ORIGINAL_ATTACK_ACCEPTED;
        break;
    default:return false;
    }
    result->energy=energy;
    return true;
}

bool marvel_original_player_check_idle_attack(const MarvelOriginalIdleAttackOps *o,
    const MarvelOriginalPlayerEnergyCall *c,float dt,bool select_idle_if_still,MarvelOriginalIdleAttackResult *result)
{
    if (!result) return false;
    *result=MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE;
    bool yes;
    if (!o || !c || !c->actor || !c->fixed_hero || !c->player_info || !c->source_visit ||
        !isfinite(dt) || dt<0.f || !CALL(o,owns_idle_attack_occurrence,c,dt,select_idle_if_still) ||
        !CALL(o,should_attack,c,&yes)) return false;
    if (!yes) {
        *result=MARVEL_ORIGINAL_IDLE_ATTACK_NOT_REQUESTED;
        return true; /* original 00ce, subsequent power/special/heavy */
    }

    /* #9678 actual current attack step then virtual GetStandardAttack;
     * the selection lease is the same exact reached actor/source visit,
     * not a selected-index lookup or substitute actor. */
    const MarvelOriginalStandardAttackCall selection={
        c->actor,c->fixed_hero,c->character_info,c->source_visit
    };
    int32_t step;
    MarvelOriginalStandardAttackRef attack;
    if (!CALL(o,read_current_attack_step,c,&step) ||
        !marvel_original_player_get_standard_attack(o->standard,&selection,step,&attack)) return false;
    MarvelOriginalAttackStartResult start;
    if (!marvel_original_player_try_start_attack(o->start,c,attack,false,&start)) return false;

    if (start.status==MARVEL_ORIGINAL_ATTACK_ACCEPTED) {
        MarvelOriginalEnergyRef fsm=0;
        /* Original writes current attack step before the actual FSM
         * getter and source state change. Do not assign state directly. */
        if (!CALL(o,write_current_attack_step,c,0) || !CALL(o,read_fsm,c,&fsm) || !fsm ||
            !CALL(o,change_state,c,fsm,11)) return false;
        *result=MARVEL_ORIGINAL_IDLE_ATTACK_STARTED;
        return true;
    }
    switch (start.status) {
    case MARVEL_ORIGINAL_ATTACK_NO_AUTHORITY:
    case MARVEL_ORIGINAL_ATTACK_NULL_ROW:
    case MARVEL_ORIGINAL_ATTACK_DROPPING_IN:
    case MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED:
        /* Original 00b7 branches directly to 0104 on actual false,
         * skipping subsequent power/special/heavy tests. */
        if (!CALL(o,select_movement_state,c,dt,select_idle_if_still)) return false;
        *result=MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT;
        return true;
    default:return false;
    }
}

#undef CALL
