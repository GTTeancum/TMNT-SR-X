#include "marvel_original_player_sprint_start.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpSprint{int n;};struct MOSprintStartOccurrence{int n;};struct MOJumpController{int n;};struct MarvelSourceDirectionId{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[48];unsigned n,fail;bool flick,null_controller,null_id,missing_settings;float flick_timer,analog_timer,digital_timer,dir;MOJumpVec2 analog,digital;MOJumpSprint sprint;MOSprintStartOccurrence occ;MOJumpController controller;MarvelSourceDirectionId analog_id,digital_id;MOJumpSettings settings;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool own(void*x,MOJumpSprint*s,const MOSprintStartOccurrence*q,MOJumpController*c,const MOOriginalSprintResetOps*f){F*p=x;assert(s==&p->sprint&&q==&p->occ&&c==(p->null_controller?NULL:&p->controller)&&f->ctx==p);return mark(p,'Q');}
static bool analog(void*x,MOJumpController*c,const MarvelSourceDirectionId**out){F*f=x;assert(c==&f->controller);if(!mark(f,'A'))return false;*out=f->null_id?NULL:&f->analog_id;return true;}
static bool digital(void*x,MOJumpController*c,const MarvelSourceDirectionId**out){F*f=x;assert(c==&f->controller);if(!mark(f,'D'))return false;*out=&f->digital_id;return true;}
static bool direction(void*x,MOJumpController*c,const MarvelSourceDirectionId*i,bool just,bool smooth,MOJumpVec2*out){F*f=x;assert(c==&f->controller&&just&&!smooth&&(i==&f->analog_id||i==&f->digital_id||(!i&&f->null_id)));if(!mark(f,i==&f->digital_id?'d':'a'))return false;*out=i==&f->digital_id?f->digital:f->analog;return true;}
static bool flick(void*x,bool*out){F*f=x;if(!mark(f,'F'))return false;*out=f->flick;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
#define FIELD(name,tag,k) static bool name(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,tag))return false;*out=k;return true;}
FIELD(flick_time,'U',3) FIELD(analog_time,'V',5) FIELD(digital_time,'W',7)
#undef FIELD
static bool sign(void*x,float v,int32_t*out){F*f=x;assert(!isnan(v)&&v!=0);if(!mark(f,'I'))return false;*out=v<0?-1:1;return true;}
static bool write(void*x,MOJumpSprint*s,MOSprintFloatField m,float v){F*f=x;assert(s==&f->sprint);switch(m){case MO_SPRINT_ANALOG_FLICK_TIMER:if(!mark(f,'u'))return false;f->flick_timer=v;break;case MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER:if(!mark(f,'v'))return false;f->analog_timer=v;break;case MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER:if(!mark(f,'w'))return false;f->digital_timer=v;break;case MO_SPRINT_DIR:if(!mark(f,'R'))return false;f->dir=v;break;default:return false;}return true;}
static bool run(F*f){MOOriginalSprintResetOps fields={.ctx=f,.write_float=write};MOOriginalSprintStartOps p={.fields=&fields,.owns_start=own,.movement_analog=analog,.movement_digital=digital,.get_direction=direction,.static_sprint_on_analog_flick=flick,.game_settings=settings,.sprint_analog_flick_time=flick_time,.sprint_analog_double_tap_time=analog_time,.sprint_digital_double_tap_time=digital_time,.math_sign_single=sign};return marvel_original_player_sprint_start(&p,&f->sprint,&f->occ,f->null_controller?NULL:&f->controller);}
static unsigned tests;
static void test(F f,bool ok,const char*t,float u,float v,float w,float dir){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.flick_timer==u&&f.analog_timer==v&&f.digital_timer==w&&f.dir==dir);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.flick=true,.analog={-2,1},.digital={3,2},.flick_timer=9,.analog_timer=8,.digital_timer=6,.dir=-1};const char*both="QAaFEUuIRDdEWwIR";test(f,true,both,3,8,7,1);fail_each(f,both);
 f.flick=false;test(f,true,"QAaFEVvIRDdEWwIR",9,5,7,1);
 f.digital=(MOJumpVec2){2,2};test(f,true,"QAaFEVvIRDd",9,5,6,-1);
 f.analog=(MOJumpVec2){NAN,1};f.digital=(MOJumpVec2){0,0};test(f,true,"QAaFDd",9,8,6,-1);
 f.analog=(MOJumpVec2){1,2};f.digital=(MOJumpVec2){-3,2};test(f,true,"QAaFDdEWwIR",9,8,7,-1);
 f.null_id=true;test(f,true,"QAaFDdEWwIR",9,8,7,-1);
 f.null_controller=true;test(f,false,"Q",9,8,6,-1);
 f.null_controller=false;f.missing_settings=true;test(f,false,"QAaFDdE",9,8,6,-1);
 printf("PASS %u shared original PlayerSprint Start host cases\n",tests);return 0;}
