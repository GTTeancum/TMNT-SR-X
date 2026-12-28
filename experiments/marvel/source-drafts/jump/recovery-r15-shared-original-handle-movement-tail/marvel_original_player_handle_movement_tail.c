#include "marvel_original_player_handle_movement_tail.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody**b,MOJumpDisplacement**d){void*ctx=o->ctx;GET(o,body_component,a,b);if(!*b)return false;GET(o,displacement,*b,d);return *d!=0;}
bool marvel_original_player_handle_movement_tail(const MOOriginalHandleMovementTailOps*p,MOJumpActor*a,const MOMovementOccurrence*q,float delta,bool allow,bool stop,MOJumpVec2 direction,bool*out){
 if(!p||!p->prefix||!p->body||!p->sprint||!p->fall||!a||!q||!out)return false;
 const MOOriginalHandleMovementOps*u=p->prefix;const MOOriginalJumpOps*o=u->shared;
 if(!o||!u->flight||u->flight->shared!=o||p->body->shared!=o||p->sprint->shared!=o||p->fall->shared!=o)return false;
 void*ctx=o->ctx;bool b;MOJumpVec2 zero;
 GET(p,owns_tail_boundary,a,q,delta,allow,stop,direction);
 GET(u,vector2_zero,&zero);GET(p,vector2_inequality,direction,zero,&b);
 MOJumpBody*body,*again_b;MOJumpDisplacement*disp,*again_d;MOJumpVec3 max;
 if(b){
  if(direction.x!=0.0f){
   bool flip=direction.x<0.0f,actual,turn=false;
   GET(p,write_last_movement_flip,a,flip);GET(p,horizontal_flipped_virtual,a,&actual);
   if(actual!=flip){
    MOJumpAnimator*anim;const char*current,*idle;
    GET(p->body,animator,a,&anim);if(!anim)return false;
    GET(p->body,current_animation_name,anim,&current);GET(p,idle_anim_name_virtual,a,&idle);
    GET(p->body,string_equality,current,idle,&turn);
   }
   if(turn){MOJumpVec3 pos,unit,offset,target;
    GET(o,position,a,&pos);GET(p,vector3_unit_x,&unit);GET(p,vector3_multiply_scalar,unit,direction.x,&offset);GET(p,vector3_add,pos,offset,&target);GET(p,turn_to_face_position_virtual,a,target);
   }else{GET(p,is_turning_around,a,&b);if(!b)GET(p,set_horizontal_flipped_virtual,a,flip);}
  }
  if(!lookup(o,a,&body,&disp))return false;
  GET(p->fall,read_max_speed,disp,&max);
  float walk;MOJumpVec2 speed;GET(o,current_walk_speed,a,&walk);GET(p->sprint,scalar_multiply_vector2,walk,direction,&speed);
  if(!lookup(o,a,&again_b,&again_d)||again_b!=body||again_d!=disp)return false;
  GET(p->sprint,write_max_speed,again_d,((MOJumpVec3){speed.x,speed.y,max.z}));
  GET(p,handle_movement_reversal,a);*out=true;return true;
 }
 GET(u->flight,get_is_flying,a,&b);
 if(!b&&stop){
  if(!lookup(o,a,&body,&disp))return false;
  max=(MOJumpVec3){0.0f,0.0f,0.0f};GET(p->sprint,gravity_max_speed_virtual,a,&max.z);GET(p->sprint,write_max_speed,disp,max);
 }
 *out=false;return true;
}
#undef GET
