#include "marvel_original_player_flight_util.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOFlightOccurrence{int n;};struct MOJumpBody{int n;};struct MOJumpCharacterInfo{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[32];unsigned n,fail;MOFlightMethod method;bool ground,flying,missing_info,double_jump,missing_body,missing_settings,web,output_bool;MOJumpVec3 output_pos;float output_float;MOJumpActor actor;MOFlightOccurrence occ;MOJumpBody body;MOJumpCharacterInfo info;MOJumpSettings settings;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOFlightOccurrence*q,MOFlightMethod m){A;assert(q==&f->occ&&m==f->method);return mark(f,'Q')&&(m!=MO_FLIGHT_CAN_QUICK_TOGGLE_WEB||f->web);}
static bool ground(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'G'))return false;*out=f->ground;return true;}
static bool flying(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'F'))return false;*out=f->flying;return true;}
static bool set(void*x,MOJumpActor*a,bool b){A;assert(b!=f->flying);if(!mark(f,'S'))return false;f->flying=b;return true;}
static bool info(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'I'))return false;*out=f->missing_info?NULL:&f->info;return true;}
static bool can(void*x,MOJumpCharacterInfo*i,bool*out){F*f=x;assert(i==&f->info);if(!mark(f,'D'))return false;*out=f->double_jump;return true;}
static bool pos(void*x,MOJumpActor*a,MOJumpVec3*out){A;if(!mark(f,'P'))return false;*out=(MOJumpVec3){4,5,99};return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=f->missing_body?NULL:&f->body;return true;}
static bool height(void*x,MOJumpBody*b,float*out){F*f=x;assert(b==&f->body);if(!mark(f,'H'))return false;*out=-7;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->missing_settings?NULL:&f->settings;return true;}
static bool offset(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'O'))return false;*out=17;return true;}
static bool clear(void*x,MOJumpActor*a,int32_t slot){A;assert(slot==3);return mark(f,'C');}
static bool setup(void*x,MOJumpActor*a){A;return mark(f,'U');}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.current_character_info=info,.can_double_jump=can,.position=pos,.body_component=body,.game_settings=settings,.clear_back_buffer_virtual=clear};MOOriginalPlayerFlightOps p={.shared=&o,.owns_method=own,.actor2d_is_on_ground_base=ground,.get_is_flying=flying,.set_is_flying=set,.floor_height_ignoring_pits=height,.flight_floor_offset=offset,.setup_flying_speeds=setup};switch(f->method){case MO_FLIGHT_IS_ON_GROUND:return marvel_original_player_is_on_ground(&p,&f->actor,&f->occ,&f->output_bool);case MO_FLIGHT_CAN_QUICK_TOGGLE_PLAYER:return marvel_original_player_can_quick_toggle_to_flight_hero(&p,&f->actor,&f->occ,&f->output_bool);case MO_FLIGHT_CAN_QUICK_TOGGLE_WEB:return marvel_original_web_can_quick_toggle_to_flight_hero(&p,&f->actor,&f->occ,&f->output_bool);case MO_FLIGHT_GROUND_POSITION:return marvel_original_player_ground_position(&p,&f->actor,&f->occ,&f->output_pos);case MO_FLIGHT_FLOOR_OFFSET:return marvel_original_player_flight_floor_offset(&p,&f->actor,&f->occ,&f->output_float);case MO_FLIGHT_TOGGLE:return marvel_original_player_toggle_flying(&p,&f->actor,&f->occ);}return false;}
static unsigned tests;
static void pred(F f,bool ok,const char*t,bool out){f.output_bool=!out;assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.output_bool==(ok?out:!out));++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));if(q.method==MO_FLIGHT_TOGGLE)assert(q.flying==(i==strlen(t)?!f.flying:f.flying));++tests;}}
int main(void){F f={.method=MO_FLIGHT_IS_ON_GROUND,.ground=true};pred(f,true,"QG",true);fail_each(f,"QG");f.ground=false;f.flying=true;pred(f,true,"QGF",true);fail_each(f,"QGF");f.flying=false;pred(f,true,"QGF",false);
 f=(F){.method=MO_FLIGHT_CAN_QUICK_TOGGLE_PLAYER,.missing_info=true};pred(f,true,"QI",true);f.missing_info=false;pred(f,true,"QID",true);fail_each(f,"QID");f.double_jump=true;pred(f,true,"QID",false);
 f=(F){.method=MO_FLIGHT_CAN_QUICK_TOGGLE_WEB,.web=true};pred(f,true,"Q",false);f.web=false;pred(f,false,"Q",false);
 f=(F){.method=MO_FLIGHT_GROUND_POSITION};fail_each(f,"QPBH");assert(run(&f)&&!strcmp(f.log,"QPBH")&&f.output_pos.x==4&&f.output_pos.y==5&&f.output_pos.z==-7);++tests;
 f=(F){.method=MO_FLIGHT_GROUND_POSITION,.missing_body=true};assert(!run(&f)&&!strcmp(f.log,"QPB"));++tests;
 f=(F){.method=MO_FLIGHT_FLOOR_OFFSET};fail_each(f,"QEO");assert(run(&f)&&!strcmp(f.log,"QEO")&&f.output_float==17);++tests;
 f=(F){.method=MO_FLIGHT_FLOOR_OFFSET,.missing_settings=true};assert(!run(&f)&&!strcmp(f.log,"QE"));++tests;
 f=(F){.method=MO_FLIGHT_TOGGLE};fail_each(f,"QCFSU");assert(run(&f)&&f.flying&&!strcmp(f.log,"QCFSU"));++tests;
 f=(F){.method=MO_FLIGHT_TOGGLE,.flying=true};fail_each(f,"QCFSU");assert(run(&f)&&!f.flying&&!strcmp(f.log,"QCFSU"));++tests;
 printf("PASS %u shared original Player flight utility host cases\n",tests);return 0;}
