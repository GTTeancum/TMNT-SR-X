#include "marvel_source_scalar_id_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarId{int n;};
struct MarvelSourceScalarRepeatMap{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
static const MarvelSourceScalarId id={1};
static MarvelSourceScalarRepeatMap map={1};
static const MarvelSourceInputSetName names[]={{0},{1}};
static const MarvelSourceInputActionManager managers[]={{0},{1}};
static const MarvelSourceInputActionSetList list={1};
static MarvelSourceInputSetEnumerator en={1};
typedef struct F{
    unsigned calls,fail,manager_reads,map_writes,action_writes,set_writes;
    bool null_map,null_empty,bad_default;
    const MarvelSourceInputSetName *name;
    const MarvelSourceInputActionManager *manager;
    MarvelSourceScalarRepeatMap *stored;
    char trace[96];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool construct_map(void*ctx,MarvelSourceScalarRepeatMap**m){F*f=ctx;if(!v(f,'n'))return false;*m=f->null_map?0:&map;return true;}
static bool store_map(void*ctx,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=ctx;assert(i==&id&&m==&map);if(!v(f,'m'))return false;f->stored=m;++f->map_writes;return true;}
static bool object_ctor(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->stored==&map);return v(f,'o');}
static bool default_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputDefaultStringBody*b){F*f=ctx;assert(i==&id);if(!v(f,'d'))return false;*b=f->bad_default?0:MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING;return true;}
static bool empty(void*ctx,const MarvelSourceInputSetName**n){F*f=ctx;if(!v(f,'Z'))return false;*n=f->null_empty?0:&names[0];return true;}
static bool set_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*b){F*f=ctx;assert(i==&id&&f->stored==&map);if(!v(f,'V'))return false;*b=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return true;}
static bool write_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=ctx;assert(i==&id);if(!v(f,'W'))return false;f->name=n;return true;}
static bool read_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**n){F*f=ctx;assert(i==&id);if(!v(f,'G'))return false;*n=f->name;return true;}
static bool raise(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*b){F*f=ctx;assert(i==&id);if(!v(f,"IEP"[p]))return false;*b=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'M'))return false;f->manager=*m=&managers[f->manager_reads++%2];return true;}
static bool cast(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id);return v(f,'K');}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==f->manager);if(!v(f,'L'))return false;*l=&list;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**e){F*f=ctx;assert(l==&list);if(!v(f,'B'))return false;*e=&en;return true;}
static bool move_sets(void*ctx,MarvelSourceInputSetEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=false;return true;}
static bool dispose_sets(void*ctx,MarvelSourceInputSetEnumerator*e){F*f=ctx;assert(e==&en);return v(f,'X');}
static bool write_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=ctx;assert(i==&id&&!a);if(!v(f,'A'))return false;++f->action_writes;return true;}
static bool read_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&id);if(!v(f,'J'))return false;*a=0;return true;}
static bool write_set(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=ctx;assert(i==&id&&!s);if(!v(f,'S'))return false;++f->set_writes;return true;}
static unsigned checks;
static void run(F f,bool default_ctor,const MarvelSourceInputSetName*name,const char*trace,bool ok,unsigned map_writes,unsigned bindings,const MarvelSourceInputSetName*expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=move_sets;owner.dispose_sets=dispose_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_name;
    MarvelSourceInputIdBindingOps b={&lookup,write_name,raise,empty,set_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps c={&b,construct_map,store_map,object_ctor,default_body};
    bool got=default_ctor?marvel_source_scalar_id_base_ctor(&c,&id):marvel_source_scalar_id_base_ctor_string(&c,&id,name);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.map_writes==map_writes);
    assert(f.action_writes==bindings&&f.set_writes==bindings);
    if(ok)assert(f.name==expected);
    ++checks;
}
int main(void){
    const char *binding="VWIGEMKGLBNXAMJLBNXSPIG";
    char def[96]="nmodZ";strcat(def,binding);
    char str[96]="nmo";strcat(str,binding);
    F f={0};run(f,true,0,def,true,1,1,&names[0]);run(f,false,&names[1],str,true,1,1,&names[1]);
    char nested[96]="nmoVWIGZ";strcat(nested,binding);strcat(nested,binding+4);
    run(f,false,0,nested,true,1,2,&names[0]);
    f.fail=1;run(f,true,0,"n",false,0,0,0);f.fail=2;run(f,true,0,"nm",false,0,0,0);
    f.fail=3;run(f,true,0,"nmo",false,1,0,0);f.fail=4;run(f,true,0,"nmod",false,1,0,0);
    f.fail=5;run(f,true,0,"nmodZ",false,1,0,0);f.fail=6;run(f,true,0,"nmodZV",false,1,0,0);
    f.fail=0;f.null_map=true;run(f,true,0,"n",false,0,0,0);f.null_map=false;
    f.bad_default=true;run(f,true,0,"nmod",false,1,0,0);f.bad_default=false;
    f.null_empty=true;run(f,true,0,"nmodZ",false,1,0,0);f.null_empty=false;
    printf("PASS %u representative original scalar ID constructor checks\n",checks);
}
