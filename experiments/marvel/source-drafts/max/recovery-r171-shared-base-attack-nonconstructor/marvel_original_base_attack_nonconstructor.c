#include "marvel_original_base_attack_nonconstructor.h"
#include <limits.h>
#include <math.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,name,c) ((o)->name && (o)->name((o)->ctx,(c)))

static bool direction(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalAttackDirection *d)
{return o->state && CALL(o->state,direction,c,d);}
static bool authority(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *yes)
{return o->try_start && o->try_start->energy && CALL(o->try_start->energy,authority,c,yes);}
static bool fsm(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *r)
{*r=0;return o->idle && CALL(o->idle,read_fsm,c,r) && *r;}
static bool change_state(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t state)
{
    MarvelOriginalEnergyRef r;
    return fsm(o,c,&r) && CALL(o->idle,change_state,c,r,state);
}
static bool in_state(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t state,bool *yes)
{
    MarvelOriginalEnergyRef r;
    return fsm(o,c,&r) && CALL(o,fsm_is_state,c,r,state,yes);
}
static int32_t increment(int32_t n)
{
    uint32_t bits=(uint32_t)n+UINT32_C(1);
    return bits<=(uint32_t)INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));
}
static MarvelOriginalStandardAttackCall selection(const MarvelOriginalPlayerEnergyCall *c)
{return (MarvelOriginalStandardAttackCall){c->actor,c->fixed_hero,c->character_info,c->source_visit};}
static bool count(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *n)
{
    MarvelOriginalStandardAttackCall s=selection(c);
    return marvel_original_player_get_standard_attack_count(o->standard,&s,n);
}
static bool read_step(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *step)
{return o->state && CALL(o->state,current_attack_step,c,step);}
static bool should_attack(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *yes)
{return o->idle && CALL(o->idle,should_attack,c,yes);}
static bool check_power(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *yes)
{return o->state && CALL(o->state,check_power_attack,c,false,yes);}
static bool phase_23(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *yes)
{
    int32_t p;
    if (!CALL(o,current_attack_phase,c,&p)) return false;
    if (p==2) {
        *yes=true;
        return true;
    }
    if (!CALL(o,current_attack_phase,c,&p)) return false;
    *yes=p==3;
    return true;
}
static bool buffer_active(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t slot,bool *yes)
{
    float v;
    if (!o->swap || !CALL(o->swap,read_back_buffer,c,slot,&v)) return false;
    *yes=v>0.f; /* original IsBackBufferActive(slot,false) */
    return true;
}
/* #9793 00a8..010e. Source early heavy branches short circuit before
 * UpdateAttack; actual special FSM state and aerial predicates reread. */
static bool heavy_prefix(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,float dt,bool *returned)
{
    bool yes,special,aerial;
    MarvelOriginalEnergyRef r;
    int32_t state;
    *returned=false;
    if (!authority(o,c,&yes)) return false;
    if (!yes) return true;
    if (!CALL0(o,handle_melee_deflect,c) || !fsm(o,c,&r) ||
        !CALL(o,special_attack_state,c,&state) || !CALL(o,fsm_is_state,c,r,state,&special) ||
        !CALL(o,is_in_aerial_attack,c,&aerial)) return false;
    if (!aerial) {
        if (!CALL(o,check_heavy_attack,c,dt,false,special,&yes)) return false;
        if (yes) {
            if (!fsm(o,c,&r) || !CALL(o,fsm_previous_state,c,r,&state) ||
                !CALL(o,set_force_heavy_fully_charged,c,state==12)) return false;
            *returned=true;
            return true;
        }
    }
    if (!CALL(o,is_in_aerial_attack,c,&aerial)) return false;
    if (aerial) {
        bool doubled;
        if (!CALL(o,is_double_jump,c,&doubled)) return false;
        if (!doubled) {
            if (!CALL(o,check_heavy_attack,c,dt,true,false,&yes)) return false;
            if (yes) *returned=true;
        }
    }
    return true;
}
/* #9793 0152..0180. Actual virtual HasStandardAttack, current/count,
 * then fresh current step and shared signed virtual selection. */
static bool next_standard(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalStandardAttackRef *candidate)
{
    MarvelOriginalStandardAttackRef current;
    bool member;
    int32_t step,n;
    *candidate=0;
    if (!CALL(o,current_player_attack,c,&current) || !CALL(o,has_standard_attack,c,current,&member)) return false;
    if (!member) return true;
    if (!read_step(o,c,&step) || !count(o,c,&n)) return false;
    if (step>=n-1) return true;
    if (!read_step(o,c,&step)) return false;
    MarvelOriginalStandardAttackCall s=selection(c);
    return marvel_original_player_get_standard_attack(o->standard,&s,increment(step),candidate);
}
/* #9793 0180..01e8. The stack-retained initial authority&&!frozen
 * gate is distinct from later hit/phase interruption eligibility. */
