#include "marvel_original_player_update_fall_join.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOUpdateFallOccurrence{int n;};struct MOJumpAnimator{int n;};struct MOJumpSprint{int n;};struct MOJumpController{int n;};struct MOJumpAction{int n;};struct MOJumpCharacterInfo{int n;};struct MOJumpFSM{int n;};
typedef struct{char log[80];unsigned n,fail;bool claimed,advanced,finished,moved,swap,edge,wrong_shared;MOJumpActor actor;MOUpdateFallOccurrence occ;MOJumpAnimator anim;MOJumpSprint sprint;MOJumpController ctl;MOJumpAction action;MOJumpCharacterInfo info;MOJumpFSM fsm;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
#define O A;assert(q==&f->occ)
static bool claim(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,const char*d,const char*p,float dt){O;assert(!strcmp(d,"down")&&!strcmp(p,"apex")&&dt==.5f);if(f->claimed||!mark(f,'!'))return false;f->claimed=true;return true;}
static bool own(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,const char*d,const char*p,float dt){O;assert(f->claimed&&!f->advanced&&!strcmp(d,"down")&&!strcmp(p,"apex")&&dt==.5f);return mark(f,'Q');}
static bool advance(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,float dt,bool m){O;assert(f->claimed&&!f->advanced&&!f->finished&&dt==.5f&&m==f->moved);if(!mark(f,'>'))return false;f->advanced=true;return true;}
static bool own_tail(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,float dt,bool m){O;assert(f->claimed&&f->advanced&&!f->finished&&dt==.5f&&m==f->moved);return mark(f,'q');}
static bool finish(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,MOUpdateFallReturn r){O;assert(f->claimed&&!f->finished&&f->advanced==(r==MO_FALL_RETURN_TAIL));if(!mark(f,r==MO_FALL_RETURN_PREFIX?'e':'.'))return false;f->finished=true;return true;}
static bool swap(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'S'))return false;*out=f->swap;return true;}
static bool timer(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'T'))return false;*out=1;return true;}
static bool timer_write(void*x,MOJumpActor*a,float t){A;assert(t==1.5f);return mark(f,'W');}
static bool animator(void*x,MOJumpActor*a,MOJumpAnimator**out){A;if(!mark(f,'M'))return false;*out=&f->anim;return true;}
static bool finished(void*x,MOJumpAnimator*m,bool*out){F*f=x;assert(m==&f->anim);if(!mark(f,'F'))return false;*out=false;return true;}
static bool own_move(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q){O;assert(f->claimed&&!f->advanced);return mark(f,'O');}
static bool move(void*x,MOJumpActor*a,float dt,bool b,bool c,bool*out){A;assert(dt==0&&b&&c);if(!mark(f,'H'))return false;*out=f->moved;return true;}
static bool read(void*x,MOJumpActor*a,MOJumpBoolField field,bool*out){A;assert(field==MO_IS_SPRINT_JUMP||field==MO_IS_DOUBLE_JUMP);if(!mark(f,field==MO_IS_SPRINT_JUMP?'R':'B'))return false;*out=false;return true;}
static bool ctl(void*x,MOJumpActor*a,MOJumpController**out){A;if(!mark(f,'K'))return false;*out=&f->ctl;return true;}
static bool action(void*x,MOJumpController*c,MOJumpAction**out){F*f=x;assert(c==&f->ctl);if(!mark(f,'A'))return false;*out=&f->action;return true;}
static bool edge(void*x,MOJumpActor*a,MOJumpAction*j,bool*out){A;assert(j==&f->action);if(!mark(f,'J'))return false;*out=f->edge;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'I'))return false;*out=&f->info;return true;}
static bool can(void*x,MOJumpCharacterInfo*i,bool*out){F*f=x;assert(i==&f->info);if(!mark(f,'V'))return false;*out=true;return true;}
static bool dbl(void*x,MOJumpActor*a){A;return mark(f,'X');}
static bool sprint(void*x,MOJumpActor*a,MOJumpSprint**out){A;if(!mark(f,'s'))return false;*out=&f->sprint;return true;}
static bool start(void*x,MOJumpSprint*s,MOJumpController*c){F*f=x;assert(s==&f->sprint&&c==&f->ctl);return mark(f,'a');}
static bool update(void*x,MOJumpSprint*s,float dt,bool m){F*f=x;assert(s==&f->sprint&&dt==.5f&&m==f->moved&&f->advanced);return mark(f,'u');}
static bool ground(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'G'))return false;*out=true;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'L'))return false;*out=&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*l,uint8_t state){F*f=x;assert(l==&f->fsm&&state==(f->advanced?10:8));return mark(f,'Z');}
#undef A
#undef O
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.get_controller=ctl,.controller_jump_action=action,.handle_movement=move,.read_bool=read,.current_character_info=info,.can_double_jump=can,.get_sprint=sprint};MOOriginalJumpOps wrong=o;MOOriginalJumpTickPrefixOps p={.shared=&o,.check_hero_swap=swap,.is_just_triggered=edge,.do_double_jump_virtual=dbl};MOOriginalJumpTickBodyOps b={.shared=&o,.animator=animator};MOOriginalJumpTickSprintOps s={.shared=&o};MOOriginalJumpTickTailOps t={.shared=&o,.is_on_ground_virtual=ground,.fsm_field=fsm,.change_state=change};MOOriginalFallOps l={.shared=f->wrong_shared?&wrong:&o,.write_local_timer=timer_write};MOOriginalUpdateFallOps u={.prefix=&p,.body=&b,.sprint=&s,.tail=&t,.fall=&l,.owns_update_fall=own,.owns_air_movement=own_move,.local_timer=timer,.animator_finished=finished};MOOriginalUpdateFallTailOps tail={.shared=&u,.owns_tail_boundary=own_tail,.sprint_start=start,.sprint_update=update};MOOriginalUpdateFallJoinOps all={.tail=&tail,.claim_update_fall=claim,.advance_tail=advance,.finish_return=finish};return marvel_original_player_update_fall(&all,&f->actor,&f->occ,"down","apex",.5f);}
static unsigned tests;
static void check(F f,const char*t){assert(run(&f)&&f.finished&&!strcmp(f.log,t));unsigned n=f.n;assert(!run(&f)&&f.n==n);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&!q.finished&&q.n==i&&!strncmp(q.log,t,i));if(q.claimed){unsigned n=q.n;assert(!run(&q)&&q.n==n);}++tests;}}
int main(void){F f={.moved=true};const char*t="!QSTWMFOHRKAJ>qsKasuGLZ.";check(f,t);fail_each(f,t);
 f.moved=false;check(f,t);fail_each(f,t);
 f.swap=true;check(f,"!QSe");fail_each(f,"!QSe");
 f.swap=false;f.edge=true;check(f,"!QSTWMFOHRKAJIVBXLZe");fail_each(f,"!QSTWMFOHRKAJIVBXLZe");
 f=(F){.wrong_shared=true};assert(!run(&f)&&!f.n&&!f.claimed);++tests;
 printf("PASS %u joined original UpdateFall host cases\n",tests);return 0;}
