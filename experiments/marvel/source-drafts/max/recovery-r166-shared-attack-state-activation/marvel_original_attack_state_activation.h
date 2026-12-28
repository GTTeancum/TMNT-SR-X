#ifndef MARVEL_ORIGINAL_ATTACK_STATE_ACTIVATION_H
#define MARVEL_ORIGINAL_ATTACK_STATE_ACTIVATION_H

#include "marvel_original_player_energy.h"
#include "marvel_original_standard_attack.h"

typedef struct MarvelOriginalAttackDirection { float x,y; } MarvelOriginalAttackDirection;
typedef struct MarvelOriginalAttackNullableBool { bool present,value; } MarvelOriginalAttackNullableBool;

/* Original Player.CheckChangeDirection #9703, SetupCheckHeavyAttack #9728,
 * BaseStateAttack constructor #9793 and StateAttack wrapper #9794.
 * Caller supplies an actual retained source receiver and actual phase/
 * state occurrence. No input, selected row, actor, phase or state created. */
typedef struct MarvelOriginalAttackStateOps {
    void *ctx;
    const MarvelOriginalStandardAttackOps *standard;
    const MarvelOriginalPlayerEnergyOps *audio; /* actual shared source audio/CharacterInfo callbacks */
    bool (*owns_player_method)(void *,const MarvelOriginalPlayerEnergyCall *);
    bool (*owns_state_attack)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,float);
    bool (*owns_base_attack_constructor)(void *,const MarvelOriginalPlayerEnergyCall *,float,bool,MarvelOriginalAttackNullableBool,bool);
    /* Actual reached source Player.GetDirection and virtual flip access;
     * provider owns raw controller/context/actor semantics. */
    bool (*direction)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalAttackDirection *);
    /* Actual common original Vector2.Length owner, same retained vector.
     * Shared with Jump source; no alternate guessed length semantics. */
    bool (*direction_length)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalAttackDirection,float *);
    bool (*set_flipped)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
    bool (*read_flipped)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*current_attack_step)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    /* Actual Character.CurrentAttack getter/setter; null typed row is
     * a genuine source result and must not be replaced by a default. */
    bool (*set_current_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef);
    bool (*current_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef *);
    bool (*combo_finisher_sound)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,MarvelOriginalEnergyRef *);
    bool (*set_local_timer)(void *,const MarvelOriginalPlayerEnergyCall *,float);
    bool (*set_was_state_interrupted)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
    bool (*check_power_attack)(void *,const MarvelOriginalPlayerEnergyCall *,bool,bool *);
    /* Actual resolved Character.StartAttack virtual with retained typed row
     * and source movement/boolean parameters. No damage/physics invented. */
    bool (*start_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef,bool,bool,bool,bool);
    bool (*set_initial_input_direction)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalAttackDirection);
    bool (*set_waiting_release_direction)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
    bool (*current_attack_damage_info)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*hero_swap_attacked)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*set_was_hero_swap_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool);
    bool (*set_time_since_last_attack)(void *,const MarvelOriginalPlayerEnergyCall *,float);
    bool (*set_attack_movement_state)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t);
    /* Actual shared BaseStateAttack nonconstructor method with all original
     * args. Its full Tick/Post/Exit bodies remain a separate source owner. */
    bool (*base_attack_nonconstructor)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,float,bool,MarvelOriginalAttackNullableBool,bool);
} MarvelOriginalAttackStateOps;

/* Success = original source body completed; false = unavailable/failed,
 * not a true gameplay transition or permission to retry prior effects. */
bool marvel_original_player_check_change_direction(const MarvelOriginalAttackStateOps *,
    const MarvelOriginalPlayerEnergyCall *);
bool marvel_original_player_setup_check_heavy_attack(const MarvelOriginalAttackStateOps *,
    const MarvelOriginalPlayerEnergyCall *);
bool marvel_original_player_base_attack_constructor(const MarvelOriginalAttackStateOps *,
    const MarvelOriginalPlayerEnergyCall *,float dt,bool arg3,MarvelOriginalAttackNullableBool movement,bool arg5);
bool marvel_original_player_state_attack(const MarvelOriginalAttackStateOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t phase,float dt);

#endif
