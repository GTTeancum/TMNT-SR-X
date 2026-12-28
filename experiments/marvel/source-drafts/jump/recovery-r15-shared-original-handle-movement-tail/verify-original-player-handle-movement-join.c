#include "marvel_original_player_handle_movement_join.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOMovementOccurrence{int n;};struct MOJumpSettings{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};
typedef struct{char log[64];unsigned n,fail;bool claimed,advanced,finished,allow,stop,wrong_shared,result;MOJumpVec2 retained;MOJumpActor actor;MOMovementOccurrence occ;MOJumpSettings settings;MOJumpBody body;MOJumpDisplacement disp;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
#define Q A;assert(q==&f->occ&&dt==.5f&&allow==f->allow&&stop==f->stop)
static bool claim(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float dt,bool allow,bool stop){Q;if(f->claimed||!mark(f,'!'))return false;f->claimed=true;return true;}
static bool own(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float dt,bool allow,bool stop){Q;assert(f->claimed&&!f->advanced);return mark(f,'Q');}
static bool advance(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float dt,bool allow,bool stop,MOJumpVec2 d){Q;assert(f->claimed&&!f->advanced&&d.x==0&&d.y==(allow?1:0));if(!mark(f,'>'))return false;f->retained=d;f->advanced=true;return true;}
static bool own_tail(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float dt,bool allow,bool stop,MOJumpVec2 d){Q;assert(f->advanced&&d.x==f->retained.x&&d.y==f->retained.y);return mark(f,'q');}
static bool finish(void*x,MOJumpActor*a,const MOMovementOccurrence*q,bool result){A;assert(q==&f->occ&&f->advanced&&!f->finished&&result==f->allow);if(!mark(f,'.'))return false;f->finished=true;return true;}
#undef Q
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=&f->settings;return true;}
static bool jump(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'J'))return false;*out=3;return true;}
static bool ground(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'G'))return false;*out=false;return true;}
static bool control(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'C'))return false;*out=true;return true;}
static bool direction(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'D'))return false;*out=(MOJumpVec2){0,1};return true;}
static bool zero(void*x,MOJumpVec2*out){F*f=x;if(!mark(f,'Z'))return false;*out=(MOJumpVec2){0,0};return true;}
static bool flying(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,f->advanced?'V':'F'))return false;*out=true;return true;}
static bool fly(void*x,MOJumpActor*a,float accel,bool drag,float dt){A;assert(accel==3&&drag==f->allow&&dt==.5f);return mark(f,'U');}
static bool unequal(void*x,MOJumpVec2 d,MOJumpVec2 z,bool*out){F*f=x;assert(f->advanced&&d.x==f->retained.x&&d.y==f->retained.y&&z.x==0&&z.y==0);if(!mark(f,'I'))return false;*out=d.x!=z.x||d.y!=z.y;return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body);if(!mark(f,'D'))return false;*out=&f->disp;return true;}
static bool max(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp);if(!mark(f,'M'))return false;*out=(MOJumpVec3){1,2,3};return true;}
static bool walk(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'W'))return false;*out=7;return true;}
static bool mul(void*x,float s,MOJumpVec2 v,MOJumpVec2*out){F*f=x;assert(s==7&&v.x==f->retained.x&&v.y==f->retained.y);if(!mark(f,'K'))return false;*out=(MOJumpVec2){s*v.x,s*v.y};return true;}
static bool write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp&&v.x==0&&v.y==7&&v.z==3);return mark(f,'X');}
static bool reversal(void*x,MOJumpActor*a){A;return mark(f,'R');}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.game_settings=settings,.get_direction=direction,.body_component=body,.displacement=disp,.current_walk_speed=walk};MOOriginalJumpOps wrong=o;MOOriginalJumpTickTailOps t={.shared=&o,.is_on_ground_virtual=ground};MOOriginalPlayerFlightOps h={.shared=&o,.get_is_flying=flying};MOOriginalHandleMovementOps u={.shared=&o,.tail=&t,.flight=&h,.owns_handle_movement=own,.jump_move_acceleration=jump,.has_control_virtual=control,.vector2_zero=zero,.update_flying_movement_speeds=fly};MOOriginalJumpTickBodyOps b={.shared=&o};MOOriginalJumpTickSprintOps s={.shared=&o,.scalar_multiply_vector2=mul,.write_max_speed=write};MOOriginalFallOps l={.shared=f->wrong_shared?&wrong:&o,.read_max_speed=max};MOOriginalHandleMovementTailOps tail={.prefix=&u,.body=&b,.sprint=&s,.fall=&l,.owns_tail_boundary=own_tail,.vector2_inequality=unequal,.handle_movement_reversal=reversal};MOOriginalHandleMovementJoinOps j={.tail=&tail,.claim_handle_movement=claim,.advance_tail=advance,.finish_return=finish};return marvel_original_player_handle_movement(&j,&f->actor,&f->occ,.5f,f->allow,f->stop,&f->result);}
static unsigned tests;
static void check(F f,const char*t){f.result=!f.allow;assert(run(&f)&&f.finished&&f.result==f.allow&&!strcmp(f.log,t));unsigned n=f.n;assert(!run(&f)&&f.n==n);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;q.result=!q.allow;assert(!run(&q)&&!q.finished&&q.result!=q.allow&&q.n==i&&!strncmp(q.log,t,i));if(q.claimed){unsigned n=q.n;assert(!run(&q)&&q.n==n);}++tests;}}
int main(void){F f={.allow=true,.stop=true};const char*move="!QEJGCDFU>qZIBDMWKBDXR.";check(f,move);fail_each(f,move);
 f.allow=false;const char*neutral="!QEJGCZFU>qZIV.";check(f,neutral);fail_each(f,neutral);
 f=(F){.wrong_shared=true};assert(!run(&f)&&!f.n&&!f.claimed);++tests;
 printf("PASS %u joined original HandleMovement host cases\n",tests);return 0;}
