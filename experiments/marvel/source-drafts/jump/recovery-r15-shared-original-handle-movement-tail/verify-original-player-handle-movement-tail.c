#include "marvel_original_player_handle_movement_tail.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOMovementOccurrence{int n;};struct MOJumpAnimator{int n;};struct MOJumpBody{int n;};struct MOJumpDisplacement{int n;};
typedef struct{char log[64];unsigned n,fail,bodies;bool allow,stop,actual_flip,turning,equal,flying,mismatch,result;MOJumpVec2 direction;MOJumpActor actor;MOMovementOccurrence occ;MOJumpAnimator anim;MOJumpBody body[2];MOJumpDisplacement disp[2];}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool eq(float a,float b){return a==b||(isnan(a)&&isnan(b));}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOMovementOccurrence*q,float dt,bool allow,bool stop,MOJumpVec2 d){A;assert(q==&f->occ&&dt==.5f&&allow==f->allow&&stop==f->stop&&eq(d.x,f->direction.x)&&eq(d.y,f->direction.y));return mark(f,'Q');}
static bool zero(void*x,MOJumpVec2*out){F*f=x;if(!mark(f,'Z'))return false;*out=(MOJumpVec2){0,0};return true;}
static bool inequality(void*x,MOJumpVec2 a,MOJumpVec2 b,bool*out){F*f=x;assert(eq(a.x,f->direction.x)&&eq(a.y,f->direction.y)&&b.x==0&&b.y==0);if(!mark(f,'I'))return false;*out=a.x!=b.x||a.y!=b.y;return true;}
static bool last_flip(void*x,MOJumpActor*a,bool b){A;assert(b==(f->direction.x<0));return mark(f,'L');}
static bool flipped(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'F'))return false;*out=f->actual_flip;return true;}
static bool animator(void*x,MOJumpActor*a,MOJumpAnimator**out){A;if(!mark(f,'A'))return false;*out=&f->anim;return true;}
static bool current(void*x,MOJumpAnimator*m,const char**out){F*f=x;assert(m==&f->anim);if(!mark(f,'C'))return false;*out="current";return true;}
static bool idle(void*x,MOJumpActor*a,const char**out){A;if(!mark(f,'N'))return false;*out="idle";return true;}
static bool equal(void*x,const char*a,const char*b,bool*out){F*f=x;assert(!strcmp(a,"current")&&!strcmp(b,"idle"));if(!mark(f,'E'))return false;*out=f->equal;return true;}
static bool pos(void*x,MOJumpActor*a,MOJumpVec3*out){A;if(!mark(f,'P'))return false;*out=(MOJumpVec3){3,4,5};return true;}
static bool unit(void*x,MOJumpVec3*out){F*f=x;if(!mark(f,'U'))return false;*out=(MOJumpVec3){1,0,0};return true;}
static bool mul3(void*x,MOJumpVec3 v,float k,MOJumpVec3*out){F*f=x;assert(v.x==1&&v.y==0&&v.z==0&&eq(k,f->direction.x));if(!mark(f,'m'))return false;*out=(MOJumpVec3){v.x*k,v.y*k,v.z*k};return true;}
static bool add3(void*x,MOJumpVec3 a,MOJumpVec3 b,MOJumpVec3*out){F*f=x;assert(a.x==3&&a.y==4&&a.z==5&&eq(b.x,f->direction.x));if(!mark(f,'a'))return false;*out=(MOJumpVec3){a.x+b.x,a.y+b.y,a.z+b.z};return true;}
static bool turn(void*x,MOJumpActor*a,MOJumpVec3 p){A;assert(eq(p.x,3+f->direction.x));return mark(f,'T');}
static bool turning(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'Y'))return false;*out=f->turning;return true;}
static bool set_flip(void*x,MOJumpActor*a,bool b){A;assert(b==(f->direction.x<0));return mark(f,'S');}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body[f->mismatch&&f->bodies>0];++f->bodies;return true;}
static bool disp(void*x,MOJumpBody*b,MOJumpDisplacement**out){F*f=x;assert(b==&f->body[0]||b==&f->body[1]);if(!mark(f,'D'))return false;*out=&f->disp[b==&f->body[1]];return true;}
static bool read_max(void*x,MOJumpDisplacement*d,MOJumpVec3*out){F*f=x;assert(d==&f->disp[0]);if(!mark(f,'M'))return false;*out=(MOJumpVec3){99,98,-7};return true;}
static bool walk(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'W'))return false;*out=9;return true;}
static bool mul2(void*x,float w,MOJumpVec2 v,MOJumpVec2*out){F*f=x;assert(w==9&&eq(v.x,f->direction.x)&&eq(v.y,f->direction.y));if(!mark(f,'K'))return false;*out=(MOJumpVec2){w*v.x,w*v.y};return true;}
static bool write_max(void*x,MOJumpDisplacement*d,MOJumpVec3 v){F*f=x;assert(d==&f->disp[0]);if(f->direction.x!=0||f->direction.y!=0)assert(eq(v.x,9*f->direction.x)&&eq(v.y,9*f->direction.y)&&v.z==-7);else assert(v.x==0&&v.y==0&&v.z==-11);return mark(f,'X');}
static bool reversal(void*x,MOJumpActor*a){A;return mark(f,'R');}
static bool flying(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'V'))return false;*out=f->flying;return true;}
static bool gravity(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'G'))return false;*out=-11;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.position=pos,.body_component=body,.displacement=disp,.current_walk_speed=walk};MOOriginalPlayerFlightOps flight={.shared=&o,.get_is_flying=flying};MOOriginalHandleMovementOps u={.shared=&o,.flight=&flight,.vector2_zero=zero};MOOriginalJumpTickBodyOps b={.shared=&o,.animator=animator,.current_animation_name=current,.string_equality=equal};MOOriginalJumpTickSprintOps s={.shared=&o,.scalar_multiply_vector2=mul2,.write_max_speed=write_max,.gravity_max_speed_virtual=gravity};MOOriginalFallOps l={.shared=&o,.read_max_speed=read_max};MOOriginalHandleMovementTailOps p={.prefix=&u,.body=&b,.sprint=&s,.fall=&l,.owns_tail_boundary=own,.vector2_inequality=inequality,.write_last_movement_flip=last_flip,.horizontal_flipped_virtual=flipped,.idle_anim_name_virtual=idle,.vector3_unit_x=unit,.vector3_multiply_scalar=mul3,.vector3_add=add3,.turn_to_face_position_virtual=turn,.is_turning_around=turning,.set_horizontal_flipped_virtual=set_flip,.handle_movement_reversal=reversal};return marvel_original_player_handle_movement_tail(&p,&f->actor,&f->occ,.5f,f->allow,f->stop,f->direction,&f->result);}
static unsigned tests;
static void test(F f,bool ok,const char*t,bool result){f.result=!result;assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.result==(ok?result:!result));++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;q.result=false;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&!q.result);++tests;}}
int main(void){F f={.direction={-1,1},.equal=true,.allow=true,.stop=true};const char*turn="QZILFACNEPUmaTBDMWKBDXR";test(f,true,turn,true);fail_each(f,turn);
 f.equal=false;test(f,true,"QZILFACNEYSBDMWKBDXR",true);
 f.turning=true;test(f,true,"QZILFACNEYBDMWKBDXR",true);
 f.actual_flip=true;f.turning=false;test(f,true,"QZILFYSBDMWKBDXR",true);
 f.direction.x=0;test(f,true,"QZIBDMWKBDXR",true);
 f.direction.x=NAN;f.actual_flip=false;test(f,true,"QZILFYSBDMWKBDXR",true);
 f.direction=(MOJumpVec2){0,0};test(f,true,"QZIVBDGX",false);fail_each(f,"QZIVBDGX");
 f.flying=true;test(f,true,"QZIV",false);f.flying=false;f.stop=false;test(f,true,"QZIV",false);
 f.direction.y=1;f.mismatch=true;test(f,false,"QZIBDMWKBD",true);
 printf("PASS %u shared original HandleMovement-tail host cases\n",tests);return 0;}
