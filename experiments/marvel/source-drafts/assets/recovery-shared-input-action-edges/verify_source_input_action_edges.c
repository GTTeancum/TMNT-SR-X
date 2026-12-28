#include "marvel_source_input_action_edges.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract provider identities/results, never actual input hardware, named
 * game actions, source scans, devices, keyboard/mouse or platform state. */
struct MarvelSourceScalarController{unsigned id;};struct MarvelSourceScalarId{unsigned id;};
struct MarvelSourceScalarAction{unsigned id;};struct MarvelSourceInputManager{unsigned id;};
struct MarvelSourceDirectionInputs{unsigned id;};struct MarvelSourceDirectionEnumerator{unsigned id;};
struct MarvelSourceDirectionInputData{unsigned id;};struct MarvelSourceRecordedInputData{unsigned id;};
static const MarvelSourceScalarController controller={1};static const MarvelSourceScalarId id={2};
static const MarvelSourceScalarAction action={0},prior={1};static const MarvelSourceInputManager manager={3};
static const MarvelSourceDirectionInputs inputs={4};static MarvelSourceDirectionEnumerator enumerator={5};
static const MarvelSourceDirectionInputData rows[]={{0},{1},{2},{3}};static const MarvelSourceRecordedInputData recorded={6};
typedef struct Fixture {
    int32_t type;MarvelSourceActionEdgeMode mode;MarvelSourceActionEdgeBody action_body,prior_body;MarvelSourceScalarIdBody id_body;
    bool reset,use_recorded,recorded_hit,has_prior,null_prior_second,null_recorded,null_inputs,null_enum;
    bool ctrl,alt,shift,current,previous,scalar_just,held;
    int32_t sources[4],ids[4],groups[4][2];float axes[4];bool row_hits[4];unsigned row_count,next,group_reads[4];
    int32_t confirm_groups[4];bool confirm_hits[4];unsigned confirm_count,confirm_reads;
    unsigned prior_reads,id_reads,null_id_at,manager_reads,null_manager_at,calls,fail_at,disposes;
    char trace[160];
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'R'))return false;*out=f->reset;return true;}
static bool body(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionEdgeMode mode,MarvelSourceActionEdgeBody*out){Fixture*f=ctx;assert((a==&action||a==&prior)&&mode==f->mode);if(!visit(f,'D'))return false;*out=a==&action?f->action_body:f->prior_body;return true;}
static bool prioritized(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(a==&action&&f->prior_reads<2);if(!visit(f,'P'))return false;++f->prior_reads;*out=f->has_prior&&!(f->null_prior_second&&f->prior_reads==2)?&prior:0;return true;}
static bool get_inputs(void*ctx,const MarvelSourceScalarAction*a,int32_t t,const MarvelSourceDirectionInputs**out){Fixture*f=ctx;assert(a==&action&&t==f->type);if(!visit(f,'L'))return false;*out=f->null_inputs?0:&inputs;return true;}
static bool begin(void*ctx,const MarvelSourceDirectionInputs*i,MarvelSourceDirectionEnumerator**out){Fixture*f=ctx;assert(i==&inputs);if(!visit(f,'B'))return false;*out=f->null_enum?0:&enumerator;return true;}
static bool move(void*ctx,MarvelSourceDirectionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&enumerator);if(!visit(f,'M'))return false;*out=f->next<f->row_count;return true;}
static bool current_input(void*ctx,MarvelSourceDirectionEnumerator*e,const MarvelSourceDirectionInputData**out){Fixture*f=ctx;assert(e==&enumerator&&f->next<f->row_count);if(!visit(f,'C'))return false;*out=&rows[f->next++];return true;}
static bool dispose(void*ctx,MarvelSourceDirectionEnumerator*e){Fixture*f=ctx;assert(e==&enumerator&&!f->disposes);++f->disposes;return visit(f,'X');}
static unsigned actual_row(Fixture*f,const MarvelSourceDirectionInputData*r){assert(f->next>0&&r==&rows[f->next-1]);return r->id;}
static bool input_source(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);if(!visit(f,'S'))return false;*out=f->sources[i];return true;}
static bool input_id(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);if(!visit(f,'I'))return false;*out=f->ids[i];return true;}
static bool deadzone(void*ctx,const MarvelSourceDirectionInputData*r,float*out){Fixture*f=ctx;actual_row(f,r);if(!visit(f,'Z'))return false;*out=0.25f;return true;}
static bool preswapped(void*ctx,const MarvelSourceDirectionInputData*r,int32_t t,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);assert(t==f->type);if(!visit(f,'U'))return false;*out=f->ids[i]+100;return true;}
static bool group(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);assert(f->group_reads[i]<2);if(!visit(f,'G'))return false;*out=f->groups[i][f->group_reads[i]++];return true;}
static bool singleton(void*ctx,const MarvelSourceInputManager**out){Fixture*f=ctx;if(!visit(f,'N'))return false;++f->manager_reads;*out=f->manager_reads==f->null_manager_at?0:&manager;return true;}
static bool axis(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,float z,bool just,bool absolute,bool smooth,float*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&k==f->ids[f->next-1]&&z==0.25f&&just&&!absolute&&!smooth&&f->mode==MARVEL_SOURCE_ACTION_JUST_TRIGGERED);if(!visit(f,'a'))return false;*out=f->axes[f->next-1];return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,MarvelSourceActionEdgeMode mode,bool*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&k==f->ids[f->next-1]+100&&mode==f->mode);if(!visit(f,'b'))return false;*out=f->row_hits[f->next-1];return true;}
static bool modifier(void*ctx,const MarvelSourceInputManager*m,MarvelSourceActionModifier mod,bool*out){Fixture*f=ctx;assert(m==&manager);char c[]="cth";assert((unsigned)mod<3);if(!visit(f,c[mod]))return false;*out=mod==MARVEL_SOURCE_ACTION_CTRL?f->ctrl:mod==MARVEL_SOURCE_ACTION_ALT?f->alt:f->shift;return true;}
static bool key(void*ctx,const MarvelSourceInputManager*m,int32_t k,bool flag,MarvelSourceActionEdgeMode mode,bool*out){Fixture*f=ctx;assert(m==&manager&&k==f->ids[f->next-1]&&!flag&&mode==f->mode);if(!visit(f,'k'))return false;*out=f->row_hits[f->next-1];return true;}
static bool mouse(void*ctx,const MarvelSourceInputManager*m,int32_t k,MarvelSourceActionEdgeMode mode,bool*out){Fixture*f=ctx;assert(m==&manager&&k==f->ids[f->next-1]&&mode==f->mode);if(!visit(f,'m'))return false;*out=f->row_hits[f->next-1];return true;}
static bool use_recorded(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action||a==&prior);if(!visit(f,'Y'))return false;*out=f->use_recorded;return true;}
static bool get_recorded(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData**out){Fixture*f=ctx;assert(a==&action||a==&prior);if(!visit(f,'Q'))return false;*out=f->null_recorded?0:&recorded;return true;}
static bool recorded_hit(void*ctx,const MarvelSourceRecordedInputData*r,bool*out){Fixture*f=ctx;assert(r==&recorded);if(!visit(f,'F'))return false;*out=f->recorded_hit;return true;}
static bool confirm(void*ctx,const MarvelSourceScalarAction*a,int32_t t,int32_t g,bool*out){Fixture*f=ctx;assert(a==&action&&t==f->type&&f->disposes==1&&f->confirm_reads<f->confirm_count&&g==f->confirm_groups[f->confirm_reads]);if(!visit(f,'T'))return false;*out=f->confirm_hits[f->confirm_reads++];return true;}
static bool id_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceScalarIdBody*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'J'))return false;*out=f->id_body;return true;}
static bool id_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'A'))return false;++f->id_reads;*out=f->id_reads==f->null_id_at?0:&action;return true;}
static bool current_pressed(void*ctx,const MarvelSourceScalarId*i,bool*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'p'))return false;*out=f->current;return true;}
static bool previous_pressed(void*ctx,const MarvelSourceScalarId*i,bool*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'v'))return false;*out=f->previous;return true;}
static bool get_type(void*ctx,const MarvelSourceScalarController*c,int32_t*out){Fixture*f=ctx;assert(c==&controller);if(!visit(f,'K'))return false;*out=f->type;return true;}
/* Actual distinct prior scalar InputAction virtual edge and Held-class
 * callback used by original #11592 non13 direct #11839. */
