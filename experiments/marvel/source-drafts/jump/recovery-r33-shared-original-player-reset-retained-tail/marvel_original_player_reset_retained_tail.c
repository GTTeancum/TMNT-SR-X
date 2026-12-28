#include "marvel_original_player_reset_retained_tail.h"
#define DO(name,...) do {if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
static bool wi(const MOOriginalPlayerSpecialInstanceSetOps*o,MOJumpActor*a,MOPlayerResetTailIntField f,int32_t v)
{return o&&o->write_int_field&&o->write_int_field(o->ctx,a,f,v);}
bool mo_original_player_set_special_attack_instance_id(const MOOriginalPlayerSpecialInstanceSetOps*o,MOJumpActor*a,const MOPlayerSpecialInstanceSetOccurrence*p,int32_t value)
{
 if(!o||!a||!p)return false;
 DO(owns_special_instance_set,a,p);return wi(o,a,MO_PLAYER_SPECIAL_ATTACK_INSTANCE_ID,value);
}
bool mo_original_player_reset_special_retained_fields(const MOOriginalPlayerResetRetainedTailOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 if(!o||!a||!p)return false;
 DO(owns_reset_phase,a,p,0x0264);
 DO(write_bool_field,a,MO_RESET_DEATH_COMPLETED,false);DO(write_bool_field,a,MO_RESET_SPECIAL_IS_HELD,false);
 DO(write_bool_field,a,MO_RESET_SPECIAL_WAS_HELD,false);DO(write_bool_field,a,MO_RESET_SPECIAL_ALREADY_RELEASED,false);
 MOPlayerSpecialWaitingIDs*list=0;DO(read_special_waiting_ids_field,a,&list);if(!list)return false;DO(clear_list_byte,list);
 DO(write_float_field,a,MO_RESET_SPECIAL_HOLD_TIMER,0.f);DO(write_bool_field,a,MO_RESET_SPECIAL_READY_TEAM_UP,false);
 DO(write_bool_field,a,MO_RESET_SPECIAL_TEAM_UP_BONUS,false);return true;
}
bool mo_original_player_reset_final_retained_fields(const MOOriginalPlayerResetRetainedTailOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 if(!o||!a||!p)return false;
 DO(owns_reset_phase,a,p,0x02af);
 if(!wi(o->integer,a,MO_RESET_OLD_ENERGY,-1)||!wi(o->integer,a,MO_RESET_OLD_AMMO,-1))return false;
 DO(write_float_field,a,MO_RESET_AMMO_REFRESH_COOLDOWN,0.f);DO(write_float_field,a,MO_RESET_DODGE_ELAPSED,0.f);
 DO(write_float_field,a,MO_RESET_GRAB_REACTION_TIMER,0.f);
 const MOPlayerSpecialInstanceSetOccurrence*q=0;DO(claim_special_instance_set,a,p,&q);
 if(!mo_original_player_set_special_attack_instance_id(o->integer,a,q,0))return false;
 const MOStartStateOccurrence*s=0;DO(claim_select_start_state,a,p,&s);
 return marvel_original_player_select_start_state(o->start_state,a,s,true);
}
#undef DO
