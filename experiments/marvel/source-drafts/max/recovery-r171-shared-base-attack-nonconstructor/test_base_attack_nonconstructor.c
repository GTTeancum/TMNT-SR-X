/* Abstract callback trace linking actual shared R163/R164/R165/R169/R170
 * method code. No product Player, input, state, attack or game effects. */
#include "marvel_original_base_attack_nonconstructor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

enum Event { OWN=1,DIR,AUTH,MELEE,FSM,SPECIAL_STATE,FSM_IS,AERIAL,HEAVY,PREVIOUS,FORCE_HEAVY,
 UOWN,UATTACK,UANIMATOR,UFOWN,UMOVING,UAIR,UALT,UINFO,UHOMING,UFINISHED,UNAME,UEQUAL,UPHASE,
 CUTSCENE,HANDLE_MOVEMENT,FLIPPED,CURRENT_PLAYER,HAS_STANDARD,STEP,SOWN,RESOLVE,LIST,COUNT,ITEM,
 FROZEN,DAMAGE,HIT,CAN_INTERRUPT,PHASE,SWAP_OWN,PLAYER,LIMIT,JUMP_CANCELLABLE,DOUBLE_JUMP,BUFFER,INCREMENT,SHOULD_JUMP,
 SHOULD_ATTACK,ACTIVE_PLAYER,TARGET_GRAB,TARGET_RETAIN,TARGET_CAST,EOWN,DROP,ROW_OWN,COST,EHERO,ENERGY,FACTOR,STATUS,HAS_STATUS,CHEAT,
 HAS_CHEAT,SET_ENERGY,ASSERT_NEXT,WRITE_STEP,CHANGE,WINDOW,CHECK_POWER,GROUND,SHOULD_POWER,SHOULD_SPECIAL,START_SPECIAL,
 SHOULD_DODGE,CHARACTER,DEFENSE,DODGE,MOVE_STATE,WRITE_MOVE,SPRINT,CTRL,SPRINT_START,SPRINT_UPDATE,DO_SPRINT,SELECT_MOVEMENT,
 PIT,NEXT_ATTACK,RESOLVE_STOP,STOP_OVERRIDE,STOP_PLAYER_OWN,TEAM_SETTINGS,USE_PASSIVE,STOP_CHAR_OWN,KEEP_DATA,NEXT_STATE,SET_SWAP_FLAG };
enum Ref { ACTOR=1,HERO=2,PLAYER_INFO=3,CHAR_INFO=4,ROW=5,NEXT_ROW=6,LIST_REF=7,FSM_REF=8,ANIMATOR=9,ANTIC_REF=10,LOOP_REF=11,
 RECOVERY_REF=12,DAMAGE_REF=13,SPRINT_REF=14,STATUS_REF=15,CHEAT_REF=16,ENEMY_REF=17 };