static bool interrupt_gate(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *swap_gate,bool *interrupt)
{
    bool yes,frozen;
    *swap_gate=*interrupt=false;
    if (!authority(o,c,&yes)) return false;
    if (!yes) return true;
    if (!CALL(o,is_frozen,c,&frozen)) return false;
    if (frozen) return true;
    *swap_gate=true;
    MarvelOriginalEnergyRef damage=0;
    if (!o->state || !CALL(o->state,current_attack_damage_info,c,&damage)) return false;
    if (damage) {
        if (!CALL(o,damage_info_has_hit,c,damage,&yes)) return false;
        if (!yes) return true;
    }
    if (!in_state(o,c,16,&yes)) return false;
    if (yes) {
        if (!CALL(o,can_interrupt_special_after_hit,c,&yes)) return false;
        if (!yes) return true;
    }
    return phase_23(o,c,interrupt);
}
/* #9793 01f5..0256: source current typed player attack is retained in
 * local across these branches. Frozen buffer renewal separate from jump. */
static bool jump_gate(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,float dt,bool interrupt,bool *returned)
{
    MarvelOriginalStandardAttackRef row;
    bool yes,active,doubled;
    *returned=false;
    if (!CALL(o,current_player_attack,c,&row) || !CALL(o,is_frozen,c,&yes)) return false;
    if (yes) {
        if (!buffer_active(o,c,3,&active)) return false;
        if (active) {
            if (!row || !CALL(o,is_jump_cancellable,c,row,&yes)) return false;
            if (yes) {
                if (!CALL(o,is_double_jump,c,&doubled)) return false;
                if (!doubled && !CALL(o,increment_back_buffer,c,3,dt)) return false;
            }
        }
    }
    if (interrupt) {
        if (!row || !CALL(o,is_jump_cancellable,c,row,&yes)) return false;
        if (yes) {
            if (!CALL(o,is_double_jump,c,&doubled)) return false;
            if (!doubled) {
                if (!CALL(o,should_jump,c,&yes)) return false;
                if (yes) {
                    if (!change_state(o,c,8)) return false;
                    *returned=true;
                }
            }
        }
    }
    return true;
}
/* #9793 0257..02f0. Preserve repeated ShouldAttack, including original
 * nonshort-circuit OR with nullable team target, and return after any
 * genuine combo request even when energy refuses it. */
static bool combo_gate(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,
    MarvelOriginalStandardAttackRef candidate,bool can_combo,bool complete,bool *returned)
{
    bool request=false,yes;
    *returned=false;
    if (can_combo) {
        if (!should_attack(o,c,&request)) return false;
        if (!request) {
            if (!CALL(o,active_player_object,c,&yes)) return false;
            request=!yes;
        }
    }
    if (!request && complete && can_combo) {
        bool target=false;
        if (!CALL(o,active_player_object,c,&yes)) return false;
        if (!yes) {
            MarvelOriginalEnergyRef enemy=0;
            if (!marvel_original_player_get_team_swap_target(o->switch_target,c,&enemy)) return false;
            target=enemy!=0;
        }
        if (!should_attack(o,c,&yes)) return false; /* non-short-circuit */
        request=yes||target;
    }
    if (!request) return true;
    MarvelOriginalAttackStartResult start;
    if (!marvel_original_player_try_start_attack(o->try_start,c,candidate,false,&start)) return false;
    if (start.status==MARVEL_ORIGINAL_ATTACK_ACCEPTED) {
        int32_t step,n;
        if (!read_step(o,c,&step) || !count(o,c,&n)) return false;
        yes=step<n-1;
        if (!CALL(o,assert_next_attack_state,c,yes)) return false;
        if (yes) {
            if (!read_step(o,c,&step) || !o->idle ||
                !CALL(o->idle,write_current_attack_step,c,increment(step)) || !change_state(o,c,11)) return false;
        }
    } else switch(start.status) {
    case MARVEL_ORIGINAL_ATTACK_NO_AUTHORITY:
    case MARVEL_ORIGINAL_ATTACK_NULL_ROW:
    case MARVEL_ORIGINAL_ATTACK_DROPPING_IN:
    case MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED:break;
    default:return false;
    }
    *returned=true;
    return true;
}
/* #9793 02f1..0373. Source ShouldPower/Special(true) are separately
 * evaluated whenever interrupt is true, even when phase eligibility
 * is false. Preserve actual source callback consumption. */
