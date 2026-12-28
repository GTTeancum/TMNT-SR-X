#include "marvel_source_direction_id_generic_binding.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract already-reserved receiver and source identity contracts only.
 * No actual allocation/constructor execution, platform state or game input. */
struct MarvelSourceDirectionId{unsigned id;};
struct MarvelSourceDirectionAction{unsigned id;};
struct MarvelSourceInputSetName{unsigned id;};
struct MarvelSourceInputActionManager{unsigned id;};
struct MarvelSourceInputActionSet{unsigned id;};
struct MarvelSourceInputActionSetList{unsigned id;};
struct MarvelSourceInputSetEnumerator{unsigned id;};
struct MarvelSourceInputDirectionCollection{unsigned id;};
struct MarvelSourceInputDirectionEnumerator{unsigned id;};
static const MarvelSourceDirectionId id={1};
static const MarvelSourceDirectionAction actions[]={{0},{1},{2}};
static const MarvelSourceInputSetName names[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionManager manager={4};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputActionSetList list={5};
static MarvelSourceInputSetEnumerator set_enum={6};
static const MarvelSourceInputDirectionCollection collections[]={{0},{1}};
static MarvelSourceInputDirectionEnumerator direction_enums[]={{0},{1}};

typedef struct Fixture {
    const MarvelSourceInputSetName *name,*direction_names[2];
    const MarvelSourceDirectionAction *action;
    MarvelSourceInputRaiseBody raise_body;
    MarvelSourceInputSetIdBody set_id_body;
    MarvelSourceInputDefaultStringBody default_body;
    bool null_empty,null_manager;
    unsigned calls,fail_at,set_next,active,direction_next,ctor_calls,name_writes,action_writes,set_disposes,direction_disposes;
    char trace[128]; unsigned zeros,prev,curr; bool deadzone,published,bad_owner; unsigned retired; const MarvelSourceInputSetName *lower; int32_t source;
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool object_ctor(void*ctx,const MarvelSourceDirectionId*i){Fixture*f=ctx;assert(i==&id);if(!visit(f,'O'))return false;++f->ctor_calls;return true;}
static bool write_name(void*ctx,const MarvelSourceDirectionId*i,const MarvelSourceInputSetName*n){Fixture*f=ctx;assert(i==&id);if(!visit(f,'W'))return false;f->name=n;++f->name_writes;return true;}
static bool read_name(void*ctx,const MarvelSourceDirectionId*i,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'G'))return false;*out=f->name;return true;}
static bool raise_body(void*ctx,const MarvelSourceDirectionId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){Fixture*f=ctx;assert(i==&id&&(p==MARVEL_SOURCE_INPUT_PROPERTY_ID||p==MARVEL_SOURCE_INPUT_PROPERTY_IS_EMPTY));if(!visit(f,p==MARVEL_SOURCE_INPUT_PROPERTY_ID?'I':'E'))return false;*out=f->raise_body;return true;}
static bool empty_name(void*ctx,const MarvelSourceInputSetName**out){Fixture*f=ctx;if(!visit(f,'Z'))return false;*out=f->null_empty?0:&names[0];return true;}
static bool set_id_body(void*ctx,const MarvelSourceDirectionId*i,MarvelSourceInputSetIdBody*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'V'))return false;*out=f->set_id_body;return true;}
static bool default_body(void*ctx,const MarvelSourceDirectionId*i,MarvelSourceInputDefaultStringBody*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'D'))return false;*out=f->default_body;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**out){Fixture*f=ctx;if(!visit(f,'M'))return false;*out=f->null_manager?0:&manager;return true;}
static bool write_action(void*ctx,const MarvelSourceDirectionId*i,const MarvelSourceDirectionAction*a){Fixture*f=ctx;assert(i==&id);if(!visit(f,'A'))return false;f->action=a;++f->action_writes;return true;}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'L'))return false;*out=&list;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){Fixture*f=ctx;assert(l==&list);if(!visit(f,'B'))return false;f->set_next=0;*out=&set_enum;return true;}
static bool move_set(void*ctx,MarvelSourceInputSetEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&set_enum);if(!visit(f,'N'))return false;*out=f->set_next<2;return true;}
static bool current_set(void*ctx,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**out){Fixture*f=ctx;assert(e==&set_enum&&f->set_next<2);if(!visit(f,'C'))return false;f->active=f->set_next++;*out=&sets[f->active];return true;}
static bool dispose_sets(void*ctx,MarvelSourceInputSetEnumerator*e){Fixture*f=ctx;assert(e==&set_enum);++f->set_disposes;return visit(f,'X');}
static bool get_directions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**out){Fixture*f=ctx;assert(s==&sets[f->active]);if(!visit(f,'d'))return false;*out=&collections[f->active];return true;}
struct MarvelSourceObservableCollectionType{int id;};
struct MarvelSourceObservableCollection{int id;};
struct MarvelSourceObservableList{int id;};
struct MarvelSourceObservableListInterfaceEnumerator{int id;};
static const MarvelSourceObservableCollectionType type={0};
static const MarvelSourceObservableCollection wrappers[]={{0},{1}};
static const MarvelSourceObservableList lists[]={{0},{1}};
static const MarvelSourceObservableListInterfaceEnumerator generic[]={{0},{1}};
static bool qualify(void*x,const MarvelSourceInputDirectionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**o){Fixture*f=x;assert(c==&collections[f->active]&&t==&type);if(!visit(f,'q'))return false;*o=&wrappers[f->active];return true;}
static bool read_list(void*x,const MarvelSourceObservableCollection*w,const MarvelSourceObservableList**o){Fixture*f=x;assert(w==&wrappers[f->active]);if(!visit(f,'g'))return false;*o=&lists[f->active];return true;}
static bool enum_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableListInterfaceEnumerator**o){Fixture*f=x;assert(l==&lists[f->active]);if(!visit(f,'e'))return false;*o=&generic[f->active];return true;}
static bool project(void*x,const MarvelSourceObservableListInterfaceEnumerator*e,const MarvelSourceObservableCollectionType*t,MarvelSourceInputDirectionEnumerator**o){Fixture*f=x;assert(e==&generic[f->active]&&t==&type);if(!visit(f,'f'))return false;f->direction_next=0;*o=&direction_enums[f->active];return true;}
static bool retire(void*x,const MarvelSourceObservableListInterfaceEnumerator*e){Fixture*f=x;assert(e==&generic[f->active]);++f->retired;return visit(f,'!');}
static bool move_direction(void*ctx,MarvelSourceInputDirectionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&direction_enums[f->active]);if(!visit(f,'m'))return false;*out=f->direction_next==0;return true;}
static bool current_direction(void*ctx,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**out){Fixture*f=ctx;assert(e==&direction_enums[f->active]&&!f->direction_next);if(!visit(f,'k'))return false;++f->direction_next;*out=&actions[f->active];return true;}
static bool dispose_directions(void*ctx,MarvelSourceInputDirectionEnumerator*e){Fixture*f=ctx;assert(e==&direction_enums[f->active]);++f->direction_disposes;return visit(f,'y');}
static bool direction_name(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(a==&actions[f->active]);if(!visit(f,'p'))return false;*out=f->direction_names[a->id];return true;}
static bool compare(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*out){Fixture*f=ctx;assert(ignore);if(!visit(f,'s'))return false;*out=a==b?0:7;return true;}
static Fixture fixture(void){Fixture f={0};f.name=&names[3];f.action=&actions[2];f.direction_names[0]=&names[1];f.direction_names[1]=&names[2];f.raise_body=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;f.set_id_body=MARVEL_SOURCE_INPUT_SET_ID_COLLECTION_STRING;f.default_body=MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING;return f;}

