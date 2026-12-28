#include "marvel_original_player_jump_tick_prefix.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor {int x;}; struct MOJumpController {int x;};
struct MOJumpAction {int x;}; struct MOJumpCharacterInfo {int x;};
struct MOJumpTickOccurrence {int x;}; struct MOJumpCutscene {int x;};
typedef struct {
 char log[64]; unsigned n,fail,controllers,actions,reads;
 bool triggered,held,swap,heavy,super,doubled,edge,cutscene,can,missing_info,missing_controller;
 bool rewrite_timer; float timer,delta;
 MOJumpActor actor; MOJumpTickOccurrence occurrence; MOJumpController ctl[2];
 MOJumpAction action[2]; MOJumpCharacterInfo info; MOJumpCutscene cut;
} F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define ACT F*f=v;assert(a==&f->actor)
static bool own(void*v,MOJumpActor*a,const MOJumpTickOccurrence*q,float dt){ACT;assert(dt==f->delta||(isnan(dt)&&isnan(f->delta)));return mark(f,'Q')&&q==&f->occurrence;}
static bool ctl(void*v,MOJumpActor*a,MOJumpController**out){ACT;if(!mark(f,'C'))return false;assert(f->controllers<2);*out=f->missing_controller?NULL:&f->ctl[f->controllers++];return true;}
static bool action(void*v,MOJumpController*c,MOJumpAction**out){F*f=v;assert(f->actions<2&&c==&f->ctl[f->actions]);if(!mark(f,'A'))return false;*out=&f->action[f->actions++];return true;}
static bool held_query(void*v,MOJumpActor*a,MOJumpAction*x,bool*out){ACT;assert(x==&f->action[0]);if(!mark(f,'H'))return false;*out=f->triggered;return true;}
static bool write_bool(void*v,MOJumpActor*a,MOJumpBoolField field,bool b){ACT;assert(field==MO_IS_JUMP_HELD&&!b);if(!mark(f,'L'))return false;f->held=b;return true;}
static bool swap(void*v,MOJumpActor*a,bool*out){ACT;if(!mark(f,'S'))return false;*out=f->swap;return true;}
static bool heavy(void*v,MOJumpActor*a,float d,bool x,bool y,bool*out){ACT;assert((d==f->delta||(isnan(d)&&isnan(f->delta)))&&x&&!y);if(!mark(f,'V'))return false;*out=f->heavy;return true;}
static bool read_bool(void*v,MOJumpActor*a,MOJumpBoolField field,bool*out){ACT;if(field==MO_IS_SUPER_JUMP){if(!mark(f,'U'))return false;*out=f->super;}else{assert(field==MO_IS_DOUBLE_JUMP);if(!mark(f,'D'))return false;*out=f->doubled;}return true;}
static bool timer_read(void*v,MOJumpActor*a,MOJumpFloatField field,float*out){ACT;assert(field==MO_EXTRA_JUMP_DOUBLE_TAP_TIMER);if(!mark(f,'T'))return false;assert(f->reads<2);++f->reads;*out=f->timer;return true;}
static bool timer_write(void*v,MOJumpActor*a,MOJumpFloatField field,float x){ACT;assert(field==MO_EXTRA_JUMP_DOUBLE_TAP_TIMER);if(!mark(f,'W'))return false;float want=f->timer-f->delta;assert(x==want||(isnan(x)&&isnan(want)));f->timer=x;return true;}
static bool edge(void*v,MOJumpActor*a,MOJumpAction*x,bool*out){ACT;assert(x==&f->action[1]);if(!mark(f,'J'))return false;*out=f->edge;if(f->rewrite_timer)f->timer=0;return true;}
static bool cut(void*v,MOJumpActor*a,MOJumpCutscene**out){ACT;if(!mark(f,'K'))return false;*out=f->cutscene?&f->cut:NULL;return true;}
static bool info(void*v,MOJumpActor*a,MOJumpCharacterInfo**out){ACT;if(!mark(f,'I'))return false;*out=f->missing_info?NULL:&f->info;return true;}
static bool can(void*v,MOJumpCharacterInfo*i,bool*out){F*f=v;assert(i==&f->info);if(!mark(f,'B'))return false;*out=f->can;return true;}
static bool dbl(void*v,MOJumpActor*a){ACT;return mark(f,'X');}
#undef ACT
static MOJumpTickPrefixResult run(F*f){
 MOOriginalJumpOps o={.ctx=f,.get_controller=ctl,.controller_jump_action=action,.is_triggered=held_query,.write_bool=write_bool,.read_bool=read_bool,.write_float=timer_write,.current_character_info=info,.can_double_jump=can};
 MOOriginalJumpTickPrefixOps p={.shared=&o,.owns_base_tick=own,.check_hero_swap=swap,.check_heavy_attack_virtual=heavy,.read_float=timer_read,.is_just_triggered=edge,.current_cutscene=cut,.do_double_jump_virtual=dbl};
 return marvel_original_player_state_jump_tick_prefix(&p,&f->actor,&f->occurrence,f->delta);
}
static unsigned tests;
static F base(void){return (F){.triggered=true,.held=true,.edge=true,.can=true,.timer=2,.delta=1};}
static void verify(F f,MOJumpTickPrefixResult r,const char*trace,bool held){assert(run(&f)==r);assert(!strcmp(f.log,trace)&&f.held==held);++tests;}
static void fail_each(F f,const char*trace){for(unsigned i=1;i<=strlen(trace);i++){F q=f;q.fail=i;assert(run(&q)==MO_JUMP_TICK_UNAVAILABLE);assert(q.n==i&&!strncmp(q.log,trace,i));++tests;}}
int main(void){
 const char*full="QCAHSVUDTWCAJTKIBX";
 const char*released="QCAHLSVUDTWCAJTKIBX";
 F f=base();verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,full,true);fail_each(f,full);
 f.triggered=false;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,released,false);fail_each(f,released);
 f=base();f.swap=true;verify(f,MO_JUMP_TICK_SOURCE_RETURN,"QCAHS",true);
 f.triggered=false;verify(f,MO_JUMP_TICK_SOURCE_RETURN,"QCAHLS",false);
 f=base();f.heavy=true;verify(f,MO_JUMP_TICK_SOURCE_RETURN,"QCAHSV",true);
 f=base();f.super=true;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVU",true);
 f=base();f.doubled=true;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUD",true);
 f=base();f.edge=false;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJ",true);
 f=base();f.timer=1;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJT",true);
 f=base();f.timer=0;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJT",true);
 f=base();f.timer=NAN;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJT",true);
 f=base();f.delta=NAN;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJT",true);
 f=base();f.rewrite_timer=true;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJT",true);
 f=base();f.cutscene=true;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJTK",true);
 f=base();f.can=false;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,"QCAHSVUDTWCAJTKIB",true);
 f=base();f.missing_info=true;verify(f,MO_JUMP_TICK_UNAVAILABLE,"QCAHSVUDTWCAJTKI",true);
 f=base();f.missing_controller=true;verify(f,MO_JUMP_TICK_UNAVAILABLE,"QC",true);
 f=base();f.held=false;verify(f,MO_JUMP_TICK_REACHED_BODY_BOUNDARY,full,false);
 assert(marvel_original_player_state_jump_tick_prefix(NULL,&f.actor,&f.occurrence,1)==MO_JUMP_TICK_UNAVAILABLE);++tests;
 printf("PASS %u shared original StateJump Tick-prefix host cases\n",tests);return 0;
}