static bool power_special(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,bool interrupt,bool *returned)
{
    float window;
    bool yes,eligible=false,ground,aerial,requested;
    *returned=false;
    if (!CALL(o,hero_swap_cancel_power_window,c,&window)) return false;
    if (window>=0.f) {
        if (!check_power(o,c,&yes)) return false;
        if (yes) {*returned=true;return true;}
    }
    if (!CALL(o,is_on_ground,c,&ground)) return false;
    if (!ground) return true;
    if (!CALL(o,is_in_aerial_attack,c,&aerial)) return false;
    if (!aerial && !phase_23(o,c,&eligible)) return false;
    requested=false;
    if (interrupt && !CALL(o,should_power_attack,c,true,&requested)) return false;
    if (eligible && requested) {
        if (!check_power(o,c,&yes)) return false;
        if (yes) {*returned=true;return true;}
    }
    requested=false;
    if (interrupt && !CALL(o,should_special_attack,c,true,&requested)) return false;
    if (eligible && requested) {
        if (!CALL(o,start_special,c,false,&yes)) return false;
        if (yes) *returned=true;
    }
    return true;
}
/* #9793 0374..03e2. The frozen buffer extension is unconditional
 * relative to the computed dodge interrupt gate. */
static bool dodge_gate(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,float dt,bool enabled,bool *returned)
{
    bool allowed=false,yes,aerial,frozen,active;
    *returned=false;
    if (enabled) {
        if (!authority(o,c,&yes)) return false;
        if (yes) {
            if (!CALL(o,is_frozen,c,&frozen)) return false;
            if (!frozen) {
                if (!CALL(o,is_in_aerial_attack,c,&aerial)) return false;
                allowed=!aerial;
            }
        }
    }
    if (!CALL(o,is_frozen,c,&frozen)) return false;
    if (frozen) {
        if (!buffer_active(o,c,4,&active)) return false;
        if (active && !CALL(o,increment_back_buffer,c,4,dt)) return false;
    }
    if (!allowed) return true;
    if (!CALL(o,should_dodge_block_parry,c,&yes)) return false;
    if (!yes) return true;
    MarvelOriginalEnergyRef ci=0;
    int32_t defense;
    if (!o->try_start || !o->try_start->energy ||
        !CALL(o->try_start->energy,current_character,c,&ci) || !ci || ci!=c->character_info ||
        !CALL(o,defense,c,ci,&defense)) return false;
    if (!defense) {
        MarvelOriginalAttackDirection d;
        if (!direction(o,c,&d) || !CALL(o,do_dodge_or_roundoff,c,d)) return false;
    } else if (!change_state(o,c,35)) return false;
    *returned=true;
    return true;
}
static bool movement_state(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *out)
{return CALL(o,attack_movement_state,c,out);}
static bool write_movement_state(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t n)
{return o->state && CALL(o->state,set_attack_movement_state,c,n);}
/* #9793 03e3..04ca. Source initial direction local (not forceMoving)
 * drives attack-movement enum and Sprint lifecycle on authority. */
