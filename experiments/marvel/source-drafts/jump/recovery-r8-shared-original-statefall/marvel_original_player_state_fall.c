#include "marvel_original_player_state_fall.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody**b,MOJumpDisplacement**d){void*ctx=o->ctx;GET(o,body_component,a,b);if(!*b)return false;GET(o,displacement,*b,d);return *d!=0;}
static bool same(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody*b,MOJumpDisplacement*d){MOJumpBody*b2;MOJumpDisplacement*d2;return lookup(o,a,&b2,&d2)&&b2==b&&d2==d;}
bool marvel_original_player_state_fall(const MOOriginalFallOps*p,MOJumpActor*a,const MOFallOccurrence*q,MOFallPhase phase,float delta){
 if(!p||!p->shared||!a||!q||(phase!=MO_FALL_ENTER&&phase!=MO_FALL_TICK&&phase!=MO_FALL_EXIT))return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;
 GET(p,owns_fall_occurrence,a,q,phase,delta);
 MOJumpBody*b,*again;MOJumpDisplacement*d;
 MOJumpAnimation*anim;const char*down,*apex;
 if(phase==MO_FALL_TICK){
  GET(p,jump_down_anim,a,&anim);if(!anim)return false;
  GET(o,animation_id,anim,&down);
  GET(p,jump_apex_anim,a,&anim);if(!anim)return false;
  GET(o,animation_id,anim,&apex);
  GET(p,update_fall,a,down,apex,delta);return true;
 }
 if(phase==MO_FALL_EXIT){
  if(!lookup(o,a,&b,&d))return false;
  GET(p,clear_override_deceleration_nullable,d);
  GET(o,body_component,a,&again);if(!again||again!=b)return false;
  GET(p,write_camera_top,again,true);return true;
 }
 uint8_t previous;GET(o,previous_state,a,&previous);
 if(previous!=8){
  GET(o,write_bool,a,MO_IS_SPRINT_JUMP,false);
  GET(o,write_bool,a,MO_IS_SUPER_JUMP,false);
  GET(p,jump_down_anim,a,&anim);if(!anim)return false;
  GET(o,animation_id,anim,&down);
  GET(o,play_animation_virtual,a,down,false,1.0f);
 }
 MOJumpVec3 max;bool dropping;
 if(!lookup(o,a,&b,&d))return false;
 GET(p,read_max_speed,d,&max);
 if(max.z>=0.0f){
  if(!same(o,a,b,d)||!same(o,a,b,d))return false;
  GET(p,read_max_speed,d,&max);
  GET(p,gravity_max_speed_virtual,a,&max.z);
  GET(p,write_max_speed,d,max);
 }
 GET(p,is_spawn_dropping_in,a,&dropping);
 if(dropping){
  uint32_t mask;
  GET(o,body_component,a,&again);if(!again||again!=b)return false;
  GET(p,read_collision_mask,again,&mask);
  GET(p,write_collision_mask,again,mask|UINT32_C(1024));
  GET(o,body_component,a,&again);if(!again||again!=b)return false;
  GET(p,write_camera_top,again,false);
 }
 GET(p,write_local_timer,a,0.0f);return true;
}
#undef GET
