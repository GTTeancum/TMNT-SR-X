#include "marvel_original_player_reset_util.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup_array(const MOOriginalClearOps*o,MOJumpActor*a,MOActionBuffer**retained){
 void*ctx=o->ctx;MOActionBuffer*b;GET(o,action_back_buffers,a,&b);if(!b||(*retained&&*retained!=b))return false;*retained=b;return true;
}
bool marvel_original_player_clear_back_buffers(const MOOriginalPlayerClearAllOps*p,MOJumpActor*a,const MOClearAllOccurrence*q){
 if(!p||!p->clear||!a||!q)return false;
 const MOOriginalClearOps*o=p->clear;void*ctx=o->ctx;MOActionBuffer*b=0;
 GET(p,owns_clear_all,a,q,o);
 for(int32_t i=0;;++i){
  int32_t n;if(!lookup_array(o,a,&b))return false;GET(p,array_length,b,&n);if(n<0)return false;
  if(i>=n)break;
  if(!lookup_array(o,a,&b))return false;
  GET(o,write_float_cell,b,i,0.0f);
 }
 GET(p,write_attack_hold_timer,a,0.0f);GET(p,write_attack_force_release,a,true);GET(p,write_power_force_release,a,true);return true;
}
bool marvel_original_player_add_as_camera_target(const MOOriginalPlayerCameraTargetOps*p,MOJumpActor*a,const MOCameraTargetOccurrence*q){
 if(!p||!p->wait||!p->wait->select||!p->wait->select->shared||!a||!q)return false;
 void*ctx=p->wait->select->shared->ctx;
 GET(p,owns_add_as_camera_target,a,q);
 MOStartScene*s;MarvelOriginalRepresentativeRef camera,target;
 GET(p->wait,active_scene,&s);if(!s)return false;
 GET(p,current_camera,s,&camera);if(!marvel_original_representative_nullable(camera))return false;
 if(!camera.object)return true;
 if(!p->camera_target)return false;
 GET(p,claim_add_target,a,q,camera,p->camera_target,&target);
 if(!marvel_original_representative_valid(target))return false;
 return marvel_original_camera_add_target(camera,p->camera_target,target)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef GET
