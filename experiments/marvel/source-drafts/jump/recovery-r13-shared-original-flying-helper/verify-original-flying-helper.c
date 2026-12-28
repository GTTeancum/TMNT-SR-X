#include "marvel_original_flying_helper.h"
#include "marvel_source_input_action_value.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOFlyingCharacter{int n;};struct MOFlyingInterface{int n;};struct MOFlyingOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[80];unsigned n,fail,bodies,speed_reads,max_gets,writes;bool flying,no_interface,null_character,mismatch,missing_settings;float source_z,min,max,gravity;MOFlyingCharacter character;MOFlyingInterface iface;MOFlyingOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpSettings settings;MOJumpVec3 acceleration,speed,max_speed;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define C F*f=x;assert(c==&f->character)
static bool own(void*x,MOFlyingCharacter*c,const MOFlyingOccurrence*q){F*f=x;assert(c==(f->null_character?NULL:&f->character)&&q==&f->occ);return mark(f,'Q');}
static bool cast(void*x,MOFlyingCharacter*c,MOFlyingInterface**out){F*f=x;assert(c==(f->null_character?NULL:&f->character));if(!mark(f,'I'))return false;*out=(f->no_interface||!c)?NULL:&f->iface;return true;}
static bool flying(void*x,MOFlyingInterface*i,bool*out){F*f=x;assert(i==&f->iface);if(!mark(f,'F'))return false;*out=f->flying;return true;}
static bool body(void*x,MOFlyingCharacter*c,MOJumpBody**out){C;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool accel(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'A'))return false;*out=(MOJumpVec3){1,2,3};return true;}
static bool accel_write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]&&v.x==1&&v.y==2);if(!mark(f,'a'))return false;f->acceleration=v;++f->writes;return true;}
static bool speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'S'))return false;assert(f->speed_reads<2);*out=f->speed_reads++?(MOJumpVec3){7,8,f->source_z}:(MOJumpVec3){4,5,99};return true;}
static bool speed_write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]&&v.x==4&&v.y==5);if(!mark(f,'s'))return false;f->speed=v;++f->writes;return true;}
static bool max_speed(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'M'))return false;*out=(MOJumpVec3){9,10,11};return true;}
static bool max_write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]&&v.x==9&&v.y==10);if(!mark(f,'m'))return false;f->max_speed=v;++f->writes;return true;}
static bool gravity(void*x,MOFlyingCharacter*c,float*out){C;if(!mark(f,'G'))return false;*out=f->gravity;return true;}
static bool max_gravity(void*x,MOFlyingCharacter*c,float*out){C;if(!mark(f,'L'))return false;assert(f->max_gets<2);*out=f->max_gets++?f->min-1:f->min;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
static bool impulse(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'J'))return false;*out=f->max;return true;}
#undef C
static bool run(F*f){MOOriginalFlyingHelperOps o={.ctx=f,.owns_setup=own,.try_as_iflying=cast,.iflying_is_flying_virtual=flying,.body_component_virtual=body,.displacement=disp,.read_acceleration=accel,.write_acceleration=accel_write,.read_speed=speed,.write_speed=speed_write,.read_max_speed=max_speed,.write_max_speed=max_write,.gravity_acceleration_virtual=gravity,.gravity_max_speed_virtual=max_gravity,.game_settings=settings,.jump_impulse=impulse};return marvel_original_flying_helper_setup_speeds(&o,f->null_character?NULL:&f->character,&f->occ);}
static unsigned tests;
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
static void test(F f,const char*t,float a,float s,float m){assert(run(&f)&&!strcmp(f.log,t)&&f.writes==3);assert(f.acceleration.z==a);assert(f.speed.z==s||(isnan(f.speed.z)&&isnan(s)));assert(f.max_speed.z==m);++tests;}
int main(void){F f={.flying=true,.source_z=-20,.min=-10,.max=12,.gravity=-3};const char*on="QIFBDBDAaBDBDSsBDBDMm";test(f,on,0,0,0);fail_each(f,on);
 f.flying=false;const char*off="QIFBDBDAGaBDBDSBDSLEJsBDBDMLm";test(f,off,-3,-10,-11);fail_each(f,off);
 f.source_z=20;test(f,off,-3,12,-11);
 f.source_z=7;test(f,off,-3,7,-11);
 f.source_z=NAN;test(f,off,-3,NAN,-11);
 f.source_z=-100;f.min=5;f.max=-2;test(f,off,-3,5,4);
 f=(F){.no_interface=true};assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=(F){.null_character=true};assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=(F){.mismatch=true,.flying=true};assert(!run(&f)&&!strcmp(f.log,"QIFBDBD")&&!f.writes);++tests;
 f=(F){.missing_settings=true};assert(!run(&f)&&!strcmp(f.log,"QIFBDBDAGaBDBDSBDSLE")&&f.writes==1);++tests;
 assert(marvel_source_paris_clamp_single(99,5,-2)==5);++tests;
 assert(marvel_source_paris_clamp_single(-9,5,-2)==5);++tests;
 assert(isnan(marvel_source_paris_clamp_single(NAN,-1,1)));++tests;
 assert(marvel_source_paris_clamp_single(9,NAN,2)==2);++tests;
 assert(marvel_source_paris_clamp_single(-9,-2,NAN)==-2);++tests;
 assert(signbit(marvel_source_paris_clamp_single(-0.0f,-1,1)));++tests;
 printf("PASS %u shared original FlyingHelper host cases\n",tests);return 0;}
