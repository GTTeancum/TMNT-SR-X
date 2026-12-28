#include "marvel_original_player_jump_tick_sprint.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOJumpTickOccurrence{int n;};struct MOJumpSprint{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};
typedef struct{char log[40];unsigned n,fail,writes,clears;bool moved,sprinting,missing;float dir,walk,gravity;MOJumpVec2 input;MOJumpVec3 max;MOJumpActor actor;MOJumpTickOccurrence occ;MOJumpSprint sprint;MOJumpBody body;MOJumpDisplacement disp;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool move(void*x,MOJumpActor*a,float d,bool b,bool c,bool*out){A;assert(d==0&&b&&c);if(!mark(f,'M'))return false;*out=f->moved;return true;}
static bool read(void*x,MOJumpActor*a,MOJumpBoolField field,bool*out){A;assert(field==MO_IS_SPRINT_JUMP);if(!mark(f,'R'))return false;*out=f->sprinting;return true;}
static bool write(void*x,MOJumpActor*a,MOJumpBoolField field,bool value){A;assert(field==MO_IS_SPRINT_JUMP&&!value);if(!mark(f,'C'))return false;f->sprinting=false;++f->clears;return true;}
static bool direction(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'D'))return false;*out=f->input;return true;}
static bool sprint(void*x,MOJumpActor*a,MOJumpSprint**out){A;if(!mark(f,'S'))return false;*out=f->missing?NULL:&f->sprint;return true;}
static bool dir(void*x,MOJumpSprint*s,float*out){F*f=x;assert(s==&f->sprint);if(!mark(f,'I'))return false;*out=f->dir;return true;}
static bool walk(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'W'))return false;*out=f->walk;return true;}
static bool unit(void*x,MOJumpVec2*out){F*f=x;if(!mark(f,'U'))return false;*out=(MOJumpVec2){1,0};return true;}
static bool m1(void*x,float w,MOJumpVec2 v,MOJumpVec2*out){F*f=x;assert(w==f->walk&&v.x==1&&v.y==0);if(!mark(f,'L'))return false;*out=(MOJumpVec2){w*v.x,w*v.y};return true;}
static bool m2(void*x,MOJumpVec2 v,float d,MOJumpVec2*out){F*f=x;assert(v.x==f->walk&&v.y==0&&(d==f->dir||(isnan(d)&&isnan(f->dir))));if(!mark(f,'N'))return false;*out=(MOJumpVec2){v.x*d,v.y*d};return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body);if(!mark(f,'P'))return false;*out=&f->disp;return true;}
static bool gravity(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'G'))return false;*out=f->gravity;return true;}
static bool max(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp);if(!mark(f,'X'))return false;f->max=v;++f->writes;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.handle_movement=move,.read_bool=read,.write_bool=write,.get_direction=direction,.get_sprint=sprint,.sprint_dir=dir,.current_walk_speed=walk,.body_component=body,.displacement=disp};MOOriginalJumpTickSprintOps p={.shared=&o,.owns_movement_boundary=own,.vector2_unit_x=unit,.scalar_multiply_vector2=m1,.vector2_multiply_scalar=m2,.gravity_max_speed_virtual=gravity,.write_max_speed=max};return marvel_original_player_state_jump_tick_sprint(&p,&f->actor,&f->occ);}
static F base(void){return(F){.moved=true,.sprinting=true,.dir=-1,.walk=3,.gravity=-7,.input={-2,1}};}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned clears,unsigned writes){assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.clears==clears&&f.writes==writes);if(writes){float x=f.walk*f.dir;if(isnan(x))assert(isnan(f.max.x)&&isnan(f.max.y));else assert(f.max.x==x&&f.max.y==0&&!!signbit(f.max.y)==!!signbit((0.0f*f.walk)*f.dir));assert(f.max.z==f.gravity);}++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);i++){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f=base();check(f,true,"QMRDSI",0,0);fail_each(f,"QMRDSI");
 f.sprinting=false;check(f,true,"QMR",0,0);
 f=base();f.input.y=3;check(f,true,"QMRDC",1,0);fail_each(f,"QMRDC");
 f=base();f.input.x=1;check(f,true,"QMRDSIC",1,0);fail_each(f,"QMRDSIC");
 f=base();f.input.x=-1;check(f,true,"QMRDSI",0,0);
 f=base();f.input.x=NAN;check(f,false,"QMRD",0,0);
 f=base();f.input.y=NAN;check(f,true,"QMRDSI",0,0);
 f=base();f.dir=NAN;check(f,true,"QMRDSIC",1,0);
 f=base();f.input=(MOJumpVec2){-0.0f,0};f.dir=0;check(f,true,"QMRDSI",0,0);
 f=base();f.missing=true;check(f,false,"QMRDS",0,0);
 f=base();f.moved=false;check(f,true,"QMRWULSINBPGX",0,1);fail_each(f,"QMRWULSINBPGX");
 f.dir=2;check(f,true,"QMRWULSINBPGX",0,1);
 f.dir=NAN;check(f,true,"QMRWULSINBPGX",0,1);
 f.missing=true;check(f,false,"QMRWULS",0,0);
 printf("PASS %u shared original StateJump Tick-sprint host cases\n",tests);return 0;}
