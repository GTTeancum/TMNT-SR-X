#include "marvel_original_player_should_jump.h"
#define GET(name,...) do{if(!o->name||!o->name(ctx,__VA_ARGS__))return MOSJ_UNAVAILABLE;}while(0)
MOSJResult marvel_original_player_should_jump(const MOSJOps*o,void*ctx,const void*player,const void*occurrence)
{
 bool b;
 if(!o||!player||!occurrence)return MOSJ_UNAVAILABLE;
 GET(owns_occurrence,player,occurrence);
 GET(has_control_virtual,player,&b);
 if(!b)return MOSJ_FALSE;
 GET(is_flying,player,&b);
 if(b)return MOSJ_FALSE;
 GET(is_doing_room_exit,player,&b);
 if(b){
  float timer;int32_t step,count,action;const void *exit,*steps,*item;
  GET(room_exit_start_timer,player,&timer);
  /* bgt.un against zero: positive OR unordered returns false. */
  if(!(timer<=0.0f))return MOSJ_FALSE;
  GET(room_exit_step,player,&step);
  GET(current_room_exit,player,&exit);if(!exit)return MOSJ_UNAVAILABLE;
  GET(room_exit_steps,exit,&steps);if(!steps)return MOSJ_UNAVAILABLE;
  GET(room_exit_count,steps,&count);if(count<0)return MOSJ_UNAVAILABLE;
  if(step>=count)return MOSJ_FALSE;
  GET(current_room_exit,player,&exit);if(!exit)return MOSJ_UNAVAILABLE;
  GET(room_exit_steps,exit,&steps);if(!steps)return MOSJ_UNAVAILABLE;
  GET(room_exit_step,player,&step);
  GET(room_exit_item,steps,step,&item);if(!item)return MOSJ_UNAVAILABLE;
  GET(room_exit_action,item,&action);return action==2?MOSJ_TRUE:MOSJ_FALSE;
 }
 GET(has_authority,player,&b);if(!b)return MOSJ_FALSE;
 GET(is_ko,player,&b);if(b)return MOSJ_FALSE;
 GET(is_back_buffer_active,player,3,false,&b);return b?MOSJ_TRUE:MOSJ_FALSE;
}
#undef GET
