#include "marvel_source_input_id_binding.h"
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
    char trace[128];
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
typedef enum Method{DIRECT,VIRTUAL,CTOR,CTOR_STRING}Method;
static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static unsigned completed(const Fixture*f,const char*s,char c){unsigned n=0;for(unsigned i=0;s[i];++i)if(s[i]==c&&f->fail_at!=i+1)++n;return n;}
static void check(Fixture f,Method method,const MarvelSourceInputSetName*name,const char*trace,bool ok,const MarvelSourceInputSetName*expected_name,const MarvelSourceDirectionAction*expected_action)
{
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=move_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_directions;lookup.begin_directions=begin_directions;lookup.move_next_direction=move_direction;lookup.current_direction=current_direction;lookup.dispose_directions=dispose_directions;lookup.get_direction_name=direction_name;lookup.compare_name=compare;
    MarvelSourceInputDirectionIdBindingOps ops={&lookup,object_ctor,write_name,read_name,raise_body,empty_name,set_id_body,default_body,singleton,write_action};
    bool ret=false;switch(method){case DIRECT:ret=marvel_source_direction_id_collection_set_id(&ops,&id,name);break;case VIRTUAL:ret=marvel_source_direction_id_virtual_set_id(&ops,&id,name);break;case CTOR:ret=marvel_source_direction_id_base_ctor(&ops,&id);break;case CTOR_STRING:ret=marvel_source_direction_id_base_ctor_string(&ops,&id,name);break;}
    assert(ret==ok&&!strcmp(f.trace,trace));assert(f.ctor_calls==completed(&f,trace,'O')&&f.name_writes==completed(&f,trace,'W')&&f.action_writes==completed(&f,trace,'A'));
    assert(f.set_disposes==count(trace,'X')&&f.direction_disposes==count(trace,'y'));
    if(ok)assert(f.name==expected_name&&f.action==expected_action);
    ++checks;
}
static void failures(Fixture f,Method method,const MarvelSourceInputSetName*name,const char*trace,const MarvelSourceInputSetName*expected_name,const MarvelSourceDirectionAction*expected_action)
{
    check(f,method,name,trace,true,expected_name,expected_action);
    for(unsigned i=1;trace[i-1];++i){char p[128]={0};bool sets_open=false,dirs_open=false;for(unsigned j=0;j<i;++j){char c=trace[j];bool fail=j+1==i;p[j]=c;if(c=='B'&&!fail)sets_open=true;if(c=='e'&&!fail)dirs_open=true;if(c=='y')dirs_open=false;if(c=='X')sets_open=false;}if(dirs_open)strcat(p,"y");if(sets_open)strcat(p,"X");f.fail_at=i;check(f,method,name,p,false,0,0);}
}
int main(void)
{
    Fixture f=fixture();failures(f,DIRECT,&names[1],"WIGE",&names[1],&actions[2]);
    failures(f,VIRTUAL,&names[1],"VWIGE",&names[1],&actions[2]);
    failures(f,DIRECT,0,"WIGZVWIGEE",&names[0],&actions[2]); /* no scalar binding */
    failures(f,CTOR,0,"ODZVWIGE",&names[0],&actions[2]); /* no actual Action write */
    failures(f,CTOR_STRING,&names[1],"OVWIGEMLBNCdemkpsyXA",&names[1],&actions[0]);
    failures(f,CTOR_STRING,&names[2],"OVWIGEMLBNCdemkpsmyNCdemkpsyXA",&names[2],&actions[1]);
    failures(f,CTOR_STRING,&names[3],"OVWIGEMLBNCdemkpsmyNCdemkpsmyNXA",&names[3],0);
    f=fixture();f.direction_names[0]=0;f.direction_names[1]=&names[0];
    failures(f,CTOR_STRING,0,"OVWIGZVWIGEEMLBNCdemkpsyXA",&names[0],&actions[0]); /* ORIGINAL null lookup, not repaired empty */
    f=fixture();f.direction_names[0]=&names[0];f.direction_names[1]=&names[0];
    failures(f,CTOR_STRING,0,"OVWIGZVWIGEEMLBNCdemkpsmyNCdemkpsmyNXA",&names[0],0);
    f=fixture();f.null_manager=true;check(f,CTOR_STRING,&names[1],"OVWIGEM",false,0,0);
    f=fixture();f.default_body=(MarvelSourceInputDefaultStringBody)0;check(f,CTOR,0,"OD",false,0,0);
    f=fixture();f.null_empty=true;check(f,CTOR,0,"ODZ",false,0,0);check(f,DIRECT,0,"WIGZ",false,0,0);
    f=fixture();f.set_id_body=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;check(f,VIRTUAL,&names[1],"V",false,0,0);check(f,CTOR_STRING,&names[1],"OV",false,0,0);
    f=fixture();f.raise_body=(MarvelSourceInputRaiseBody)0;check(f,DIRECT,&names[1],"WI",false,0,0);
    printf("PASS %u abstract direction ID binding/order/failure checks\n",checks);return 0;
}
