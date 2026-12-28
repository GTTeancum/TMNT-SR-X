#include "marvel_source_input_action_value.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract callback values and identity sentinels only; no actual devices,
 * physical input, sampled pad state, authored action or source root. */
struct MarvelSourceScalarAction{unsigned id;};struct MarvelSourceInputManager{unsigned id;};
struct MarvelSourceDirectionInputs{unsigned id;};struct MarvelSourceDirectionEnumerator{unsigned id;};
struct MarvelSourceDirectionInputData{unsigned id;};struct MarvelSourceRecordedInputData{unsigned id;};
static const MarvelSourceScalarAction action={1};static const MarvelSourceInputManager manager={2};
static const MarvelSourceDirectionInputs inputs={3};static MarvelSourceDirectionEnumerator enums[]={{0},{1}};
static const MarvelSourceDirectionInputData rows[]={{0},{1},{2},{3}};static const MarvelSourceRecordedInputData recorded={4};
typedef struct Fixture {
    int32_t type; bool just,smooth,reset,use_recorded,null_recorded,null_inputs,null_enum;
    MarvelSourceActionValueBody value_body;MarvelSourceActionEdgeBody edge_body;
    int32_t sources[4],groups[4],ids[4];float axis_values[4];bool held_results[4],fresh_results[4];
    float recorded_value,recorded_just_value;bool nested_button_hit;
    unsigned row_count,depth,next[2],held_next,fresh_next,manager_reads,null_manager_at,calls,fail_at,disposes;
    char trace[192];
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool value_body(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionValueBody*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'V'))return false;*out=f->value_body;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'R'))return false;*out=f->reset;return true;}
static bool get_inputs(void*ctx,const MarvelSourceScalarAction*a,int32_t t,const MarvelSourceDirectionInputs**out){Fixture*f=ctx;assert(a==&action&&t==f->type);if(!visit(f,'L'))return false;*out=f->null_inputs?0:&inputs;return true;}
static bool begin(void*ctx,const MarvelSourceDirectionInputs*i,MarvelSourceDirectionEnumerator**out){Fixture*f=ctx;assert(i==&inputs&&f->depth<2);if(!visit(f,'B'))return false;if(f->null_enum){*out=0;return true;}f->next[f->depth]=0;*out=&enums[f->depth++];return true;}
static bool move(void*ctx,MarvelSourceDirectionEnumerator*e,bool*out){Fixture*f=ctx;assert(f->depth&&e==&enums[f->depth-1]);if(!visit(f,'M'))return false;*out=f->next[e->id]<f->row_count;return true;}
static bool current_input(void*ctx,MarvelSourceDirectionEnumerator*e,const MarvelSourceDirectionInputData**out){Fixture*f=ctx;assert(f->depth&&e==&enums[f->depth-1]&&f->next[e->id]<f->row_count);if(!visit(f,'C'))return false;*out=&rows[f->next[e->id]++];return true;}
static bool dispose(void*ctx,MarvelSourceDirectionEnumerator*e){Fixture*f=ctx;assert(f->depth&&e==&enums[f->depth-1]);--f->depth;++f->disposes;return visit(f,'X');}
static unsigned actual_row(Fixture*f,const MarvelSourceDirectionInputData*r){assert(f->depth&&f->next[f->depth-1]>0&&r==&rows[f->next[f->depth-1]-1]);return r->id;}
static bool source(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);if(!visit(f,'S'))return false;*out=f->sources[i];return true;}
static bool group(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);if(!visit(f,'G'))return false;*out=f->groups[i];return true;}
static bool input_id(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);if(!visit(f,'I'))return false;*out=f->ids[i];return true;}
static bool deadzone(void*ctx,const MarvelSourceDirectionInputData*r,float*out){Fixture*f=ctx;actual_row(f,r);if(!visit(f,'Z'))return false;*out=0.125f;return true;}
static bool singleton(void*ctx,const MarvelSourceInputManager**out){Fixture*f=ctx;if(!visit(f,'N'))return false;++f->manager_reads;*out=f->manager_reads==f->null_manager_at?0:&manager;return true;}
static bool axis(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,float z,bool just,bool second,bool smooth,float*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&f->depth==1&&k==f->ids[f->next[0]-1]&&z==0.125f&&just==f->just&&second&&smooth==f->smooth);if(!visit(f,'A'))return false;*out=f->axis_values[f->next[0]-1];return true;}
static bool held(void*ctx,const MarvelSourceScalarAction*a,int32_t t,int32_t combo,bool*out){Fixture*f=ctx;assert(a==&action&&t==f->type&&combo==-1&&f->depth==1&&f->held_next<4);if(!visit(f,'T'))return false;*out=f->held_results[f->held_next++];return true;}
static bool edge_body(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionEdgeMode mode,MarvelSourceActionEdgeBody*out){Fixture*f=ctx;assert(a==&action&&mode==MARVEL_SOURCE_ACTION_JUST_TRIGGERED);if(!visit(f,'D'))return false;*out=f->edge_body;return true;}
static bool use_recorded(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'Y'))return false;*out=f->use_recorded;return true;}
static bool get_recorded(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData**out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'Q'))return false;*out=f->null_recorded?0:&recorded;return true;}
static bool fresh(void*ctx,const MarvelSourceRecordedInputData*r,bool*out){Fixture*f=ctx;assert(r==&recorded&&f->fresh_next<4);if(!visit(f,'F'))return false;*out=f->fresh_results[f->fresh_next++];return true;}
static bool recorded_value(void*ctx,const MarvelSourceRecordedInputData*r,float*out){Fixture*f=ctx;assert(r==&recorded&&!f->just);if(!visit(f,'v'))return false;*out=f->recorded_value;return true;}
static bool recorded_just_value(void*ctx,const MarvelSourceRecordedInputData*r,float*out){Fixture*f=ctx;assert(r==&recorded&&f->just);if(!visit(f,'j'))return false;*out=f->recorded_just_value;return true;}
static bool priority(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'P'))return false;*out=0;return true;}
static bool preswapped(void*ctx,const MarvelSourceDirectionInputData*r,int32_t t,int32_t*out){Fixture*f=ctx;unsigned i=actual_row(f,r);assert(t==f->type&&f->depth==2);if(!visit(f,'U'))return false;*out=f->ids[i]+100;return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,MarvelSourceActionEdgeMode mode,bool*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&f->depth==2&&k==f->ids[f->next[1]-1]+100&&mode==MARVEL_SOURCE_ACTION_JUST_TRIGGERED);if(!visit(f,'b'))return false;*out=f->nested_button_hit;return true;}
static Fixture fixture(void){Fixture f={0};f.type=2;f.value_body=MARVEL_SOURCE_ACTION_VALUE_BASE;f.edge_body=MARVEL_SOURCE_ACTION_EDGE_RECORDABLE;f.use_recorded=true;f.row_count=1;for(unsigned i=0;i<4;++i){f.sources[i]=MARVEL_SOURCE_ACTION_INPUT_AXIS;f.ids[i]=20+(int32_t)i;f.axis_values[i]=-0.25f;}f.recorded_value=-2.0f;f.recorded_just_value=3.0f;return f;}
static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static bool fequal(float a,float b){return (isnan(a)&&isnan(b))||a==b;}
static void check(Fixture f,const char*trace,bool ok,float result)
{
    for(unsigned smooth=0;smooth<2;++smooth){Fixture x=f;x.smooth=smooth!=0;MarvelSourceInputScalarOps scalar={0};scalar.ctx=&x;scalar.get_was_just_reset=reset;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;life.action_is_triggered=held;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_manager_singleton=singleton;
    MarvelSourceInputDirectionOps collections={0};collections.ctx=&x;collections.begin_inputs=begin;collections.move_next_input=move;collections.get_current_input=current_input;collections.dispose_inputs=dispose;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;edge.input_collections=&collections;edge.resolve_action_edge_body=edge_body;edge.read_prioritized_action=priority;edge.get_inputs=get_inputs;edge.get_input_source=source;edge.get_input_id=input_id;edge.get_input_deadzone=deadzone;edge.get_combo_group=group;edge.manager_axis=axis;edge.get_use_recorded_data=use_recorded;edge.get_recorded_data=get_recorded;edge.get_recorded_just_triggered=fresh;edge.get_preswapped_input_id=preswapped;edge.manager_button_edge=button;
    MarvelSourceInputActionValueOps ops={&edge,value_body,recorded_value,recorded_just_value};float out=-9.75f;
    assert(marvel_source_action_virtual_get_value(&ops,&action,x.type,x.just,x.smooth,&out)==ok);
    assert(fequal(out,ok?result:-9.75f)&&!strcmp(x.trace,trace)&&!x.depth&&x.disposes==count(trace,'X'));++checks;}
}
static void failures(Fixture f,const char*trace,float result)
{
    check(f,trace,true,result);for(unsigned i=1;trace[i-1];++i){char p[192]={0};unsigned depth=0;for(unsigned j=0;j<i;++j){char c=trace[j];p[j]=c;if(c=='B'&&j+1!=i)++depth;if(c=='X'){assert(depth);--depth;}}while(depth>0){--depth;strcat(p,"X");}f.fail_at=i;check(f,p,false,0);}
}
int main(void)
{
    Fixture f=fixture();f.reset=true;failures(f,"VR",0);f.reset=false;f.type=8;failures(f,"VR",0);
    f=fixture();f.type=9;f.sources[0]=4;failures(f,"VRLBMCSMX",0); /* Debug not skipped */
    f=fixture();f.row_count=0;failures(f,"VRLBMX",0);
    f=fixture();failures(f,"VRLBMCSGNIZAMX",0.25f);f.just=true;failures(f,"VRLBMCSGNIZAMX",0.25f); /* group 0 bypasses query */
    f.type=6;failures(f,"VRLBMCSGMX",0);
    f=fixture();f.groups[0]=-1;failures(f,"VRLBMCSGTMX",0);f.held_results[0]=true;failures(f,"VRLBMCSGTNIZAMX",0.25f);
    f.type=6;failures(f,"VRLBMCSGTMX",0); /* group test before keyboard skip */
    f=fixture();f.groups[0]=2;f.just=true;f.fresh_results[0]=true;failures(f,"VRLBMCSGDYQFNIZAMX",0.25f);f.fresh_results[0]=false;failures(f,"VRLBMCSGDYQFMX",0);
    f=fixture();f.sources[0]=0;f.held_results[0]=true;failures(f,"VRLBMCSTMX",1);f.row_count=2;f.sources[1]=0;f.held_results[1]=true;failures(f,"VRLBMCSTMCSTMX",1); /* repeated whole-action query, clamp only after all rows */
    f.type=6;failures(f,"VRLBMCSMCSMX",0); /* button rows skip Keyboard */
    f=fixture();f.type=6;f.row_count=2;f.sources[0]=2;f.sources[1]=3;f.held_results[0]=true;f.held_results[1]=true;failures(f,"VRLBMCSTMCSTMX",1);
    f.type=2;failures(f,"VRLBMCSMCSMX",0);
    f=fixture();f.just=true;f.sources[0]=0;f.row_count=2;f.sources[1]=0;f.fresh_results[0]=false;f.fresh_results[1]=true;failures(f,"VRLBMCSDYQFMCSDYQFMX",1);
    f=fixture();f.row_count=2;f.axis_values[0]=-0.75f;f.axis_values[1]=0.75f;failures(f,"VRLBMCSGNIZAMCSGNIZAMX",1);
    f.axis_values[0]=NAN;failures(f,"VRLBMCSGNIZAMCSGNIZAMX",NAN);f.row_count=1;f.axis_values[0]=-INFINITY;failures(f,"VRLBMCSGNIZAMX",1);
    f=fixture();f.null_manager_at=1;check(f,"VRLBMCSGNIZX",false,0);
    f=fixture();f.null_inputs=true;check(f,"VRL",false,0);f.null_inputs=false;f.null_enum=true;check(f,"VRLB",false,0);
    f=fixture();f.value_body=(MarvelSourceActionValueBody)0;check(f,"V",false,0);
    f=fixture();f.value_body=MARVEL_SOURCE_ACTION_VALUE_RECORDABLE;f.type=8;f.reset=true;failures(f,"VYQv",-2);f.just=true;failures(f,"VYQj",3);
    f.recorded_just_value=NAN;failures(f,"VYQj",NAN);f.null_recorded=true;check(f,"VYQ",false,0);
    f=fixture();f.value_body=MARVEL_SOURCE_ACTION_VALUE_RECORDABLE;f.use_recorded=false;failures(f,"VYRLBMCSGNIZAMX",0.25f);

    /* Actual previously written fresh-edge base invoked inside actual Value
     * list traversal. Both independent abstract enumerators are disposed in
     * inner-before-outer order even on a reached callback failure. */
    f=fixture();f.just=true;f.sources[0]=0;f.edge_body=MARVEL_SOURCE_ACTION_EDGE_BASE;f.groups[0]=-1;f.nested_button_hit=true;
    failures(f,"VRLBMCSDRPLBMCSUNbGXMX",1);
    f.nested_button_hit=false;failures(f,"VRLBMCSDRPLBMCSUNbMXMX",0);

    /* General original Single Clamp including reversed-bound collapse and
     * unordered comparisons (no guessed swap / NaN replacement). */
    assert(marvel_source_paris_clamp_single(-2,0,1)==0);++checks;
    assert(marvel_source_paris_clamp_single(3,0,1)==1);++checks;
    assert(marvel_source_paris_clamp_single(0.5f,0,1)==0.5f);++checks;
    assert(marvel_source_paris_clamp_single(-9,2,-1)==2);++checks;
    assert(marvel_source_paris_clamp_single(9,2,-1)==2);++checks;
    assert(isnan(marvel_source_paris_clamp_single(NAN,0,1)));++checks;
    assert(marvel_source_paris_clamp_single(2,NAN,1)==1);++checks;
    assert(marvel_source_paris_clamp_single(-2,0,NAN)==0);++checks;
    printf("PASS %u abstract original action value/clamp/order/failure checks\n",checks);
    return 0;
}
