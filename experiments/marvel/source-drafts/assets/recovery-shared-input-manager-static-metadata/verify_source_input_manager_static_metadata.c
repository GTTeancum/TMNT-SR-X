#include "marvel_source_input_manager_static_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionNameModifierMap{int n;};
struct MarvelSourceInputManager{int n;};
static const MarvelSourceInputActionNameModifierMap map={1},previous={2};
static const MarvelSourceInputManager manager={1};
typedef struct F{unsigned n,fail;bool null_ctor,null_manager;int32_t fixed;char trace[8];const MarvelSourceInputActionNameModifierMap *retained;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool read(void*x,const MarvelSourceInputActionNameModifierMap**out){F*f=x;if(!visit(f,'G'))return false;*out=f->retained;return true;}
static bool write(void*x,const MarvelSourceInputActionNameModifierMap*m){F*f=x;if(!visit(f,'S'))return false;f->retained=m;return true;}
static bool ctor(void*x,const MarvelSourceInputActionNameModifierMap**out){F*f=x;if(!visit(f,'N'))return false;*out=f->null_ctor?0:&map;return true;}
static bool field(void*x,int32_t n){F*f=x;assert(n==0);if(!visit(f,'T'))return false;f->fixed=n;return true;}
static bool singleton(void*x,const MarvelSourceInputManager**out){F*f=x;if(!visit(f,'M'))return false;*out=f->null_manager?0:&manager;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,const MarvelSourceInputActionNameModifierMap *retained,int32_t fixed,bool null_write){
    F old=f;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=singleton;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&o;
    MarvelSourceInputIdBindingOps b={0};b.lookup=&lookup;
    MarvelSourceScalarLogicalHandleUpdateOps u={0};u.binding=&b;u.read_modifier_map=read;
    MarvelSourceInputManagerStaticMetadataOps m={&o,&u,field,ctor,write};
    const MarvelSourceInputActionNameModifierMap *out=&previous;
    const MarvelSourceInputManager *actual=&manager;
    bool ok=route==0?marvel_source_input_manager_static_ctor(&m):
        route==1?marvel_source_input_manager_get_action_name_modifiers(&m,&out):
        route==2?marvel_source_input_manager_set_action_name_modifiers(&m,null_write?0:&map):
                 marvel_source_input_manager_base_get_singleton(&m,&actual);
    assert(ok==expected&&!strcmp(trace,f.trace)&&f.retained==retained&&f.fixed==fixed);
    assert(out==(ok&&route==1?old.retained:&previous));
    assert(actual==(ok&&route==3&&old.null_manager?0:&manager));
    ++checks;
}
int main(void){
    F f={0};f.fixed=7;f.retained=&previous;
    run(f,0,"TNS",true,&map,0,false);
    f.fail=1;run(f,0,"T",false,&previous,7,false);
    f.fail=2;run(f,0,"TN",false,&previous,0,false);
    f.fail=3;run(f,0,"TNS",false,&previous,0,false);
    f.fail=0;f.null_ctor=true;run(f,0,"TN",false,&previous,0,false);f.null_ctor=false;
    run(f,1,"G",true,&previous,7,false);run(f,2,"S",true,&map,7,false);
    run(f,2,"S",true,0,7,true);f.retained=0;run(f,1,"G",true,0,7,false);
    run(f,3,"M",true,0,7,false);f.null_manager=true;run(f,3,"M",true,0,7,false);
    f.fail=1;run(f,3,"M",false,0,7,false);run(f,1,"G",false,0,7,false);
    printf("PASS %u original input-manager static metadata checks\n",checks);
}
