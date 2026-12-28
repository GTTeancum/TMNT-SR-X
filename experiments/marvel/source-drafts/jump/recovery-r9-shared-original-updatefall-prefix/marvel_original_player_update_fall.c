#include "marvel_original_player_update_fall.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return MO_UPDATE_FALL_UNAVAILABLE;}while(0)
MOUpdateFallResult marvel_original_player_update_fall_prefix(const MOOriginalUpdateFallOps*p,MOJumpActor*a,const MOUpdateFallOccurrence*q,const char*down,const char*apex,float delta,bool*moved){
 if(!p||!a||!q||!moved||!p->prefix||!p->body||!p->sprint||!p->tail||!p->fall)return MO_UPDATE_FALL_UNAVAILABLE;
 const MOOriginalJumpOps*o=p->prefix->shared;
 if(!o||p->body->shared!=o||p->sprint->shared!=o||p->tail->shared!=o||p->fall->shared!=o)return MO_UPDATE_FALL_UNAVAILABLE;
 void*ctx=o->ctx;bool b,initial_sprint,actual_moved;
 GET(p,owns_update_fall,a,q,down,apex,delta);
 GET(p->prefix,check_hero_swap,a,&b);if(b)return MO_UPDATE_FALL_SOURCE_RETURN;
 float timer;GET(p,local_timer,a,&timer);volatile float next=timer+delta;GET(p->fall,write_local_timer,a,next);
 MOJumpAnimator*anim,*again;GET(p->body,animator,a,&anim);if(!anim)return MO_UPDATE_FALL_UNAVAILABLE;
 GET(p,animator_finished,anim,&b);
 if(b){const char*current;GET(p->body,animator,a,&again);if(!again||again!=anim)return MO_UPDATE_FALL_UNAVAILABLE;
  GET(p->body,current_animation_name,again,&current);
  GET(p->body,string_equality,current,apex,&b);
  if(b)GET(o,play_animation_virtual,a,down,false,1.0f);
 }
 if(!marvel_original_player_update_fall_air_sprint(p->sprint,a,q,p->owns_air_movement,&actual_moved,&initial_sprint))return MO_UPDATE_FALL_UNAVAILABLE;
 if(!initial_sprint){MOJumpController*c;MOJumpAction*action;
  GET(o,get_controller,a,&c);if(!c)return MO_UPDATE_FALL_UNAVAILABLE;
  GET(o,controller_jump_action,c,&action);GET(p->prefix,is_just_triggered,a,action,&b);
  if(b){MOJumpCharacterInfo*info;GET(o,current_character_info,a,&info);if(!info)return MO_UPDATE_FALL_UNAVAILABLE;
   GET(o,can_double_jump,info,&b);
   if(b){GET(o,read_bool,a,MO_IS_DOUBLE_JUMP,&b);
    if(!b){GET(p->prefix,do_double_jump_virtual,a);MOJumpFSM*fsm;GET(p->tail,fsm_field,a,&fsm);if(!fsm)return MO_UPDATE_FALL_UNAVAILABLE;GET(p->tail,change_state,fsm,8);return MO_UPDATE_FALL_SOURCE_RETURN;}
   }
  }
 }
 *moved=actual_moved;return MO_UPDATE_FALL_REACHED_SPRINT_UPDATE;
}
#undef GET
