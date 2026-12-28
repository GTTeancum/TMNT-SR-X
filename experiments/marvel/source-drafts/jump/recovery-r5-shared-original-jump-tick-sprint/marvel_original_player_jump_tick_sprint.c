#include "marvel_original_player_jump_tick_sprint.h"
#include <math.h>
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool original_air_sprint_core(const MOOriginalJumpTickSprintOps*p,MOJumpActor*a,bool*moved_out,bool*sprint_out)
{
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;
 bool moved,sprinting;float dir;MOJumpSprint*sprint;
 GET(o,handle_movement,a,0.0f,true,true,&moved);
 GET(o,read_bool,a,MO_IS_SPRINT_JUMP,&sprinting);
 *moved_out=moved;*sprint_out=sprinting;
 if(!sprinting)return true;
 if(moved){
  MOJumpVec2 v;GET(o,get_direction,a,&v);
  if(!(fabsf(v.x)<fabsf(v.y))){
   if(isnan(v.x))return false;
   float sign=v.x>0.0f?1.0f:v.x<0.0f?-1.0f:0.0f;
   GET(o,get_sprint,a,&sprint);if(!sprint)return false;
   GET(o,sprint_dir,sprint,&dir);
   if(sign==dir)return true;
  }
  GET(o,write_bool,a,MO_IS_SPRINT_JUMP,false);
  return true;
 }
 float walk;MOJumpVec2 unit,scaled,oriented;
 GET(o,current_walk_speed,a,&walk);
 GET(p,vector2_unit_x,&unit);
 GET(p,scalar_multiply_vector2,walk,unit,&scaled);
 GET(o,get_sprint,a,&sprint);if(!sprint)return false;
 GET(o,sprint_dir,sprint,&dir);
 GET(p,vector2_multiply_scalar,scaled,dir,&oriented);
 MOJumpBody*b;MOJumpDisplacement*d;
 GET(o,body_component,a,&b);if(!b)return false;
 GET(o,displacement,b,&d);if(!d)return false;
 MOJumpVec3 max_speed={oriented.x,oriented.y,0.0f};
 GET(p,gravity_max_speed_virtual,a,&max_speed.z);
 GET(p,write_max_speed,d,max_speed);
 return true;
}
bool marvel_original_player_state_jump_tick_sprint(const MOOriginalJumpTickSprintOps*p,MOJumpActor*a,const MOJumpTickOccurrence*q){
 if(!p||!p->shared||!a||!q)return false;
 void*ctx=p->shared->ctx;bool moved,sprinting;
 GET(p,owns_movement_boundary,a,q);
 return original_air_sprint_core(p,a,&moved,&sprinting);
}
bool marvel_original_player_update_fall_air_sprint(const MOOriginalJumpTickSprintOps*p,MOJumpActor*a,const MOUpdateFallOccurrence*q,bool (*owns_movement)(void*,MOJumpActor*,const MOUpdateFallOccurrence*),bool*moved,bool*initial_sprint){
 if(!p||!p->shared||!a||!q||!owns_movement||!moved||!initial_sprint||moved==initial_sprint||!owns_movement(p->shared->ctx,a,q))return false;
 return original_air_sprint_core(p,a,moved,initial_sprint);
}
#undef GET
