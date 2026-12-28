#include "marvel_source_input_action_edges.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract provider results and identity tokens only, no actual input scans,
 * platform/device state, controller or game actions. */
struct MarvelSourceScalarAction{unsigned id;};struct MarvelSourceInputManager{unsigned id;};
struct MarvelSourceDirectionInputs{unsigned id;};struct MarvelSourceDirectionEnumerator{unsigned id;};
struct MarvelSourceDirectionInputData{unsigned id;};struct MarvelSourceRecordedInputData{unsigned id;};
static const MarvelSourceScalarAction action={0},prior={1};static const MarvelSourceInputManager manager={2};
static const MarvelSourceDirectionInputs inputs={3};static MarvelSourceDirectionEnumerator enumerator={4};
static const MarvelSourceDirectionInputData rows[]={{0},{1},{2},{3}};static const MarvelSourceRecordedInputData recorded={5};
typedef struct Fixture {
    int32_t type,combo;MarvelSourceActionHeldBody body,prior_body;
    bool reset,has_prior,null_prior_second,use_recorded,recorded_hit,null_recorded,null_inputs,null_enum,null_row;
    bool ctrl,alt,shift,row_hits[4];int32_t sources[4],ids[4],groups[4][8];float axes[4];
    unsigned row_count,next,group_reads[4],priority_reads,manager_reads,null_manager_at,calls,fail_at,disposes;
    char trace[192];
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool body(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionHeldBody*out){Fixture*f=ctx;assert(a==&action||a==&prior);if(!visit(f,'D'))return false;*out=a==&action?f->body:f->prior_body;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action);if(!visit(f,'R'))return false;*out=f->reset;return true;}
static bool priority(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(a==&action&&f->priority_reads<2);if(!visit(f,'P'))return false;++f->priority_reads;*out=f->has_prior&&!(f->null_prior_second&&f->priority_reads==2)?&prior:0;return true;}
static bool get_inputs(void*ctx,const MarvelSourceScalarAction*a,int32_t t,const MarvelSourceDirectionInputs**out){Fixture*f=ctx;assert(a==&action&&t==f->type);if(!visit(f,'L'))return false;*out=f->null_inputs?0:&inputs;return true;}
static bool begin(void*ctx,const MarvelSourceDirectionInputs*i,MarvelSourceDirectionEnumerator**out){Fixture*f=ctx;assert(i==&inputs);if(!visit(f,'B'))return false;*out=f->null_enum?0:&enumerator;return true;}
static bool move(void*ctx,MarvelSourceDirectionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&enumerator);if(!visit(f,'M'))return false;*out=f->next<f->row_count;return true;}
static bool current(void*ctx,MarvelSourceDirectionEnumerator*e,const MarvelSourceDirectionInputData**out){Fixture*f=ctx;assert(e==&enumerator&&f->next<f->row_count);if(!visit(f,'C'))return false;*out=f->null_row?0:&rows[f->next];++f->next;return true;}
static bool dispose(void*ctx,MarvelSourceDirectionEnumerator*e){Fixture*f=ctx;assert(e==&enumerator&&!f->disposes);++f->disposes;return visit(f,'X');}
static unsigned row(Fixture*f,const MarvelSourceDirectionInputData*r){assert(f->next>0&&r==&rows[f->next-1]);return r->id;}
static bool group(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=row(f,r);assert(f->group_reads[i]<8);if(!visit(f,'G'))return false;*out=f->groups[i][f->group_reads[i]++];return true;}
static bool source(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=row(f,r);if(!visit(f,'S'))return false;*out=f->sources[i];return true;}
static bool input_id(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*out){Fixture*f=ctx;unsigned i=row(f,r);if(!visit(f,'I'))return false;*out=f->ids[i];return true;}
static bool deadzone(void*ctx,const MarvelSourceDirectionInputData*r,float*out){Fixture*f=ctx;row(f,r);if(!visit(f,'Z'))return false;*out=0.125f;return true;}
static bool preswapped(void*ctx,const MarvelSourceDirectionInputData*r,int32_t t,int32_t*out){Fixture*f=ctx;unsigned i=row(f,r);assert(t==f->type);if(!visit(f,'U'))return false;*out=f->ids[i]+100;return true;}
static bool singleton(void*ctx,const MarvelSourceInputManager**out){Fixture*f=ctx;if(!visit(f,'N'))return false;++f->manager_reads;*out=f->manager_reads==f->null_manager_at?0:&manager;return true;}
static bool axis(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,float z,bool a,bool b,bool c,float*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&k==f->ids[f->next-1]&&z==0.125f&&!a&&!b&&!c);if(!visit(f,'a'))return false;*out=f->axes[f->next-1];return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t k,bool*out){Fixture*f=ctx;assert(m==&manager&&t==f->type&&k==f->ids[f->next-1]+100);if(!visit(f,'b'))return false;*out=f->row_hits[f->next-1];return true;}
static bool modifier(void*ctx,const MarvelSourceInputManager*m,MarvelSourceActionModifier mod,bool*out){Fixture*f=ctx;char c[]="cth";assert(m==&manager&&(unsigned)mod<3);if(!visit(f,c[mod]))return false;*out=mod==MARVEL_SOURCE_ACTION_CTRL?f->ctrl:mod==MARVEL_SOURCE_ACTION_ALT?f->alt:f->shift;return true;}
static bool key(void*ctx,const MarvelSourceInputManager*m,int32_t k,bool flag,bool*out){Fixture*f=ctx;assert(m==&manager&&k==f->ids[f->next-1]&&!flag);if(!visit(f,'k'))return false;*out=f->row_hits[f->next-1];return true;}
static bool mouse(void*ctx,const MarvelSourceInputManager*m,int32_t k,bool*out){Fixture*f=ctx;assert(m==&manager&&k==f->ids[f->next-1]);if(!visit(f,'m'))return false;*out=f->row_hits[f->next-1];return true;}
static bool use_recorded(void*ctx,const MarvelSourceScalarAction*a,bool*out){Fixture*f=ctx;assert(a==&action||a==&prior);if(!visit(f,'Y'))return false;*out=f->use_recorded;return true;}
static bool get_recorded(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData**out){Fixture*f=ctx;assert(a==&action||a==&prior);if(!visit(f,'Q'))return false;*out=f->null_recorded?0:&recorded;return true;}
static bool recorded_trigger(void*ctx,const MarvelSourceRecordedInputData*r,bool*out){Fixture*f=ctx;assert(r==&recorded);if(!visit(f,'F'))return false;*out=f->recorded_hit;return true;}
static void same_group(Fixture*f,unsigned i,int32_t g){for(unsigned j=0;j<8;++j)f->groups[i][j]=g;}
static Fixture fixture(void){Fixture f={0};f.type=2;f.combo=-1;f.body=MARVEL_SOURCE_ACTION_HELD_BASE;f.prior_body=MARVEL_SOURCE_ACTION_HELD_RECORDABLE;f.row_count=1;for(unsigned i=0;i<4;++i){f.ids[i]=30+(int32_t)i;same_group(&f,i,-1);}return f;}
static unsigned checks;
static void check(Fixture f,const char*trace,bool ok,bool result,bool wrapper)
{
    for(unsigned init=0;init<2;++init){Fixture x=f;MarvelSourceInputScalarOps scalar={0};scalar.ctx=&x;scalar.get_was_just_reset=reset;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_manager_singleton=singleton;
    MarvelSourceInputDirectionOps collection={0};collection.ctx=&x;collection.begin_inputs=begin;collection.move_next_input=move;collection.get_current_input=current;collection.dispose_inputs=dispose;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;edge.input_collections=&collection;edge.read_prioritized_action=priority;edge.get_inputs=get_inputs;edge.get_input_source=source;edge.get_input_id=input_id;edge.get_input_deadzone=deadzone;edge.get_preswapped_input_id=preswapped;edge.get_combo_group=group;edge.manager_axis=axis;edge.manager_modifier_pressed=modifier;edge.get_use_recorded_data=use_recorded;edge.get_recorded_data=get_recorded;
    MarvelSourceInputActionHeldOps ops={&edge,body,button,key,mouse,recorded_trigger};bool out=init!=0;
    bool ret=wrapper?marvel_source_action_is_triggered_all(&ops,&action,x.type,&out):marvel_source_action_virtual_is_triggered(&ops,&action,x.type,x.combo,&out);
    assert(ret==ok&&out==(ok?result:init!=0));assert(!strcmp(x.trace,trace));assert(x.disposes==(strchr(trace,'X')!=0));++checks;}
}
static void failures(Fixture f,const char*trace,bool result)
{
    check(f,trace,true,result,false);
    for(unsigned i=1;trace[i-1];++i){char p[192]={0};bool acquired=false;for(unsigned j=0;j<i;++j){char c=trace[j];p[j]=c;if(c=='B'&&j+1!=i)acquired=true;if(c=='X')acquired=false;}if(acquired)strcat(p,"X");f.fail_at=i;check(f,p,false,false,false);}
}
int main(void)
{
    Fixture f=fixture();f.reset=true;failures(f,"DR",false);f.reset=false;f.type=8;failures(f,"DR",false);f.type=9;failures(f,"DR",false);
    f=fixture();f.body=(MarvelSourceActionHeldBody)0;check(f,"D",false,false,false);
    f=fixture();f.has_prior=true;f.use_recorded=true;f.recorded_hit=true;f.combo=3;failures(f,"DRPPDYQF",false);
    f.recorded_hit=false;f.row_hits[0]=true;same_group(&f,0,3);failures(f,"DRPPDYQFLBMCGGGGGSUNbGMX",true);
    f.null_prior_second=true;check(f,"DRPP",false,false,false);
    f=fixture();f.body=MARVEL_SOURCE_ACTION_HELD_RECORDABLE;f.use_recorded=true;f.recorded_hit=true;f.type=8;f.combo=5;failures(f,"DYQF",true);f.recorded_hit=false;failures(f,"DYQF",false);
    f.null_recorded=true;check(f,"DYQ",false,false,false);f.null_recorded=false;f.use_recorded=false;failures(f,"DYR",false);
    f=fixture();f.row_hits[0]=true;failures(f,"DRPLBMCGSUNbGX",true);check(f,"DRPLBMCGSUNbGX",true,true,true);f.row_hits[0]=false;failures(f,"DRPLBMCGSUNbGMX",false);
    f=fixture();f.type=6;failures(f,"DRPLBMCGSGMX",false); /* button skip */
    f=fixture();f.sources[0]=1;f.axes[0]=0.25f;failures(f,"DRPLBMCGSNIZaGX",true);f.axes[0]=NAN;failures(f,"DRPLBMCGSNIZaGX",true);f.axes[0]=0;failures(f,"DRPLBMCGSNIZaGMX",false);
    f.null_manager_at=1;check(f,"DRPLBMCGSNIZX",false,false,false);
    f=fixture();f.type=6;f.sources[0]=2;f.row_hits[0]=true;failures(f,"DRPLBMCGSINcNtNhNkGX",true);f.ctrl=true;failures(f,"DRPLBMCGSINcNtNhNkGMX",false);f.ids[0]=163;failures(f,"DRPLBMCGSINcNtNhNkGX",true);
    f.ctrl=false;f.alt=true;f.ids[0]=165;failures(f,"DRPLBMCGSINcNtNhNkGX",true);f.alt=false;f.shift=true;f.ids[0]=160;failures(f,"DRPLBMCGSINcNtNhNkGX",true);
    f=fixture();f.type=6;f.sources[0]=3;f.row_hits[0]=true;failures(f,"DRPLBMCGSNImGX",true);f.type=2;failures(f,"DRPLBMCGSGMX",false);
    f=fixture();f.sources[0]=4;failures(f,"DRPLBMCGSGMX",false);f.row_count=0;failures(f,"DRPLBMX",false);
    f=fixture();f.null_inputs=true;check(f,"DRPL",false,false,false);f.null_inputs=false;f.null_enum=true;check(f,"DRPLB",false,false,false);f.null_enum=false;f.null_row=true;check(f,"DRPLBMCX",false,false,false);

    /* Exact original masks. First group reads four times before row, then
     * actual post-row group read; failed group adds separate clear read. */
    f=fixture();same_group(&f,0,0);f.row_hits[0]=true;failures(f,"DRPLBMCGGGGSUNbGMX",true);
    f.row_hits[0]=false;failures(f,"DRPLBMCGGGGSUNbGGMX",false);
    f=fixture();f.row_count=2;same_group(&f,0,2);same_group(&f,1,2);f.row_hits[0]=true;f.row_hits[1]=true;
    failures(f,"DRPLBMCGGGGSUNbGMCGGSUNbGMX",true);
    f.row_hits[0]=false;failures(f,"DRPLBMCGGGGSUNbGGMCGGSUNbGMX",false); /* seen prevents reinitialize */
    f.row_hits[0]=true;f.row_hits[1]=false;failures(f,"DRPLBMCGGGGSUNbGMCGGSUNbGGMX",false);
    f.row_hits[0]=false;f.row_hits[1]=true;same_group(&f,1,3);failures(f,"DRPLBMCGGGGSUNbGGMCGGGGSUNbGMX",true);
    f=fixture();same_group(&f,0,-2);f.row_hits[0]=true;failures(f,"DRPLBMCGGGGSUNbGMX",true); /* masked bit30 */
    f.combo=-2;failures(f,"DRPLBMCGGGGGSUNbGMX",true); /* no held group range clamp */
    f.combo=3;failures(f,"DRPLBMCGMX",false);
    f=fixture();f.combo=3;f.row_count=2;same_group(&f,0,1);same_group(&f,1,3);f.row_hits[1]=true;failures(f,"DRPLBMCGMCGGGGGSUNbGMX",true);
    f=fixture();f.groups[0][0]=1;f.groups[0][1]=2;f.groups[0][2]=4;f.groups[0][3]=7;f.groups[0][4]=8;f.groups[0][5]=7;f.row_hits[0]=false;
    failures(f,"DRPLBMCGGGGSUNbGGMX",false); /* every getter independent; final clear bit7 */
    f.groups[0][5]=8;failures(f,"DRPLBMCGGGGSUNbGGMX",true); /* preserve original distinct getter result */
    f=fixture();f.row_count=2;same_group(&f,0,0);same_group(&f,1,32);f.row_hits[0]=false;f.row_hits[1]=true;
    failures(f,"DRPLBMCGGGGSUNbGGMCGGSUNbGMX",false); /* bit alias, no reinitialization */
    f=fixture();f.row_count=2;same_group(&f,0,2);f.row_hits[0]=false;f.row_hits[1]=true;
    failures(f,"DRPLBMCGGGGSUNbGGMCGSUNbGX",true); /* standalone hit after failed group */
    printf("PASS %u abstract original held action/combo/order/failure checks\n",checks);return 0;
}
