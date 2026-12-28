#include "marvel_source_input_action_manager_load.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionPathEnumerable{int n;};
struct MarvelSourceInputActionPathEnumerator{int n;};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSetList lists[]={{0},{1}};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceDirectionContextManager contexts[]={{0},{1}};
static const MarvelSourceInputSetName paths[]={{0},{1}},shortened={2};
static const MarvelSourceInputActionPathEnumerable path_list={1};
static MarvelSourceInputActionPathEnumerator en={1};
typedef struct F{
    unsigned calls,fail,count,pos,adds;
    bool serializing,null_paths,null_context,null_path,null_resource,null_list;
    const MarvelSourceInputActionSet *resource;
    char trace[48];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool set_serial(void*ctx,const MarvelSourceInputActionManager*m,bool b){F*f=ctx;assert(m==&manager);if(!v(f,b?'S':'F'))return false;f->serializing=b;return true;}
static bool begin(void*ctx,const MarvelSourceInputActionPathEnumerable*p,MarvelSourceInputActionPathEnumerator**e){F*f=ctx;assert(p==&path_list&&f->serializing);if(!v(f,'B'))return false;*e=&en;return true;}
static bool next(void*ctx,MarvelSourceInputActionPathEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=f->pos<f->count;return true;}
static bool current(void*ctx,MarvelSourceInputActionPathEnumerator*e,const MarvelSourceInputSetName**p){F*f=ctx;assert(e==&en&&f->pos<f->count);if(!v(f,'C'))return false;*p=f->null_path?0:&paths[f->pos];++f->pos;return true;}
static bool context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;assert(f->pos>0);if(!v(f,'M'))return false;*c=f->null_context?0:&contexts[f->pos-1];return true;}
static bool dot(void*ctx,const MarvelSourceInputSetName*p,int32_t*i){F*f=ctx;assert(p==&paths[f->pos?f->pos-1:0]);if(!v(f,'D'))return false;*i=p==&paths[0]?4:-1;return true;}
static bool substring(void*ctx,const MarvelSourceInputSetName*p,int32_t start,int32_t len,const MarvelSourceInputSetName**r){F*f=ctx;assert(p==&paths[0]&&start==0&&len==4);if(!v(f,'T'))return false;*r=&shortened;return true;}
/* Abstract retained typed resource reference only: no file/path I/O. */
static bool typed_load(void*ctx,const MarvelSourceDirectionContextManager*c,const MarvelSourceInputSetName*p,const MarvelSourceInputActionSet**s){F*f=ctx;assert(c==&contexts[f->pos-1]&&p==(f->pos==1?&shortened:&paths[1]));if(!v(f,'L'))return false;f->resource=*s=f->null_resource?0:&sets[f->pos-1];return true;}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&manager&&f->pos>0);if(!v(f,'R'))return false;*l=f->null_list?0:&lists[f->pos-1];return true;}
static bool add(void*ctx,const MarvelSourceInputActionSetList*l,const MarvelSourceInputActionSet*s){F*f=ctx;assert(l==&lists[f->pos-1]&&s==f->resource);if(!v(f,'A'))return false;++f->adds;return true;}
static bool dispose(void*ctx,MarvelSourceInputActionPathEnumerator*e){F*f=ctx;assert(e==&en&&f->serializing);return v(f,'X');}
static unsigned checks;
static void run(F f,const char*trace,bool ok,bool serializing,unsigned adds){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputManagerRegistrationOps registry={0};registry.lookup=&lookup;registry.add_set=add; /* no Find/Remove: original direct Add */
    MarvelSourceInputActionManagerCtorOps mgr={0};mgr.owner=&owner;mgr.get_context_manager=context;mgr.write_serializing_field=set_serial;
    MarvelSourceInputActionManagerLoadOps ops={&mgr,&registry,begin,next,current,dispose,dot,substring,typed_load};
    assert(marvel_source_input_action_manager_load_sets(&ops,&manager,f.null_paths?0:&path_list)==ok);
    assert(!strcmp(trace,f.trace)&&f.serializing==serializing&&f.adds==adds);++checks;
}
int main(void){
    F f={0};f.count=2;run(f,"SBNCMDTLRANCMDLRANXF",true,false,2);
    f.null_resource=true;run(f,"SBNCMDTLRANCMDLRANXF",true,false,2);f.null_resource=false;
    f.count=0;run(f,"SBNXF",true,false,0);f.count=2;
    f.null_paths=true;run(f,"S",false,true,0);f.null_paths=false;
    f.null_context=true;run(f,"SBNCMDTX",false,true,0);f.null_context=false;
    f.null_path=true;run(f,"SBNCMX",false,true,0);f.null_path=false;
    f.null_list=true;run(f,"SBNCMDTLRX",false,true,0);f.null_list=false;
    f.fail=1;run(f,"S",false,false,0);f.fail=2;run(f,"SB",false,true,0);
    f.fail=8;run(f,"SBNCMDTLX",false,true,0);
    f.fail=15;run(f,"SBNCMDTLRANCMDLX",false,true,1);
    f.fail=19;run(f,"SBNCMDTLRANCMDLRANX",false,true,2);
    f.fail=20;run(f,"SBNCMDTLRANCMDLRANXF",false,true,2);
    printf("PASS %u representative original LoadActionSets flow checks\n",checks);
}
