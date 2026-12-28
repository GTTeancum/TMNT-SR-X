#include "marvel_original_player_jump_tick.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOJumpTickOccurrence{int n;};struct MOJumpController{int n;};struct MOJumpAction{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpSettings{int n;};struct MOJumpFSM{int n;};
typedef struct{char log[80];unsigned n,fail;bool swap,heavy,claimed,finished,wrong_shared;MOJumpTickBoundary phase;MOJumpActor actor;MOJumpTickOccurrence occ;MOJumpController ctl;MOJumpAction act;MOJumpBody body;MOJumpDisplacement disp;MOJumpSettings settings;MOJumpFSM fsm;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
#define Q A;assert(q==&f->occ)
static bool claim(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q,float d){Q;assert(d==.25f);if(f->claimed||!mark(f,'!'))return false;f->claimed=true;f->phase=MO_JUMP_TICK_ENTRY;return true;}
static bool advance(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q,MOJumpTickBoundary from,MOJumpTickBoundary to){Q;assert(f->claimed&&!f->finished&&f->phase==from);char tag=from==MO_JUMP_TICK_ENTRY?'1':from==MO_JUMP_TICK_BODY?'2':'3';assert((tag=='1'&&to==MO_JUMP_TICK_BODY)||(tag=='2'&&to==MO_JUMP_TICK_SPRINT)||(tag=='3'&&from==MO_JUMP_TICK_SPRINT&&to==MO_JUMP_TICK_TAIL));if(!mark(f,tag))return false;f->phase=to;return true;}
static bool finish(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q,MOJumpTickReturn r){Q;assert(f->claimed&&!f->finished);assert((r==MO_JUMP_TICK_PREFIX_RETURN&&f->phase==MO_JUMP_TICK_ENTRY)||(r==MO_JUMP_TICK_TAIL_RETURN&&f->phase==MO_JUMP_TICK_TAIL));if(!mark(f,r==MO_JUMP_TICK_PREFIX_RETURN?'e':'.'))return false;f->finished=true;return true;}
static bool prefix(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q,float d){Q;assert(d==.25f&&f->claimed&&f->phase==MO_JUMP_TICK_ENTRY);return mark(f,'Q');}
#define QUAL(name,tag,phase_value) static bool name(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q){Q;assert(f->claimed&&f->phase==phase_value);return mark(f,tag);}
QUAL(own_body,'b',MO_JUMP_TICK_BODY) QUAL(own_sprint,'s',MO_JUMP_TICK_SPRINT) QUAL(own_tail,'t',MO_JUMP_TICK_TAIL)
#undef QUAL
static bool controller(void*x,MOJumpActor*a,MOJumpController**out){A;if(!mark(f,'C'))return false;*out=&f->ctl;return true;}
static bool action(void*x,MOJumpController*c,MOJumpAction**out){F*f=x;assert(c==&f->ctl);if(!mark(f,'A'))return false;*out=&f->act;return true;}
static bool held(void*x,MOJumpActor*a,MOJumpAction*action,bool*out){A;assert(action==&f->act);if(!mark(f,'H'))return false;*out=true;return true;}
static bool swap(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'S'))return false;*out=f->swap;return true;}
static bool heavy(void*x,MOJumpActor*a,float d,bool b,bool c,bool*out){A;assert(d==.25f&&b&&!c);if(!mark(f,'V'))return false;*out=f->heavy;return true;}
static bool read_bool(void*x,MOJumpActor*a,MOJumpBoolField field,bool*out){A;assert(field==MO_IS_SUPER_JUMP||field==MO_IS_SPRINT_JUMP);if(!mark(f,field==MO_IS_SUPER_JUMP?'U':'R'))return false;*out=field==MO_IS_SUPER_JUMP;return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body);if(!mark(f,'D'))return false;*out=&f->disp;return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp);if(!mark(f,'S'))return false;*out=(MOJumpVec3){0,0,1};return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=&f->settings;return true;}
static bool peak(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'P'))return false;*out=0;return true;}
static bool move(void*x,MOJumpActor*a,float d,bool b,bool c,bool*out){A;assert(d==0&&b&&c);if(!mark(f,'M'))return false;*out=false;return true;}
static bool ground(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'G'))return false;*out=true;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'M'))return false;*out=&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*m,uint8_t state){F*f=x;assert(m==&f->fsm&&state==10);return mark(f,'C');}
#undef A
#undef Q
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.get_controller=controller,.controller_jump_action=action,.is_triggered=held,.read_bool=read_bool,.body_component=body,.displacement=disp,.read_speed=speed,.game_settings=settings,.handle_movement=move};MOOriginalJumpOps wrong=o;
 MOOriginalJumpTickPrefixOps p={.shared=&o,.owns_base_tick=prefix,.check_hero_swap=swap,.check_heavy_attack_virtual=heavy};
 MOOriginalJumpTickBodyOps b={.shared=&o,.owns_body_boundary=own_body,.jump_peak_required_speed=peak};
 MOOriginalJumpTickSprintOps s={.shared=&o,.owns_movement_boundary=own_sprint};
 MOOriginalJumpTickTailOps t={.shared=f->wrong_shared?&wrong:&o,.owns_tail_boundary=own_tail,.is_on_ground_virtual=ground,.fsm_field=fsm,.change_state=change};
 MOOriginalJumpTickOps all={.prefix=&p,.body=&b,.sprint=&s,.tail=&t,.claim_tick=claim,.advance_boundary=advance,.finish_return=finish};return marvel_original_player_state_jump_tick(&all,&f->actor,&f->occ,.25f);}
static unsigned tests;
static void check(F f,const char*trace){assert(run(&f)&&f.finished&&!strcmp(f.log,trace));unsigned n=f.n;assert(!run(&f)&&f.n==n);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&!q.finished&&q.n==i&&!strncmp(q.log,t,i));if(q.claimed){unsigned n=q.n;assert(!run(&q)&&q.n==n);}++tests;}}
int main(void){const char*t="!QCAHSVU1bBDSBDSEP2sMR3tBDSGMC.";F f={0};check(f,t);fail_each(f,t);
 f.swap=true;check(f,"!QCAHSe");fail_each(f,"!QCAHSe");
 f.swap=false;f.heavy=true;check(f,"!QCAHSVe");fail_each(f,"!QCAHSVe");
 f=(F){.wrong_shared=true};assert(!run(&f)&&!f.n&&!f.claimed);++tests;
 printf("PASS %u joined original StateJump Tick host cases\n",tests);return 0;}
