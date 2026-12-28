#include "marvel_source_action_input_bindings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceScalarController{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceInputManager{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceInputEnumerable{int n;};
static const MarvelSourceInputActionManager mgr={1};
static const MarvelSourceScalarId id={1};
static const MarvelSourceScalarController ctl={1};
static const MarvelSourceScalarAction act={1};
static const MarvelSourceInputManager im={1};
static const MarvelSourceActionCustomInputArray arr={1};
static const MarvelSourceActionDefaultInputCollection def={1};
static const MarvelSourceDirectionInputs list={1},alternate={2};
static const MarvelSourceInputEnumerable empty={1},projection={2},sentinel={3};
typedef struct F{
    unsigned calls,fail,reads;
    bool no_action,no_controller,no_id,null_empty,null_projection,null_final,alt;
    int count;
    const MarvelSourceDirectionInputs *last;
    char trace[32];
}F;
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool id_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&id);if(!v(f,'I'))return false;*a=f->no_action?0:&act;return true;}
static bool controller(void*ctx,const MarvelSourceScalarController*c,int32_t*t){F*f=ctx;assert(c==&ctl);if(!v(f,'T'))return false;*t=4;return true;}
static bool manager(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&im;return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==&im&&t==(f->no_controller?11:4));if(!v(f,'B'))return false;*b=7;return true;}
static bool array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&act);if(!v(f,'A'))return false;*p=&arr;return true;}
static bool at(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t b,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&arr&&b==7);if(!v(f,'C'))return false;f->last=*p=&list;return true;}
static bool count(void*ctx,const MarvelSourceDirectionInputs*p,int32_t*n){F*f=ctx;assert(p==&list);if(!v(f,'N'))return false;*n=f->count;return true;}
static bool alt(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&act);if(!v(f,'L'))return false;++f->reads;f->last=*p=f->alt&&!(f->null_final&&f->reads==2)?&alternate:0;return true;}
static bool default_inputs(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;assert(a==&act);if(!v(f,'D'))return false;*p=&def;return true;}
static bool default_list(void*ctx,const MarvelSourceActionDefaultInputCollection*d,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(d==&def);if(!v(f,'P'))return false;f->last=*p=f->null_final?0:&list;return true;}
static bool get_empty(void*ctx,const MarvelSourceInputEnumerable**p){F*f=ctx;if(!v(f,'E'))return false;*p=f->null_empty?0:&empty;return true;}
static bool project(void*ctx,const MarvelSourceDirectionInputs*p,const MarvelSourceInputEnumerable**e){F*f=ctx;assert(p==f->last&&p);if(!v(f,'Q'))return false;*e=f->null_projection?0:&projection;return true;}
static unsigned checks;
static void run(F f,bool route,const char*trace,bool ok,bool found,const MarvelSourceInputEnumerable*expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=id_action;s.get_controller_type=controller;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=manager;
    MarvelSourceActionInputBindingsOps b={&o,button,array,at,count,alt,default_inputs,default_list,0};
    MarvelSourceInputManagerActionInputsOps m={&b,get_empty,project};
    const MarvelSourceInputEnumerable *out=&sentinel;bool result=!found;
    bool got=route?marvel_source_input_manager_get_inputs_for_id(&m,&mgr,f.no_controller?0:&ctl,f.no_id?0:&id,&out,&result):
        marvel_source_input_manager_get_inputs_for_action(&m,&mgr,f.no_controller?0:&ctl,f.no_action?0:&act,&out,&result);
    assert(got==ok&&!strcmp(f.trace,trace)&&out==(ok?expected:&sentinel)&&result==(ok?found:!found));++checks;
}
static void all(F f,bool route,const char*trace,bool found,const MarvelSourceInputEnumerable*expected){
    run(f,route,trace,true,found,expected);
    for(unsigned i=0;trace[i];++i){char prefix[32]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,route,prefix,false,found,0);}
}
int main(void){
    F f={0};f.no_action=true;all(f,false,"E",false,&empty);all(f,true,"IE",false,&empty);
    f.null_empty=true;run(f,true,"IE",false,false,0);f.null_empty=false;f.no_id=true;run(f,true,"",false,false,0);f.no_id=false;
    f.no_action=false;f.count=1;all(f,true,"ITMBACNQ",true,&projection);
    f.no_controller=true;all(f,false,"MBACNQ",true,&projection);f.no_controller=false;
    f.null_projection=true;run(f,true,"ITMBACNQ",false,true,0);f.null_projection=false;
    f.count=0;f.alt=true;all(f,true,"ITMBACNLLQ",true,&projection);
    f.null_final=true;all(f,true,"ITMBACNLL",true,0);
    f.alt=false;all(f,true,"ITMBACNLDP",true,0);f.null_final=false;all(f,true,"ITMBACNLDPQ",true,&projection);
    printf("PASS %u representative original manager action input checks\n",checks);
}
