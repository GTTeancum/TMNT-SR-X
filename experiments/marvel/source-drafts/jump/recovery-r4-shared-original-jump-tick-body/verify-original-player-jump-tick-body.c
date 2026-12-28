#include "marvel_original_player_jump_tick_body.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOJumpTickOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpSettings{int n;};struct MOJumpAnimator{int n;};struct MOJumpAnimation{int n;};
typedef struct {
 char log[64];unsigned n,fail,bodies,disps,speeds;
 float z1,z2,gravity,peak; MOJumpVec3 accel;
 bool mismatch,missing,not_equal,null_names;unsigned writes,plays;
 MOJumpActor actor;MOJumpTickOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpSettings settings;MOJumpAnimator animator;MOJumpAnimation up,apex;
 char current[3],up_id[3],apex_id[5];
}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOJumpTickOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=b==&f->body[0]?&f->disp[0]:&f->disp[1];++f->disps;return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'S'))return false;assert(f->speeds<2);*out=(MOJumpVec3){7,8,f->speeds++?f->z2:f->z1};return true;}
static bool read_accel(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'R'))return false;*out=f->accel;return true;}
static bool gravity(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'G'))return false;*out=f->gravity;return true;}
static bool write_accel(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]);assert(v.x==f->accel.x&&v.y==f->accel.y&&v.z==f->gravity);if(!mark(f,'W'))return false;f->accel=v;++f->writes;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing?NULL:&f->settings;return true;}
static bool peak(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'P'))return false;*out=f->peak;return true;}
static bool animator(void*x,MOJumpActor*a,MOJumpAnimator**out){A;if(!mark(f,'M'))return false;*out=&f->animator;return true;}
static bool current(void*x,MOJumpAnimator*m,const char**out){F*f=x;assert(m==&f->animator);if(!mark(f,'N'))return false;*out=f->null_names?NULL:f->current;return true;}
static bool up(void*x,MOJumpActor*a,MOJumpAnimation**out){A;if(!mark(f,'U'))return false;*out=&f->up;return true;}
static bool apex(void*x,MOJumpActor*a,MOJumpAnimation**out){A;if(!mark(f,'A'))return false;*out=&f->apex;return true;}
static bool id(void*x,MOJumpAnimation*m,const char**out){F*f=x;assert(m==&f->up||m==&f->apex);if(!mark(f,'I'))return false;*out=m==&f->up?(f->null_names?NULL:f->up_id):f->apex_id;return true;}
static bool equal(void*x,const char*a,const char*b,bool*out){F*f=x;if(!mark(f,'C'))return false;assert(f->null_names?(!a&&!b):(a==f->current&&b==f->up_id&&a!=b));*out=!f->not_equal&&((!a&&!b)||(a&&b&&!strcmp(a,b)));return true;}
static bool play(void*x,MOJumpActor*a,const char*i,bool flag,float speed){A;assert(i==f->apex_id&&!flag&&speed==1.0f);if(!mark(f,'Y'))return false;++f->plays;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.body_component=body,.displacement=disp,.read_speed=speed,.read_acceleration=read_accel,.write_acceleration=write_accel,.game_settings=settings,.jump_up_anim=up,.animation_id=id,.play_animation_virtual=play};MOOriginalJumpTickBodyOps p={.shared=&o,.owns_body_boundary=own,.gravity_acceleration_virtual=gravity,.jump_peak_required_speed=peak,.animator=animator,.current_animation_name=current,.string_equality=equal,.jump_apex_anim=apex};return marvel_original_player_state_jump_tick_body(&p,&f->actor,&f->occ);}
static F base(void){F f={.z1=-1,.z2=1,.gravity=-6,.peak=2,.accel={3,4,5}};strcpy(f.current,"up");strcpy(f.up_id,"up");strcpy(f.apex_id,"apex");return f;}
static unsigned tests;
static void test(F f,bool ok,const char*t,unsigned w,unsigned p){assert(run(&f)==ok);assert(!strcmp(f.log,t)&&f.writes==w&&f.plays==p);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);i++){F q=f;q.fail=i;assert(!run(&q));assert(q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){const char *compact="QBDSBDBDRGWBDSEPMNUICAIY";
 F f=base();test(f,true,compact,1,1);fail_each(f,compact);
 f.z1=0;test(f,true,"QBDSBDSEPMNUICAIY",0,1);fail_each(f,"QBDSBDSEPMNUICAIY");
 f.z1=NAN;test(f,true,"QBDSBDSEPMNUICAIY",0,1);
 f=base();f.z2=2;test(f,true,"QBDSBDBDRGWBDSEP",1,0);
 f.z2=NAN;test(f,true,"QBDSBDBDRGWBDSEP",1,0);
 f=base();f.peak=NAN;test(f,true,"QBDSBDBDRGWBDSEP",1,0);
 f=base();f.not_equal=true;test(f,true,"QBDSBDBDRGWBDSEPMNUIC",1,0);
 f=base();f.null_names=true;test(f,true,compact,1,1);
 f=base();f.mismatch=true;test(f,false,"QBDSBD",0,0);
 f=base();f.missing=true;test(f,false,"QBDSBDBDRGWBDSE",1,0);
 printf("PASS %u shared original StateJump Tick-body host cases\n",tests);return 0;}