static bool update_movement_state(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,
    float dt,bool moving,bool interrupt)
{
    int32_t state;
    if (!movement_state(o,c,&state)) return false;
    if (moving) {
        bool reverse=state==4;
        if (!reverse) {
            if (!movement_state(o,c,&state)) return false;
            reverse=state==5;
        }
        if (reverse) {
            if (!write_movement_state(o,c,2)) return false;
        } else {
            if (!movement_state(o,c,&state)) return false;
            if (state!=1 && !write_movement_state(o,c,3)) return false;
        }
    } else {
        if (state==1) {
            if (!write_movement_state(o,c,5)) return false;
        } else {
            if (!movement_state(o,c,&state)) return false;
            if (state!=5) {
                if (!movement_state(o,c,&state)) return false;
                if (state!=4 && !write_movement_state(o,c,6)) return false;
            }
        }
    }
    MarvelOriginalEnergyRef sprint=0;
    const MarvelSourceReleaseController *controller=0;
    if (!CALL(o,sprint,c,&sprint) || !sprint || !o->swap ||
        !CALL(o->swap,current_controller,c,&controller) || !CALL(o,sprint_start,c,sprint,controller)) return false;
    sprint=0;
    if (!CALL(o,sprint,c,&sprint) || !sprint || !movement_state(o,c,&state) ||
        !CALL(o,sprint_update,c,sprint,dt,state!=6) || !movement_state(o,c,&state)) return false;
    bool phase,ignored;
    if (state==3) {
        if (!phase_23(o,c,&phase)) return false;
        if (phase && interrupt && !CALL(o,do_sprint_check,c,true,&ignored)) return false;
    } else {
        if (!movement_state(o,c,&state)) return false;
        if (state==6) {
            if (!phase_23(o,c,&phase)) return false;
            if (phase && interrupt && !CALL(o,do_sprint_check,c,false,&ignored)) return false;
        }
    }
    return true;
}
static bool tick(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c,float dt,bool enable_dodge,
    MarvelOriginalAttackDirection initial,bool moving,bool change_max_speed)
{
    bool returned,complete,yes,ignored;
    if (!heavy_prefix(o,c,dt,&returned)) return false;
    if (returned) return true;
    const MarvelOriginalCharacterStartCall cc={c->actor,c->source_visit};
    if (!marvel_original_character_update_attack(o->update,&cc,dt,0,&complete)) return false;
    if (!complete) {
        MarvelOriginalEnergyRef cutscene=0;
        if (!o->swap || !CALL(o->swap,current_cutscene,c,&cutscene)) return false;
        complete=cutscene!=0;
    }
    if (!CALL(o,handle_movement,c,dt,false,change_max_speed,&ignored) || !authority(o,c,&yes)) return false;
    if (yes) {
        /* Original Math.Sign(initial.X) then HorizontalValue getter,
         * both ignored by source. NaN Sign faults, never synthesize. */
        if (isnan(initial.x) || !o->state || !CALL(o->state,read_flipped,c,&ignored)) return false;
        MarvelOriginalStandardAttackRef candidate;
        bool swap_gate,interrupt;
        if (!next_standard(o,c,&candidate) || !interrupt_gate(o,c,&swap_gate,&interrupt)) return false;
        bool can_combo=interrupt && candidate!=0;
        if (swap_gate) {
            MarvelOriginalHeroSwapResult swap;
            if (!marvel_original_player_check_hero_swap(o->swap,c,&swap)) return false;
            if (swap.status==MARVEL_ORIGINAL_SWAP_SWITCHED) return true;
        }
        if (!jump_gate(o,c,dt,interrupt,&returned)) return false;
        if (returned) return true;
        if (!combo_gate(o,c,candidate,can_combo,complete,&returned)) return false;
        if (returned) return true;
        if (!power_special(o,c,interrupt,&returned)) return false;
        if (returned) return true;
        if (!dodge_gate(o,c,dt,enable_dodge,&returned)) return false;
        if (returned) return true;
        moving=initial.x!=0.f || initial.y!=0.f;
        if (!update_movement_state(o,c,dt,moving,interrupt)) return false;
    }
    /* #9793 04cb..04fd. Actual fresh authority and physical ground. */
    if (!complete) return true;
    if (!authority(o,c,&yes)) return false;
    if (!yes) return true;
    if (!CALL(o,is_on_ground,c,&yes)) return false;
    if (!yes) return change_state(o,c,9);
    if (!CALL(o,do_sprint_check,c,moving,&yes)) return false;
    return yes || (o->idle && CALL(o->idle,select_movement_state,c,dt,true));
}
static bool exit_attack(const MarvelOriginalBaseAttackOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    bool continuing;
    unsigned method=0;
    if (!CALL(o,is_next_state_attack_state,c,&continuing) || !CALL(o,resolve_stop_attack,c,&method)) return false;
    const MarvelOriginalCharacterStartCall cc={c->actor,c->source_visit};
    if (method==9720) {
        if (!marvel_original_player_stop_attack(o->stop,&cc,continuing)) return false;
    } else if (method==4633) {
        if (!CALL(o,stop_attack_override,c,method,continuing)) return false;
    } else return false; /* actual Player virtual slot, no base flattening */
    MarvelOriginalEnergyRef r;
    int32_t next;
    return fsm(o,c,&r) && CALL(o,fsm_next_state,c,r,&next) &&
        (next==3 || CALL(o,set_hero_swap_attacked,c,false));
}
bool marvel_original_player_base_attack_nonconstructor(const MarvelOriginalBaseAttackOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t phase,float dt,bool enable_dodge,
    MarvelOriginalAttackNullableBool force_moving,bool change_max_speed)
{
    if (!o || !c || !c->actor || !c->fixed_hero || !c->player_info || !c->source_visit || phase==0 ||
        !isfinite(dt) || dt<0.f || !CALL(o,owns_nonconstructor,c,phase,dt,enable_dodge,force_moving,change_max_speed)) return false;
    MarvelOriginalAttackDirection d;
    if (!direction(o,c,&d)) return false;
    bool moving=force_moving.present?force_moving.value:(d.x!=0.f || d.y!=0.f);
    switch (phase) {
    case 1:return tick(o,c,dt,enable_dodge,d,moving,change_max_speed);
    case 2:return CALL0(o,prevent_pit_falloff,c);
    case 4:return exit_attack(o,c);
    default:return true; /* original source default and phase3 return */
    }
}

#undef CALL
#undef CALL0
