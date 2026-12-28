#include "marvel_original_player_update_fall.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOUpdateFallOccurrence{int n;};struct MOJumpAnimator{int n;};struct MOJumpController{int n;};struct MOJumpAction{int n;};struct MOJumpCharacterInfo{int n;};struct MOJumpFSM{int n;};
typedef struct{char log[64];unsigned n,fail;bool swap,finished,equal,sprint,moved,edge,can,doubled,missing_info;MOJumpActor actor;MOUpdateFallOccurrence occ;MOJumpAnimator animator;MOJumpController ctl;MOJumpAction action;MOJumpCharacterInfo info;MOJumpFSM fsm;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,const char*d,const char*p,float dt){A;assert(q==&f->occ&&!strcmp(d,"down")&&!strcmp(p,"apex")&&dt==.5f);return mark(f,'Q');}
static bool owns_move(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q){A;assert(q==&f->occ);return mark(f,'O');}
static bool swap(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'S'))return false;*out=f->swap;return true;}
static bool timer(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'T'))return false;*out=2;return true;}
static bool timer_write(void*x,MOJumpActor*a,float n){A;assert(n==2.5f);return mark(f,'W');}
static bool animator(void*x,MOJumpActor*a,MOJumpAnimator**out){A;if(!mark(f,'M'))return false;*out=&f->animator;return true;}
static bool finished(void*x,MOJumpAnimator*m,bool*out){F*f=x;assert(m==&f->animator);if(!mark(f,'F'))return false;*out=f->finished;return true;}
static bool current(void*x,MOJumpAnimator*m,const char**out){F*f=x;assert(m==&f->animator);if(!mark(f,'N'))return false;*out="apex";return true;}
static bool equal(void*x,const char*a,const char*b,bool*out){F*f=x;assert(!strcmp(a,"apex")&&!strcmp(b,"apex"));if(!mark(f,'E'))return false;*out=f->equal;return true;}
static bool play(void*x,MOJumpActor*a,const char*d,bool b,float n){A;assert(!strcmp(d,"down")&&!b&&n==1);return mark(f,'Y');}
static bool move(void*x,MOJumpActor*a,float d,bool b,bool c,bool*out){A;assert(d==0&&b&&c);if(!mark(f,'H'))return false;*out=f->moved;return true;}
static bool read(void*x,MOJumpActor*a,MOJumpBoolField field,bool*out){A;assert(field==MO_IS_SPRINT_JUMP||field==MO_IS_DOUBLE_JUMP);if(!mark(f,field==MO_IS_SPRINT_JUMP?'R':'B'))return false;*out=field==MO_IS_SPRINT_JUMP?f->sprint:f->doubled;return true;}
static bool direction(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'D'))return false;*out=(MOJumpVec2){0,1};return true;}
static bool clear(void*x,MOJumpActor*a,MOJumpBoolField field,bool v){A;assert(field==MO_IS_SPRINT_JUMP&&!v);if(!mark(f,'C'))return false;f->sprint=false;return true;}
static bool controller(void*x,MOJumpActor*a,MOJumpController**out){A;if(!mark(f,'K'))return false;*out=&f->ctl;return true;}
static bool action(void*x,MOJumpController*c,MOJumpAction**out){F*f=x;assert(c==&f->ctl);if(!mark(f,'A'))return false;*out=&f->action;return true;}
static bool edge(void*x,MOJumpActor*a,MOJumpAction*j,bool*out){A;assert(j==&f->action);if(!mark(f,'J'))return false;*out=f->edge;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'I'))return false;*out=f->missing_info?NULL:&f->info;return true;}
static bool can(void*x,MOJumpCharacterInfo*i,bool*out){F*f=x;assert(i==&f->info);if(!mark(f,'V'))return false;*out=f->can;return true;}
static bool dbl(void*x,MOJumpActor*a){A;return mark(f,'X');}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'L'))return false;*out=&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*l,uint8_t state){F*f=x;assert(l==&f->fsm&&state==8);return mark(f,'Z');}
#undef A
static MOUpdateFallResult run(F*f,bool*moved){MOOriginalJumpOps o={.ctx=f,.play_animation_virtual=play,.handle_movement=move,.read_bool=read,.get_direction=direction,.write_bool=clear,.get_controller=controller,.controller_jump_action=action,.current_character_info=info,.can_double_jump=can};MOOriginalJumpTickPrefixOps p={.shared=&o,.check_hero_swap=swap,.is_just_triggered=edge,.do_double_jump_virtual=dbl};MOOriginalJumpTickBodyOps b={.shared=&o,.animator=animator,.current_animation_name=current,.string_equality=equal};MOOriginalJumpTickSprintOps s={.shared=&o};MOOriginalJumpTickTailOps t={.shared=&o,.fsm_field=fsm,.change_state=change};MOOriginalFallOps l={.shared=&o,.write_local_timer=timer_write};MOOriginalUpdateFallOps u={.prefix=&p,.body=&b,.sprint=&s,.tail=&t,.fall=&l,.owns_update_fall=own,.owns_air_movement=owns_move,.local_timer=timer,.animator_finished=finished};return marvel_original_player_update_fall_prefix(&u,&f->actor,&f->occ,"down","apex",.5f,moved);}
static unsigned tests;
static void test(F f,MOUpdateFallResult r,const char*t){bool moved=!f.moved;assert(run(&f,&moved)==r&&!strcmp(f.log,t));if(r==MO_UPDATE_FALL_REACHED_SPRINT_UPDATE)assert(moved==f.moved);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;bool moved=false;q.fail=i;assert(run(&q,&moved)==MO_UPDATE_FALL_UNAVAILABLE&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.finished=true,.equal=true,.moved=true,.edge=true,.can=true};const char*full="QSTWMFMNEYOHRKAJIVBXLZ";test(f,MO_UPDATE_FALL_SOURCE_RETURN,full);fail_each(f,full);
 f.swap=true;test(f,MO_UPDATE_FALL_SOURCE_RETURN,"QS");
 f.swap=false;f.sprint=true;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFMNEYOHRDC");fail_each(f,"QSTWMFMNEYOHRDC");
 f.sprint=false;f.doubled=true;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFMNEYOHRKAJIVB");
 f.doubled=false;f.can=false;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFMNEYOHRKAJIV");
 f.can=true;f.missing_info=true;test(f,MO_UPDATE_FALL_UNAVAILABLE,"QSTWMFMNEYOHRKAJI");
 f.missing_info=false;f.edge=false;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFMNEYOHRKAJ");
 f.finished=false;f.moved=false;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFOHRKAJ");
 f.finished=true;f.equal=false;test(f,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE,"QSTWMFMNEOHRKAJ");
 printf("PASS %u shared original UpdateFall prefix host cases\n",tests);return 0;}
