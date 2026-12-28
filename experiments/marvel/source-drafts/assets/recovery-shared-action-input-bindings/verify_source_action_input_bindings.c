#include "marvel_source_action_input_bindings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputManager{int n;};
struct MarvelSourceScalarController{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
static const MarvelSourceInputManager mgr={1};
static const MarvelSourceScalarController ctl={2};
static const MarvelSourceScalarAction action={3};
static const MarvelSourceActionCustomInputArray arr={4};
static const MarvelSourceDirectionInputs lists[]={{5},{6},{7},{8},{9}};
static const MarvelSourceActionDefaultInputCollection def={10};
typedef struct F{
    int32_t type,button,count;
    const MarvelSourceDirectionInputs *custom,*alternate[2],*default_list;
    bool null_mgr,null_arr,null_def;
    unsigned visits,fail,alts,clears,resets;
    char trace[32];
}F;
static bool visit(F*f,char c){f->trace[f->visits++]=c;return f->visits!=f->fail;}
static bool controller(void *ctx,const MarvelSourceScalarController*c,int32_t*t){F*f=ctx;assert(c==&ctl);if(!visit(f,'T'))return false;*t=f->type;return true;}
static bool manager(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;if(!visit(f,'M'))return false;*m=f->null_mgr?0:&mgr;return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==&mgr&&t==f->type);if(!visit(f,'B'))return false;*b=f->button;return true;}
static bool array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&action);if(!visit(f,'A'))return false;*p=f->null_arr?0:&arr;return true;}
static bool at(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t b,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&arr&&b==f->button);if(!visit(f,'I'))return false;*p=f->custom;return true;}
static bool count(void*ctx,const MarvelSourceDirectionInputs*p,int32_t*n){F*f=ctx;assert(p==f->custom&&p);if(!visit(f,'C'))return false;*n=f->count;return true;}
static bool alt(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&action&&f->alts<2);if(!visit(f,'L'))return false;*p=f->alternate[f->alts++];return true;}
static bool default_inputs(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;assert(a==&action);if(!visit(f,'D'))return false;*p=f->null_def?0:&def;return true;}
static bool default_list(void*ctx,const MarvelSourceActionDefaultInputCollection*d,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(d==&def);if(!visit(f,'P'))return false;*p=f->default_list;return true;}
static bool clear(void*ctx,const MarvelSourceDirectionInputs*p){F*f=ctx;assert(p==f->custom&&p);if(!visit(f,'X'))return false;++f->clears;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool v){F*f=ctx;assert(a==&action&&v&&f->clears==1);if(!visit(f,'R'))return false;++f->resets;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,const MarvelSourceDirectionInputs*expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_controller_type=controller;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;l.set_was_just_reset=reset;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=manager;
    MarvelSourceActionInputBindingsOps b={&o,button,array,at,count,alt,default_inputs,default_list,clear};
    const MarvelSourceDirectionInputs *out=&lists[4];
    bool actual=route==0?marvel_source_action_get_inputs_type(&b,&action,f.type,&out):
        route==1?marvel_source_action_get_inputs_controller(&b,&action,&ctl,&out):
        route==2?marvel_source_action_get_inputs_controller(&b,&action,0,&out):
        route==3?marvel_source_action_get_custom_inputs(&b,&action,f.button,&out):
        marvel_source_action_clear_custom_inputs(&b,&action,f.button);
    assert(actual==ok&&!strcmp(trace,f.trace));
    assert(out==(ok&&route!=4?expected:&lists[4]));
    if(route==4){assert(f.clears==(strchr(trace,'X')&&(!f.fail||f.fail!=3)?1u:0u));assert(f.resets==(ok?1u:0u));}
    ++checks;
}
static void all(F f,int route,const char*trace,const MarvelSourceDirectionInputs*expected){
    run(f,route,trace,true,expected);
    for(unsigned i=0;trace[i];i++){char prefix[32]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,route,prefix,false,0);}
}
int main(void){
    F f={0};f.type=6;f.button=9;f.custom=&lists[0];f.alternate[0]=&lists[1];f.alternate[1]=&lists[2];f.default_list=&lists[3];
    f.count=2;all(f,0,"MBAIC",&lists[0]);all(f,1,"TMBAIC",&lists[0]);
    f.type=11;all(f,2,"MBAIC",&lists[0]);f.type=13;
    f.count=0;all(f,1,"TMBAICLL",&lists[2]);f.alternate[1]=0;all(f,0,"MBAICLL",0);
    f.alternate[0]=0;all(f,0,"MBAICLDP",&lists[3]);f.default_list=0;all(f,0,"MBAICLDP",0);
    f.count=-1;all(f,0,"MBAICLDP",0);
    f.null_def=true;run(f,0,"MBAICLD",false,0);f.null_def=false;
    f.null_mgr=true;run(f,0,"M",false,0);f.null_mgr=false;
    f.null_arr=true;run(f,0,"MBA",false,0);f.null_arr=false;
    f.custom=0;run(f,0,"MBAI",false,0);all(f,3,"AI",0);run(f,4,"AI",false,0);
    f.custom=&lists[0];all(f,3,"AI",&lists[0]);all(f,4,"AIXR",0);
    printf("PASS %u representative original input binding checks\n",checks);
}
