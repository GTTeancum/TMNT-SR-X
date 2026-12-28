#include "marvel_original_player_handle_movement.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOMovementOccurrence{int n;};struct MOJumpSettings{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};
typedef struct{char log[40];unsigned n,fail,bodies;bool ground,sprint,control,allow,stop,flying,missing_settings,mismatch;float jump,walk,run,delta;MOJumpVec2 direction,result;float used_accel;bool used_drag;MOJumpActor actor;MOMovementOccurrence occ;MOJumpSettings settings;MOJumpBody body[2];MOJumpDisplacement disp[2];}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool eq(float a,float b){return a==b||(isnan(a)&&isnan(b));}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float d,bool m,bool s){A;assert(q==&f->occ&&eq(d,f->delta)&&m==f->allow&&s==f->stop);return mark(f,'Q');}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
static bool jump(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'J'))return false;*out=f->jump;return true;}
#define PRED(name,tag,field) static bool name(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,tag))return false;*out=f->field;return true;}
PRED(ground,'G',ground) PRED(sprint,'S',sprint) PRED(control,'C',control) PRED(flying,'F',flying)
#undef PRED
static bool walk(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'W'))return false;*out=f->walk;return true;}
static bool running(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'R'))return false;*out=f->run;return true;}
static bool direction(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'D'))return false;*out=f->direction;return true;}
static bool zero(void*x,MOJumpVec2*out){F*f=x;if(!mark(f,'Z'))return false;*out=(MOJumpVec2){0,0};return true;}
static bool fly(void*x,MOJumpActor*a,float accel,bool drag,float dt){A;assert(eq(dt,f->delta));if(!mark(f,'U'))return false;f->used_accel=accel;f->used_drag=drag;return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'L'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool read(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'A'))return false;*out=(MOJumpVec3){33,44,-7};return true;}
static bool write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]&&eq(v.x,v.y)&&v.z==-7);if(!mark(f,'X'))return false;f->used_accel=v.x;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.game_settings=settings,.get_direction=direction,.body_component=body,.displacement=disp,.read_acceleration=read,.write_acceleration=write};MOOriginalJumpTickTailOps t={.shared=&o,.is_on_ground_virtual=ground};MOOriginalPlayerFlightOps h={.shared=&o,.get_is_flying=flying};MOOriginalHandleMovementOps p={.shared=&o,.tail=&t,.flight=&h,.owns_handle_movement=own,.jump_move_acceleration=jump,.is_sprinting=sprint,.current_walk_acceleration=walk,.current_run_acceleration=running,.has_control_virtual=control,.vector2_zero=zero,.update_flying_movement_speeds=fly};return marvel_original_player_handle_movement_prefix(&p,&f->actor,&f->occ,f->delta,f->allow,f->stop,&f->result);}
static unsigned tests;
static F base(void){return(F){.control=true,.allow=true,.stop=true,.flying=true,.jump=3,.walk=7,.run=9,.delta=.5f,.direction={1,0},.result={77,88}};}
static void test(F f,bool ok,const char*t,float accel,bool drag){assert(run(&f)==ok&&!strcmp(f.log,t));if(ok){MOJumpVec2 want=f.control&&f.allow?f.direction:(MOJumpVec2){0,0};assert(eq(f.result.x,want.x)&&eq(f.result.y,want.y)&&eq(f.used_accel,accel));if(f.flying)assert(f.used_drag==drag);}else assert(f.result.x==77&&f.result.y==88);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&q.result.x==77&&q.result.y==88);++tests;}}
int main(void){F f=base();test(f,true,"QEJGCDFU",3,true);fail_each(f,"QEJGCDFU");
 f.ground=true;test(f,true,"QEJGSWCDFU",7,true);f.sprint=true;test(f,true,"QEJGSRCDFU",9,true);
 f=base();f.allow=false;test(f,true,"QEJGCZFU",3,false);
 f.allow=true;f.control=false;test(f,true,"QEJGCZFU",3,false);
 f=base();f.direction=(MOJumpVec2){0,-1};test(f,true,"QEJGCDFU",3,true);
 f.direction=(MOJumpVec2){0,0};test(f,true,"QEJGCDFU",3,false);
 f.direction.x=NAN;test(f,true,"QEJGCDFU",3,true);f.direction.x=0;f.direction.y=NAN;test(f,true,"QEJGCDFU",3,true);
 f=base();f.flying=false;test(f,true,"QEJGCDFBLBLAX",3,false);fail_each(f,"QEJGCDFBLBLAX");
 f.ground=true;f.sprint=true;test(f,true,"QEJGSRCDFBLBLAX",9,false);
 f.mismatch=true;test(f,false,"QEJGSRCDFBLBL",0,false);
 f=base();f.missing_settings=true;test(f,false,"QE",0,false);
 printf("PASS %u shared original HandleMovement-prefix host cases\n",tests);return 0;}
