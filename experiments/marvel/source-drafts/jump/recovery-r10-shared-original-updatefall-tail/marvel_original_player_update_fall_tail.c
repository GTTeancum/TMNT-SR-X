#include "marvel_original_player_update_fall_tail.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool change(const MOOriginalJumpTickTailOps*t,MOJumpActor*a,uint8_t state){void*ctx=t->shared->ctx;MOJumpFSM*f;GET(t,fsm_field,a,&f);if(!f)return false;GET(t,change_state,f,state);return true;}
static bool lookup_body(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody**retained){void*ctx=o->ctx;MOJumpBody*b;GET(o,body_component,a,&b);if(!b||(*retained&&*retained!=b))return false;*retained=b;return true;}
static bool lookup_camera(const MOOriginalUpdateFallTailOps*p,MOJumpActor*a,MOFallScene**s,MOFallCamera**c){void*ctx=p->shared->prefix->shared->ctx;MOFallScene*scene;MOFallCamera*camera;GET(p,scene,a,&scene);if(!scene||(*s&&*s!=scene))return false;*s=scene;GET(p,current_camera,scene,&camera);if(!camera||(*c&&*c!=camera))return false;*c=camera;return true;}
bool marvel_original_player_update_fall_tail(const MOOriginalUpdateFallTailOps*p,MOJumpActor*a,const MOUpdateFallOccurrence*q,float delta,bool moved){
 if(!p||!p->shared||!a||!q)return false;
 const MOOriginalUpdateFallOps*u=p->shared;
 if(!u->prefix||!u->body||!u->sprint||!u->tail||!u->fall)return false;
 const MOOriginalJumpOps*o=u->prefix->shared;const MOOriginalJumpTickTailOps*t=u->tail;const MOOriginalFallOps*f=u->fall;
 if(!o||u->body->shared!=o||u->sprint->shared!=o||t->shared!=o||f->shared!=o)return false;
 void*ctx=o->ctx;bool v;MOJumpSprint*s,*again;MOJumpController*controller;
 GET(p,owns_tail_boundary,a,q,delta,moved);
 GET(o,get_sprint,a,&s);if(!s)return false;
 GET(o,get_controller,a,&controller);
 GET(p,sprint_start,s,controller);
 GET(o,get_sprint,a,&again);if(!again||again!=s)return false;
 GET(p,sprint_update,again,delta,moved);
 GET(t,is_on_ground_virtual,a,&v);if(v)return change(t,a,10);
 GET(t,is_flying,a,&v);
 if(!v){GET(t,should_jump,a,&v);if(v){MOJumpCharacterInfo*ci,*ci2;GET(o,current_character_info,a,&ci);if(ci){GET(t,can_quick_toggle_to_flight_hero_virtual,a,&v);if(v){GET(o,current_character_info,a,&ci2);if(!ci2||ci2!=ci)return false;GET(t,flying,ci2,&v);if(v){GET(t,toggle_flying,a);return change(t,a,5);}}}}}
 GET(t,is_on_ground_virtual,a,&v);
 if(v){GET(p,do_sprint_check,a,moved,&v);if(!v)return change(t,a,10);}
 GET(t,handle_jump_attack_virtual,a,&v);if(v)return true;
 GET(t,check_power_attack_virtual,a,false,&v);if(v)return true;
 GET(t,check_special_attack_virtual,a,false,&v);if(v)return true;
 GET(f,is_spawn_dropping_in,a,&v);if(!v)return true;
 MOFallScene*scene=0;MOFallCamera*cam=0;MOJumpBody*body=0;MOJumpVec3 pos,cpos;MOJumpVec2 csize;MOFallCollisionRect rect;
 GET(p,is_visible_on_screen_virtual,a,&v);
 bool outside=false;
 if(v){GET(p,scene,a,&scene);if(scene){
  GET(o,position,a,&pos);if(!lookup_body(o,a,&body))return false;
  GET(p,collision_rect,body,&rect);
  float actor_top=pos.y+(float)rect.y;
  if(!lookup_camera(p,a,&scene,&cam))return false;
  GET(p,camera_position_virtual,cam,&cpos);
  outside=actor_top<cpos.y;
 }}
 if(!outside){
  GET(o,position,a,&pos);if(!lookup_body(o,a,&body))return false;
  GET(p,collision_rect,body,&rect);
  float actor_top=pos.y+(float)rect.y;
  if(!lookup_body(o,a,&body))return false;
  GET(p,collision_rect,body,&rect);
  float actor_bottom=actor_top+(float)rect.height;
  if(!lookup_camera(p,a,&scene,&cam))return false;
  GET(p,camera_position_virtual,cam,&cpos);
  if(!lookup_camera(p,a,&scene,&cam))return false;
  GET(p,camera_size_virtual,cam,&csize);
  outside=actor_bottom>cpos.y+csize.y;
 }
 if(outside){uint32_t mask;if(!lookup_body(o,a,&body))return false;GET(f,read_collision_mask,body,&mask);GET(f,write_collision_mask,body,mask|UINT32_C(1024));}
 return true;
}
#undef GET
