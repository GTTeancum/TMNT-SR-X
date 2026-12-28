#include "marvel_source_input_action_id_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarId{int n;};
struct MarvelSourceInputActionSetHandleValue{int n;};
struct MarvelSourceScalarRepeatMap{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
static const MarvelSourceScalarId id={1};
static const MarvelSourceInputActionSetHandleValue handle={1};
static MarvelSourceScalarRepeatMap map={1};
static const MarvelSourceInputSetName names[]={{0},{1}};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSetList list={1};
static MarvelSourceInputSetEnumerator en={1};
typedef struct F{
    unsigned calls,fail,action_writes,set_writes;
    bool null_handle,missing_tail,handle_written,map_written,tail_called;
    const MarvelSourceInputSetName *name;
    char trace[80];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool convert(void*ctx,uint64_t n,const MarvelSourceInputActionSetHandleValue**h){F*f=ctx;assert(n==0);if(!v(f,'H'))return false;*h=f->null_handle?0:&handle;return true;}
static bool write_handle(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSetHandleValue*h){F*f=ctx;assert(i==&id&&h==&handle);if(!v(f,'P'))return false;f->handle_written=true;return true;}
static bool construct_map(void*ctx,MarvelSourceScalarRepeatMap**m){F*f=ctx;assert(f->handle_written);if(!v(f,'n'))return false;*m=&map;return true;}
static bool write_map(void*ctx,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=ctx;assert(i==&id&&m==&map&&f->handle_written);if(!v(f,'m'))return false;f->map_written=true;return true;}
static bool object(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->map_written);return v(f,'o');}
static bool default_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputDefaultStringBody*b){F*f=ctx;assert(i==&id);if(!v(f,'d'))return false;*b=MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING;return true;}
static bool empty(void*ctx,const MarvelSourceInputSetName**n){F*f=ctx;if(!v(f,'Z'))return false;*n=&names[0];return true;}
static bool set_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*b){F*f=ctx;assert(i==&id&&f->map_written);if(!v(f,'V'))return false;*b=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return true;}
static bool write_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=ctx;assert(i==&id);if(!v(f,'W'))return false;f->name=n;return true;}
static bool read_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**n){F*f=ctx;assert(i==&id);if(!v(f,'G'))return false;*n=f->name;return true;}
static bool raise(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*b){F*f=ctx;assert(i==&id);if(!v(f,"IEP"[p]))return false;*b=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&manager;return true;}
static bool cast(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id);return v(f,'K');}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&manager);if(!v(f,'L'))return false;*l=&list;return true;}
static bool begin(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**e){F*f=ctx;assert(l==&list);if(!v(f,'B'))return false;*e=&en;return true;}
static bool next(void*ctx,MarvelSourceInputSetEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=false;return true;}
static bool dispose(void*ctx,MarvelSourceInputSetEnumerator*e){F*f=ctx;assert(e==&en);return v(f,'X');}
static bool write_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=ctx;assert(i==&id&&!a);if(!v(f,'A'))return false;++f->action_writes;return true;}
static bool read_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&id);if(!v(f,'J'))return false;*a=0;return true;}
static bool write_set(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=ctx;assert(i==&id&&!s);if(!v(f,'S'))return false;++f->set_writes;return true;}
/* Qualified abstract source tail completion only; no actual platform. */
static bool tail(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->map_written&&f->action_writes==f->set_writes&&f->set_writes>0);if(!v(f,'T'))return false;f->tail_called=true;return true;}
static unsigned checks;
static void run(F f,bool named,const MarvelSourceInputSetName*n,const char*trace,bool ok,bool hw,bool mw,unsigned binds,bool called){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin;owner.move_next_set=next;owner.dispose_sets=dispose;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_name;
    MarvelSourceInputIdBindingOps binding={&lookup,write_name,raise,empty,set_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps base={&binding,construct_map,write_map,object,default_body};
    MarvelSourceInputActionIdCtorOps ops={&base,convert,write_handle,f.missing_tail?0:tail};
    bool got=named?marvel_source_input_action_id_ctor_string(&ops,&id,n):marvel_source_input_action_id_ctor(&ops,&id);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.handle_written==hw&&f.map_written==mw&&f.action_writes==binds&&f.set_writes==binds&&f.tail_called==called);++checks;
}
int main(void){
    const char*base="VWIGEMKGLBNXAMJLBNXSPIG";
    char noarg[80]="HPnmodZ";strcat(noarg,base);
    char named[80]="HPnmo";strcat(named,base);strcat(named,"T");
    F f={0};run(f,false,0,noarg,true,true,true,1,false);
    f.missing_tail=true;run(f,false,0,noarg,true,true,true,1,false);
    f.missing_tail=false;run(f,true,&names[1],named,true,true,true,1,true);
    char nested[80]="HPnmoVWIGZ";strcat(nested,base);strcat(nested,base+4);strcat(nested,"T");
    run(f,true,0,nested,true,true,true,2,true);
    char prefix[80];strcpy(prefix,named);prefix[strlen(prefix)-1]=0;
    f.missing_tail=true;run(f,true,&names[1],prefix,false,true,true,1,false);f.missing_tail=false;
    f.fail=(unsigned)strlen(named);run(f,true,&names[1],named,false,true,true,1,false);
    f.fail=1;run(f,false,0,"H",false,false,false,0,false);f.fail=2;run(f,false,0,"HP",false,false,false,0,false);
    f.fail=3;run(f,false,0,"HPn",false,true,false,0,false);f.fail=5;run(f,false,0,"HPnmo",false,true,true,0,false);
    f.fail=0;f.null_handle=true;run(f,false,0,"H",false,false,false,0,false);
    printf("PASS %u representative original InputActionID derived constructor checks\n",checks);
}
