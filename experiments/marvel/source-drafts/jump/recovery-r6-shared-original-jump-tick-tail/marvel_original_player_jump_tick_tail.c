#include "marvel_original_player_jump_tick_tail.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool source_change_state(const MOOriginalJumpTickTailOps*p,MOJumpActor*a,uint8_t state){
 void*ctx=p->shared->ctx;MOJumpFSM*fsm;GET(p,fsm_field,a,&fsm);if(!fsm)return false;GET(p,change_state,fsm,state);return true;
}
bool marvel_original_player_state_jump_tick_tail(const MOOriginalJumpTickTailOps*p,MOJumpActor*a,const MOJumpTickOccurrence*q){
 if(!p||!p->shared||!a||!q)return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;
 MOJumpBody*b;MOJumpDisplacement*d;MOJumpVec3 v;MOJumpCharacterInfo*ci,*again;bool value;
 GET(p,owns_tail_boundary,a,q);
 GET(o,body_component,a,&b);if(!b)return false;
 GET(o,displacement,b,&d);if(!d)return false;
 GET(o,read_speed,d,&v);
 if(v.z<0.0f){
  GET(o,read_bool,a,MO_IS_JUMP_HELD,&value);
  if(value){
   GET(o,current_character_info,a,&ci);
   if(ci){
    GET(o,current_character_info,a,&again);if(!again||again!=ci)return false;
    GET(p,flying,again,&value);
    if(value){
     GET(p,is_flying,a,&value);
     if(!value){GET(p,toggle_flying,a);return true;}
    }
   }
  }
  return source_change_state(p,a,9);
 }
 GET(p,is_on_ground_virtual,a,&value);
 if(value)return source_change_state(p,a,10);
 GET(p,is_flying,a,&value);
 if(!value){
  GET(p,should_jump,a,&value);
  if(value){
   GET(o,current_character_info,a,&ci);
   if(ci){
    GET(p,can_quick_toggle_to_flight_hero_virtual,a,&value);
    if(value){
     GET(o,current_character_info,a,&again);if(!again||again!=ci)return false;
     GET(p,flying,again,&value);
     if(value){GET(p,toggle_flying,a);return true;}
    }
   }
  }
 }
 GET(p,handle_jump_attack_virtual,a,&value);
 if(value)return true;
 GET(p,check_power_attack_virtual,a,false,&value);
 if(value)return true;
 GET(p,check_special_attack_virtual,a,false,&value);
 return true;
}
#undef GET
