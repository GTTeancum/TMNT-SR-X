#include "marvel_original_player_start_state.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOStartStateOccurrence{int n;};struct MOWaitForLoadOccurrence{int n;};struct MOStartContextManager{int n;};struct MOStartScene{int n;};struct MOStartCollisionManager{int n;};struct MOJumpFSM{int n;};struct MOJumpPlayerInfo{int n;};struct MOJumpCutscene{int n;};struct MOJumpBody{int n;};
typedef struct{char log[48];unsigned n,fail,bodies,changes;bool wait,reset,editor,has_info,cutscene,authority,missing_child,mismatch_body,enabled;uint8_t next,state;MOWaitForLoadPhase phase;MOJumpActor actor;MOStartStateOccurrence select;MOWaitForLoadOccurrence parent;MOStartContextManager ctx;MOStartScene scene;MOStartCollisionManager manager;MOJumpFSM fsm;MOJumpPlayerInfo info;MOJumpCutscene cut;MOJumpBody body[2];}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOStartStateOccurrence*q,bool reset){A;assert(q==&f->select&&reset==(f->wait?false:f->reset));return mark(f,'Q');}
static bool own_wait(void*x,MOJumpActor*a,const MOWaitForLoadOccurrence*q,MOWaitForLoadPhase p){A;assert(q==&f->parent&&p==f->phase);return mark(f,'W');}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'F'))return false;*out=&f->fsm;return true;}
static bool init(void*x,MOJumpFSM*s){F*f=x;assert(s==&f->fsm);return mark(f,'I');}
static bool ctx(void*x,MOStartContextManager**out){F*f=x;if(!mark(f,'C'))return false;*out=&f->ctx;return true;}
static bool editor(void*x,MOStartContextManager*c,bool*out){F*f=x;assert(c==&f->ctx);if(!mark(f,'E'))return false;*out=f->editor;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpPlayerInfo**out){A;if(!mark(f,'P'))return false;*out=f->has_info?&f->info:NULL;return true;}
static bool cut(void*x,MOJumpActor*a,MOJumpCutscene**out){A;if(!mark(f,'K'))return false;*out=f->cutscene?&f->cut:NULL;return true;}
static bool change(void*x,MOJumpFSM*s,uint8_t state){F*f=x;assert(s==&f->fsm);if(!mark(f,'T'))return false;f->state=state;++f->changes;return true;}
static bool authority(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'A'))return false;*out=f->authority;return true;}
static bool child(void*x,MOJumpActor*a,const MOWaitForLoadOccurrence*q,const MOStartStateOccurrence**out){A;assert(q==&f->parent);if(!mark(f,'H'))return false;*out=f->missing_child?NULL:&f->select;return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch_body&&f->bodies>0];++f->bodies;return true;}
static bool enabled(void*x,MOJumpBody*b,bool v){F*f=x;assert(b==&f->body[0]&&v==(f->phase==MO_WAIT_EXIT));if(!mark(f,'b'))return false;f->enabled=v;return true;}
static bool next(void*x,MOJumpFSM*s,uint8_t*out){F*f=x;assert(s==&f->fsm);if(!mark(f,'N'))return false;*out=f->next;return true;}
static bool scene(void*x,MOStartScene**out){F*f=x;if(!mark(f,'S'))return false;*out=&f->scene;return true;}
static bool manager(void*x,MOStartScene*s,MOStartCollisionManager**out){F*f=x;assert(s==&f->scene);if(!mark(f,'M'))return false;*out=&f->manager;return true;}
static bool invalidate_game(void*x,MOStartCollisionManager*m,MOJumpActor*a){A;assert(m==&f->manager&&f->enabled);return mark(f,'G');}
static bool invalidate_body(void*x,MOStartCollisionManager*m,MOJumpBody*b){F*f=x;assert(m==&f->manager&&b==&f->body[0]&&f->enabled);return mark(f,'R');}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.body_component=body};MOOriginalJumpTickTailOps t={.shared=&o,.fsm_field=fsm,.change_state=change};MOOriginalPlayerStartStateOps p={.shared=&o,.fsm=&t,.owns_select_start_state=own,.fsm_init=init,.context_manager_singleton=ctx,.editor_mode=editor,.player_info_field=info,.current_cutscene_field=cut};if(!f->wait)return marvel_original_player_select_start_state(&p,&f->actor,&f->select,f->reset);MOOriginalPlayerWaitForLoadOps q={.select=&p,.owns_wait_phase=own_wait,.has_authority=authority,.claim_select_start_state=child,.write_body_enabled=enabled,.fsm_next_state=next,.active_scene=scene,.collision_manager=manager,.invalidate_game_object=invalidate_game,.invalidate_rigid_body=invalidate_body};return marvel_original_player_wait_for_game_to_load(&q,&f->actor,&f->parent,f->phase);}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned changes,uint8_t state){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.changes==changes);if(changes)assert(f.state==state);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.reset=true,.editor=true};check(f,true,"QFICEFT",1,5);fail_each(f,"QFICEFT");
 f.reset=false;f.editor=false;check(f,true,"QCEPFT",1,0);
 f.has_info=true;f.cutscene=true;check(f,true,"QCEPKFT",1,1);f.cutscene=false;check(f,true,"QCEPKFT",1,5);
 f=(F){.wait=true,.phase=MO_WAIT_ENTER,.enabled=true};check(f,true,"WBb",0,0);fail_each(f,"WBb");
 f.phase=MO_WAIT_TICK;check(f,true,"WP",0,0);f.has_info=true;check(f,true,"WPA",0,0);
 f.authority=true;const char*t="WPAHQCEPKFT";check(f,true,t,1,5);fail_each(f,t);
 f.missing_child=true;check(f,false,"WPAH",0,0);
 f=(F){.wait=true,.phase=MO_WAIT_EXIT,.next=1};check(f,true,"WFN",0,0);
 f.next=5;const char*x="WFNBbSMGSMBR";check(f,true,x,0,0);fail_each(f,x);
 f.mismatch_body=true;check(f,false,"WFNBbSMGSMB",0,0);
 printf("PASS %u shared original Player start/wait state host cases\n",tests);return 0;}
