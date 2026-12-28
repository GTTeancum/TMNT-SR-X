#include "marvel_original_flying_helper.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOFlyingCharacter{int n;};struct MOFlyingInterface{int n;};struct MOFlyingOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[96];unsigned n,fail,bodies,positions,offsets,speed_reads,writes;bool flying,no_interface,null_character,mismatch,missing_settings,drag_up;float arg,delta,drag_a,drag_d,offset1,offset2,floor,z1,z2,old_speed,max_z,acc_z;MOFlyingCharacter character;MOFlyingInterface iface;MOFlyingOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpSettings settings;MOJumpVec3 speed,max,accel;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool eq(float a,float b){return a==b||(isnan(a)&&isnan(b));}
#define C F*f=x;assert(c==&f->character)
static bool own(void*x,MOFlyingCharacter*c,const MOFlyingOccurrence*q,float arg,bool up,float dt){F*f=x;assert(c==(f->null_character?NULL:&f->character)&&q==&f->occ&&eq(arg,f->arg)&&up==f->drag_up&&eq(dt,f->delta));return mark(f,'Q');}
static bool cast(void*x,MOFlyingCharacter*c,MOFlyingInterface**out){F*f=x;assert(c==(f->null_character?NULL:&f->character));if(!mark(f,'I'))return false;*out=(f->no_interface||!c)?NULL:&f->iface;return true;}
static bool flying(void*x,MOFlyingInterface*i,bool*out){F*f=x;assert(i==&f->iface);if(!mark(f,'F'))return false;*out=f->flying;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
#define SETTING(name,tag,field) static bool name(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,tag))return false;*out=f->field;return true;}
SETTING(drag_a,'A',drag_a) SETTING(drag_d,'a',drag_d) SETTING(zmax,'Z',max_z) SETTING(zacc,'G',acc_z)
#undef SETTING
static bool offset(void*x,MOFlyingInterface*i,float*out){F*f=x;assert(i==&f->iface&&f->offsets<2);if(!mark(f,'O'))return false;*out=f->offsets++?f->offset2:f->offset1;return true;}
static bool body(void*x,MOFlyingCharacter*c,MOJumpBody**out){C;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool floor_height(void*x,MOJumpBody*b,float*out){F*f=x;assert(b==&f->body[0]);if(!mark(f,'H'))return false;*out=f->floor;return true;}
static bool position(void*x,MOFlyingCharacter*c,MOJumpVec3*out){C;assert(f->positions<2);if(!mark(f,'P'))return false;*out=(MOJumpVec3){1,2,f->positions++?f->z2:f->z1};return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool speed_read(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]&&f->speed_reads<2);if(!mark(f,'S'))return false;*out=f->speed_reads++?(MOJumpVec3){3,4,99}:(MOJumpVec3){1,2,f->old_speed};return true;}
static bool max_read(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'M'))return false;*out=(MOJumpVec3){5,6,99};return true;}
#define WRITE(name,tag,field) static bool name(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]);if(!mark(f,tag))return false;f->field=v;++f->writes;return true;}
WRITE(speed_write,'W',speed) WRITE(max_write,'X',max) WRITE(accel_write,'C',accel)
#undef WRITE
#undef C
static bool run(F*f){MOOriginalFlyingHelperOps o={.ctx=f,.owns_update_flying=own,.try_as_iflying=cast,.iflying_is_flying_virtual=flying,.game_settings=settings,.flying_drag_acceleration=drag_a,.flying_drag_deceleration=drag_d,.iflying_flight_floor_offset_virtual=offset,.body_component_virtual=body,.floor_height_ignoring_pits=floor_height,.position_virtual=position,.flying_z_max_speed=zmax,.flying_z_acceleration=zacc,.displacement=disp,.read_speed=speed_read,.write_speed=speed_write,.read_max_speed=max_read,.write_max_speed=max_write,.write_acceleration=accel_write};return marvel_original_flying_helper_update_movement_speeds(&o,f->null_character?NULL:&f->character,&f->occ,f->arg,f->drag_up,f->delta);}
static F base(void){return(F){.flying=true,.drag_up=true,.arg=2,.delta=.5f,.drag_a=3,.drag_d=4,.offset1=4,.offset2=8,.floor=10,.z1=12,.z2=13,.old_speed=10,.max_z=20,.acc_z=-3};}
static unsigned tests;
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
static void test(F f,const char*t,bool overshoot,float speed,float max,float xy){assert(run(&f)&&!strcmp(f.log,t)&&f.writes==(overshoot?3u:2u));if(overshoot)assert(f.speed.x==3&&f.speed.y==4&&eq(f.speed.z,speed));assert(f.max.x==5&&f.max.y==6&&eq(f.max.z,max));assert(eq(f.accel.x,xy)&&eq(f.accel.y,xy)&&f.accel.z==f.acc_z);++tests;}
int main(void){const char*over="QIFEAOBHPOZGPBDSBDBDSWBDBDMXBDC";const char*none="QIFEAOBHPOZGPBDSBDBDMXBDC";F f=base();test(f,over,true,4,5,6);fail_each(f,over);
 f.z2=15;test(f,over,true,-4,-5,6);
 f.drag_up=false;test(f,"QIFEaOBHPOZGPBDSBDBDSWBDBDMXBDC",true,-4,-5,8);
 f=base();f.old_speed=4;test(f,none,false,0,5,6);fail_each(f,none);
 f.old_speed=2;test(f,none,false,0,5,6);
 f.old_speed=NAN;test(f,none,false,0,5,6);
 f=base();f.z1=NAN;test(f,none,false,0,NAN,6);
 f=base();f.offset2=0;test(f,over,true,4,20,6);
 f=base();f.offset2=0;f.z1=14;test(f,over,true,0,NAN,6);
 f=base();f.delta=0;test(f,none,false,0,5,6);
 f=base();f.delta=-.5f;test(f,over,true,-4,5,6);
 f=base();f.z2=NAN;test(f,over,true,-4,-5,6);
 f=base();f.arg=NAN;test(f,over,true,4,5,NAN);
 f=base();f.flying=false;assert(run(&f)&&!strcmp(f.log,"QIF")&&!f.writes);++tests;
 f=base();f.no_interface=true;assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=base();f.null_character=true;assert(run(&f)&&!strcmp(f.log,"QI")&&!f.writes);++tests;
 f=base();f.missing_settings=true;assert(!run(&f)&&!strcmp(f.log,"QIFE")&&!f.writes);++tests;
 f=base();f.mismatch=true;assert(!run(&f)&&!strcmp(f.log,"QIFEAOBHPOZGPBD")&&!f.writes);++tests;
 printf("PASS %u shared original FlyingHelper UpdateFlyingMovementSpeeds host cases\n",tests);return 0;}
