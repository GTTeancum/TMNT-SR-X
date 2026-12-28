#include "marvel_original_flying_helper.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOFlyingCharacter{int n;};struct MOFlyingInterface{int n;};struct MOFlyingOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};
typedef struct{char log[48];unsigned n,fail,bodies,writes;bool flying,no_interface,null_character,mismatch;float arg,gravity,max_g;MOFlyingCharacter character;MOFlyingInterface iface;MOFlyingOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpVec3 a,s,m;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define C F*f=x;assert(c==&f->character)
static bool own(void*x,MOFlyingCharacter*c,const MOFlyingOccurrence*q,float arg){F*f=x;assert(c==(f->null_character?NULL:&f->character)&&q==&f->occ&&(arg==f->arg||(isnan(arg)&&isnan(f->arg))));return mark(f,'Q');}
static bool cast(void*x,MOFlyingCharacter*c,MOFlyingInterface**out){F*f=x;assert(c==(f->null_character?NULL:&f->character));if(!mark(f,'I'))return false;*out=(f->no_interface||!c)?NULL:&f->iface;return true;}
static bool flying(void*x,MOFlyingInterface*i,bool*out){F*f=x;assert(i==&f->iface);if(!mark(f,'F'))return false;*out=f->flying;return true;}
static bool body(void*x,MOFlyingCharacter*c,MOJumpBody**out){C;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]&&f->flying);if(!mark(f,'R'))return false;*out=(MOJumpVec3){7,8,9};return true;}
#define WRITE(name,tag,field) static bool name(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]);if(!mark(f,tag))return false;f->field=v;++f->writes;return true;}
WRITE(accel,'A',a) WRITE(speed_write,'S',s) WRITE(max_write,'M',m)
#undef WRITE
static bool gravity(void*x,MOFlyingCharacter*c,float*out){C;assert(!f->flying);if(!mark(f,'G'))return false;*out=f->gravity;return true;}
static bool max_gravity(void*x,MOFlyingCharacter*c,float*out){C;assert(!f->flying);if(!mark(f,'L'))return false;*out=f->max_g;return true;}
#undef C
static bool run(F*f){MOOriginalFlyingHelperOps o={.ctx=f,.owns_stop_horizontal=own,.try_as_iflying=cast,.iflying_is_flying_virtual=flying,.body_component_virtual=body,.displacement=disp,.read_speed=speed,.write_acceleration=accel,.write_speed=speed_write,.write_max_speed=max_write,.gravity_acceleration_virtual=gravity,.gravity_max_speed_virtual=max_gravity};return marvel_original_flying_helper_stop_horizontal(&o,f->null_character?NULL:&f->character,&f->occ,f->arg);}
static unsigned tests;
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
static void test(F f,const char*t){assert(run(&f)&&!strcmp(f.log,t)&&f.writes==3);if(f.flying){assert((f.a.x==f.arg||(isnan(f.a.x)&&isnan(f.arg)))&&(f.a.y==f.arg||(isnan(f.a.y)&&isnan(f.arg)))&&f.a.z==0);assert(f.s.x==7&&f.s.y==8&&f.s.z==0);assert(f.m.x==0&&f.m.y==0&&f.m.z==0);}else{assert(f.a.x==0&&f.a.y==0&&f.a.z==f.gravity);assert(f.s.x==0&&f.s.y==0&&f.s.z==0);assert(f.m.x==0&&f.m.y==0&&f.m.z==f.max_g);}++tests;}
int main(void){F f={.flying=true,.arg=-3,.gravity=-7,.max_g=-11};const char*on="QIFBDABDBDRSBDM";test(f,on);fail_each(f,on);
 f.arg=NAN;test(f,on);
 f.flying=false;const char*off="QIFBDGABDSBDLM";test(f,off);fail_each(f,off);
 f=(F){.no_interface=true};assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=(F){.null_character=true};assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=(F){.flying=true,.mismatch=true};assert(!run(&f)&&!strcmp(f.log,"QIFBDABD")&&f.writes==1);++tests;
 printf("PASS %u shared original FlyingHelper StopHorizontalMovement host cases\n",tests);return 0;}
