#include "marvel_original_flying_helper.h"
#include "marvel_source_input_action_value.h"
#include <math.h>
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup(const MOOriginalFlyingHelperOps*o,MOFlyingCharacter*c,MOJumpBody**retained_b,MOJumpDisplacement**retained_d){
 void*ctx=o->ctx;MOJumpBody*b;MOJumpDisplacement*d;
 GET(o,body_component_virtual,c,&b);if(!b)return false;
 GET(o,displacement,b,&d);if(!d)return false;
 if((*retained_b&&*retained_b!=b)||(*retained_d&&*retained_d!=d))return false;
 *retained_b=b;*retained_d=d;return true;
}
bool marvel_original_flying_helper_setup_speeds(const MOOriginalFlyingHelperOps*o,MOFlyingCharacter*c,const MOFlyingOccurrence*q){
 if(!o||!q)return false;
 void*ctx=o->ctx;MOFlyingInterface*i;bool flying;
 GET(o,owns_setup,c,q);GET(o,try_as_iflying,c,&i);if(!i)return true;
 if(!c)return false;
 GET(o,iflying_is_flying_virtual,i,&flying);
 MOJumpBody*b=0;MOJumpDisplacement*d=0;MOJumpVec3 v,zvalue;
 if(!lookup(o,c,&b,&d)||!lookup(o,c,&b,&d))return false;
 GET(o,read_acceleration,d,&v);
 if(flying)v.z=0.0f;else GET(o,gravity_acceleration_virtual,c,&v.z);
 GET(o,write_acceleration,d,v);
 if(!lookup(o,c,&b,&d)||!lookup(o,c,&b,&d))return false;
 GET(o,read_speed,d,&v);
 if(flying)v.z=0.0f;else{
  if(!lookup(o,c,&b,&d))return false;
  GET(o,read_speed,d,&zvalue);float minimum,maximum;MOJumpSettings*s;
  GET(o,gravity_max_speed_virtual,c,&minimum);
  GET(o,game_settings,&s);if(!s)return false;
  GET(o,jump_impulse,s,&maximum);
  v.z=marvel_source_paris_clamp_single(zvalue.z,minimum,maximum);
 }
 GET(o,write_speed,d,v);
 if(!lookup(o,c,&b,&d)||!lookup(o,c,&b,&d))return false;
 GET(o,read_max_speed,d,&v);
 if(flying)v.z=0.0f;else GET(o,gravity_max_speed_virtual,c,&v.z);
 GET(o,write_max_speed,d,v);return true;
}
bool marvel_original_flying_helper_stop_horizontal(const MOOriginalFlyingHelperOps*o,MOFlyingCharacter*c,const MOFlyingOccurrence*q,float acceleration){
 if(!o||!q)return false;
 void*ctx=o->ctx;MOFlyingInterface*i;bool flying;
 GET(o,owns_stop_horizontal,c,q,acceleration);
 GET(o,try_as_iflying,c,&i);if(!i)return true;
 if(!c)return false;
 GET(o,iflying_is_flying_virtual,i,&flying);
 MOJumpBody*b=0;MOJumpDisplacement*d=0;MOJumpVec3 v;
 if(!lookup(o,c,&b,&d))return false;
 if(flying)v=(MOJumpVec3){acceleration,acceleration,0.0f};
 else{v=(MOJumpVec3){0.0f,0.0f,0.0f};GET(o,gravity_acceleration_virtual,c,&v.z);}
 GET(o,write_acceleration,d,v);
 if(!lookup(o,c,&b,&d))return false;
 if(flying){
  if(!lookup(o,c,&b,&d))return false;
  GET(o,read_speed,d,&v);v.z=0.0f;
 }else v=(MOJumpVec3){0.0f,0.0f,0.0f};
 GET(o,write_speed,d,v);
 if(!lookup(o,c,&b,&d))return false;
 v=(MOJumpVec3){0.0f,0.0f,0.0f};
 if(!flying)GET(o,gravity_max_speed_virtual,c,&v.z);
 GET(o,write_max_speed,d,v);return true;
}
bool marvel_original_flying_helper_update_movement_speeds(const MOOriginalFlyingHelperOps*o,MOFlyingCharacter*c,const MOFlyingOccurrence*q,float horizontal,bool drag_acceleration,float delta){
 if(!o||!q)return false;
 void*ctx=o->ctx;MOFlyingInterface*i;bool flying;
 GET(o,owns_update_flying,c,q,horizontal,drag_acceleration,delta);
 GET(o,try_as_iflying,c,&i);if(!i)return true;
 if(!c)return false;
 GET(o,iflying_is_flying_virtual,i,&flying);if(!flying)return true;
 MOJumpSettings*s;GET(o,game_settings,&s);if(!s)return false;
 float drag;
 if(drag_acceleration)GET(o,flying_drag_acceleration,s,&drag);
 else GET(o,flying_drag_deceleration,s,&drag);
 horizontal=horizontal*drag;
 float offset,floor_height;
 GET(o,iflying_flight_floor_offset_virtual,i,&offset);
 MOJumpBody*b;MOJumpDisplacement*d=0;
 GET(o,body_component_virtual,c,&b);if(!b)return false;
 GET(o,floor_height_ignoring_pits,b,&floor_height);
 float target=offset+floor_height;
 MOJumpVec3 pos,v;
 GET(o,position_virtual,c,&pos);
 float distance=fabsf(pos.z-target);
 GET(o,iflying_flight_floor_offset_virtual,i,&offset);
 float ratio=marvel_source_paris_clamp_single(distance/offset,0.0f,1.0f);
 float z_max,z_accel;
 GET(o,flying_z_max_speed,s,&z_max);z_max=z_max*ratio;
 GET(o,flying_z_acceleration,s,&z_accel);
 GET(o,position_virtual,c,&pos);bool up=target>pos.z;
 if(!lookup(o,c,&b,&d))return false;
 GET(o,read_speed,d,&v);
 if(fabsf(v.z*delta)>distance){
  if(!lookup(o,c,&b,&d)||!lookup(o,c,&b,&d))return false;
  GET(o,read_speed,d,&v);
  v.z=(distance/delta)*(up?1.0f:-1.0f);
  GET(o,write_speed,d,v);
 }
 if(!lookup(o,c,&b,&d)||!lookup(o,c,&b,&d))return false;
 GET(o,read_max_speed,d,&v);v.z=up?z_max:-z_max;
 GET(o,write_max_speed,d,v);
 if(!lookup(o,c,&b,&d))return false;
 v=(MOJumpVec3){horizontal,horizontal,z_accel};
 GET(o,write_acceleration,d,v);
 return true;
}
#undef GET
