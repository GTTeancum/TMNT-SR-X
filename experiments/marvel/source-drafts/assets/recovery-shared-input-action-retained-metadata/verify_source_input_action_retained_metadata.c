#include "marvel_source_input_action_retained_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
struct MarvelSourceActionObservableInputCollection{int n;};
struct MarvelSourceDirectionInputs{int n;};
static const MarvelSourceScalarAction a={1},other={2};
static const MarvelSourceActionDefaultInputCollection w={1};
static const MarvelSourceActionObservableInputCollection obs={1};
static const MarvelSourceDirectionInputs list={1};
typedef struct F{char trace[8];unsigned n,fail;bool reset,null_view;const MarvelSourceActionDefaultInputCollection *wrapper;const MarvelSourceScalarAction *priority;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool get(void*x,const MarvelSourceScalarAction*p,const MarvelSourceActionDefaultInputCollection**r){F*f=x;assert(p==&a);if(!v(f,'W'))return false;*r=f->wrapper;return true;}
static bool set(void*x,const MarvelSourceScalarAction*p,const MarvelSourceActionDefaultInputCollection*r){F*f=x;assert(p==&a);if(!v(f,'w'))return false;f->wrapper=r;return true;}
static bool get_obs(void*x,const MarvelSourceActionDefaultInputCollection*p,const MarvelSourceActionObservableInputCollection**r){F*f=x;assert(p==&w);if(!v(f,'O'))return false;*r=f->null_view?0:&obs;return true;}
static bool get_list(void*x,const MarvelSourceActionDefaultInputCollection*p,const MarvelSourceDirectionInputs**r){F*f=x;assert(p==&w);if(!v(f,'L'))return false;*r=f->null_view?0:&list;return true;}
static bool get_reset(void*x,const MarvelSourceScalarAction*p,bool*r){F*f=x;assert(p==&a);if(!v(f,'R'))return false;*r=f->reset;return true;}
static bool set_reset(void*x,const MarvelSourceScalarAction*p,bool r){F*f=x;assert(p==&a);if(!v(f,'r'))return false;f->reset=r;return true;}
static bool get_priority(void*x,const MarvelSourceScalarAction*p,const MarvelSourceScalarAction**r){F*f=x;assert(p==&a);if(!v(f,'P'))return false;*r=f->priority;return true;}
static bool set_priority(void*x,const MarvelSourceScalarAction*p,const MarvelSourceScalarAction*r){F*f=x;assert(p==&a);if(!v(f,'p'))return false;f->priority=r;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,bool flag,const MarvelSourceScalarAction *priority,bool null_wrap){
    F old=f;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_was_just_reset=get_reset;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;l.set_was_just_reset=set_reset;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceBaseInputActionCtorOps b={0};b.owner=&o;
    MarvelSourceActionInputBindingsOps binding={0};binding.owner=&o;binding.get_default_inputs=get;binding.get_default_list=get_list;
    MarvelSourceInputActionCtorOps c={0};c.bindings=&binding;c.base=&b;c.write_default_inputs=set;c.get_default_collection=get_obs;
    MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.read_prioritized_action=get_priority;
    MarvelSourceInputActionRetainedMetadataOps m={&c,&e,set_priority};
    const MarvelSourceActionDefaultInputCollection *wr=&w;
    const MarvelSourceActionObservableInputCollection *ob=&obs;
    const MarvelSourceDirectionInputs *li=&list;
    const MarvelSourceScalarAction *pr=&other;
    bool reset=true;
    bool ok=route==0?marvel_source_input_action_get_default_inputs(&m,&a,&wr):
        route==1?marvel_source_input_action_set_default_inputs(&m,&a,null_wrap?0:&w):
        route==2?marvel_source_input_action_get_editor_inputs(&m,&a,&ob):
        route==3?marvel_source_input_action_get_json_inputs(&m,&a,&li):
        route==4?marvel_source_input_action_get_was_just_reset(&m,&a,&reset):
        route==5?marvel_source_input_action_set_was_just_reset(&m,&a,flag):
        route==6?marvel_source_input_action_get_prioritized_action(&m,&a,&pr):
                 marvel_source_input_action_set_prioritized_action(&m,&a,priority);
    assert(ok==expected&&!strcmp(trace,f.trace));
    assert(wr==(ok&&route==0?old.wrapper:&w));
    assert(ob==(ok&&route==2&&old.null_view?0:&obs));
    assert(li==(ok&&route==3&&old.null_view?0:&list));
    assert(reset==(ok&&route==4?old.reset:true));
    assert(pr==(ok&&route==6?old.priority:&other));
    assert(f.wrapper==(ok&&route==1?(null_wrap?0:&w):old.wrapper));
    assert(f.reset==(ok&&route==5?flag:old.reset));
    assert(f.priority==(ok&&route==7?priority:old.priority));++checks;
}
int main(void){
    F f={0};run(f,0,"W",true,false,0,false);
    run(f,1,"w",true,false,0,false);
    run(f,2,"W",false,false,0,false);
    f.wrapper=&w;run(f,0,"W",true,false,0,false);run(f,1,"w",true,false,0,true);
    run(f,2,"WO",true,false,0,false);run(f,3,"WL",true,false,0,false);
    f.null_view=true;run(f,2,"WO",true,false,0,false);run(f,3,"WL",true,false,0,false);
    f.fail=2;run(f,2,"WO",false,false,0,false);f.fail=0;
    run(f,4,"R",true,false,0,false);run(f,5,"r",true,true,0,false);
    f.reset=true;run(f,5,"r",true,false,0,false);
    run(f,6,"P",true,false,0,false);run(f,7,"p",true,false,&a,false);
    f.priority=&other;run(f,6,"P",true,false,0,false);run(f,7,"p",true,false,0,false);
    f.fail=1;run(f,7,"p",false,false,0,false);
    printf("PASS %u original InputAction retained metadata checks\n",checks);
}
