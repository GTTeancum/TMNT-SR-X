#include "marvel_source_direction_id_constructors.h"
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
    char trace[128]; unsigned zeros,prev,curr; bool deadzone,published; const MarvelSourceInputSetName *lower; int32_t source;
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
static bool begin_directions(void*ctx,const MarvelSourceInputDirectionCollection*c,MarvelSourceInputDirectionEnumerator**out){Fixture*f=ctx;assert(c==&collections[f->active]);if(!visit(f,'e'))return false;f->direction_next=0;*out=&direction_enums[f->active];return true;}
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
static void run(Fixture f,int route,const MarvelSourceInputSetName *input,const char*trace,bool expected,bool dz_written,bool published,const MarvelSourceInputSetName *lowered,int32_t src){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=move_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_directions;lookup.begin_directions=begin_directions;lookup.move_next_direction=move_direction;lookup.current_direction=current_direction;lookup.dispose_directions=dispose_directions;lookup.get_direction_name=direction_name;lookup.compare_name=compare;
    MarvelSourceInputDirectionIdBindingOps ops={&lookup,object_ctor,write_name,read_name,raise_body,empty_name,set_id_body,default_body,singleton,write_action};
    MarvelSourceLogicalSteamInputHandleOps h={&ops,handle_ctor,lower,get_lower,set_lower,get_src,set_src};
    MarvelSourceDirectionIdCtorOps c={&ops,&h,zero,prev,curr,dz,reserve,publish};
    const MarvelSourceInputSetName *out=&names[3];int32_t v=-99;
    bool ok=route==0?marvel_source_direction_id_ctor(&c,&id):
        route==1?marvel_source_direction_id_ctor_string(&c,&id,input):
        route==2?marvel_source_logical_steam_handle_ctor(&h,&handle,input,3):
        route==3?marvel_source_logical_steam_handle_set_action_name(&h,&handle,input):
        route==4?marvel_source_logical_steam_handle_get_action_name(&h,&handle,&out):
        route==5?marvel_source_logical_steam_handle_set_source(&h,&handle,99):
                 marvel_source_logical_steam_handle_get_source(&h,&handle,&v);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.deadzone==dz_written&&f.published==published&&f.lower==lowered&&f.source==src);
    if(route==4&&ok)assert(out==lowered);
    if(route==6&&ok)assert(v==src);
    ++checks;
}
int main(void){
    Fixture f=fixture();run(f,0,0,"zazbcODZVWIGE",true,true,false,0,0);
    const char *named="zazbcOVWIGEMLBNCdemkpsyXAHhlnsP";
    run(f,1,&names[1],named,true,true,true,&names[2],3);
    f.fail_at=3;run(f,0,0,"zaz",false,false,false,0,0);
    f.fail_at=(unsigned)strlen(named);run(f,1,&names[1],named,false,true,false,&names[2],3);
    f.fail_at=0;f.direction_names[0]=0;
    run(f,1,0,"zazbcOVWIGZVWIGEEMLBNCdemkpsyXAHh",false,true,false,0,0);
    f=fixture();run(f,2,&names[1],"hlns",true,false,false,&names[2],3);
    run(f,2,0,"h",false,false,false,0,0);
    run(f,3,0,"n",true,false,false,0,0);
    f.lower=&names[2];run(f,4,0,"j",true,false,false,&names[2],0);
    run(f,5,0,"s",true,false,false,&names[2],99);
    f.source=3;run(f,6,0,"t",true,false,false,&names[2],3);
    printf("PASS %u original direction ID derived constructor checks\n",checks);
}
