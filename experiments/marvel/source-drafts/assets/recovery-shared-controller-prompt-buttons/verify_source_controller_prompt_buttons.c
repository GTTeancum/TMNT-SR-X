#include "marvel_source_controller_prompt_buttons.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputEnumerable{int n;};
struct MarvelSourceInputEnumerableEnumerator{int n;};
struct MarvelSourcePromptButtonList{int n;};
struct MarvelSourceDirectionInputData{int n;};
struct MarvelSourceScalarController{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceInputManager{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
static const MarvelSourceInputEnumerable inputs={1},empty={2};
static MarvelSourceInputEnumerableEnumerator enumerators[]={{0},{1}};
static MarvelSourcePromptButtonList output={1};
static const MarvelSourceDirectionInputData rows[]={{0},{1},{2}};
static const MarvelSourceScalarController ctl={1};
static const MarvelSourceScalarId id={1};
static const MarvelSourceScalarAction act={1};
static const MarvelSourceInputManager manager={1};
static const MarvelSourceInputActionManager action_manager={1};
static const MarvelSourceActionCustomInputArray array={1};
static const MarvelSourceDirectionInputs list={1};
typedef struct F {
    unsigned calls,fail,passes,row_index,rows,adds,clears,type_reads;
    int32_t types[3],source[3],groups[3],ids[3],added[3];
    bool no_action,no_controller,no_id,null_provider;
    char trace[128];
} F;
static bool visit(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool clear(void*ctx,MarvelSourcePromptButtonList*l){F*f=ctx;assert(l==&output);if(!visit(f,'C'))return false;++f->clears;f->adds=0;return true;}
static bool add(void*ctx,MarvelSourcePromptButtonList*l,int32_t b){F*f=ctx;assert(l==&output&&f->adds<3);if(!visit(f,'A'))return false;f->added[f->adds++]=b;return true;}
static bool begin(void*ctx,const MarvelSourceInputEnumerable*i,MarvelSourceInputEnumerableEnumerator**e){F*f=ctx;assert(i==&inputs&&f->passes<2);if(!visit(f,'B'))return false;*e=&enumerators[f->passes++];f->row_index=0;return true;}
static bool next(void*ctx,MarvelSourceInputEnumerableEnumerator*e,bool*b){F*f=ctx;assert(f->passes&&e==&enumerators[f->passes-1]);if(!visit(f,'N'))return false;*b=f->row_index<f->rows;return true;}
static bool current(void*ctx,MarvelSourceInputEnumerableEnumerator*e,const MarvelSourceDirectionInputData**r){F*f=ctx;assert(e==&enumerators[f->passes-1]&&f->row_index<f->rows);if(!visit(f,'R'))return false;*r=&rows[f->row_index++];return true;}
static bool dispose(void*ctx,MarvelSourceInputEnumerableEnumerator*e){F*f=ctx;assert(e==&enumerators[f->passes-1]);return visit(f,'X');}
static bool source(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*s){F*f=ctx;assert(r==&rows[r->n]);if(!visit(f,'S'))return false;*s=f->source[r->n];return true;}
static bool group(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*g){F*f=ctx;assert(r==&rows[r->n]);if(!visit(f,'G'))return false;*g=f->groups[r->n];return true;}
static bool raw_id(void*ctx,const MarvelSourceDirectionInputData*r,int32_t*i){F*f=ctx;assert(r==&rows[r->n]);if(!visit(f,'I'))return false;*i=f->ids[r->n];return true;}
static bool swap(void*ctx,const MarvelSourceDirectionInputData*r,bool*b){F*f=ctx;assert(r==&rows[r->n]);if(!visit(f,'W'))return false;*b=false;return true;}
static bool input_manager(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;if(!visit(f,'M'))return false;*m=&manager;return true;}
static bool type(void*ctx,const MarvelSourceScalarController*c,int32_t*t){F*f=ctx;assert(c==&ctl&&f->type_reads<3);if(!visit(f,'T'))return false;*t=f->types[f->type_reads++];return true;}
static bool button_type(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==&manager&&(t==0||t==6||t==4));if(!visit(f,'K'))return false;*b=7;return true;}
static bool action_mgr(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!visit(f,'Y'))return false;*m=&action_manager;return true;}
static bool read_id(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&id);if(!visit(f,'D'))return false;*a=f->no_action?0:&act;return true;}
static bool custom(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&act);if(!visit(f,'U'))return false;*p=&array;return true;}
static bool at(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t b,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&array&&b==7);if(!visit(f,'L'))return false;*p=&list;return true;}
static bool count(void*ctx,const MarvelSourceDirectionInputs*l,int32_t*c){F*f=ctx;assert(l==&list);if(!visit(f,'Q'))return false;*c=3;return true;}
static bool project(void*ctx,const MarvelSourceDirectionInputs*l,const MarvelSourceInputEnumerable**p){F*f=ctx;assert(l==&list);if(!visit(f,'P'))return false;*p=&inputs;return true;}
static bool get_empty(void*ctx,const MarvelSourceInputEnumerable**p){F*f=ctx;if(!visit(f,'E'))return false;*p=&empty;return true;}
static bool get_handle(void*ctx,const MarvelSourceScalarController*c,uint64_t*h){F*f=ctx;assert(c==&ctl);if(!visit(f,'H'))return false;*h=UINT64_C(42);return true;}
/* Abstract original qualified provider result only, no platform/device query. */
static bool external(void*ctx,const MarvelSourceScalarId*i,int32_t t,uint64_t h,int32_t*style,MarvelSourcePromptButtonList*l,bool*b){F*f=ctx;assert(i==&id&&t==4&&h==42&&*style==0&&l==&output);if(!visit(f,'Z'))return false;*b=false;return true;}
static unsigned checks;
static void run(F f,bool action_route,int32_t input_type,const char*trace,bool ok,bool found,int style,unsigned adds){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_controller_type=type;s.read_id_action=read_id;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_manager_singleton=input_manager;owner.get_input_handle=get_handle;
    MarvelSourceActionInputBindingsOps b={&owner,button_type,custom,at,count,0,0,0,0};
    MarvelSourceInputManagerActionInputsOps m={&b,get_empty,project};
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputIdBindingOps binding={0};binding.lookup=&lookup;binding.get_action_manager_singleton=action_mgr;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;edge.get_input_source=source;edge.get_input_id=raw_id;edge.get_combo_group=group;
    MarvelSourceInputButtonMappingOps map={&b,&edge,0,swap};
    MarvelSourceControllerPromptButtonsOps ops={&m,&binding,&map,clear,add,begin,next,current,dispose,f.null_provider?0:external};
    bool result=!found;int32_t got_style=99;
    bool got=action_route?marvel_source_controller_default_buttons_for_action(&ops,f.no_controller?0:&ctl,f.no_id?0:&id,&got_style,&output,&result):
        marvel_source_controller_default_buttons_for_inputs(&ops,input_type,&inputs,&got_style,&output,&result);
    assert(got==ok&&!strcmp(trace,f.trace)&&result==(ok?found:!found)&&got_style==style&&f.adds==adds);
    if(ok&&adds==1) assert(f.added[0]==f.ids[input_type==6?0:1]);
    if(ok&&adds==2) assert(f.added[0]==f.ids[0]&&f.added[1]==f.ids[1]);
    ++checks;
}
int main(void){
    F f={0};f.rows=3;f.source[0]=3;f.source[1]=1;f.source[2]=0;f.ids[0]=55;f.ids[1]=7;f.ids[2]=4;
    f.groups[0]=-1;f.groups[1]=-1;f.groups[2]=4;
    run(f,false,0,"CBNRSSNRSMKXGIWA",true,true,7,1);
    run(f,false,6,"CBNRSSMKXGIWA",true,true,7,1);
    run(f,false,8,"CBNRNRNRNX",true,false,0,0);
    f.groups[0]=2;f.groups[1]=2;run(f,false,0,"CBNRSSNRSMKXGBNRGGIWANRGGIWANRGGNX",true,true,7,2);
    /* Source list mutation remains after failure; enumerator finally still visited. */
    f.fail=9;run(f,false,0,"CBNRSSNRSX",false,false,0,0);
    f.fail=28;run(f,false,0,"CBNRSSNRSMKXGBNRGGIWANRGGIWAX",false,false,7,1);f.fail=0;
    f.groups[0]=-1;f.groups[1]=-1;f.types[0]=0;f.types[1]=4;f.types[2]=0;
    run(f,true,0,"CTYDTMKULQPTCBNRSSNRSMKXGIWA",true,true,7,1);
    f.no_action=true;run(f,true,0,"CTYDE",true,false,0,0);f.no_action=false;
    f.no_id=true;run(f,true,0,"C",true,false,0,0);f.no_id=false;
    f.no_controller=true;run(f,true,0,"C",true,false,0,0);f.no_controller=false;
    f.types[0]=13;f.types[1]=4;run(f,true,0,"CTTHZ",true,false,0,0);
    f.null_provider=true;run(f,true,0,"CTTH",false,false,0,0);
    /* Representative failure branch: chosen style write happens before disposal. */
    f.fail=12;run(f,false,0,"CBNRSSNRSMKX",false,false,7,0);f.fail=0;
    printf("PASS %u representative original frontend prompt-button checks\n",checks);
}
