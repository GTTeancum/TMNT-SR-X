#include "marvel_source_input_action_manager_load.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionSetCatalog{int n;};
struct MarvelSourceInputActionSetCatalogItems{int n;};
struct MarvelSourceInputActionSetCatalogItem{int n;};
struct MarvelSourceInputActionCatalogClosure{int n;};
struct MarvelSourceInputActionCatalogSelector{int n;};
struct MarvelSourceInputActionSelectedPaths{int n;};
struct MarvelSourceInputActionMaterializedPaths{int n;};
struct MarvelSourceInputActionPathEnumerable{int n;};
struct MarvelSourceInputActionPathEnumerator{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputActionSet{int n;};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceDirectionContextManager contexts[]={{0},{1}};
static const MarvelSourceInputSetName names[]={{0},{1}};
static const MarvelSourceInputActionSetCatalog catalog={1};
static const MarvelSourceInputActionSetCatalogItems items={1};
static const MarvelSourceInputActionSetCatalogItem item={1};
static const MarvelSourceInputActionCatalogClosure closure={1};
static const MarvelSourceInputActionCatalogSelector selectors[]={{0},{1}};
static const MarvelSourceInputActionSelectedPaths selected={1};
static const MarvelSourceInputActionMaterializedPaths materialized={1};
static const MarvelSourceInputActionPathEnumerable paths={1};
static MarvelSourceInputActionPathEnumerator en={1};
static const MarvelSourceInputActionSetList list={1};
static const MarvelSourceInputActionSet set={1};
typedef struct F{
    unsigned calls,fail,contexts,next,adds;
    bool serializing,null_catalog,null_items,null_path,null_closure,null_item;
    const MarvelSourceInputActionCatalogSelector *cached;
    const MarvelSourceInputSetName *materialized_path;
    const MarvelSourceInputActionCatalogLoadOps *ops;
    char trace[64];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;assert(f->contexts<2);if(!v(f,'M'))return false;*c=&contexts[f->contexts++];return true;}
/* Abstract source returned catalog only; no actual asset reading. */
static bool load_catalog(void*ctx,const MarvelSourceDirectionContextManager*c,const MarvelSourceInputSetName*p,bool global,bool shared,const MarvelSourceInputActionSetCatalog**r){F*f=ctx;assert(c==&contexts[0]&&p==&names[0]&&global&&!shared&&!f->serializing);if(!v(f,'L'))return false;*r=f->null_catalog?0:&catalog;return true;}
static bool get_items(void*ctx,const MarvelSourceInputActionSetCatalog*c,const MarvelSourceInputActionSetCatalogItems**i){F*f=ctx;assert(c==&catalog);if(!v(f,'I'))return false;*i=f->null_items?0:&items;return true;}
static bool cached(void*ctx,const MarvelSourceInputActionCatalogSelector**s){F*f=ctx;if(!v(f,'C'))return false;*s=f->cached;return true;}
static bool get_closure(void*ctx,const MarvelSourceInputActionCatalogClosure**c){F*f=ctx;if(!v(f,'H'))return false;*c=f->null_closure?0:&closure;return true;}
static bool make_selector(void*ctx,const MarvelSourceInputActionCatalogClosure*c,const MarvelSourceInputActionCatalogSelector**s){F*f=ctx;assert(c==(f->null_closure?0:&closure));if(!v(f,'D'))return false;*s=&selectors[1];return true;}
static bool store_cache(void*ctx,const MarvelSourceInputActionCatalogSelector*s){F*f=ctx;assert(!f->cached&&s==&selectors[1]);if(!v(f,'W'))return false;f->cached=s;return true;}
static bool get_path(void*ctx,const MarvelSourceInputActionSetCatalogItem*i,const MarvelSourceInputSetName**p){F*f=ctx;assert(i==&item&&!f->serializing);if(!v(f,'P'))return false;*p=f->null_path?0:&names[1];return true;}
static bool select_paths(void*ctx,const MarvelSourceInputActionSetCatalogItems*i,const MarvelSourceInputActionCatalogSelector*s,const MarvelSourceInputActionSelectedPaths**p){F*f=ctx;assert(s==f->cached&&i==(f->null_items?0:&items));if(!v(f,'S')||!i)return false;*p=&selected;return true;}
static bool to_list(void*ctx,const MarvelSourceInputActionSelectedPaths*s,const MarvelSourceInputActionMaterializedPaths**p){F*f=ctx;assert(s==&selected);if(!v(f,'T'))return false;
    if(!marvel_source_input_action_catalog_select_path(f->ops,f->null_item?0:&item,&f->materialized_path))return false;
    *p=&materialized;return true;}
static bool project(void*ctx,const MarvelSourceInputActionMaterializedPaths*p,const MarvelSourceInputActionPathEnumerable**e){F*f=ctx;assert(p==&materialized);if(!v(f,'Q'))return false;*e=&paths;return true;}
static bool serial(void*ctx,const MarvelSourceInputActionManager*m,bool b){F*f=ctx;assert(m==&manager);if(!v(f,b?'1':'0'))return false;f->serializing=b;return true;}
static bool begin(void*ctx,const MarvelSourceInputActionPathEnumerable*p,MarvelSourceInputActionPathEnumerator**e){F*f=ctx;assert(p==&paths&&f->serializing);if(!v(f,'B'))return false;*e=&en;return true;}
static bool next(void*ctx,MarvelSourceInputActionPathEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=f->next++==0;return true;}
static bool current(void*ctx,MarvelSourceInputActionPathEnumerator*e,const MarvelSourceInputSetName**p){F*f=ctx;assert(e==&en);if(!v(f,'R'))return false;*p=f->materialized_path;return true;}
static bool dot(void*ctx,const MarvelSourceInputSetName*p,int32_t*i){F*f=ctx;assert(p==&names[1]);if(!v(f,'E'))return false;*i=-1;return true;}
static bool load_set(void*ctx,const MarvelSourceDirectionContextManager*c,const MarvelSourceInputSetName*p,const MarvelSourceInputActionSet**s){F*f=ctx;assert(c==&contexts[1]&&p==&names[1]);if(!v(f,'A'))return false;*s=&set;return true;}
static bool get_list(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&manager);if(!v(f,'J'))return false;*l=&list;return true;}
static bool add(void*ctx,const MarvelSourceInputActionSetList*l,const MarvelSourceInputActionSet*s){F*f=ctx;assert(l==&list&&s==&set);if(!v(f,'+'))return false;++f->adds;return true;}
static bool dispose(void*ctx,MarvelSourceInputActionPathEnumerator*e){F*f=ctx;assert(e==&en);return v(f,'X');}
static unsigned checks;
static void run(F f,const char*trace,bool ok,bool serializing,unsigned adds,const MarvelSourceInputActionCatalogSelector*expected_cache){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&life;o.read_action_sets=get_list;MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&o;
    MarvelSourceInputManagerRegistrationOps r={0};r.lookup=&lookup;r.add_set=add;
    MarvelSourceInputActionManagerCtorOps m={0};m.owner=&o;m.get_context_manager=get_context;m.write_serializing_field=serial;
    MarvelSourceInputActionManagerLoadOps sets={&m,&r,begin,next,current,dispose,dot,0,load_set};
    MarvelSourceInputActionCatalogLoadOps ops={&sets,load_catalog,get_items,cached,get_closure,make_selector,store_cache,get_path,select_paths,to_list,project};
    f.ops=&ops;
    assert(marvel_source_input_action_manager_load_catalog(&ops,&manager,&names[0])==ok);
    assert(!strcmp(trace,f.trace)&&f.serializing==serializing&&f.adds==adds&&f.cached==expected_cache);++checks;
}
int main(void){
    F f={0};run(f,"MLICHDWSTPQ1BNRMEAJ+NX0",true,false,1,&selectors[1]);
    f.cached=&selectors[0];run(f,"MLICSTPQ1BNRMEAJ+NX0",true,false,1,&selectors[0]);
    f.null_catalog=true;run(f,"ML",false,false,0,&selectors[0]);f.null_catalog=false;
    f.null_item=true;run(f,"MLICST",false,false,0,&selectors[0]);f.null_item=false;
    f.cached=0;f.null_items=true;run(f,"MLICHDWS",false,false,0,&selectors[1]);f.null_items=false;
    f.null_closure=true;run(f,"MLICHDWSTPQ1BNRMEAJ+NX0",true,false,1,&selectors[1]);f.null_closure=false;
    f.null_path=true;run(f,"MLICHDWSTPQ1BNRMX",false,true,0,&selectors[1]);f.null_path=false;
    f.fail=7;run(f,"MLICHDW",false,false,0,0);
    f.fail=9;run(f,"MLICHDWST",false,false,0,&selectors[1]);
    f.fail=10;run(f,"MLICHDWSTP",false,false,0,&selectors[1]);f.fail=0;
    printf("PASS %u representative original catalog Load checks\n",checks);
}
