#include "marvel_original_player_team_swap_target_set.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_player_set_team_swap_target(const MOOriginalTeamSwapTargetSetOps*p,MOJumpActor*a,const MOTeamSwapTargetOccurrence*q,MOTeamSwapEnemy*target){
 if(!p||!p->shared||!a||!q)return false;
 const MOOriginalJumpOps*o=p->shared;void*ctx=o->ctx;
 GET(p,owns_set_target,a,q,target);
 GET(p,write_target_field,a,target);
 MOTeamSwapEnemy*actual;GET(p,read_target_field,a,&actual);
 float timer=0.0f;
 if(actual){MOJumpSettings*s;GET(o,game_settings,&s);if(!s)return false;GET(p,team_swap_target_timer,s,&timer);}
 GET(p,write_target_timer_field,a,timer);return true;
}
#undef GET
