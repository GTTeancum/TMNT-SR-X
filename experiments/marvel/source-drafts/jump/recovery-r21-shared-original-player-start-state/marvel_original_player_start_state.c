#include "marvel_original_player_start_state.h"
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
static const MOOriginalJumpOps*shared(const MOOriginalPlayerStartStateOps*p){return p&&p->shared&&p->fsm&&p->fsm->shared==p->shared?p->shared:0;}
static bool lookup_fsm(const MOOriginalPlayerStartStateOps*p,MOJumpActor*a,MOJumpFSM**retained){void*ctx=p->shared->ctx;MOJumpFSM*f;GET(p->fsm,fsm_field,a,&f);if(!f||(*retained&&*retained!=f))return false;*retained=f;return true;}
bool marvel_original_player_select_start_state(const MOOriginalPlayerStartStateOps*p,MOJumpActor*a,const MOStartStateOccurrence*q,bool reset){
 const MOOriginalJumpOps*o=shared(p);if(!o||!a||!q)return false;void*ctx=o->ctx;MOJumpFSM*f=0;
 GET(p,owns_select_start_state,a,q,reset);
 if(reset){if(!lookup_fsm(p,a,&f))return false;GET(p,fsm_init,f);}
 MOStartContextManager*m;bool editor;uint8_t state;
 GET(p,context_manager_singleton,&m);if(!m)return false;GET(p,editor_mode,m,&editor);
 if(editor)state=5;
 else{MOJumpPlayerInfo*i;GET(p,player_info_field,a,&i);
  if(!i)state=0;
  else{MOJumpCutscene*c;GET(p,current_cutscene_field,a,&c);state=c?1:5;}
 }
 if(!lookup_fsm(p,a,&f))return false;
 GET(p->fsm,change_state,f,state);return true;
}
static bool lookup_collision_manager(const MOOriginalPlayerWaitForLoadOps*p,MOStartScene**scene,MOStartCollisionManager**manager){void*ctx=p->select->shared->ctx;MOStartScene*s;MOStartCollisionManager*m;GET(p,active_scene,&s);if(!s||(*scene&&*scene!=s))return false;GET(p,collision_manager,s,&m);if(!m||(*manager&&*manager!=m))return false;*scene=s;*manager=m;return true;}
bool marvel_original_player_wait_for_game_to_load(const MOOriginalPlayerWaitForLoadOps*p,MOJumpActor*a,const MOWaitForLoadOccurrence*q,MOWaitForLoadPhase phase){
 if(!p||!a||!q||(phase!=MO_WAIT_ENTER&&phase!=MO_WAIT_TICK&&phase!=MO_WAIT_EXIT))return false;
 const MOOriginalPlayerStartStateOps*s=p->select;const MOOriginalJumpOps*o=shared(s);if(!o)return false;void*ctx=o->ctx;
 GET(p,owns_wait_phase,a,q,phase);
 if(phase==MO_WAIT_TICK){MOJumpPlayerInfo*i;bool authority;GET(s,player_info_field,a,&i);if(!i)return true;GET(p,has_authority,a,&authority);if(!authority)return true;
  const MOStartStateOccurrence*child;GET(p,claim_select_start_state,a,q,&child);if(!child)return false;return marvel_original_player_select_start_state(s,a,child,false);
 }
 MOJumpBody*b;
 if(phase==MO_WAIT_ENTER){GET(o,body_component,a,&b);if(!b)return false;GET(p,write_body_enabled,b,false);return true;}
 MOJumpFSM*f=0;uint8_t next;if(!lookup_fsm(s,a,&f))return false;GET(p,fsm_next_state,f,&next);if(next==1)return true;
 GET(o,body_component,a,&b);if(!b)return false;GET(p,write_body_enabled,b,true);
 MOStartScene*scene=0;MOStartCollisionManager*manager=0;
 if(!lookup_collision_manager(p,&scene,&manager))return false;
 GET(p,invalidate_game_object,manager,a);
 if(!lookup_collision_manager(p,&scene,&manager))return false;
 MOJumpBody*again;GET(o,body_component,a,&again);if(!again||again!=b)return false;
 GET(p,invalidate_rigid_body,manager,again);return true;
}
#undef GET
