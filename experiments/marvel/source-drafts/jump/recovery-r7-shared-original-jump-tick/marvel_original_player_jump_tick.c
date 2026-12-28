#include "marvel_original_player_jump_tick.h"
bool marvel_original_player_state_jump_tick(const MOOriginalJumpTickOps*p,MOJumpActor*a,const MOJumpTickOccurrence*q,float delta){
 if(!p||!a||!q||!p->prefix||!p->body||!p->sprint||!p->tail||!p->claim_tick||!p->advance_boundary||!p->finish_return)return false;
 const MOOriginalJumpOps*o=p->prefix->shared;
 if(!o||p->body->shared!=o||p->sprint->shared!=o||p->tail->shared!=o)return false;
 void*ctx=o->ctx;
 if(!p->claim_tick(ctx,a,q,delta))return false;
 MOJumpTickPrefixResult r=marvel_original_player_state_jump_tick_prefix(p->prefix,a,q,delta);
 if(r==MO_JUMP_TICK_SOURCE_RETURN)return p->finish_return(ctx,a,q,MO_JUMP_TICK_PREFIX_RETURN);
 if(r!=MO_JUMP_TICK_REACHED_BODY_BOUNDARY)return false;
 if(!p->advance_boundary(ctx,a,q,MO_JUMP_TICK_ENTRY,MO_JUMP_TICK_BODY))return false;
 if(!marvel_original_player_state_jump_tick_body(p->body,a,q))return false;
 if(!p->advance_boundary(ctx,a,q,MO_JUMP_TICK_BODY,MO_JUMP_TICK_SPRINT))return false;
 if(!marvel_original_player_state_jump_tick_sprint(p->sprint,a,q))return false;
 if(!p->advance_boundary(ctx,a,q,MO_JUMP_TICK_SPRINT,MO_JUMP_TICK_TAIL))return false;
 if(!marvel_original_player_state_jump_tick_tail(p->tail,a,q))return false;
 return p->finish_return(ctx,a,q,MO_JUMP_TICK_TAIL_RETURN);
}
