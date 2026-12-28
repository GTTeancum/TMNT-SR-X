#include "marvel_original_player_handle_movement.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody**b,MOJumpDisplacement**d){void*ctx=o->ctx;GET(o,body_component,a,b);if(!*b)return false;GET(o,displacement,*b,d);return *d!=0;}
bool marvel_original_player_handle_movement_prefix(const MOOriginalHandleMovementOps*p,MOJumpActor*a,const MOMovementOccurrence*q,float delta,bool allow_movement,bool stop_when_neutral,MOJumpVec2*out){
 if(!p||!p->shared||!p->tail||!p->flight||!a||!q||!out)return false;
 const MOOriginalJumpOps*o=p->shared;if(p->tail->shared!=o||p->flight->shared!=o)return false;void*ctx=o->ctx;
 GET(p,owns_handle_movement,a,q,delta,allow_movement,stop_when_neutral);
 MOJumpSettings*s;float accel;bool b;
 GET(o,game_settings,&s);if(!s)return false;
 GET(p,jump_move_acceleration,s,&accel);
 GET(p->tail,is_on_ground_virtual,a,&b);
 if(b){GET(p,is_sprinting,a,&b);if(b)GET(p,current_run_acceleration,a,&accel);else GET(p,current_walk_acceleration,a,&accel);}
 GET(p,has_control_virtual,a,&b);
 MOJumpVec2 direction;
 if(b&&allow_movement)GET(o,get_direction,a,&direction);
 else GET(p,vector2_zero,&direction);
 GET(p->flight,get_is_flying,a,&b);
 if(b){
  GET(p,update_flying_movement_speeds,a,accel,direction.x!=0.0f||direction.y!=0.0f,delta);
 }else{
  MOJumpBody*target_b,*read_b;MOJumpDisplacement*target_d,*read_d;MOJumpVec3 prior;
  if(!lookup(o,a,&target_b,&target_d)||!lookup(o,a,&read_b,&read_d)||target_b!=read_b||target_d!=read_d)return false;
  GET(o,read_acceleration,read_d,&prior);
  GET(o,write_acceleration,target_d,((MOJumpVec3){accel,accel,prior.z}));
 }
 *out=direction;return true;
}
#undef GET
