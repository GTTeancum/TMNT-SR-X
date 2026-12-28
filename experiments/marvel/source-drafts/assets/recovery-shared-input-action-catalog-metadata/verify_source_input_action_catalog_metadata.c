#include "marvel_source_input_action_catalog_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSetCatalog{int n;};
struct MarvelSourceInputActionSetCatalogItems{int n;};
struct MarvelSourceInputActionSetCatalogItem{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
static const MarvelSourceInputActionSetCatalog catalog={1};
static const MarvelSourceInputActionSetCatalogItems items={1};
static const MarvelSourceInputActionSetCatalogItem item={1};
static const MarvelSourceInputSetName path={1};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputActionSetList registry={1};
static const MarvelSourceInputActionCollection actions={1};
static const MarvelSourceInputDirectionCollection dirs={1};
typedef struct F{char trace[8];unsigned n,fail;bool null_return;const MarvelSourceInputActionSetCatalogItems *items;const MarvelSourceInputSetName *path;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool new_items(void*x,const MarvelSourceInputActionSetCatalogItems**out){F*f=x;if(!v(f,'N'))return false;*out=f->null_return?0:&items;return true;}
static bool get_items(void*x,const MarvelSourceInputActionSetCatalog*p,const MarvelSourceInputActionSetCatalogItems**out){F*f=x;assert(p==&catalog);if(!v(f,'I'))return false;*out=f->items;return true;}
static bool write_items(void*x,const MarvelSourceInputActionSetCatalog*p,const MarvelSourceInputActionSetCatalogItems*out){F*f=x;assert(p==&catalog);if(!v(f,'i'))return false;f->items=out;return true;}
static bool ctor(void*x,const MarvelSourceInputActionSetCatalog*p){F*f=x;assert(p==&catalog);return v(f,'O');}
static bool item_ctor(void*x,const MarvelSourceInputActionSetCatalogItem*p){F*f=x;assert(p==&item);return v(f,'o');}
static bool read_path(void*x,const MarvelSourceInputActionSetCatalogItem*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&item);if(!v(f,'P'))return false;*out=f->path;return true;}
static bool write_path(void*x,const MarvelSourceInputActionSetCatalogItem*p,const MarvelSourceInputSetName*out){F*f=x;assert(p==&item);if(!v(f,'p'))return false;f->path=out;return true;}
static bool reg(void*x,const MarvelSourceInputActionManager*p,const MarvelSourceInputActionSetList**out){F*f=x;assert(p==&manager);if(!v(f,'R'))return false;*out=f->null_return?0:&registry;return true;}
static bool name(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&set);if(!v(f,'S'))return false;*out=f->null_return?0:&path;return true;}
static bool get_actions(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputActionCollection**out){F*f=x;assert(p==&set);if(!v(f,'A'))return false;*out=f->null_return?0:&actions;return true;}
static bool get_dirs(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputDirectionCollection**out){F*f=x;assert(p==&set);if(!v(f,'D'))return false;*out=f->null_return?0:&dirs;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,bool null_in,const MarvelSourceInputActionSetCatalogItems *final_items,const MarvelSourceInputSetName *final_path){
    F old=f;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.read_action_sets=reg;o.get_actions=get_actions;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&o;q.get_set_name=name;q.get_directions=get_dirs;
    MarvelSourceInputManagerRegistrationOps r={0};r.lookup=&q;
    MarvelSourceInputActionManagerCtorOps c={0};c.owner=&o;
    MarvelSourceInputActionManagerLoadOps load={0};load.manager=&c;load.registry=&r;
    MarvelSourceInputActionCatalogLoadOps cl={0};cl.sets=&load;cl.get_catalog_items=get_items;cl.get_item_path=read_path;
    MarvelSourceInputActionCatalogMetadataOps m={&cl,new_items,write_items,ctor,write_path,item_ctor};
    const MarvelSourceInputActionSetCatalogItems *it=&items;
    const MarvelSourceInputSetName *p=&path;
    const MarvelSourceInputActionSetList *ls=&registry;
    const MarvelSourceInputActionCollection *a=&actions;
    const MarvelSourceInputDirectionCollection *d=&dirs;
    bool ok=route==0?marvel_source_input_catalog_ctor(&m,&catalog):
        route==1?marvel_source_input_catalog_get_items(&m,&catalog,&it):
        route==2?marvel_source_input_catalog_set_items(&m,&catalog,null_in?0:&items):
        route==3?marvel_source_input_catalog_item_ctor(&m,&item):
        route==4?marvel_source_input_catalog_item_ctor_path(&m,&item,null_in?0:&path):
        route==5?marvel_source_input_catalog_item_get_path(&m,&item,&p):
        route==6?marvel_source_input_catalog_item_set_path(&m,&item,null_in?0:&path):
        route==7?marvel_source_input_action_manager_get_action_sets(&m,&manager,&ls):
        route==8?marvel_source_input_action_set_get_name(&m,&set,&p):
        route==9?marvel_source_input_action_set_get_actions(&m,&set,&a):
        marvel_source_input_action_set_get_directions(&m,&set,&d);
    assert(ok==expected&&!strcmp(trace,f.trace)&&f.items==final_items&&f.path==final_path);
    assert(it==(ok&&route==1?old.items:&items));
    assert(p==(ok&&route==5?old.path:ok&&route==8&&old.null_return?0:&path));
    assert(ls==(ok&&route==7&&old.null_return?0:&registry));
    assert(a==(ok&&route==9&&old.null_return?0:&actions));
    assert(d==(ok&&route==10&&old.null_return?0:&dirs));++checks;
}
int main(void){
    F f={0};run(f,0,"NiO",true,false,&items,0);
    f.fail=3;run(f,0,"NiO",false,false,&items,0);
    f.fail=0;f.null_return=true;run(f,0,"N",false,false,0,0);f.null_return=false;
    run(f,1,"I",true,false,0,0);run(f,2,"i",true,false,&items,0);
    f.items=&items;run(f,2,"i",true,true,0,0);
    run(f,3,"o",true,false,&items,0);run(f,4,"op",true,false,&items,&path);
    f.path=&path;run(f,4,"op",true,true,&items,0);run(f,5,"P",true,false,&items,&path);run(f,6,"p",true,true,&items,0);
    f.fail=1;run(f,4,"o",false,true,&items,&path);f.fail=0;
    run(f,7,"R",true,false,&items,&path);run(f,8,"S",true,false,&items,&path);run(f,9,"A",true,false,&items,&path);run(f,10,"D",true,false,&items,&path);
    f.null_return=true;run(f,7,"R",true,false,&items,&path);run(f,8,"S",true,false,&items,&path);run(f,9,"A",true,false,&items,&path);run(f,10,"D",true,false,&items,&path);
    printf("PASS %u original catalog/registry metadata checks\n",checks);
}
