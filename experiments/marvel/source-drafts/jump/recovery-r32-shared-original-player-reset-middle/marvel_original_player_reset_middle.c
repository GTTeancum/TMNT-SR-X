#include "marvel_original_player_reset_middle.h"
#define DO(owner,name,...) do {if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool mo_original_player_reset_middle(const MOOriginalPlayerResetMiddleOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 if(!o||!a||!p||!o->team_swap||!o->team_swap->shared)return false;
 const MOOriginalTeamSwapTargetSetOps*t=o->team_swap;const MOOriginalJumpOps*shared=t->shared;void*ctx=shared->ctx;
 DO(o,owns_reset_middle,a,p);
 const MOTeamSwapTargetOccurrence*team=0;DO(o,claim_team_swap_set,a,p,t,&team);
 if(!marvel_original_player_set_team_swap_target(t,a,team,0))return false;
 /* Separate original stfld IL01c7 even though child already wrote timer. */
 DO(t,write_target_timer_field,a,0.f);
 const MOClearAllOccurrence*clear=0;DO(o,claim_clear_all,a,p,o->clear_all,&clear);
 if(!marvel_original_player_clear_back_buffers(o->clear_all,a,clear))return false;
 MOCombatRing*ring=0;DO(o,get_combat_ring,a,&ring);if(!ring)return false;
 const MORingResetOccurrence*rr=0;DO(o,claim_ring_reset,a,p,ring,o->ring_reset,&rr);
 if(!marvel_original_combat_ring_reset(o->ring_reset,ring,rr))return false;
 const MOOriginalHandleMovementTailOps*m=o->movement_fields;bool flipped;
 if(!m||!m->prefix||m->prefix->shared!=shared)return false;
 DO(m,horizontal_flipped_virtual,a,&flipped);DO(m,write_last_movement_flip,a,flipped);return true;
}
#undef DO
