#include "marvel_original_player_movement_reversal.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static bool lookup(const MOOriginalJumpOps*o,MOJumpActor*a,MOJumpBody**b,MOJumpDisplacement**d){void*ctx=o->ctx;GET(o,body_component,a,b);if(!*b)return false;GET(o,displacement,*b,d);return *d!=0;}
bool marvel_original_player_handle_movement_reversal(const MOOriginalMovementReversalOps*p,MOJumpActor*a,const MOReversalOccurrence*q){
 if(!p||!p->shared||!p->fall||!a||!q||p->fall->shared!=p->shared)return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;
 GET(p,owns_reversal,a,q);
 MOJumpBody*b,*again_b;MOJumpDisplacement*d,*again_d;MOJumpVec3 max,speed;
 if(!lookup(o,a,&b,&d))return false;
 GET(p->fall,read_max_speed,d,&max);
 if(!lookup(o,a,&again_b,&again_d)||again_b!=b||again_d!=d)return false;
 GET(o,read_speed,d,&speed);
 float*component=0;int32_t current_sign,target_sign;
 if(speed.x!=0.0f){GET(p,math_sign_single,speed.x,&current_sign);GET(p,math_sign_single,max.x,&target_sign);if(current_sign!=target_sign)component=&speed.x;}
 if(!component&&speed.y!=0.0f){GET(p,math_sign_single,speed.y,&current_sign);GET(p,math_sign_single,max.y,&target_sign);if(current_sign!=target_sign)component=&speed.y;}
 if(component){MOJumpSettings*s;float factor;GET(o,game_settings,&s);if(!s)return false;GET(p,speed_factor_when_reversing,s,&factor);*component=*component*(-factor);}
 if(!lookup(o,a,&again_b,&again_d)||again_b!=b||again_d!=d)return false;
 GET(o,write_speed,d,speed);return true;
}
#undef GET
