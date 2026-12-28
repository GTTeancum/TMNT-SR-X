#include "marvel_original_player_jump_tick_prefix.h"
#define CALL(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return MO_JUMP_TICK_UNAVAILABLE;}while(0)
MOJumpTickPrefixResult marvel_original_player_state_jump_tick_prefix(
 const MOOriginalJumpTickPrefixOps*p,MOJumpActor*a,const MOJumpTickOccurrence*occurrence,float delta)
{
 if(!p||!p->shared||!a||!occurrence)return MO_JUMP_TICK_UNAVAILABLE;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;MOJumpController*controller;MOJumpAction*action;bool b;
 CALL(p,owns_base_tick,a,occurrence,delta);
 CALL(o,get_controller,a,&controller);if(!controller)return MO_JUMP_TICK_UNAVAILABLE;
 CALL(o,controller_jump_action,controller,&action);
 CALL(o,is_triggered,a,action,&b);
 if(!b)CALL(o,write_bool,a,MO_IS_JUMP_HELD,false);
 CALL(p,check_hero_swap,a,&b);if(b)return MO_JUMP_TICK_SOURCE_RETURN;
 CALL(p,check_heavy_attack_virtual,a,delta,true,false,&b);if(b)return MO_JUMP_TICK_SOURCE_RETURN;
 CALL(o,read_bool,a,MO_IS_SUPER_JUMP,&b);if(b)return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
 CALL(o,read_bool,a,MO_IS_DOUBLE_JUMP,&b);if(b)return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
 float timer;CALL(p,read_float,a,MO_EXTRA_JUMP_DOUBLE_TAP_TIMER,&timer);
 volatile float elapsed=timer-delta;
 CALL(o,write_float,a,MO_EXTRA_JUMP_DOUBLE_TAP_TIMER,elapsed);
 CALL(o,get_controller,a,&controller);if(!controller)return MO_JUMP_TICK_UNAVAILABLE;
 CALL(o,controller_jump_action,controller,&action);
 CALL(p,is_just_triggered,a,action,&b);
 if(!b)return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
 CALL(p,read_float,a,MO_EXTRA_JUMP_DOUBLE_TAP_TIMER,&timer);
 if(!(timer>0.0f))return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
 MOJumpCutscene*cutscene;CALL(p,current_cutscene,a,&cutscene);
 if(cutscene)return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
 MOJumpCharacterInfo*info;CALL(o,current_character_info,a,&info);if(!info)return MO_JUMP_TICK_UNAVAILABLE;
 CALL(o,can_double_jump,info,&b);if(b)CALL(p,do_double_jump_virtual,a);
 return MO_JUMP_TICK_REACHED_BODY_BOUNDARY;
}
#undef CALL