struct MarvelSourceLogicalSteamInputHandle{unsigned id;};
static const MarvelSourceLogicalSteamInputHandle handle={1};
static bool zero(void*x,MarvelSourceDirectionVector*p){Fixture*f=x;if(!visit(f,'z'))return false;++f->zeros;p->x=0;p->y=0;return true;}
static bool prev(void*x,const MarvelSourceDirectionId*i,MarvelSourceDirectionVector p){Fixture*f=x;assert(i==&id&&p.x==0&&p.y==0&&f->zeros==1);if(!visit(f,'a'))return false;++f->prev;return true;}
static bool curr(void*x,const MarvelSourceDirectionId*i,MarvelSourceDirectionVector p){Fixture*f=x;assert(i==&id&&p.x==0&&p.y==0&&f->zeros==2);if(!visit(f,'b'))return false;++f->curr;return true;}
static bool dz(void*x,const MarvelSourceDirectionId*i,float p){Fixture*f=x;assert(i==&id&&p==-1.0f);if(!visit(f,'c'))return false;f->deadzone=true;return true;}
static bool reserve(void*x,const MarvelSourceLogicalSteamInputHandle**h){Fixture*f=x;if(!visit(f,'H'))return false;*h=&handle;return true;}
static bool handle_ctor(void*x,const MarvelSourceLogicalSteamInputHandle*h){Fixture*f=x;assert(h==&handle);return visit(f,'h');}
static bool lower(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName**out){Fixture*f=x;assert(p==&names[1]);if(!visit(f,'l'))return false;*out=&names[2];return true;}
static bool set_lower(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*p){Fixture*f=x;assert(h==&handle);if(!visit(f,'n'))return false;f->lower=p;return true;}
static bool get_lower(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName**p){Fixture*f=x;assert(h==&handle);if(!visit(f,'j'))return false;*p=f->lower;return true;}
static bool set_src(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t v){Fixture*f=x;assert(h==&handle);if(!visit(f,'s'))return false;f->source=v;return true;}
static bool get_src(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t*v){Fixture*f=x;assert(h==&handle);if(!visit(f,'t'))return false;*v=f->source;return true;}
static bool publish(void*x,const MarvelSourceDirectionId*i,const MarvelSourceLogicalSteamInputHandle*h){Fixture*f=x;assert(i==&id&&h==&handle);if(!visit(f,'P'))return false;f->published=true;return true;}
static unsigned checks;
static void run(Fixture f,bool derived,const MarvelSourceInputSetName *input,const char*trace,bool expected,const MarvelSourceInputSetName*id_name,const MarvelSourceDirectionAction*action,bool published,unsigned writes,unsigned retired){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=move_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_directions;lookup.move_next_direction=move_direction;lookup.current_direction=current_direction;lookup.dispose_directions=dispose_directions;lookup.get_direction_name=direction_name;lookup.compare_name=compare;
    MarvelSourceInputDirectionIdBindingOps ops={&lookup,object_ctor,write_name,read_name,raise_body,empty_name,set_id_body,default_body,singleton,write_action};
    MarvelSourceLogicalSteamInputHandleOps h={&owner,handle_ctor,lower,get_lower,set_lower,get_src,set_src};
    MarvelSourceDirectionIdCtorOps c={&ops,&h,zero,prev,curr,dz,reserve,publish};
    MarvelSourceActionSetMembershipOps mem={0};mem.lookup=&lookup;MarvelSourceActionSetCtorOps set_ctor={0};set_ctor.membership=&mem;
    MarvelSourceJsonObservableCollectionOps g={0};g.ctx=&f;g.type=&type;g.read_list=read_list;g.get_list_interface_enumerator=enum_list;
    MarvelSourceInputWrapperGenericCompositionOps wrap={0};wrap.set=&set_ctor;wrap.direction_actions=&g;wrap.qualify_direction_actions=qualify;
    MarvelSourceActionSetGenericEnumeratorOps e={f.bad_owner?0:&lookup,&wrap,project,retire};
    MarvelSourceDirectionIdGenericBindingOps o={&c,&e};
    bool ok=derived?marvel_source_direction_id_ctor_string_generic(&o,&id,input):marvel_source_direction_id_base_ctor_string_generic(&o,&id,input);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.name==id_name&&f.action==action&&f.published==published&&f.action_writes==writes&&f.retired==retired);
    if(published)assert(f.lower==&names[2]&&f.source==3);
    ++checks;
}
int main(void){
    Fixture f=fixture();
    run(f,true,&names[1],"zazbcOVWIGEMLBNCdqgefmkpsyXAHhlnsP",true,&names[1],&actions[0],true,1,0);
    run(f,false,&names[2],"OVWIGEMLBNCdqgefmkpsmyNCdqgefmkpsyXA",true,&names[2],&actions[1],false,1,0);
    run(f,false,&names[3],"OVWIGEMLBNCdqgefmkpsmyNCdqgefmkpsmyNXA",true,&names[3],0,false,1,0);
    f.direction_names[0]=0;
    run(f,false,0,"OVWIGZVWIGEEMLBNCdqgefmkpsyXA",true,&names[0],&actions[0],false,1,0);
    run(f,true,0,"zazbcOVWIGZVWIGEEMLBNCdqgefmkpsyXAHh",false,&names[0],&actions[0],false,1,0);
    f=fixture();f.bad_owner=true;run(f,true,&names[1],"",false,&names[3],&actions[2],false,0,0);f.bad_owner=false;
    f.null_manager=true;run(f,true,&names[1],"zazbcOVWIGEM",false,&names[1],&actions[2],false,0,0);f.null_manager=false;
    f.fail_at=16;run(f,false,&names[1],"OVWIGEMLBNCdqgef!X",false,&names[1],&actions[2],false,0,1);
    assert(checks==8);puts("PASS 8 genuine direction ID generic manager binding checks");return 0;
}
