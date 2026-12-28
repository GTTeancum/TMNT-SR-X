#include "marvel_source_input_id_binding.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identities and retained field effects only. Not a game ID,
 * actual controller, input state, authored name or platform registration. */
struct MarvelSourceScalarId{unsigned id;};
struct MarvelSourceScalarAction{unsigned id;};
struct MarvelSourceInputSetName{unsigned id;};
struct MarvelSourceInputActionManager{unsigned id;};
struct MarvelSourceInputActionSet{unsigned id;};
struct MarvelSourceInputActionSetList{unsigned id;};
struct MarvelSourceInputActionCollection{unsigned id;};
struct MarvelSourceInputSetEnumerator{unsigned id;};
struct MarvelSourceInputActionEnumerator{unsigned id;};
static const MarvelSourceScalarId id={1};
static const MarvelSourceScalarAction actions[]={{0},{1}};
static const MarvelSourceInputSetName names[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionManager managers[]={{0},{1}};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputActionSetList list={4};
static const MarvelSourceInputActionCollection collections[]={{0},{1}};
static MarvelSourceInputSetEnumerator set_enum={5};
static MarvelSourceInputActionEnumerator action_enums[]={{0},{1}};

typedef struct Fixture {
    const MarvelSourceInputSetName *name,*action_names[2];
    const MarvelSourceScalarAction *action,*reread_action;
    const MarvelSourceInputActionSet *set;
    const MarvelSourceInputActionManager *last_manager;
    MarvelSourceInputRaiseBody raise_body;
    MarvelSourceInputSetIdBody set_id_body;
    bool cast_ok,override_reread,null_empty;
    unsigned calls,fail_at,manager_reads,null_manager_at,set_next,action_next,active;
    unsigned name_writes,action_writes,set_writes,set_disposes,action_disposes;
    char trace[192];
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool write_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){Fixture*f=ctx;assert(i==&id);if(!visit(f,'W'))return false;f->name=n;++f->name_writes;return true;}
static bool raise_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){Fixture*f=ctx;assert(i==&id);const char markers[]="IEP";assert((unsigned)p<3);if(!visit(f,markers[p]))return false;*out=f->raise_body;return true;}
static bool read_id_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'G'))return false;*out=f->name;return true;}
static bool empty_name(void*ctx,const MarvelSourceInputSetName**out){Fixture*f=ctx;if(!visit(f,'Z'))return false;*out=f->null_empty?0:&names[0];return true;}
static bool set_id_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'V'))return false;*out=f->set_id_body;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**out){Fixture*f=ctx;if(!visit(f,'M'))return false;++f->manager_reads;*out=f->manager_reads==f->null_manager_at?0:&managers[(f->manager_reads-1)%2];f->last_manager=*out;return true;}
static bool cast_id(void*ctx,const MarvelSourceScalarId*i){Fixture*f=ctx;assert(i==&id);return visit(f,'K')&&f->cast_ok;}
static bool write_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){Fixture*f=ctx;assert(i==&id);if(!visit(f,'A'))return false;f->action=a;++f->action_writes;return true;}
static bool read_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(i==&id);if(!visit(f,'J'))return false;*out=f->override_reread?f->reread_action:f->action;return true;}
static bool write_set(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){Fixture*f=ctx;assert(i==&id);if(!visit(f,'S'))return false;f->set=s;++f->set_writes;return true;}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){Fixture*f=ctx;assert(m&&m==f->last_manager);if(!visit(f,'L'))return false;*out=&list;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){Fixture*f=ctx;assert(l==&list);if(!visit(f,'B'))return false;f->set_next=0;*out=&set_enum;return true;}
static bool move_set(void*ctx,MarvelSourceInputSetEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&set_enum);if(!visit(f,'N'))return false;*out=f->set_next<2;return true;}
static bool current_set(void*ctx,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**out){Fixture*f=ctx;assert(e==&set_enum&&f->set_next<2);if(!visit(f,'C'))return false;f->active=f->set_next++;*out=&sets[f->active];return true;}
static bool dispose_sets(void*ctx,MarvelSourceInputSetEnumerator*e){Fixture*f=ctx;assert(e==&set_enum);++f->set_disposes;return visit(f,'X');}
static bool get_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){Fixture*f=ctx;assert(s==&sets[f->active]);if(!visit(f,'a'))return false;*out=&collections[f->active];return true;}
static bool begin_actions(void*ctx,const MarvelSourceInputActionCollection*c,MarvelSourceInputActionEnumerator**out){Fixture*f=ctx;assert(c==&collections[f->active]);if(!visit(f,'b'))return false;f->action_next=0;*out=&action_enums[f->active];return true;}
static bool move_action(void*ctx,MarvelSourceInputActionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&action_enums[f->active]);if(!visit(f,'n'))return false;*out=f->action_next==0;return true;}
static bool current_action(void*ctx,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(e==&action_enums[f->active]&&!f->action_next);if(!visit(f,'c'))return false;++f->action_next;*out=&actions[f->active];return true;}
static bool dispose_actions(void*ctx,MarvelSourceInputActionEnumerator*e){Fixture*f=ctx;assert(e==&action_enums[f->active]);++f->action_disposes;return visit(f,'x');}
static bool scalar_name(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(a==&actions[f->active]);if(!visit(f,'q'))return false;*out=f->action_names[a->id];return true;}
static bool compare(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*out){Fixture*f=ctx;assert(ignore);if(!visit(f,'s'))return false;*out=a==b?0:9;return true;}
static Fixture fixture(void){Fixture f={0};f.name=&names[3];f.action_names[0]=&names[1];f.action_names[1]=&names[2];f.raise_body=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;f.set_id_body=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;f.cast_ok=true;return f;}
typedef enum Method{BASE,VIRTUAL,SET}Method;
static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static unsigned completed(const Fixture*f,const char*s,char c){unsigned n=0;for(unsigned i=0;s[i];++i)if(s[i]==c&&f->fail_at!=i+1)++n;return n;}
static void check(Fixture f,Method method,const MarvelSourceInputSetName*name,const MarvelSourceInputActionSet*newset,const char*trace,bool ok,const MarvelSourceInputSetName*expected_name,const MarvelSourceScalarAction*expected_action,const MarvelSourceInputActionSet*expected_set)
{
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;scalar.read_id_action=read_action;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=move_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;owner.get_actions=get_actions;owner.begin_actions=begin_actions;owner.move_next_action=move_action;owner.current_action=current_action;owner.dispose_actions=dispose_actions;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_id_name;lookup.get_scalar_name=scalar_name;lookup.compare_name=compare;
    MarvelSourceInputIdBindingOps ops={&lookup,write_name,raise_body,empty_name,set_id_body,singleton,cast_id,write_action,write_set};
    bool ret=false;
    switch(method){case BASE:ret=marvel_source_scalar_id_base_set_id(&ops,&id,name);break;case VIRTUAL:ret=marvel_source_scalar_id_virtual_set_id(&ops,&id,name);break;case SET:ret=marvel_source_scalar_id_set_set(&ops,&id,newset);break;}
    assert(ret==ok);assert(!strcmp(f.trace,trace));
    assert(f.name_writes==completed(&f,trace,'W')&&f.action_writes==completed(&f,trace,'A')&&f.set_writes==completed(&f,trace,'S'));
    assert(f.action_disposes==count(trace,'x')&&f.set_disposes==count(trace,'X'));
    if(ok){assert(f.name==expected_name&&f.action==expected_action&&f.set==expected_set);}
    ++checks;
}
static void failures(Fixture f,Method method,const MarvelSourceInputSetName*name,const MarvelSourceInputActionSet*newset,const char*trace,const MarvelSourceInputSetName*expected_name,const MarvelSourceScalarAction*expected_action,const MarvelSourceInputActionSet*expected_set)
{
    check(f,method,name,newset,trace,true,expected_name,expected_action,expected_set);
    for(unsigned i=1;trace[i-1];++i){char p[192]={0};bool sets_open=false,actions_open=false;for(unsigned j=0;j<i;++j){char c=trace[j];bool fail=j+1==i;p[j]=c;if(c=='B'&&!fail)sets_open=true;if(c=='b'&&!fail)actions_open=true;if(c=='x')actions_open=false;if(c=='X')sets_open=false;}if(actions_open)strcat(p,"x");if(sets_open)strcat(p,"X");f.fail_at=i;check(f,method,name,newset,p,false,0,0,0);}
}
int main(void)
{
    const char*normal="WIGEMKGLBNCabncqsxXAMJLBNCabncxXSPIG";
    Fixture f=fixture();failures(f,BASE,&names[1],0,normal,&names[1],&actions[0],&sets[0]);
    char virt[192]="V";strcat(virt,normal);failures(f,VIRTUAL,&names[1],0,virt,&names[1],&actions[0],&sets[0]);
    f=fixture();failures(f,BASE,&names[2],0,"WIGEMKGLBNCabncqsnxNCabncqsxXAMJLBNCabncnxNCabncxXSPIG",&names[2],&actions[1],&sets[1]);
    f=fixture();failures(f,BASE,&names[3],0,"WIGEMKGLBNCabncqsnxNCabncqsnxNXAMJLBNCabncnxNCabncnxNXSPIG",&names[3],0,0);
    f=fixture();f.override_reread=true;f.reread_action=&actions[1];failures(f,BASE,&names[1],0,"WIGEMKGLBNCabncqsxXAMJLBNCabncnxNCabncxXSPIG",&names[1],&actions[0],&sets[1]);
    f=fixture();f.action_names[0]=&names[0];char nested[192]="WIGZV";strcat(nested,normal);strcat(nested,normal+3);failures(f,BASE,0,0,nested,&names[0],&actions[0],&sets[0]);
    f=fixture();f.null_manager_at=1;check(f,BASE,&names[1],0,"WIGEMK",false,0,0,0); /* cast evaluated before null callvirt */
    f=fixture();f.null_manager_at=2;check(f,BASE,&names[1],0,"WIGEMKGLBNCabncqsxXAMJ",false,0,0,0); /* read Action before null callvirt */
    f=fixture();f.cast_ok=false;check(f,BASE,&names[1],0,"WIGEMK",false,0,0,0);
    f=fixture();f.raise_body=(MarvelSourceInputRaiseBody)0;check(f,BASE,&names[1],0,"WI",false,0,0,0);
    f=fixture();f.set_id_body=(MarvelSourceInputSetIdBody)0;check(f,VIRTUAL,&names[1],0,"V",false,0,0,0);check(f,BASE,0,0,"WIGZV",false,0,0,0);
    f=fixture();f.null_empty=true;check(f,BASE,0,0,"WIGZ",false,0,0,0);
    f=fixture();failures(f,SET,0,&sets[1],"SP",&names[3],0,&sets[1]);failures(f,SET,0,0,"SP",&names[3],0,0);
    printf("PASS %u abstract original input ID binding/order/failure checks\n",checks);return 0;
}
