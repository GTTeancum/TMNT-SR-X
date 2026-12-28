#include "marvel_original_player_sprint_start.h"
#include <math.h>
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_player_sprint_start(const MOOriginalSprintStartOps*p,MOJumpSprint*s,const MOSprintStartOccurrence*q,MOJumpController*c){
 if(!p||!p->fields||!s||!q)return false;
 const MOOriginalSprintResetOps*f=p->fields;void*ctx=f->ctx;
 GET(p,owns_start,s,q,c,f);
 if(!c)return false;
 const MarvelSourceDirectionId*id;MOJumpVec2 d;bool flick;MOJumpSettings*settings;float duration;int32_t sign;
 GET(p,movement_analog,c,&id);GET(p,get_direction,c,id,true,false,&d);
 GET(p,static_sprint_on_analog_flick,&flick);
 if(fabsf(d.x)>fabsf(d.y)){
  GET(p,game_settings,&settings);if(!settings)return false;
  if(flick){GET(p,sprint_analog_flick_time,settings,&duration);GET(f,write_float,s,MO_SPRINT_ANALOG_FLICK_TIMER,duration);}
  else{GET(p,sprint_analog_double_tap_time,settings,&duration);GET(f,write_float,s,MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER,duration);}
  GET(p,math_sign_single,d.x,&sign);GET(f,write_float,s,MO_SPRINT_DIR,(float)sign);
 }
 GET(p,movement_digital,c,&id);GET(p,get_direction,c,id,true,false,&d);
 if(fabsf(d.x)>fabsf(d.y)){
  GET(p,game_settings,&settings);if(!settings)return false;
  GET(p,sprint_digital_double_tap_time,settings,&duration);GET(f,write_float,s,MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER,duration);
  GET(p,math_sign_single,d.x,&sign);GET(f,write_float,s,MO_SPRINT_DIR,(float)sign);
 }
 return true;
}
#undef GET
