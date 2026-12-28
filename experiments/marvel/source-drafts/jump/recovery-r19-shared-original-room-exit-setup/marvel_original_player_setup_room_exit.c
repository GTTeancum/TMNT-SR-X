#include "marvel_original_player_setup_room_exit.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool steps(const MOSJOps*r,void*ctx,MOJumpActor*a,const void**list){const void*exit;GET(r,current_room_exit,a,&exit);if(!exit)return false;GET(r,room_exit_steps,exit,list);return *list!=0;}
static bool count(const MOSJOps*r,void*ctx,MOJumpActor*a,int32_t*out){const void*list;if(!steps(r,ctx,a,&list))return false;GET(r,room_exit_count,list,out);return *out>=0;}
static bool item(const MOSJOps*r,void*ctx,MOJumpActor*a,int32_t index,const void**out){const void*list;if(!steps(r,ctx,a,&list))return false;GET(r,room_exit_item,list,index,out);return *out!=0;}
bool marvel_original_player_setup_room_exit_step(const MOOriginalRoomExitSetupOps*p,MOJumpActor*a,const MORoomExitOccurrence*q){
 if(!p||!p->shared||!p->room_exit||!a||!q)return false;
 const MOOriginalJumpOps*o=p->shared;const MOSJOps*r=p->room_exit;void*ctx=o->ctx;
 bool b;int32_t n,index;GET(p,owns_setup_room_exit,a,q);GET(r,is_doing_room_exit,a,&b);if(!b)return true;
 if(!count(r,ctx,a,&n))return false;
 if(!n){MOJumpVec2 pos,size;MORoomExitActiveScene*scene;
  GET(p,position2d,a,&pos);GET(p,active_scene,&scene);if(!scene)return false;GET(p,playfield_size,scene,&size);pos.x=size.x+100.0f;GET(p,write_room_exit_target,a,pos);return true;
 }
 GET(r,room_exit_step,a,&index);
 for(;;){
  if(!count(r,ctx,a,&n))return false;
  if(index>=n)return true;
  const void*row;MORoomExitRect zone;MOJumpVec2 point;
  if(!item(r,ctx,a,index,&row))return false;
  GET(p,room_exit_step_zone,row,&zone);GET(p,random_in_zone,zone,&point);
  if(!count(r,ctx,a,&n))return false;
  bool candidate=index==n-1;
  if(!candidate){MOJumpVec3 pos;GET(o,position,a,&pos);candidate=point.x>pos.x;}
  if(candidate){
   GET(p,write_room_exit_step,a,index);GET(p,write_room_exit_target,a,point);
   if(!item(r,ctx,a,index,&row))return false;
   GET(p,room_exit_keep_previous_y,row,&b);
   if(b){MOJumpVec2 target;MOJumpVec3 pos;GET(p,read_room_exit_target,a,&target);GET(o,position,a,&pos);target.y=pos.y;GET(p,write_room_exit_target,a,target);}
   return true;
  }
  ++index;
 }
}
#undef GET
