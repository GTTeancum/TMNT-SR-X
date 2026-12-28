#ifndef MARVEL_ORIGINAL_BASE_ATTACK_NONCONSTRUCTOR_H
#define MARVEL_ORIGINAL_BASE_ATTACK_NONCONSTRUCTOR_H

#include "marvel_original_attack_state_activation.h"
#include "marvel_original_try_start_attack.h"
#include "marvel_original_switch_hero.h"
#include "marvel_original_character_update_attack.h"

/* Original Player.BaseStateAttack #9793 nonconstructor phases. Shared
 * exact source methods are reused; genuinely resolved method callbacks
 * are retained for other original owners (no guessed derived branch). */
typedef struct MarvelOriginalBaseAttackOps {
    void *ctx;
    const MarvelOriginalAttackStateOps *state; /* R166 actual direction, step, fields, power */
    const MarvelOriginalIdleAttackOps *idle;   /* R163 actual predicate, FSM, movement */
    const MarvelOriginalTryStartAttackOps *try_start; /* R163/R161 */
    const MarvelOriginalStandardAttackOps *standard; /* R162 virtual lookup/count */
    const MarvelOriginalHeroSwapOps *swap; /* R164 shared request/buffer/cutscene/controller */
    const MarvelOriginalSwitchHeroOps *switch_target; /* R165 actual TeamSwapTarget getter */
    const MarvelOriginalCharacterUpdateAttackOps *update; /* R170 actual UpdateAttack */
    const MarvelOriginalCharacterStopAttackOps *stop; /* R169 actual common StopAttack bodies */
    bool (*owns_nonconstructor)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,float,bool,MarvelOriginalAttackNullableBool,bool);
    bool (*handle_melee_deflect)(void *,const MarvelOriginalPlayerEnergyCall *);
    bool (*special_attack_state)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    bool (*fsm_is_state)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t,bool *);
    bool (*fsm_previous_state)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*fsm_next_state)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*is_in_aerial_attack)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*is_double_jump)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*check_heavy_attack)(void *,const MarvelOriginalPlayerEnergyCall *,float,bool,bool,bool *);
    bool (*set_force_heavy_fully_charged)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
    bool (*handle_movement)(void *,const MarvelOriginalPlayerEnergyCall *,float,bool,bool,bool *);
    /* Actual CurrentPlayerAttack (#9508 isinst) and virtual
     * HasStandardAttack (#9661/#9099). No guessed typed membership. */
    bool (*current_player_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef *);
    bool (*has_standard_attack)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef,bool *);
    bool (*is_frozen)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*damage_info_has_hit)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,bool *);
    bool (*can_interrupt_special_after_hit)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*current_attack_phase)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    bool (*is_jump_cancellable)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalStandardAttackRef,bool *);
    bool (*increment_back_buffer)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t,float);
    bool (*should_jump)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*active_player_object)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    /* Exact source Assert.Throw(condition, original diagnostic) occurrence. */
    bool (*assert_next_attack_state)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
    bool (*hero_swap_cancel_power_window)(void *,const MarvelOriginalPlayerEnergyCall *,float *);
    bool (*is_on_ground)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*should_power_attack)(void *,const MarvelOriginalPlayerEnergyCall *,bool,bool *);
    bool (*should_special_attack)(void *,const MarvelOriginalPlayerEnergyCall *,bool,bool *);
    bool (*start_special)(void *,const MarvelOriginalPlayerEnergyCall *,bool,bool *);
    bool (*should_dodge_block_parry)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    bool (*defense)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,int32_t *);
    bool (*do_dodge_or_roundoff)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalAttackDirection);
    bool (*attack_movement_state)(void *,const MarvelOriginalPlayerEnergyCall *,int32_t *);
    bool (*sprint)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef *);
    bool (*sprint_start)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,const MarvelSourceReleaseController *);
    bool (*sprint_update)(void *,const MarvelOriginalPlayerEnergyCall *,MarvelOriginalEnergyRef,float,bool);
    bool (*do_sprint_check)(void *,const MarvelOriginalPlayerEnergyCall *,bool,bool *);
    bool (*prevent_pit_falloff)(void *,const MarvelOriginalPlayerEnergyCall *);
    bool (*is_next_state_attack_state)(void *,const MarvelOriginalPlayerEnergyCall *,bool *);
    /* Actual Player-class-resolved StopAttack MethodDef row. R169 implements
     * inherited Player #9720 (which calls Character #5464); actual derived
     * #4633 requires its exact original callback. Do not route a resolved
     * Player virtual call to Character/Enemy body or unknown method. */
    bool (*resolve_stop_attack)(void *,const MarvelOriginalPlayerEnergyCall *,unsigned *);
    bool (*stop_attack_override)(void *,const MarvelOriginalPlayerEnergyCall *,unsigned,bool);
    bool (*set_hero_swap_attacked)(void *,const MarvelOriginalPlayerEnergyCall *,bool);
} MarvelOriginalBaseAttackOps;

/* Nonconstructor phases only. C true = original source occurrence
 * completed/returned, not a claim of gameplay. C false = unavailable/
 * failed actual provider (including partial effects), never retry/fallback. */
bool marvel_original_player_base_attack_nonconstructor(const MarvelOriginalBaseAttackOps *,
    const MarvelOriginalPlayerEnergyCall *,int32_t phase,float dt,bool enable_interrupt_with_dodge,
    MarvelOriginalAttackNullableBool force_moving,bool change_max_speed);

#endif
