#include "marvel_original_player_jump_tick_tail.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOJumpTickOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpCharacterInfo{int n;};struct MOJumpFSM{int n;};
typedef struct {char log[48];unsigned n,fail,infos,toggles,changes;uint8_t state;float z;bool held,missing_info,mismatch_info,flying,isflying,ground,jump,quick,attack,power,special,missing_fsm;MOJumpActor actor;MOJumpTickOccurrence occ;MOJumpBody body;MOJumpDisplacement disp;MOJumpCharacterInfo info[2];MOJumpFSM fsm;} F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body);if(!mark(f,'D'))return false;*out=&f->disp;return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp);if(!mark(f,'S'))return false;*out=(MOJumpVec3){0,0,f->z};return true;}
static bool held(void*x,MOJumpActor*a,MOJumpBoolField field,bool*out){A;assert(field==MO_IS_JUMP_HELD);if(!mark(f,'H'))return false;*out=f->held;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'I'))return false;assert(f->infos<2);*out=f->missing_info?NULL:&f->info[f->mismatch_info&&f->infos>0];++f->infos;return true;}
static bool flying(void*x,MOJumpCharacterInfo*i,bool*out){F*f=x;assert(i==&f->info[0]);if(!mark(f,'F'))return false;*out=f->flying;return true;}
#define PRED(name,tag,field) static bool name(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,tag))return false;*out=f->field;return true;}
PRED(isflying,'Y',isflying) PRED(ground,'G',ground) PRED(jump,'J',jump) PRED(quick,'K',quick) PRED(attack,'A',attack)
#undef PRED
static bool toggle(void*x,MOJumpActor*a){A;if(!mark(f,'T'))return false;++f->toggles;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'M'))return false;*out=f->missing_fsm?NULL:&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*m,uint8_t state){F*f=x;assert(m==&f->fsm&&(state==9||state==10));if(!mark(f,'C'))return false;++f->changes;f->state=state;return true;}
static bool power(void*x,MOJumpActor*a,bool b,bool*out){A;assert(!b);if(!mark(f,'P'))return false;*out=f->power;return true;}
static bool special(void*x,MOJumpActor*a,bool b,bool*out){A;assert(!b);if(!mark(f,'X'))return false;*out=f->special;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.body_component=body,.displacement=disp,.read_speed=speed,.read_bool=held,.current_character_info=info};MOOriginalJumpTickTailOps p={.shared=&o,.owns_tail_boundary=own,.flying=flying,.is_flying=isflying,.toggle_flying=toggle,.fsm_field=fsm,.change_state=change,.is_on_ground_virtual=ground,.should_jump=jump,.can_quick_toggle_to_flight_hero_virtual=quick,.handle_jump_attack_virtual=attack,.check_power_attack_virtual=power,.check_special_attack_virtual=special};return marvel_original_player_state_jump_tick_tail(&p,&f->actor,&f->occ);}
static unsigned tests;
static void test(F f,bool ok,const char*t,uint8_t state,unsigned toggle_count){assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.toggles==toggle_count&&f.state==state&&f.changes==(state?1u:0u));++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);i++){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
static F base(void){return(F){.z=1,.held=true,.flying=true,.jump=true,.quick=true};}
int main(void){F f=base();f.z=-1;test(f,true,"QBDSHIIFYT",0,1);fail_each(f,"QBDSHIIFYT");
 f.held=false;test(f,true,"QBDSHMC",9,0);fail_each(f,"QBDSHMC");
 f=base();f.z=-1;f.missing_info=true;test(f,true,"QBDSHIMC",9,0);
 f=base();f.z=-1;f.flying=false;test(f,true,"QBDSHIIFMC",9,0);
 f=base();f.z=-1;f.isflying=true;test(f,true,"QBDSHIIFYMC",9,0);
 f=base();f.z=-1;f.mismatch_info=true;test(f,false,"QBDSHII",0,0);
 f=base();f.z=-1;f.held=false;f.missing_fsm=true;test(f,false,"QBDSHM",0,0);
 f=base();f.ground=true;test(f,true,"QBDSGMC",10,0);fail_each(f,"QBDSGMC");
 f.z=NAN;test(f,true,"QBDSGMC",10,0);
 f=base();test(f,true,"QBDSGYJIKIFT",0,1);fail_each(f,"QBDSGYJIKIFT");
 f.z=NAN;test(f,true,"QBDSGYJIKIFT",0,1);
 f=base();f.isflying=true;test(f,true,"QBDSGYAPX",0,0);fail_each(f,"QBDSGYAPX");
 f=base();f.jump=false;test(f,true,"QBDSGYJAPX",0,0);
 f=base();f.missing_info=true;test(f,true,"QBDSGYJIAPX",0,0);
 f=base();f.quick=false;test(f,true,"QBDSGYJIKAPX",0,0);
 f=base();f.flying=false;test(f,true,"QBDSGYJIKIFAPX",0,0);
 f.mismatch_info=true;test(f,false,"QBDSGYJIKI",0,0);
 f=base();f.jump=false;f.attack=true;test(f,true,"QBDSGYJA",0,0);
 f.attack=false;f.power=true;test(f,true,"QBDSGYJAP",0,0);
 f.power=false;f.special=true;test(f,true,"QBDSGYJAPX",0,0);
 printf("PASS %u shared original StateJump Tick-tail host cases\n",tests);return 0;}
