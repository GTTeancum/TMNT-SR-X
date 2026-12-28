#include "marvel_original_player_activation_state.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOInactiveOccurrence{int n;};struct MODelayActivationOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpPlayerInfo{int n;};struct MOJumpFSM{int n;};struct MOStartScene{int n;};struct MOStartCollisionManager{int n;};
typedef struct{char log[24];unsigned n,fail,infos,changes;bool inactive,has_info,mismatch,active,enabled;int32_t hero,next;uint8_t player,state;float timer,delta;MODelayActivationPhase phase;MOJumpActor actor;MOInactiveOccurrence in;MODelayActivationOccurrence delay;MOJumpBody body;MOJumpPlayerInfo info[2];MOJumpFSM fsm;MOStartScene scene;MOStartCollisionManager manager;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own_in(void*x,MOJumpActor*a,const MOInactiveOccurrence*q){A;return mark(f,'Q')&&q==&f->in;}
static bool own_delay(void*x,MOJumpActor*a,const MODelayActivationOccurrence*q,MODelayActivationPhase p,float d){A;assert(p==f->phase&&(d==f->delta||(isnan(d)&&isnan(f->delta))));return mark(f,'q')&&q==&f->delay;}
static bool info(void*x,MOJumpActor*a,MOJumpPlayerInfo**out){A;if(!mark(f,'I'))return false;*out=f->has_info?&f->info[f->mismatch&&f->infos>0]:NULL;++f->infos;return true;}
static bool hero(void*x,MOJumpPlayerInfo*i,int32_t*out){F*f=x;assert(i==&f->info[0]);if(!mark(f,'H'))return false;*out=f->hero;return true;}
static bool player(void*x,MOJumpActor*a,uint8_t*out){A;if(!mark(f,'P'))return false;*out=f->player;return true;}
static bool active(void*x,MOJumpActor*a,bool v){A;assert(!v);if(!mark(f,'A'))return false;f->active=v;return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool enabled(void*x,MOJumpBody*b,bool v){F*f=x;assert(b==&f->body&&v==(f->phase==MO_DELAY_EXIT));if(!mark(f,'E'))return false;f->enabled=v;return true;}
static bool scene(void*x,MOStartScene**out){F*f=x;if(!mark(f,'S'))return false;*out=&f->scene;return true;}
static bool manager(void*x,MOStartScene*s,MOStartCollisionManager**out){F*f=x;assert(s==&f->scene);if(!mark(f,'M'))return false;*out=&f->manager;return true;}
static bool invalidate(void*x,MOStartCollisionManager*m,MOJumpActor*a){A;assert(m==&f->manager);return mark(f,'G');}
static bool idle(void*x,MOJumpActor*a,const char**out){A;if(!mark(f,'L'))return false;*out="idle";return true;}
static bool play(void*x,MOJumpActor*a,const char*i,bool b,float speed){A;assert(!strcmp(i,"idle")&&!b&&speed==1);return mark(f,'Y');}
static bool read_timer(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'R'))return false;*out=f->timer;return true;}
static bool write_timer(void*x,MOJumpActor*a,float t){A;if(!mark(f,'W'))return false;f->timer=t;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'F'))return false;*out=&f->fsm;return true;}
static bool next(void*x,MOJumpActor*a,int32_t*out){A;if(!mark(f,'N'))return false;*out=f->next;return true;}
static bool change(void*x,MOJumpFSM*s,uint8_t v){F*f=x;assert(s==&f->fsm);if(!mark(f,'C'))return false;f->state=v;++f->changes;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.body_component=body,.play_animation_virtual=play};MOOriginalJumpTickTailOps t={.shared=&o,.fsm_field=fsm,.change_state=change};MOOriginalPlayerStartStateOps s={.shared=&o,.fsm=&t,.player_info_field=info};MOOriginalPlayerWaitForLoadOps w={.select=&s,.write_body_enabled=enabled,.active_scene=scene,.collision_manager=manager,.invalidate_game_object=invalidate};MOOriginalPlayerActivationOps p={.wait=&w,.owns_inactive_enter=own_in,.current_hero_index=hero,.player_index=player,.set_active_virtual=active,.owns_delay_phase=own_delay,.idle_anim_name_virtual=idle,.read_delay_timer=read_timer,.write_delay_timer=write_timer,.next_state_field=next};return f->inactive?marvel_original_player_state_inactive_enter(&p,&f->actor,&f->in):marvel_original_player_state_delay_activation(&p,&f->actor,&f->delay,f->phase,f->delta);}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned changes,uint8_t state){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.changes==changes);if(changes)assert(f.state==state);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.inactive=true,.active=true};check(f,true,"QI",0,0);f.has_info=true;f.hero=2;f.player=2;check(f,true,"QIIHP",0,0);
 f.hero=3;check(f,true,"QIIHPA",0,0);fail_each(f,"QIIHPA");f.mismatch=true;check(f,false,"QII",0,0);
 f=(F){.phase=MO_DELAY_ENTER,.enabled=true};check(f,true,"qBESMGLY",0,0);fail_each(f,"qBESMGLY");
 f.phase=MO_DELAY_EXIT;check(f,true,"qBESMG",0,0);
 f=(F){.phase=MO_DELAY_TICK,.timer=1,.delta=1,.next=5};check(f,true,"qRWR",0,0);
 f.delta=2;check(f,true,"qRWRFNC",1,5);fail_each(f,"qRWRFNC");
 f.next=-1;check(f,true,"qRWRFNC",1,255);f.delta=NAN;check(f,true,"qRWR",0,0);
 printf("PASS %u shared original Player Inactive/DelayActivation host cases\n",tests);return 0;}
