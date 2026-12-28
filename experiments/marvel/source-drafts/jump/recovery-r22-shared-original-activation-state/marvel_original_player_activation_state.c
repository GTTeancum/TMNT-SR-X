#include "marvel_original_player_activation_state.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static const MOOriginalJumpOps*shared(const MOOriginalPlayerActivationOps*p){
 if(!p||!p->wait||!p->wait->select||!p->wait->select->shared||!p->wait->select->fsm||p->wait->select->fsm->shared!=p->wait->select->shared)return 0;
 return p->wait->select->shared;
}
bool marvel_original_player_state_inactive_enter(const MOOriginalPlayerActivationOps*p,MOJumpActor*a,const MOInactiveOccurrence*q){
 const MOOriginalJumpOps*o=shared(p);if(!o||!a||!q)return false;void*ctx=o->ctx;
 const MOOriginalPlayerStartStateOps*s=p->wait->select;MOJumpPlayerInfo*i,*again;
 GET(p,owns_inactive_enter,a,q);GET(s,player_info_field,a,&i);if(!i)return true;
 GET(s,player_info_field,a,&again);if(!again||again!=i)return false;
 int32_t hero;uint8_t player;
 GET(p,current_hero_index,again,&hero);GET(p,player_index,a,&player);
 if(hero!=(int32_t)player)GET(p,set_active_virtual,a,false);
 return true;
}
static bool body_and_invalidate(const MOOriginalPlayerWaitForLoadOps*w,MOJumpActor*a,bool enabled){
 const MOOriginalJumpOps*o=w->select->shared;void*ctx=o->ctx;
 MOJumpBody*b;MOStartScene*s;MOStartCollisionManager*m;
 GET(o,body_component,a,&b);if(!b)return false;GET(w,write_body_enabled,b,enabled);
 GET(w,active_scene,&s);if(!s)return false;GET(w,collision_manager,s,&m);if(!m)return false;
 GET(w,invalidate_game_object,m,a);return true;
}
bool marvel_original_player_state_delay_activation(const MOOriginalPlayerActivationOps*p,MOJumpActor*a,const MODelayActivationOccurrence*q,MODelayActivationPhase phase,float delta){
 const MOOriginalJumpOps*o=shared(p);if(!o||!a||!q||(phase!=MO_DELAY_ENTER&&phase!=MO_DELAY_TICK&&phase!=MO_DELAY_EXIT))return false;
 void*ctx=o->ctx;
 GET(p,owns_delay_phase,a,q,phase,delta);
 if(phase==MO_DELAY_ENTER){
  if(!body_and_invalidate(p->wait,a,false))return false;
  const char*idle;GET(p,idle_anim_name_virtual,a,&idle);GET(o,play_animation_virtual,a,idle,false,1.0f);return true;
 }
 if(phase==MO_DELAY_EXIT)return body_and_invalidate(p->wait,a,true);
 float timer;GET(p,read_delay_timer,a,&timer);volatile float after=timer-delta;GET(p,write_delay_timer,a,after);
 GET(p,read_delay_timer,a,&timer);
 if(timer<0.0f){
  const MOOriginalJumpTickTailOps*fsm=p->wait->select->fsm;MOJumpFSM*f;int32_t state;
  GET(fsm,fsm_field,a,&f);if(!f)return false;
  GET(p,next_state_field,a,&state);GET(fsm,change_state,f,(uint8_t)state);
 }
 return true;
}
#undef GET
