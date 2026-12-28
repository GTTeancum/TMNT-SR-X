#include "marvel_original_player_handle_movement_join.h"
bool marvel_original_player_handle_movement(const MOOriginalHandleMovementJoinOps*p,MOJumpActor*a,const MOMovementOccurrence*q,float delta,bool allow,bool stop,bool*out){
 if(!p||!p->tail||!a||!q||!out||!p->claim_handle_movement||!p->advance_tail||!p->finish_return)return false;
 const MOOriginalHandleMovementTailOps*t=p->tail;const MOOriginalHandleMovementOps*u=t->prefix;
 if(!u||!u->shared||!u->tail||!u->flight||!t->body||!t->sprint||!t->fall||!t->owns_tail_boundary)return false;
 const MOOriginalJumpOps*o=u->shared;if(u->tail->shared!=o||u->flight->shared!=o||t->body->shared!=o||t->sprint->shared!=o||t->fall->shared!=o)return false;
 void*ctx=o->ctx;
 if(!p->claim_handle_movement(ctx,a,q,delta,allow,stop))return false;
 MOJumpVec2 retained;bool actual;
 if(!marvel_original_player_handle_movement_prefix(u,a,q,delta,allow,stop,&retained))return false;
 if(!p->advance_tail(ctx,a,q,delta,allow,stop,retained))return false;
 if(!marvel_original_player_handle_movement_tail(t,a,q,delta,allow,stop,retained,&actual))return false;
 if(!p->finish_return(ctx,a,q,actual))return false;
 *out=actual;return true;
}
