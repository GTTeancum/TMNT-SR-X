#include "marvel_source_input_action_edges.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceRecordedHeldInputData{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceDirectionEnumerator{int n;};
static const MarvelSourceScalarAction actions[]={{0},{1}};
static const MarvelSourceRecordedHeldInputData records[]={{0},{1}};
static const MarvelSourceDirectionInputs list={0};
static MarvelSourceDirectionEnumerator enumerator={0};
typedef struct F{
    MarvelSourceActionEdgeBody body[2];
    MarvelSourceActionEdgeMode mode;
    bool recorded[2],hit[2],reset[2],priority,null_record;
    int32_t type;
    unsigned visits,fail,disposals;
    char trace[48];
}F;
static bool visit(F*f,char c){f->trace[f->visits++]=c;return f->visits!=f->fail;}
static bool body(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionEdgeMode m,MarvelSourceActionEdgeBody*b){
    F*f=ctx;assert(a==&actions[a->n]&&m==f->mode);if(!visit(f,'D'))return false;*b=f->body[a->n];return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool*b){F*f=ctx;assert(a==&actions[a->n]);if(!visit(f,'R'))return false;*b=f->reset[a->n];return true;}
static bool is_recorded(void*ctx,const MarvelSourceScalarAction*a,bool*b){F*f=ctx;assert(a==&actions[a->n]);if(!visit(f,'I'))return false;*b=f->recorded[a->n];return true;}
static bool get_record(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedHeldInputData**r){F*f=ctx;assert(a==&actions[a->n]);if(!visit(f,'G'))return false;*r=f->null_record?0:&records[a->n];return true;}
static bool get_hit(void*ctx,const MarvelSourceRecordedHeldInputData*r,bool*b){F*f=ctx;assert(r==&records[r->n]);if(!visit(f,'H'))return false;*b=f->hit[r->n];return true;}
static bool prioritized(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceScalarAction**p){F*f=ctx;assert(a==&actions[a->n]);if(!visit(f,'P'))return false;*p=f->priority&&a==&actions[0]?&actions[1]:0;return true;}
static bool inputs(void*ctx,const MarvelSourceScalarAction*a,int32_t t,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&actions[a->n]&&t==f->type);if(!visit(f,'L'))return false;*p=&list;return true;}
static bool begin(void*ctx,const MarvelSourceDirectionInputs*p,MarvelSourceDirectionEnumerator**e){F*f=ctx;assert(p==&list);if(!visit(f,'B'))return false;*e=&enumerator;return true;}
static bool next(void*ctx,MarvelSourceDirectionEnumerator*e,bool*b){F*f=ctx;assert(e==&enumerator);if(!visit(f,'N'))return false;*b=false;return true;}
static bool dispose(void*ctx,MarvelSourceDirectionEnumerator*e){F*f=ctx;assert(e==&enumerator);++f->disposals;return visit(f,'X');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,bool expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_was_just_reset=reset;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceInputDirectionOps c={0};c.ctx=&f;c.begin_inputs=begin;c.move_next_input=next;c.dispose_inputs=dispose;
    MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.input_collections=&c;e.resolve_action_edge_body=body;e.read_prioritized_action=prioritized;
    e.get_inputs=inputs;e.get_held_is_recorded=is_recorded;e.get_held_recorded_data=get_record;e.get_held_recorded_just_triggered=get_hit;
    bool result=true;bool got=route==0?marvel_source_held_action_just_triggered(&e,&actions[0],f.type,&result):
        route==1?marvel_source_recordable_held_action_just_triggered(&e,&actions[0],f.type,&result):
        marvel_source_action_virtual_edge(&e,&actions[0],f.type,f.mode,&result);
    assert(got==ok&&!strcmp(trace,f.trace)&&result==(ok?expected:true));
    assert(f.disposals==(strchr(trace,'X')?1u:0u));++checks;
}
static void all(F f,int route,const char*trace,bool expected){
    run(f,route,trace,true,expected);
    for(unsigned i=0;trace[i];++i){
        char prefix[48]={0};memcpy(prefix,trace,i+1);f.fail=i+1;
        if(trace[i]=='N')prefix[i+1]='X';
        run(f,route,prefix,false,false);
    }
}
int main(void){
    F f={0};f.mode=MARVEL_SOURCE_ACTION_JUST_TRIGGERED;f.body[0]=MARVEL_SOURCE_ACTION_EDGE_HELD;
    f.type=8;all(f,0,"R",false);all(f,2,"DR",false);f.type=0;f.reset[0]=true;all(f,2,"DR",false);
    f.reset[0]=false;all(f,2,"DRPLBNX",false);
    f.body[0]=MARVEL_SOURCE_ACTION_EDGE_RECORDED_HELD;all(f,1,"IRPLBNX",false);all(f,2,"DIRPLBNX",false);
    f.recorded[0]=true;f.hit[0]=true;f.reset[0]=true;f.type=9;all(f,1,"IGH",true);all(f,2,"DIGH",true);
    f.hit[0]=false;all(f,2,"DIGH",false);f.null_record=true;run(f,2,"DIG",false,false);f.null_record=false;
    f.mode=MARVEL_SOURCE_ACTION_JUST_RELEASED;run(f,2,"D",false,false);
    f.body[0]=MARVEL_SOURCE_ACTION_EDGE_HELD;run(f,2,"D",false,false);
    f.mode=MARVEL_SOURCE_ACTION_JUST_TRIGGERED;f.type=0;f.reset[0]=false;f.priority=true;
    f.body[1]=MARVEL_SOURCE_ACTION_EDGE_RECORDED_HELD;f.recorded[1]=true;f.hit[1]=true;all(f,2,"DRPPDIGH",false);
    f.hit[1]=false;all(f,2,"DRPPDIGHLBNX",false);
    printf("PASS %u representative original held-action fresh override checks\n",checks);
}
