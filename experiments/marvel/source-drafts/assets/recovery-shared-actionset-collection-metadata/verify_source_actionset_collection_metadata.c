#include "marvel_source_actionset_collection_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceActionSetScalarObservable{int n;};
struct MarvelSourceActionSetDirectionObservable{int n;};
struct MarvelSourceActionSetScalarList{int n;};
struct MarvelSourceActionSetDirectionList{int n;};
struct MarvelSourceInputActionChangedArgs{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceActionSetChangedHandler{int n;};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputActionCollection ac={1};
static const MarvelSourceInputDirectionCollection dc={1};
static const MarvelSourceActionSetScalarObservable ao={1};
static const MarvelSourceActionSetDirectionObservable od={1};
static const MarvelSourceActionSetScalarList al={1};
static const MarvelSourceActionSetDirectionList dl={1};
static const MarvelSourceInputActionChangedArgs in={1},created={2};
static const MarvelSourceInputSetName name={1};
static const MarvelSourceActionSetChangedHandler h={1};
typedef struct F{char trace[16];unsigned n,fail;bool null_wrapper,null_view,null_handler,null_name;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool actions(void*x,const MarvelSourceInputActionSet*a,const MarvelSourceInputActionCollection**r){F*f=x;assert(a==&set);if(!v(f,'A'))return false;*r=f->null_wrapper?0:&ac;return true;}
static bool dirs(void*x,const MarvelSourceInputActionSet*a,const MarvelSourceInputDirectionCollection**r){F*f=x;assert(a==&set);if(!v(f,'D'))return false;*r=f->null_wrapper?0:&dc;return true;}
static bool aobs(void*x,const MarvelSourceInputActionCollection*a,const MarvelSourceActionSetScalarObservable**r){F*f=x;assert(a==&ac);if(!v(f,'O'))return false;*r=f->null_view?0:&ao;return true;}
static bool dobs(void*x,const MarvelSourceInputDirectionCollection*a,const MarvelSourceActionSetDirectionObservable**r){F*f=x;assert(a==&dc);if(!v(f,'o'))return false;*r=f->null_view?0:&od;return true;}
static bool alist(void*x,const MarvelSourceInputActionCollection*a,const MarvelSourceActionSetScalarList**r){F*f=x;assert(a==&ac);if(!v(f,'L'))return false;*r=f->null_view?0:&al;return true;}
static bool dlist(void*x,const MarvelSourceInputDirectionCollection*a,const MarvelSourceActionSetDirectionList**r){F*f=x;assert(a==&dc);if(!v(f,'l'))return false;*r=f->null_view?0:&dl;return true;}
static bool property(void*x,const MarvelSourceInputActionChangedArgs*a,const MarvelSourceInputSetName**r){F*f=x;assert(a==&in);if(!v(f,'P'))return false;*r=f->null_name?0:&name;return true;}
static bool handler(void*x,const MarvelSourceInputActionSet*a,const MarvelSourceActionSetChangedHandler**r){F*f=x;assert(a==&set);if(!v(f,'H'))return false;*r=f->null_handler?0:&h;return true;}
static bool args(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputActionChangedArgs**r){F*f=x;assert(p==(f->null_name?0:&name));if(!v(f,'N'))return false;*r=&created;return true;}
static bool invoke(void*x,const MarvelSourceActionSetChangedHandler*b,const MarvelSourceInputActionSet*a,const MarvelSourceInputActionChangedArgs*c){F*f=x;assert(b==&h&&a==&set&&c==&created);return v(f,'I');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_actions=actions;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&o;q.get_directions=dirs;
    MarvelSourceActionSetMembershipOps m={0};m.lookup=&q;
    MarvelSourceActionSetCtorOps c={0};c.membership=&m;c.get_actions_observable=aobs;c.get_directions_observable=dobs;
    MarvelSourceActionSetCollectionMetadataOps z={&c,alist,dlist,property,handler,args,invoke};
    const MarvelSourceActionSetScalarObservable *r0=&ao;
    const MarvelSourceActionSetScalarList *r1=&al;
    const MarvelSourceActionSetDirectionObservable *r2=&od;
    const MarvelSourceActionSetDirectionList *r3=&dl;
    bool ok=route==0?marvel_source_action_set_get_editor_actions(&z,&set,&r0):
        route==1?marvel_source_action_set_get_json_actions(&z,&set,&r1):
        route==2?marvel_source_action_set_get_editor_directions(&z,&set,&r2):
        route==3?marvel_source_action_set_get_json_directions(&z,&set,&r3):
        route==4?marvel_source_action_set_notify_property(&z,&set,f.null_name?0:&name):
        marvel_source_action_set_forward_property_changed(&z,&set,&in);
    assert(ok==expected&&!strcmp(f.trace,trace));
    assert(r0==(expected&&route==0&&f.null_view?0:&ao));
    assert(r1==(expected&&route==1&&f.null_view?0:&al));
    assert(r2==(expected&&route==2&&f.null_view?0:&od));
    assert(r3==(expected&&route==3&&f.null_view?0:&dl));++checks;
}
int main(void){
    F f={0};run(f,0,"AO",true);run(f,1,"AL",true);run(f,2,"Do",true);run(f,3,"Dl",true);
    f.null_view=true;run(f,1,"AL",true);run(f,2,"Do",true);
    f.null_wrapper=true;run(f,0,"A",false);run(f,3,"D",false);f.null_wrapper=false;
    f.fail=2;run(f,2,"Do",false);f.fail=0;
    run(f,4,"HNI",true);run(f,5,"PHNI",true);
    f.null_name=true;run(f,5,"PHNI",true);
    f.null_handler=true;run(f,4,"H",true);run(f,5,"PH",true);
    f.null_handler=false;f.fail=4;run(f,5,"PHNI",false);
    f.fail=1;run(f,5,"P",false);
    printf("PASS %u original ActionSet metadata/notification checks\n",checks);
}