typedef struct Fixture {
    MarvelOriginalPlayerEnergyCall call;
    MarvelOriginalBaseAttackOps ops;MarvelOriginalAttackStateOps state;MarvelOriginalIdleAttackOps idle;
    MarvelOriginalTryStartAttackOps start;MarvelOriginalStandardAttackOps standard;MarvelOriginalPlayerEnergyOps energy;
    MarvelOriginalHeroSwapOps swap;MarvelOriginalSwitchHeroOps target;MarvelOriginalCharacterUpdateAttackOps update;
    MarvelOriginalCharacterStartAttackOps char_shared;MarvelOriginalCharacterStopAttackOps stop;
    int events[180],fail_at,auth_reads,deny_auth_at,deny_auth_through,aerial_reads,aerial_at,frozen_reads,frozen_at,active_reads,
        active_false_at,heavy_reads,heavy_at,should_attack_reads,should_attack_at,phase_reads,phase_override_at,
        handle_calls,swap_checks,power_predicates,special_predicates,buffer_increments,change_calls,select_calls,sprint_checks,
        move_writes,energy_writes,step_writes,stop_calls,swap_flag_writes,force_writes,count_reads,short_count_at;
    unsigned n,stop_resolution;
    int32_t phase,attack_phase,phase_override,current_step,movement_state,next_state,previous_state,last_change,last_step,energy_now,
        last_increment,character_defense;
    float dt,window;
    MarvelOriginalAttackNullableBool force_moving;
    MarvelOriginalAttackDirection initial;
    bool enable_dodge,change_max,member,damage,has_hit,jump_cancel,doubled,should_jump,ground,check_power,should_power,
        should_special,start_special,should_dodge,dodge_called,flipped,complete,cutscene,do_sprint,last_sprint_moving,old_keep,
        last_force,special_state,can_interrupt_special,pit_called,assert_called,assert_value,candidate_null;
} Fixture;
static bool event(Fixture*f,int k){assert(f->n<sizeof(f->events)/sizeof(*f->events));f->events[f->n++]=k;return f->fail_at!=(int)f->n;}
static bool p(Fixture*f,const MarvelOriginalPlayerEnergyCall*c,int k){assert(c==&f->call);return event(f,k);}
static bool sc(Fixture*f,const MarvelOriginalStandardAttackCall*c,int k){
    assert(c->actor==f->call.actor&&c->fixed_hero==f->call.fixed_hero&&c->character_info==f->call.character_info&&c->source_visit==f->call.source_visit);
    return event(f,k);
}
static bool cc(Fixture*f,const MarvelOriginalCharacterStartCall*c,int k){assert(c->actor==f->call.actor&&c->source_visit==f->call.source_visit);return event(f,k);}
#define P(k) Fixture*f=u;if(!p(f,c,k))return false
#define S(k) Fixture*f=u;if(!sc(f,c,k))return false
#define C(k) Fixture*f=u;if(!cc(f,c,k))return false
#define PBOOL(name,k,field) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(k);*out=f->field;return true;}
#define PREF(name,k,ref) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){P(k);*out=ref;return true;}
static bool own(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t phase,float dt,bool dodge,MarvelOriginalAttackNullableBool m,bool max){
    P(OWN);return phase==f->phase&&dt==f->dt&&dodge==f->enable_dodge&&m.present==f->force_moving.present&&m.value==f->force_moving.value&&max==f->change_max;
}
static bool direction(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalAttackDirection*out){P(DIR);*out=f->initial;return true;}
static bool authority(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(AUTH);f->auth_reads++;*out=f->auth_reads!=f->deny_auth_at&&f->auth_reads>f->deny_auth_through;return true;}
static bool melee(void*u,const MarvelOriginalPlayerEnergyCall*c){P(MELEE);return true;}
PREF(fsm,FSM,FSM_REF)
static bool special_state(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){P(SPECIAL_STATE);*out=16;return true;}
static bool fsm_is(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t s,bool*out){P(FSM_IS);assert(r==FSM_REF&&s==16);*out=f->special_state;return true;}
static bool aerial(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(AERIAL);f->aerial_reads++;*out=f->aerial_at>0&&f->aerial_reads>=f->aerial_at;return true;}
static bool heavy(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool air,bool special,bool*out){P(HEAVY);assert(dt==f->dt);(void)air;(void)special;f->heavy_reads++;*out=f->heavy_reads==f->heavy_at;return true;}
static bool previous(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){P(PREVIOUS);assert(r==FSM_REF);*out=f->previous_state;return true;}
static bool force(void*u,const MarvelOriginalPlayerEnergyCall*c,bool v){P(FORCE_HEAVY);f->force_writes++;f->last_force=v;return true;}
static bool uown(void*u,const MarvelOriginalCharacterStartCall*c,float dt,int32_t data_type){C(UOWN);return dt==f->dt&&data_type==0;}
static bool uattack(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){C(UATTACK);*out=ROW;return true;}
static bool uanimator(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){C(UANIMATOR);assert(r==ROW);*out=ANIMATOR;return true;}
static bool ufown(void*u,const MarvelOriginalCharacterStartCall*c){C(UFOWN);return true;}
static bool umoving(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){C(UMOVING);*out=false;return true;}
static bool uair(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){C(UAIR);*out=false;return true;}
static bool ualt(void*u,const MarvelOriginalCharacterStartCall*c,int32_t*out){C(UALT);*out=1;return true;}
static bool uinfo(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef r,int32_t flags,MarvelOriginalAttackAnimationInfo*out){C(UINFO);assert(a==ANIMATOR&&r==ROW&&!flags);*out=(MarvelOriginalAttackAnimationInfo){ANTIC_REF,LOOP_REF,{false,0},RECOVERY_REF};return true;}
static bool uhoming(void*u,const MarvelOriginalCharacterStartCall*c,int32_t type,MarvelOriginalAttackNullableFloat*out){C(UHOMING);assert(type==0);*out=(MarvelOriginalAttackNullableFloat){false,0};return true;}
static bool ufinished(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,bool*out){C(UFINISHED);assert(a==ANIMATOR);*out=f->complete;return true;}
static bool uname(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef*out){C(UNAME);assert(a==ANIMATOR);*out=f->complete?RECOVERY_REF:ANTIC_REF;return true;}
static bool uequal(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef b,int32_t comparison,bool*out){C(UEQUAL);assert(comparison==3);*out=a==b;return true;}
static bool uphase(void*u,const MarvelOriginalCharacterStartCall*c,int32_t*out){C(UPHASE);*out=3;return true;}
PREF(cutscene,CUTSCENE,f->cutscene?99:0)
static bool handle_movement(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool a,bool b,bool*out){P(HANDLE_MOVEMENT);assert(dt==f->dt&&!a&&b==f->change_max);f->handle_calls++;*out=false;return true;}
PBOOL(flipped,FLIPPED,flipped)
static bool current_player(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef*out){P(CURRENT_PLAYER);*out=ROW;return true;}
static bool has_standard(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef r,bool*out){P(HAS_STANDARD);assert(r==ROW);*out=f->member;return true;}
static bool step(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){P(STEP);*out=f->current_step;return true;}
static bool sown(void*u,const MarvelOriginalStandardAttackCall*c){S(SOWN);return true;}
static bool resolve(void*u,const MarvelOriginalStandardAttackCall*c,unsigned declared,unsigned*out){S(RESOLVE);assert(declared==9660||declared==9662);*out=declared;return true;}
static bool list(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackList k,MarvelOriginalStandardAttackRef*out){S(LIST);assert(k==MARVEL_ORIGINAL_STANDARD_COMBO);*out=LIST_REF;return true;}
static bool count(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t*out){S(COUNT);assert(r==LIST_REF);f->count_reads++;*out=f->count_reads==f->short_count_at?1:3;return true;}
static bool item(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t i,MarvelOriginalStandardAttackRef*out){S(ITEM);assert(r==LIST_REF&&i==f->current_step+1);*out=f->candidate_null?0:NEXT_ROW;return true;}
static bool frozen(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(FROZEN);f->frozen_reads++;*out=f->frozen_reads==f->frozen_at;return true;}
PREF(damage,DAMAGE,f->damage?DAMAGE_REF:0)
static bool has_hit(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,bool*out){P(HIT);assert(r==DAMAGE_REF);*out=f->has_hit;return true;}
PBOOL(can_interrupt_special,CAN_INTERRUPT,can_interrupt_special)
static bool phase(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){P(PHASE);f->phase_reads++;*out=f->phase_override_at>0&&f->phase_reads>=f->phase_override_at?f->phase_override:f->attack_phase;return true;}
static bool swap_own(void*u,const MarvelOriginalPlayerEnergyCall*c){P(SWAP_OWN);f->swap_checks++;return true;}
PREF(player,PLAYER,PLAYER_INFO)
static bool limit(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){P(LIMIT);assert(r==PLAYER_INFO);*out=1;return true;}
static bool cancellable(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef r,bool*out){P(JUMP_CANCELLABLE);assert(r==ROW);*out=f->jump_cancel;return true;}
PBOOL(doubled,DOUBLE_JUMP,doubled)
static bool buffer(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t slot,float*out){P(BUFFER);assert(slot==3||slot==4);*out=1.f;return true;}
static bool increment(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t slot,float dt){P(INCREMENT);assert((slot==3||slot==4)&&dt==f->dt);f->last_increment=slot;f->buffer_increments++;return true;}
PBOOL(should_jump,SHOULD_JUMP,should_jump)
static bool should_attack(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(SHOULD_ATTACK);f->should_attack_reads++;*out=f->should_attack_reads==f->should_attack_at;return true;}
static bool active(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(ACTIVE_PLAYER);f->active_reads++;*out=f->active_reads!=f->active_false_at;return true;}
PREF(target_grab,TARGET_GRAB,0)
PREF(target_retained,TARGET_RETAIN,ENEMY_REF)
static bool target_cast(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef g,MarvelOriginalEnergyRef*out){P(TARGET_CAST);*out=g;return true;}
static bool eown(void*u,const MarvelOriginalPlayerEnergyCall*c){P(EOWN);return true;}
static bool drop(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(DROP);*out=false;return true;}
static bool row_own(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef r){P(ROW_OWN);return r==NEXT_ROW;}
static bool cost(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef r,int32_t*out){P(COST);assert(r==NEXT_ROW);*out=10;return true;}
PREF(ehero,EHERO,HERO)
static bool energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){P(ENERGY);assert(r==HERO);*out=f->energy_now;return true;}
static bool factor(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,float*out){P(FACTOR);assert(r==HERO);*out=1.f;return true;}
PREF(status,STATUS,STATUS_REF)
static bool has_status(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){P(HAS_STATUS);assert(r==STATUS_REF&&code==3);*out=false;return true;}
PREF(cheat,CHEAT,CHEAT_REF)
static bool has_cheat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){P(HAS_CHEAT);assert(r==CHEAT_REF&&code==36);*out=false;return true;}
static bool set_energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t value){P(SET_ENERGY);assert(r==HERO&&value==f->energy_now-10);f->energy_writes++;return true;}
static bool assert_next(void*u,const MarvelOriginalPlayerEnergyCall*c,bool yes){P(ASSERT_NEXT);f->assert_called=true;f->assert_value=yes;return true;}
static bool write_step(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t v){P(WRITE_STEP);f->last_step=v;f->step_writes++;return true;}
static bool change(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t s){P(CHANGE);assert(r==FSM_REF);f->last_change=s;f->change_calls++;return true;}
static bool window(void*u,const MarvelOriginalPlayerEnergyCall*c,float*out){P(WINDOW);*out=f->window;return true;}
static bool check_power(void*u,const MarvelOriginalPlayerEnergyCall*c,bool arg,bool*out){P(CHECK_POWER);assert(!arg);*out=f->check_power;return true;}
PBOOL(ground,GROUND,ground)
static bool should_power(void*u,const MarvelOriginalPlayerEnergyCall*c,bool clear,bool*out){P(SHOULD_POWER);assert(clear);f->power_predicates++;*out=f->should_power;return true;}
static bool should_special(void*u,const MarvelOriginalPlayerEnergyCall*c,bool clear,bool*out){P(SHOULD_SPECIAL);assert(clear);f->special_predicates++;*out=f->should_special;return true;}
static bool start_special(void*u,const MarvelOriginalPlayerEnergyCall*c,bool arg,bool*out){P(START_SPECIAL);assert(!arg);*out=f->start_special;return true;}
PBOOL(should_dodge,SHOULD_DODGE,should_dodge)
PREF(character,CHARACTER,CHAR_INFO)
static bool defense(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ci,int32_t*out){P(DEFENSE);assert(ci==CHAR_INFO);*out=f->character_defense;return true;}
static bool dodge(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalAttackDirection d){P(DODGE);assert(d.x==f->initial.x&&d.y==f->initial.y);f->dodge_called=true;return true;}
static bool move_state(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){P(MOVE_STATE);*out=f->movement_state;return true;}
static bool write_move(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t v){P(WRITE_MOVE);f->move_writes++;f->movement_state=v;return true;}
PREF(sprint,SPRINT,SPRINT_REF)
static bool controller(void*u,const MarvelOriginalPlayerEnergyCall*c,const MarvelSourceReleaseController**out){P(CTRL);*out=NULL;return true;}
static bool sprint_start(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,const MarvelSourceReleaseController*ctrl){P(SPRINT_START);assert(r==SPRINT_REF&&!ctrl);return true;}
static bool sprint_update(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,float dt,bool moving){P(SPRINT_UPDATE);assert(r==SPRINT_REF&&dt==f->dt&&moving==(f->movement_state!=6));return true;}
static bool do_sprint(void*u,const MarvelOriginalPlayerEnergyCall*c,bool moving,bool*out){P(DO_SPRINT);f->sprint_checks++;f->last_sprint_moving=moving;*out=f->do_sprint;return true;}
static bool select(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool yes){P(SELECT_MOVEMENT);assert(dt==f->dt&&yes);f->select_calls++;return true;}
static bool pit(void*u,const MarvelOriginalPlayerEnergyCall*c){P(PIT);f->pit_called=true;return true;}
static bool next_attack(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){P(NEXT_ATTACK);*out=true;return true;}
static bool resolve_stop(void*u,const MarvelOriginalPlayerEnergyCall*c,unsigned*out){P(RESOLVE_STOP);*out=f->stop_resolution;return true;}
static bool stop_override(void*u,const MarvelOriginalPlayerEnergyCall*c,unsigned method,bool continuing){P(STOP_OVERRIDE);assert(method==4633&&continuing);f->stop_calls++;return true;}
static bool stop_pown(void*u,const MarvelOriginalCharacterStartCall*c){C(STOP_PLAYER_OWN);return true;}
static bool team_settings(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef v){C(TEAM_SETTINGS);assert(!v);return true;}
static bool use_passive(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){C(USE_PASSIVE);*out=false;return true;}
static bool stop_cown(void*u,const MarvelOriginalCharacterStartCall*c){C(STOP_CHAR_OWN);f->stop_calls++;return true;}
static bool keep_data(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){C(KEEP_DATA);*out=f->old_keep;return true;}
static bool next_state(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){P(NEXT_STATE);assert(r==FSM_REF);*out=f->next_state;return true;}
static bool set_swap_flag(void*u,const MarvelOriginalPlayerEnergyCall*c,bool yes){P(SET_SWAP_FLAG);assert(!yes);f->swap_flag_writes++;return true;}
#undef P
#undef S
#undef C
#undef PBOOL
#undef PREF
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,HERO,PLAYER_INFO,CHAR_INFO,88};
    f->state=(MarvelOriginalAttackStateOps){.ctx=f,.direction=direction,.read_flipped=flipped,.current_attack_step=step,.check_power_attack=check_power,
        .current_attack_damage_info=damage,.set_attack_movement_state=write_move};
    f->idle=(MarvelOriginalIdleAttackOps){.ctx=f,.should_attack=should_attack,.write_current_attack_step=write_step,.read_fsm=fsm,
        .change_state=change,.select_movement_state=select};
    f->energy=(MarvelOriginalPlayerEnergyOps){.ctx=f,.owns_call=eown,.authority=authority,.spawn_dropping_in=drop,.current_hero=ehero,
        .hero_energy=energy,.hero_energy_factor=factor,.status_effect_list=status,.has_status_effect=has_status,
        .cheat_manager=cheat,.cheat_is_active=has_cheat,.set_hero_energy=set_energy,.current_character=character};
    f->start=(MarvelOriginalTryStartAttackOps){f,&f->energy,row_own,cost};
    f->standard=(MarvelOriginalStandardAttackOps){.ctx=f,.owns_call=sown,.resolve_method=resolve,.read_list=list,.list_count=count,.player_attack_item=item};
    f->swap=(MarvelOriginalHeroSwapOps){.ctx=f,.energy=&f->energy,.owns_call=swap_own,.current_player_info=player,.hero_limit=limit,
        .current_cutscene=cutscene,.read_back_buffer=buffer,.current_controller=controller};
    f->target=(MarvelOriginalSwitchHeroOps){.ctx=f,.swap=&f->swap,.grab_instigator=target_grab,.cast_enemy=target_cast,.retained_team_swap_target=target_retained};
    f->char_shared=(MarvelOriginalCharacterStartAttackOps){.ctx=f,.started_in_movement=umoving,.started_in_air=uair,.alternate_counter=ualt,
        .attack_animator=uanimator,.attack_animation_info=uinfo};
    f->update=(MarvelOriginalCharacterUpdateAttackOps){.ctx=f,.shared=&f->char_shared,.owns_update_attack_body=uown,
        .owns_current_animation_flags_body=ufown,.current_attack=uattack,.homing_timer=uhoming,.animator_finished=ufinished,
        .current_animation_name=uname,.string_equals=uequal,.current_attack_phase=uphase};
    f->stop=(MarvelOriginalCharacterStopAttackOps){.ctx=f,.shared=&f->char_shared,.owns_character_stop_body=stop_cown,.owns_player_stop_body=stop_pown,
        .keep_attack_data_on_packet_read=keep_data,.set_current_team_swap_settings=team_settings,.use_passive_on_first_melee_attack=use_passive};
    f->ops=(MarvelOriginalBaseAttackOps){.ctx=f,.state=&f->state,.idle=&f->idle,.try_start=&f->start,.standard=&f->standard,
        .swap=&f->swap,.switch_target=&f->target,.update=&f->update,.stop=&f->stop,.owns_nonconstructor=own,
        .handle_melee_deflect=melee,.special_attack_state=special_state,.fsm_is_state=fsm_is,.fsm_previous_state=previous,.fsm_next_state=next_state,
        .is_in_aerial_attack=aerial,.is_double_jump=doubled,.check_heavy_attack=heavy,.set_force_heavy_fully_charged=force,.handle_movement=handle_movement,
        .current_player_attack=current_player,.has_standard_attack=has_standard,.is_frozen=frozen,.damage_info_has_hit=has_hit,
        .can_interrupt_special_after_hit=can_interrupt_special,.current_attack_phase=phase,.is_jump_cancellable=cancellable,.increment_back_buffer=increment,
        .should_jump=should_jump,.active_player_object=active,.assert_next_attack_state=assert_next,.hero_swap_cancel_power_window=window,
        .is_on_ground=ground,.should_power_attack=should_power,.should_special_attack=should_special,.start_special=start_special,
        .should_dodge_block_parry=should_dodge,.defense=defense,.do_dodge_or_roundoff=dodge,.attack_movement_state=move_state,
        .sprint=sprint,.sprint_start=sprint_start,.sprint_update=sprint_update,.do_sprint_check=do_sprint,.prevent_pit_falloff=pit,
        .is_next_state_attack_state=next_attack,.resolve_stop_attack=resolve_stop,.stop_attack_override=stop_override,.set_hero_swap_attacked=set_swap_flag};
    f->phase=1;f->attack_phase=2;f->dt=0.03125f;f->window=-1.f;f->movement_state=1;f->enable_dodge=true;f->change_max=true;
    f->ground=f->complete=f->has_hit=f->can_interrupt_special=f->old_keep=true;f->energy_now=50;f->stop_resolution=9720;
}
static bool run(Fixture*f){return marvel_original_player_base_attack_nonconstructor(&f->ops,&f->call,f->phase,f->dt,f->enable_dodge,f->force_moving,f->change_max);}
static void expect(Fixture*f,const int*e,size_t n){if(f->n!=n||memcmp(f->events,e,n*sizeof(*e))){fprintf(stderr,"MISMATCH n=%u expected=%zu\n",f->n,n);for(unsigned i=0;i<f->n;i++)fprintf(stderr,"%d,",f->events[i]);fprintf(stderr,"\n");for(size_t i=0;i<n;i++)fprintf(stderr,"%d,",e[i]);fprintf(stderr,"\n");assert(false);}}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define PRE OWN,DIR,AUTH,MELEE,FSM,SPECIAL_STATE,FSM_IS,AERIAL,HEAVY,AERIAL
#define UPDATE UOWN,UATTACK,UATTACK,UANIMATOR,UFOWN,UMOVING,UAIR,UALT,UINFO,UHOMING,UFINISHED,UNAME,UEQUAL,UPHASE,UPHASE,UNAME,UEQUAL,UNAME,UEQUAL
#define PREFIX PRE,UPDATE,HANDLE_MOVEMENT,AUTH,FLIPPED,CURRENT_PLAYER,HAS_STANDARD
#define INTERRUPT AUTH,FROZEN,DAMAGE,FSM,FSM_IS,PHASE
#define SWAP SWAP_OWN,PLAYER,LIMIT
#define JUMP CURRENT_PLAYER,FROZEN,JUMP_CANCELLABLE
#define PS WINDOW,GROUND,AERIAL,PHASE,SHOULD_POWER,SHOULD_SPECIAL
#define DODGE_SEQ AUTH,FROZEN,AERIAL,FROZEN,SHOULD_DODGE
#define MOVE MOVE_STATE,WRITE_MOVE,SPRINT,CTRL,SPRINT_START,SPRINT,MOVE_STATE,SPRINT_UPDATE,MOVE_STATE,MOVE_STATE
#define TAIL AUTH,GROUND,DO_SPRINT,SELECT_MOVEMENT
#define FULL PREFIX,INTERRUPT,SWAP,JUMP,PS,DODGE_SEQ,MOVE,TAIL
#define NEXT_STANDARD STEP,SOWN,RESOLVE,LIST,LIST,COUNT,STEP,SOWN,RESOLVE,LIST,LIST,COUNT,LIST,COUNT,LIST,ITEM
#define TRY EOWN,AUTH,DROP,ROW_OWN,COST,EOWN,AUTH,DROP,EHERO,ENERGY,EHERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,EHERO,EHERO,ENERGY,EHERO,FACTOR,SET_ENERGY
int main(void){
    Fixture f;unsigned n=0;
    init(&f);assert(run(&f)&&f.handle_calls==1&&f.swap_checks==1&&f.select_calls==1&&f.movement_state==5&&!f.change_calls);EXPECT(&f,FULL);n++;
    init(&f);f.heavy_at=1;f.previous_state=12;assert(run(&f)&&f.force_writes==1&&f.last_force&&!f.handle_calls);
    EXPECT(&f,OWN,DIR,AUTH,MELEE,FSM,SPECIAL_STATE,FSM_IS,AERIAL,HEAVY,FSM,PREVIOUS,FORCE_HEAVY);n++;
    init(&f);f.aerial_at=1;f.heavy_at=1;assert(run(&f)&&!f.force_writes&&!f.handle_calls);
    EXPECT(&f,OWN,DIR,AUTH,MELEE,FSM,SPECIAL_STATE,FSM_IS,AERIAL,AERIAL,DOUBLE_JUMP,HEAVY);n++;
    init(&f);f.damage=true;f.has_hit=false;assert(run(&f)&&f.swap_checks==1&&!f.power_predicates&&!f.special_predicates);
    EXPECT(&f,PREFIX,AUTH,FROZEN,DAMAGE,HIT,SWAP,CURRENT_PLAYER,FROZEN,WINDOW,GROUND,AERIAL,PHASE,DODGE_SEQ,MOVE,TAIL);n++;
    init(&f);f.aerial_at=3;f.should_power=f.should_special=true;assert(run(&f)&&f.power_predicates==1&&f.special_predicates==1&&f.select_calls==1);n++;
    init(&f);f.enable_dodge=false;f.frozen_at=3;assert(run(&f)&&f.buffer_increments==1&&f.last_increment==4&&f.select_calls==1);n++;
    init(&f);f.jump_cancel=true;f.should_jump=true;assert(run(&f)&&f.change_calls==1&&f.last_change==8&&!f.select_calls);n++;
    init(&f);f.should_dodge=true;f.character_defense=0;assert(run(&f)&&f.dodge_called&&!f.select_calls);n++;
    init(&f);f.should_dodge=true;f.character_defense=1;assert(run(&f)&&f.last_change==35&&!f.select_calls);n++;
    init(&f);f.member=true;f.should_attack_at=1;assert(run(&f)&&f.energy_writes==1&&f.step_writes==1&&f.last_step==1&&f.assert_called&&f.last_change==11&&!f.select_calls);
    EXPECT(&f,PREFIX,NEXT_STANDARD,INTERRUPT,SWAP,JUMP,SHOULD_ATTACK,TRY,STEP,SOWN,RESOLVE,LIST,LIST,COUNT,ASSERT_NEXT,STEP,WRITE_STEP,FSM,CHANGE);n++;
    init(&f);f.member=true;f.should_attack_at=1;f.short_count_at=4;assert(run(&f)&&f.energy_writes==1&&f.assert_called&&!f.assert_value&&!f.step_writes&&!f.change_calls&&!f.select_calls);n++;
    init(&f);f.member=true;f.candidate_null=true;assert(run(&f)&&!f.should_attack_reads&&!f.energy_writes&&f.select_calls==1);n++;
    init(&f);f.member=true;f.should_attack_at=1;f.deny_auth_at=4;assert(run(&f)&&!f.energy_writes&&!f.step_writes&&!f.select_calls&&!f.change_calls);
    EXPECT(&f,PREFIX,NEXT_STANDARD,INTERRUPT,SWAP,JUMP,SHOULD_ATTACK,EOWN,AUTH);n++;
    init(&f);f.member=true;f.active_false_at=2;assert(run(&f)&&f.should_attack_reads==2&&f.energy_writes==1&&f.last_change==11);
    EXPECT(&f,PREFIX,NEXT_STANDARD,INTERRUPT,SWAP,JUMP,SHOULD_ATTACK,ACTIVE_PLAYER,ACTIVE_PLAYER,SWAP_OWN,TARGET_GRAB,TARGET_RETAIN,SHOULD_ATTACK,TRY,STEP,SOWN,RESOLVE,LIST,LIST,COUNT,ASSERT_NEXT,STEP,WRITE_STEP,FSM,CHANGE);n++;
    init(&f);f.window=0;f.check_power=true;assert(run(&f)&&!f.select_calls&&!f.move_writes);n++;
    init(&f);f.should_special=true;f.start_special=true;assert(run(&f)&&!f.select_calls&&!f.move_writes);n++;
    init(&f);f.deny_auth_through=2;f.force_moving=(MarvelOriginalAttackNullableBool){true,true};assert(run(&f)&&f.select_calls==1&&f.last_sprint_moving);
    EXPECT(&f,OWN,DIR,AUTH,UPDATE,HANDLE_MOVEMENT,AUTH,TAIL);n++;
    init(&f);f.ground=false;assert(run(&f)&&f.last_change==9&&!f.select_calls);n++;
    init(&f);f.initial=(MarvelOriginalAttackDirection){1,0};f.movement_state=2;assert(run(&f)&&f.movement_state==3&&f.sprint_checks==2);n++;
    init(&f);f.initial=(MarvelOriginalAttackDirection){0,0};f.movement_state=2;assert(run(&f)&&f.movement_state==6&&f.sprint_checks==2);n++;
    init(&f);f.complete=false;assert(run(&f)&&!f.select_calls&&!f.change_calls);n++;
    init(&f);f.complete=false;f.cutscene=true;assert(run(&f)&&f.select_calls==1);n++;
    init(&f);f.phase=2;assert(run(&f)&&f.pit_called);EXPECT(&f,OWN,DIR,PIT);n++;
    init(&f);f.phase=3;assert(run(&f));EXPECT(&f,OWN,DIR);n++;
    init(&f);f.phase=4;assert(run(&f)&&f.stop_calls==1&&f.swap_flag_writes==1);
    EXPECT(&f,OWN,DIR,NEXT_ATTACK,RESOLVE_STOP,STOP_PLAYER_OWN,TEAM_SETTINGS,USE_PASSIVE,STOP_CHAR_OWN,KEEP_DATA,FSM,NEXT_STATE,SET_SWAP_FLAG);n++;
    init(&f);f.phase=4;f.next_state=3;assert(run(&f)&&f.stop_calls==1&&!f.swap_flag_writes);n++;
    init(&f);f.phase=4;f.stop_resolution=4633;assert(run(&f)&&f.stop_calls==1);EXPECT(&f,OWN,DIR,NEXT_ATTACK,RESOLVE_STOP,STOP_OVERRIDE,FSM,NEXT_STATE,SET_SWAP_FLAG);n++;
    init(&f);f.phase=4;f.stop_resolution=0;assert(!run(&f)&&!f.stop_calls&&!f.swap_flag_writes);n++;
    init(&f);f.phase=4;f.stop_resolution=5464;assert(!run(&f)&&!f.stop_calls&&!f.swap_flag_writes);n++;
    init(&f);f.phase=4;f.stop_resolution=7302;assert(!run(&f)&&!f.stop_calls&&!f.swap_flag_writes);n++;
    init(&f);f.phase=0;assert(!run(&f)&&!f.n);n++;
    const int full=sizeof((int[]){FULL})/sizeof(int);
    for(int k=1;k<=full;k++){init(&f);f.fail_at=k;assert(!run(&f)&&f.n==(unsigned)k&&!f.select_calls);n++;}
    init(&f);f.member=true;f.should_attack_at=1;f.start.attack_energy_cost=NULL;assert(!run(&f)&&!f.select_calls&&!f.change_calls);n++;
    printf("PASS: %u exact shared BaseStateAttack nonconstructor callback/order/negative fixture checks, actual source dependencies; no actor/input\n",n);
}
