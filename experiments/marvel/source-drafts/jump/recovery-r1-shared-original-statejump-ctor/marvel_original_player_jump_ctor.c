#include "marvel_original_player_jump_ctor.h"
#include <limits.h>
#include <math.h>
#include <stddef.h>
#define CALL(name,...) (o->name && o->name(o->ctx,__VA_ARGS__))
bool marvel_original_player_clear_back_buffer(const MOOriginalClearOps *o,MOJumpActor *a,int32_t index)
{
 MOActionBuffer *buf=NULL;
 if(!o||!a||!CALL(owns_clear_method,a,MO_CLEAR_PLAYER_BASE)) return false;
 return CALL(action_back_buffers,a,&buf)&&buf&&CALL(write_float_cell,buf,index,0.0f);
}
bool marvel_original_web_clear_back_buffer(const MOOriginalClearOps *o,MOJumpActor *a,int32_t index)
{
 MOActionBuffer *buf=NULL;
 if(!o||!a||!CALL(owns_clear_method,a,MO_CLEAR_WEB_OVERRIDE)) return false;
 if(!marvel_original_player_clear_back_buffer(o,a,index)) return false;
 if(index!=3) return true;
 return CALL(action_back_buffers,a,&buf)&&buf&&CALL(write_float_cell,buf,9,0.0f);
}
static bool body_displacement(const MOOriginalJumpOps *o,MOJumpActor *a,MOJumpBody **body,MOJumpDisplacement **disp)
{
 *body=NULL;*disp=NULL;
 return CALL(body_component,a,body)&&*body&&CALL(displacement,*body,disp)&&*disp;
}
static bool same_displacement(const MOOriginalJumpOps *o,MOJumpActor *a,MOJumpBody *body,MOJumpDisplacement *disp)
{
 MOJumpBody *b=NULL;MOJumpDisplacement *d=NULL;
 return body_displacement(o,a,&b,&d)&&b==body&&d==disp;
}
static bool source_sign(float x,int32_t *out)
{
 if(isnan(x)) return false;
 *out=x>0.0f?1:x<0.0f?-1:0;
 return true;
}
bool marvel_original_character_start_jump(const MOOriginalJumpOps *o,MOJumpActor *a,float impulse)
{
 MOJumpBody *b=NULL;MOJumpDisplacement *d=NULL;MOJumpVec3 speed,accel,pos;
 float g;
 if(!o||!a||!CALL(owns_character_start_jump,a)) return false;
 if(!body_displacement(o,a,&b,&d)||!same_displacement(o,a,b,d)||!CALL(read_speed,d,&speed))return false;
 speed.z=impulse;
 if(!CALL(write_speed,d,speed))return false;
 if(!same_displacement(o,a,b,d)||!same_displacement(o,a,b,d)||
    !CALL(read_acceleration,d,&accel)||!CALL(jump_gravity_acceleration_virtual,a,&g))return false;
 accel.z=g;
 if(!CALL(write_acceleration,d,accel))return false;
 return CALL(position,a,&pos)&&CALL(write_float,a,MO_CHARACTER_STARTING_JUMP_HEIGHT,pos.z);
}
bool marvel_original_player_state_jump_ctor(const MOOriginalJumpOps *o,MOJumpActor *a)
{
 MOJumpVec3 pos,old_speed;MOJumpVec2 dir;
 MOJumpAnimation *anim=NULL;const char *id=NULL;
 MOJumpCharacterInfo *ci=NULL;MOJumpSprint *sprint=NULL;
 MOJumpController *controller=NULL;MOJumpAction *action=NULL;
 MOJumpSettings *settings=NULL;MOJumpPlayerInfo *info=NULL,*again=NULL;
 MOJumpBody *body=NULL;MOJumpDisplacement *disp=NULL;
 bool b=false,dbl=false,sup=false,ignored=false;uint8_t prev=0;
 float length,walk_x,walk_y,impulse,timer;
 int32_t sx,sy,jumps;
 if(!o||!a||!CALL(owns_player_jump_ctor,a))return false;
 if(!CALL(position,a,&pos)||!CALL(write_float,a,MO_JUMP_START_Z,pos.z)||
    !CALL(clear_back_buffer_virtual,a,3)||!CALL(jump_up_anim,a,&anim)||!anim||
    !CALL(animation_id,anim,&id)||!CALL(play_animation_virtual,a,id,false,1.0f)||
    !CALL(handle_movement,a,0.0f,true,true,&ignored))return false;
 if(!CALL(previous_state,a,&prev)||!CALL(write_bool,a,MO_IS_SPRINT_JUMP,prev==7)||
    !CALL(current_character_info,a,&ci)||!ci||!CALL(can_double_jump,ci,&b))return false;
 if(b){
  if(!CALL(previous_state,a,&prev))return false;
  if(prev==8)dbl=true;
  else{
   if(!CALL(previous_state,a,&prev))return false;
   if(prev==9)dbl=true;
   else if(!CALL(was_in_aerial_attack,a,&dbl))return false;
  }
 }
 if(!CALL(write_bool,a,MO_IS_DOUBLE_JUMP,dbl)||!CALL(read_bool,a,MO_IS_SPRINT_JUMP,&b)||
    !CALL(write_bool,a,MO_IS_SUPER_JUMP,b))return false;
 if(!CALL(get_direction,a,&dir)||!CALL(read_bool,a,MO_IS_SPRINT_JUMP,&b))return false;
 if(b){
  if(!CALL(get_sprint,a,&sprint)||!sprint||!CALL(sprint_dir,sprint,&dir.x))return false;
  dir.y=0.0f;
 }
 if(!CALL(direction_length,dir,&length))return false;
 if(length!=0.0f){
  if(!body_displacement(o,a,&body,&disp)||!CALL(current_walk_speed,a,&walk_x)||!source_sign(dir.x,&sx)||
     !CALL(current_walk_speed,a,&walk_y)||!source_sign(dir.y,&sy)||
     !same_displacement(o,a,body,disp)||!CALL(read_speed,disp,&old_speed))return false;
  if(!CALL(write_speed,disp,((MOJumpVec3){walk_x*(float)sx,walk_y*(float)sy,old_speed.z})))return false;
 }
 if(!CALL(get_controller,a,&controller)||!controller||!CALL(controller_jump_action,controller,&action)||
    !CALL(is_triggered,a,action,&b)||!CALL(write_bool,a,MO_IS_JUMP_HELD,b))return false;
 if(!CALL(previous_state,a,&prev))return false;
 if(prev!=3){
  if(!CALL(read_bool,a,MO_IS_SUPER_JUMP,&sup)||!CALL(game_settings,&settings)||!settings)return false;
  if(sup){if(!CALL(super_jump_impulse_sprint,settings,&impulse))return false;}
  else if(!CALL(jump_impulse,settings,&impulse))return false;
  if(!marvel_original_character_start_jump(o,a,impulse))return false;
 }
 if(!CALL(get_player_info,a,&info))return false;
 if(info){
  if(!CALL(get_player_info,a,&again)||again!=info||!CALL(jumps_performed,again,&jumps))return false;
  jumps=jumps==INT32_MAX?INT32_MIN:jumps+1;
  if(!CALL(write_jumps_performed,again,jumps))return false;
 }
 settings=NULL;
 return CALL(game_settings,&settings)&&settings&&CALL(extra_jump_double_tap_time,settings,&timer)&&CALL(write_float,a,MO_EXTRA_JUMP_DOUBLE_TAP_TIMER,timer);
}
#undef CALL
