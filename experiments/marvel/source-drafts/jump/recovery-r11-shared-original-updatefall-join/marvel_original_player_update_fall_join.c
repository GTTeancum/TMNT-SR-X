#include "marvel_original_player_update_fall_join.h"
bool marvel_original_player_update_fall(const MOOriginalUpdateFallJoinOps*p,MOJumpActor*a,const MOUpdateFallOccurrence*q,const char*down,const char*apex,float delta){
 if(!p||!p->tail||!a||!q||!p->claim_update_fall||!p->advance_tail||!p->finish_return)return false;
 const MOOriginalUpdateFallTailOps*t=p->tail;
 const MOOriginalUpdateFallOps*u=t->shared;
 if(!u||!u->prefix||!u->body||!u->sprint||!u->tail||!u->fall||!t->owns_tail_boundary)return false;
 const MOOriginalJumpOps*o=u->prefix->shared;
 if(!o||u->body->shared!=o||u->sprint->shared!=o||u->tail->shared!=o||u->fall->shared!=o)return false;
 void*ctx=o->ctx;
 if(!p->claim_update_fall(ctx,a,q,down,apex,delta))return false;
 bool moved;
 MOUpdateFallResult r=marvel_original_player_update_fall_prefix(u,a,q,down,apex,delta,&moved);
 if(r==MO_UPDATE_FALL_SOURCE_RETURN)return p->finish_return(ctx,a,q,MO_FALL_RETURN_PREFIX);
 if(r!=MO_UPDATE_FALL_REACHED_SPRINT_UPDATE)return false;
 if(!p->advance_tail(ctx,a,q,delta,moved))return false;
 if(!marvel_original_player_update_fall_tail(t,a,q,delta,moved))return false;
 return p->finish_return(ctx,a,q,MO_FALL_RETURN_TAIL);
}
