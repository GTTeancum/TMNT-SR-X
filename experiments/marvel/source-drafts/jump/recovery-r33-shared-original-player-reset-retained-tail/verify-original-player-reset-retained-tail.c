#include "marvel_original_player_reset_retained_tail.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int token;};struct MOPlayerResetOccurrence{int token;};
struct MOPlayerSpecialWaitingIDs{int token;};struct MOPlayerSpecialInstanceSetOccurrence{int token;};
struct MOStartStateOccurrence{int token;};struct MOJumpFSM{int token;};struct MOStartContextManager{int token;};
typedef struct {char trace[64];unsigned n,fail,phase;bool null_list;int32_t expect_instance;MOPlayerSpecialWaitingIDs list;MOPlayerSpecialInstanceSetOccurrence inst;MOStartStateOccurrence start;MOJumpFSM fsm;MOStartContextManager manager;} F;
static bool hit(F*f,char c){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool phase(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,unsigned il){F*f=v;assert(a->token==1&&p->token==2&&il==f->phase);return hit(f,'P');}
static bool wb(void*v,MOJumpActor*a,MOPlayerResetTailBoolField k,bool x){assert(a->token==1&&!x);char ch=0;switch(k){case MO_RESET_DEATH_COMPLETED:ch='d';break;case MO_RESET_SPECIAL_IS_HELD:ch='i';break;case MO_RESET_SPECIAL_WAS_HELD:ch='h';break;case MO_RESET_SPECIAL_ALREADY_RELEASED:ch='r';break;case MO_RESET_SPECIAL_READY_TEAM_UP:ch='y';break;case MO_RESET_SPECIAL_TEAM_UP_BONUS:ch='b';break;default:assert(0);}return hit(v,ch);}
static bool wf(void*v,MOJumpActor*a,MOPlayerResetTailFloatField k,float x){assert(a->token==1&&x==0.f);char ch=0;switch(k){case MO_RESET_SPECIAL_HOLD_TIMER:ch='t';break;case MO_RESET_AMMO_REFRESH_COOLDOWN:ch='m';break;case MO_RESET_DODGE_ELAPSED:ch='d';break;case MO_RESET_GRAB_REACTION_TIMER:ch='g';break;default:assert(0);}return hit(v,ch);}
static bool wi(void*v,MOJumpActor*a,MOPlayerResetTailIntField k,int32_t x){F*f=v;assert(a->token==1);if(k==MO_PLAYER_SPECIAL_ATTACK_INSTANCE_ID){assert(x==f->expect_instance);return hit(f,'I');}assert((k==MO_RESET_OLD_ENERGY||k==MO_RESET_OLD_AMMO)&&x==-1);return hit(f,k==MO_RESET_OLD_ENERGY?'E':'A');}
static bool readlist(void*v,MOJumpActor*a,MOPlayerSpecialWaitingIDs**out){F*f=v;assert(a->token==1);*out=f->null_list?0:&f->list;return hit(f,'L');}
static bool clear(void*v,MOPlayerSpecialWaitingIDs*l){F*f=v;assert(l==&f->list);return hit(f,'C');}
static bool claimset(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOPlayerSpecialInstanceSetOccurrence**out){F*f=v;assert(a->token==1&&p->token==2);*out=&f->inst;return hit(f,'Q');}
static bool ownset(void*v,MOJumpActor*a,const MOPlayerSpecialInstanceSetOccurrence*p){F*f=v;assert(a->token==1&&p==&f->inst);return hit(f,'s');}
static bool claimstart(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOStartStateOccurrence**out){F*f=v;assert(a->token==1&&p->token==2);*out=&f->start;return hit(f,'K');}
static bool ownstart(void*v,MOJumpActor*a,const MOStartStateOccurrence*p,bool reset){F*f=v;assert(a->token==1&&p==&f->start&&reset);return hit(f,'o');}
static bool fsm(void*v,MOJumpActor*a,MOJumpFSM**out){F*f=v;assert(a->token==1);*out=&f->fsm;return hit(f,'f');}
static bool fsm_init(void*v,MOJumpFSM*p){F*f=v;assert(p==&f->fsm);return hit(f,'n');}
static bool manager(void*v,MOStartContextManager**out){F*f=v;*out=&f->manager;return hit(f,'c');}
static bool editor(void*v,MOStartContextManager*m,bool*out){F*f=v;assert(m==&f->manager);*out=false;return hit(f,'e');}
static bool playerinfo(void*v,MOJumpActor*a,MOJumpPlayerInfo**out){assert(a->token==1);*out=0;return hit(v,'p');}
static bool state(void*v,MOJumpFSM*p,uint8_t s){F*f=v;assert(p==&f->fsm&&s==0);return hit(f,'z');}
static bool run(F*f){MOJumpActor a={1};MOPlayerResetOccurrence p={2};MOOriginalJumpOps shared={.ctx=f};MOOriginalJumpTickTailOps tail={.shared=&shared,.fsm_field=fsm,.change_state=state};MOOriginalPlayerStartStateOps start={.shared=&shared,.fsm=&tail,.owns_select_start_state=ownstart,.fsm_init=fsm_init,.context_manager_singleton=manager,.editor_mode=editor,.player_info_field=playerinfo};MOOriginalPlayerSpecialInstanceSetOps integer={f,ownset,wi};MOOriginalPlayerResetRetainedTailOps o={.ctx=f,.integer=&integer,.start_state=&start,.owns_reset_phase=phase,.write_bool_field=wb,.write_float_field=wf,.read_special_waiting_ids_field=readlist,.clear_list_byte=clear,.claim_special_instance_set=claimset,.claim_select_start_state=claimstart};return f->phase==0x264?mo_original_player_reset_special_retained_fields(&o,&a,&p):mo_original_player_reset_final_retained_fields(&o,&a,&p);}
int main(void){const char*first="PdihrLCtyb",*last="PEAmdgQsIKofncepfz";F f={.phase=0x264};assert(run(&f)&&!strcmp(f.trace,first));for(unsigned i=1;i<=strlen(first);i++){f=(F){.phase=0x264,.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,first,i));}f=(F){.phase=0x264,.null_list=true};assert(!run(&f)&&!strcmp(f.trace,"PdihrL"));f=(F){.phase=0x2af};assert(run(&f)&&!strcmp(f.trace,last));for(unsigned i=1;i<=strlen(last);i++){f=(F){.phase=0x2af,.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,last,i));}f=(F){.expect_instance=INT32_MIN};MOJumpActor a={1};MOOriginalPlayerSpecialInstanceSetOps integer={&f,ownset,wi};assert(mo_original_player_set_special_attack_instance_id(&integer,&a,&f.inst,INT32_MIN)&&!strcmp(f.trace,"sI"));printf("PASS %zu original Player retained reset tail and shared start-state composition cases; abstract logical owner only\n",strlen(first)+strlen(last)+4);return 0;}
