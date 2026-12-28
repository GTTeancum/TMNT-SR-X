#include "marvel_original_player_movement_reversal.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOReversalOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[48];unsigned n,fail,bodies,writes;bool mismatch,missing_settings;float factor;MOJumpVec3 max,speed,written;MOJumpActor actor;MOReversalOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpSettings settings;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool eq(float a,float b){return a==b||(isnan(a)&&isnan(b));}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOReversalOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool max(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'M'))return false;*out=f->max;return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'S'))return false;*out=f->speed;return true;}
static bool sign(void*x,float v,int32_t*out){F*f=x;if(!mark(f,'I')||isnan(v))return false;*out=v>0?1:v<0?-1:0;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
static bool factor(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'F'))return false;*out=f->factor;return true;}
static bool write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'W'))return false;f->written=v;++f->writes;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.body_component=body,.displacement=disp,.read_speed=speed,.write_speed=write,.game_settings=settings};MOOriginalFallOps l={.shared=&o,.read_max_speed=max};MOOriginalMovementReversalOps p={.shared=&o,.fall=&l,.owns_reversal=own,.math_sign_single=sign,.speed_factor_when_reversing=factor};return marvel_original_player_handle_movement_reversal(&p,&f->actor,&f->occ);}
static unsigned tests;
static void test(F f,bool ok,const char*t,float x,float y){assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.writes==(ok?1u:0u));if(ok)assert(eq(f.written.x,x)&&eq(f.written.y,y)&&eq(f.written.z,f.speed.z));++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&!q.writes);++tests;}}
int main(void){F f={.factor=.5f,.max={-5,-7,2},.speed={4,6,8}};const char*x="QBDMBDSIIEFBDW";test(f,true,x,-2,6);fail_each(f,x);
 f.max.x=0;test(f,true,x,-2,6);
 f.max.x=1;const char*y="QBDMBDSIIIIEFBDW";test(f,true,y,4,-3);fail_each(f,y);
 f.max.y=1;test(f,true,"QBDMBDSIIIIBDW",4,6);
 f.speed.x=-0.0f;f.max.x=NAN;f.max.y=-1;test(f,true,x,-0.0f,-3);
 f.speed.y=0;f.max.y=NAN;test(f,true,"QBDMBDSBDW",-0.0f,0);
 f.speed.x=NAN;test(f,false,"QBDMBDSI",0,0);
 f.speed.x=1;test(f,false,"QBDMBDSII",0,0);
 f.max.x=-1;f.speed.y=NAN;f.factor=NAN;test(f,true,x,NAN,NAN);
 f.missing_settings=true;test(f,false,"QBDMBDSIIE",0,0);
 f.mismatch=true;test(f,false,"QBDMBD",0,0);
 printf("PASS %u shared original HandleMovementReversal host cases\n",tests);return 0;}
