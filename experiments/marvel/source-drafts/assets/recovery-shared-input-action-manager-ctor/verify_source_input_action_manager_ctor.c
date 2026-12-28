#include "marvel_source_input_action_manager_ctor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceDirectionContextManager{int n;};
static const MarvelSourceInputActionManager managers[]={{0},{1}};
static const MarvelSourceInputActionSetList list={1};
static const MarvelSourceDirectionContextManager context={1};
typedef struct F{
    unsigned calls,fail;
    bool null_list,null_context,context_serializing,private_serializing,set_value;
    const MarvelSourceInputActionSetList *stored;
    const MarvelSourceInputActionManager *singleton;
    char trace[12];
}F;
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool construct(void*ctx,const MarvelSourceInputActionSetList**l){F*f=ctx;if(!v(f,'N'))return false;*l=f->null_list?0:&list;return true;}
static bool store(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList*l){F*f=ctx;assert(m==&managers[0]&&l==&list&&f->singleton==&managers[1]);if(!v(f,'L'))return false;f->stored=l;return true;}
static bool object(void*ctx,const MarvelSourceInputActionManager*m){F*f=ctx;assert(m==&managers[0]&&f->stored==&list&&f->singleton==&managers[1]);return v(f,'O');}
static bool publish(void*ctx,const MarvelSourceInputActionManager*m){F*f=ctx;assert(m==&managers[0]&&f->stored==&list);if(!v(f,'S'))return false;f->singleton=m;return true;}
static bool get_singleton(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'G'))return false;*m=f->singleton;return true;}
static bool get_context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;if(!v(f,'C'))return false;*c=f->null_context?0:&context;return true;}
static bool context_serial(void*ctx,const MarvelSourceDirectionContextManager*c,bool*b){F*f=ctx;assert(c==&context);if(!v(f,'T'))return false;*b=f->context_serializing;return true;}
static bool private_serial(void*ctx,const MarvelSourceInputActionManager*m,bool*b){F*f=ctx;assert(m==&managers[0]);if(!v(f,'P'))return false;*b=f->private_serializing;return true;}
static bool set_serial(void*ctx,const MarvelSourceInputActionManager*m,bool b){F*f=ctx;assert(m==&managers[0]&&b==f->set_value);if(!v(f,'W'))return false;f->private_serializing=b;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,bool result,bool list_stored,bool published,bool expected_private){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceInputActionManagerCtorOps ops={&o,construct,store,object,publish,get_singleton,get_context,context_serial,private_serial,set_serial};
    if(route==0)f.singleton=&managers[1];
    const MarvelSourceInputActionManager *initial=f.singleton,*out=&managers[1];bool flag=!result;
    bool got=route==0?marvel_source_input_action_manager_ctor(&ops,&managers[0]):
        route==1?marvel_source_input_action_manager_get_singleton(&ops,&out):
        route==2?marvel_source_input_action_manager_get_serializing(&ops,&managers[0],&flag):
        marvel_source_input_action_manager_set_serializing(&ops,&managers[0],f.set_value);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.stored==(list_stored?&list:0)&&
        f.singleton==(published?&managers[0]:initial)&&f.private_serializing==expected_private);
    assert(out==(route==1&&ok?initial:&managers[1])&&flag==(route==2&&ok?result:!result));++checks;
}
int main(void){
    F f={0};run(f,0,"NLOS",true,false,true,true,false);
    f.fail=1;run(f,0,"N",false,false,false,false,false);f.fail=2;run(f,0,"NL",false,false,false,false,false);
    f.fail=3;run(f,0,"NLO",false,false,true,false,false);f.fail=4;run(f,0,"NLOS",false,false,true,false,false);
    f.fail=0;f.null_list=true;run(f,0,"N",false,false,false,false,false);f.null_list=false;
    run(f,1,"G",true,false,false,false,false);f.singleton=&managers[0];run(f,1,"G",true,false,false,false,false);
    run(f,2,"CTP",true,false,false,false,false);f.private_serializing=true;run(f,2,"CTP",true,true,false,false,true);
    f.context_serializing=true;f.private_serializing=false;run(f,2,"CT",true,true,false,false,false);
    f.null_context=true;run(f,2,"C",false,false,false,false,false);f.null_context=false;
    f.fail=2;run(f,2,"CT",false,false,false,false,false);f.fail=0;f.context_serializing=false;
    f.set_value=true;run(f,3,"W",true,false,false,false,true);f.fail=1;run(f,3,"W",false,false,false,false,false);
    printf("PASS %u representative original manager ctor/serializing checks\n",checks);
}
