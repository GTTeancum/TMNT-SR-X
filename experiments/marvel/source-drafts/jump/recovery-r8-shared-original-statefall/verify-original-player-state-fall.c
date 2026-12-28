#include "marvel_original_player_state_fall.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOFallOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};struct MOJumpAnimation{int n;};
typedef struct{char log[64];unsigned n,fail,lookups,max_reads;uint8_t prev;float old_z,gravity;bool dropping,mismatch;uint32_t mask;MOFallPhase phase;MOJumpActor actor;MOFallOccurrence occ;MOJumpBody body[2];MOJumpDisplacement disp[2];MOJumpAnimation down,apex;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOFallOccurrence*q,MOFallPhase p,float delta){A;assert(p==f->phase&&delta==.5f);return mark(f,'Q')&&q==&f->occ;}
static bool prev(void*x,MOJumpActor*a,uint8_t*out){A;if(!mark(f,'P'))return false;*out=f->prev;return true;}
static bool flag(void*x,MOJumpActor*a,MOJumpBoolField field,bool value){A;assert(!value&&(field==MO_IS_SPRINT_JUMP||field==MO_IS_SUPER_JUMP));return mark(f,field==MO_IS_SPRINT_JUMP?'s':'u');}
static bool down(void*x,MOJumpActor*a,MOJumpAnimation**out){A;if(!mark(f,'N'))return false;*out=&f->down;return true;}
static bool apex(void*x,MOJumpActor*a,MOJumpAnimation**out){A;if(!mark(f,'A'))return false;*out=&f->apex;return true;}
static bool id(void*x,MOJumpAnimation*m,const char**out){F*f=x;assert(m==&f->down||m==&f->apex);if(!mark(f,'I'))return false;*out=m==&f->down?"down":"apex";return true;}
static bool play(void*x,MOJumpActor*a,const char*i,bool b,float speed){A;assert(!strcmp(i,"down")&&!b&&speed==1);return mark(f,'Y');}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->lookups>0];++f->lookups;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool max_read(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'R'))return false;assert(f->max_reads<2);*out=f->max_reads++?(MOJumpVec3){3,4,99}:(MOJumpVec3){1,2,f->old_z};return true;}
static bool gravity(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'G'))return false;*out=f->gravity;return true;}
static bool max_write(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]&&v.x==3&&v.y==4&&v.z==f->gravity);return mark(f,'W');}
static bool dropping(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'S'))return false;*out=f->dropping;return true;}
static bool mask_read(void*x,MOJumpBody*b,uint32_t*out){F*f=x;assert(b==&f->body[0]);if(!mark(f,'M'))return false;*out=f->mask;return true;}
static bool mask_write(void*x,MOJumpBody*b,uint32_t m){F*f=x;assert(b==&f->body[0]&&m==(f->mask|UINT32_C(1024)));return mark(f,'O');}
static bool top(void*x,MOJumpBody*b,bool value){F*f=x;assert(b==&f->body[0]&&value==(f->phase==MO_FALL_EXIT));return mark(f,'T');}
static bool timer(void*x,MOJumpActor*a,float d){A;assert(d==0);return mark(f,'L');}
static bool update(void*x,MOJumpActor*a,const char*d,const char*p,float dt){A;assert(!strcmp(d,"down")&&!strcmp(p,"apex")&&dt==.5f);return mark(f,'U');}
static bool clear(void*x,MOJumpDisplacement*d){F*f=x;assert(d==&f->disp[0]);return mark(f,'C');}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.previous_state=prev,.write_bool=flag,.animation_id=id,.play_animation_virtual=play,.body_component=body,.displacement=disp};MOOriginalFallOps p={.shared=&o,.owns_fall_occurrence=own,.jump_down_anim=down,.jump_apex_anim=apex,.read_max_speed=max_read,.gravity_max_speed_virtual=gravity,.write_max_speed=max_write,.is_spawn_dropping_in=dropping,.read_collision_mask=mask_read,.write_collision_mask=mask_write,.write_camera_top=top,.write_local_timer=timer,.update_fall=update,.clear_override_deceleration_nullable=clear};return marvel_original_player_state_fall(&p,&f->actor,&f->occ,f->phase,.5f);}
static unsigned tests;
static void test(F f,bool ok,const char*t){assert(run(&f)==ok&&!strcmp(f.log,t));++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.phase=MO_FALL_ENTER,.prev=7,.old_z=0,.gravity=-8,.dropping=true,.mask=UINT32_C(0x80000001)};
 const char*full="QPsuNIYBDRBDBDRGWSBMOBTL";test(f,true,full);fail_each(f,full);
 f.prev=8;test(f,true,"QPBDRBDBDRGWSBMOBTL");
 f.old_z=-1;test(f,true,"QPBDRSBMOBTL");
 f.old_z=NAN;test(f,true,"QPBDRSBMOBTL");
 f.dropping=false;test(f,true,"QPBDRSL");
 f.old_z=-0.0f;test(f,true,"QPBDRBDBDRGWSL");
 f.mismatch=true;test(f,false,"QPBDRBD");
 f=(F){.phase=MO_FALL_TICK};test(f,true,"QNIAIU");fail_each(f,"QNIAIU");
 f=(F){.phase=MO_FALL_EXIT};test(f,true,"QBDCBT");fail_each(f,"QBDCBT");
 f.mismatch=true;test(f,false,"QBDCB");
 f=(F){.phase=(MOFallPhase)2};test(f,false,"");
 printf("PASS %u shared original StateFall host cases\n",tests);return 0;}