static bool scalar_just(void*ctx,const MarvelSourceScalarAction*a,int32_t t,bool*out){Fixture*f=ctx;assert(a==&action&&t==f->type);if(!visit(f,'e'))return false;*out=f->scalar_just;return true;}
static bool is_held(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'H'))return false;*out=f->held;return true;}
static Fixture fixture(void){Fixture f={0};f.type=2;f.mode=MARVEL_SOURCE_ACTION_JUST_TRIGGERED;f.action_body=MARVEL_SOURCE_ACTION_EDGE_BASE;f.prior_body=MARVEL_SOURCE_ACTION_EDGE_RECORDABLE;f.id_body=MARVEL_SOURCE_SCALAR_ID_BASE;f.row_count=1;for(unsigned i=0;i<4;++i){f.ids[i]=20+(int32_t)i;f.groups[i][0]=-1;f.groups[i][1]=-1;}return f;}
typedef enum Method{ACTION,ID}Method;static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static void check(Fixture f,Method method,const char*trace,bool ok,bool result)
{
    for(unsigned init=0;init<2;++init){Fixture x=f;MarvelSourceInputScalarOps s={0};s.ctx=&x;s.get_was_just_reset=reset;s.read_id_action=id_action;s.read_id_current_pressed=current_pressed;s.read_id_previous_pressed=previous_pressed;s.get_controller_type=get_type;s.action_is_just_triggered=scalar_just;s.action_is_held_class=is_held;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;life.action_is_triggered=confirm;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_manager_singleton=singleton;
    MarvelSourceInputDirectionOps collections={0};collections.ctx=&x;collections.begin_inputs=begin;collections.move_next_input=move;collections.get_current_input=current_input;collections.dispose_inputs=dispose;
    MarvelSourceInputActionEdgeOps ops={&owner,&collections,body,prioritized,get_inputs,input_source,input_id,deadzone,preswapped,group,axis,button,modifier,key,mouse,use_recorded,get_recorded,recorded_hit,id_body};
    bool out=init!=0;bool ret=method==ACTION?marvel_source_action_virtual_edge(&ops,&action,x.type,x.mode,&out):marvel_source_scalar_controller_is_just_released(&ops,&controller,&id,&out);
    assert(ret==ok&&out==(ok?result:init!=0));assert(!strcmp(x.trace,trace));assert(x.disposes==count(trace,'X'));++checks;}
}
static void failures(Fixture f,Method method,const char*trace,bool result)
{
    check(f,method,trace,true,result);
    for(unsigned i=1;trace[i-1];++i){char p[160]={0};bool acquired=false;for(unsigned j=0;j<i;++j){char c=trace[j];bool fail=j+1==i;p[j]=c;if(c=='B'&&!fail)acquired=true;if(c=='X')acquired=false;}if(acquired)strcat(p,"X");f.fail_at=i;check(f,method,p,false,false);}
}
int main(void)
{
    Fixture f=fixture();f.reset=true;failures(f,ACTION,"DR",false);f.reset=false;f.type=8;failures(f,ACTION,"DR",false);f.type=9;failures(f,ACTION,"DR",false);
    f=fixture();f.action_body=(MarvelSourceActionEdgeBody)0;check(f,ACTION,"D",false,false);
    f=fixture();f.has_prior=true;f.use_recorded=true;f.recorded_hit=true;failures(f,ACTION,"DRPPDYQF",false);
    f.recorded_hit=false;f.row_hits[0]=true;failures(f,ACTION,"DRPPDYQFLBMCSUNbGX",true);
    f.null_prior_second=true;check(f,ACTION,"DRPP",false,false);
    f=fixture();f.action_body=MARVEL_SOURCE_ACTION_EDGE_RECORDABLE;f.use_recorded=true;f.recorded_hit=true;f.type=8;failures(f,ACTION,"DYQF",true);f.recorded_hit=false;failures(f,ACTION,"DYQF",false);
    f.null_recorded=true;check(f,ACTION,"DYQ",false,false);f.null_recorded=false;f.use_recorded=false;failures(f,ACTION,"DYR",false);
    f=fixture();f.row_hits[0]=true;failures(f,ACTION,"DRPLBMCSUNbGX",true);f.row_hits[0]=false;failures(f,ACTION,"DRPLBMCSUNbMX",false);
    f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;f.row_hits[0]=true;failures(f,ACTION,"DRPLBMCSUNbGX",true);
    f=fixture();f.type=6;failures(f,ACTION,"DRPLBMCSMX",false); /* button skip */
    f=fixture();f.sources[0]=1;f.axes[0]=0.25f;failures(f,ACTION,"DRPLBMCSNIZaGX",true);f.axes[0]=NAN;failures(f,ACTION,"DRPLBMCSNIZaGX",true);f.axes[0]=0;failures(f,ACTION,"DRPLBMCSNIZaMX",false);
    f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;failures(f,ACTION,"DRPLBMCSMX",false); /* no axis release query */
    f.mode=MARVEL_SOURCE_ACTION_JUST_TRIGGERED;f.null_manager_at=1;check(f,ACTION,"DRPLBMCSNIZX",false,false);
    f=fixture();f.type=6;f.sources[0]=2;f.row_hits[0]=true;failures(f,ACTION,"DRPLBMCSINcNtNhNkGX",true);
    f.ctrl=true;failures(f,ACTION,"DRPLBMCSINcNtNhNkMX",false);f.ids[0]=162;failures(f,ACTION,"DRPLBMCSINcNtNhNkGX",true);
    f.ctrl=false;f.alt=true;f.ids[0]=164;failures(f,ACTION,"DRPLBMCSINcNtNhNkGX",true);f.alt=false;f.shift=true;f.ids[0]=161;f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;failures(f,ACTION,"DRPLBMCSINcNtNhNkGX",true);
    f.type=2;failures(f,ACTION,"DRPLBMCSMX",false);
    f=fixture();f.type=6;f.sources[0]=3;f.row_hits[0]=true;failures(f,ACTION,"DRPLBMCSNImGX",true);f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;failures(f,ACTION,"DRPLBMCSNImGX",true);f.type=2;failures(f,ACTION,"DRPLBMCSMX",false);
    f=fixture();f.sources[0]=4;failures(f,ACTION,"DRPLBMCSMX",false);f.row_count=0;failures(f,ACTION,"DRPLBMX",false);
    f=fixture();f.null_inputs=true;check(f,ACTION,"DRPL",false,false);f.null_inputs=false;f.null_enum=true;check(f,ACTION,"DRPLB",false,false);

    /* Original group first getter controls standalone, second determines
     * masked bit. True actual combo visits after enumerator Dispose, only 0..3. */
    f=fixture();f.row_hits[0]=true;f.groups[0][0]=5;f.groups[0][1]=32;f.confirm_count=1;f.confirm_groups[0]=0;f.confirm_hits[0]=true;
    failures(f,ACTION,"DRPLBMCSUNbGGMXT",true);f.confirm_hits[0]=false;failures(f,ACTION,"DRPLBMCSUNbGGMXT",false);
    f.groups[0][1]=4;f.confirm_count=0;failures(f,ACTION,"DRPLBMCSUNbGGMX",false);
    f=fixture();f.row_count=2;f.row_hits[0]=true;f.row_hits[1]=true;f.groups[0][0]=f.groups[0][1]=3;f.groups[1][0]=f.groups[1][1]=1;f.confirm_count=2;f.confirm_groups[0]=1;f.confirm_groups[1]=3;f.confirm_hits[1]=true;
    failures(f,ACTION,"DRPLBMCSUNbGGMCSUNbGGMXTT",true);f.confirm_hits[0]=true;failures(f,ACTION,"DRPLBMCSUNbGGMCSUNbGGMXT",true);
    f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;failures(f,ACTION,"DRPLBMCSUNbGGMCSUNbGGMXT",true);
    f=fixture();f.row_count=2;f.row_hits[0]=true;f.groups[0][0]=f.groups[0][1]=3;f.row_hits[1]=true;
    failures(f,ACTION,"DRPLBMCSUNbGGMCSUNbGX",true); /* standalone overrides earlier group, no confirmation */

    /* Original Controller→virtual ID just-release variant. */
    f=fixture();f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;f.row_hits[0]=true;failures(f,ID,"KJAADRPLBMCSUNbGX",true);
    f.null_id_at=1;failures(f,ID,"KJA",false);f.null_id_at=2;check(f,ID,"KJAA",false,false);
    f=fixture();f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;f.id_body=MARVEL_SOURCE_SCALAR_ID_STANDARD;f.scalar_just=true;f.held=false;
    failures(f,ID,"KJAAeAH",true); /* exact #11592 non13 base JustTriggered */
    f.type=13;f.previous=true;failures(f,ID,"KJAARpv",true);f.previous=false;failures(f,ID,"KJAARpv",false);f.current=true;failures(f,ID,"KJAARp",false);f.reset=true;failures(f,ID,"KJAAR",false);
    f.reset=false;f.current=false;f.previous=true;f.null_id_at=1;failures(f,ID,"KJApv",true);
    f.null_id_at=2;check(f,ID,"KJAA",false,false);
    printf("PASS %u abstract original action edge/ID branch/order/failure checks\n",checks);return 0;
}
