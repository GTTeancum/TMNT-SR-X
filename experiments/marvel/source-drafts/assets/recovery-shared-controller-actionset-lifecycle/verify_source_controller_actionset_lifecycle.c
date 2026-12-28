#include "marvel_source_controller_actionset_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract identity tokens and provider outcomes, never actual platform
 * input, controller registration, Steam state or game runtime. */
struct MarvelSourceScalarController{unsigned id;};
struct MarvelSourceScalarAction{unsigned id;};
struct MarvelSourceInputManager{unsigned id;};
struct MarvelSourceInputSetName{unsigned id;};
struct MarvelSourceInputPlatformHandleArray{unsigned id;};
struct MarvelSourceInputActiveSetArray{unsigned id;};
struct MarvelSourceInputActionManager{unsigned id;};
struct MarvelSourceInputActionSet{unsigned id;};
struct MarvelSourceInputActionSetList{unsigned id;};
struct MarvelSourceInputActionCollection{unsigned id;};
struct MarvelSourceInputSetEnumerator{unsigned id;};
struct MarvelSourceInputActionEnumerator{unsigned id;};
static const MarvelSourceScalarController controller={1};
static const MarvelSourceInputManager manager={2};
static const MarvelSourceInputSetName name={3};
static const MarvelSourceInputPlatformHandleArray handle_arrays[]={{0},{1},{2},{3},{4}};
static MarvelSourceInputActiveSetArray active_sets={4};
static const MarvelSourceInputActionManager action_manager={5};
static const MarvelSourceInputActionSetList set_list={6};
static MarvelSourceInputSetEnumerator set_enum={7};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputActionCollection collections[]={{0},{1}};
static MarvelSourceInputActionEnumerator action_enums[]={{0},{1}};
static const MarvelSourceScalarAction actions[]={{0},{1},{2},{3}};

typedef struct Fixture {
    int32_t type,length,match;
    uint64_t handle;
    MarvelSourceInputActivateSetBody activate_body;
    bool initialized,ready,null_manager,null_name,null_set_list,null_current_set,null_actions,null_action_enum,null_current_action;
    bool resets[4]; MarvelSourceScalarActionTickBody tick_body;
    unsigned set_count,action_counts[2],set_next,action_next,active_set_index;
    unsigned calls,fail_at,handle_reads,comparisons,handle_writes,type_writes,active_writes,set_disposes,action_disposes,reset_writes;
    const MarvelSourceInputPlatformHandleArray *last_handles;
    char trace[128];
} Fixture;
static bool visit(Fixture *f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool set_handle(void *ctx,const MarvelSourceScalarController *c,uint64_t h){Fixture*f=ctx;assert(c==&controller&&h==f->handle);if(!visit(f,'h'))return false;++f->handle_writes;return true;}
static bool set_type(void *ctx,const MarvelSourceScalarController *c,int32_t v){Fixture*f=ctx;assert(c==&controller&&v==f->type&&f->handle_writes==1);if(!visit(f,'t'))return false;++f->type_writes;return true;}
static bool singleton(void *ctx,const MarvelSourceInputManager **out){Fixture*f=ctx;if(!visit(f,'M'))return false;*out=f->null_manager?0:&manager;return true;}
static bool get_set_name(void *ctx,const MarvelSourceScalarController *c,const MarvelSourceInputSetName **out){Fixture*f=ctx;assert(c==&controller);if(!visit(f,'S'))return false;*out=f->null_name?0:&name;return true;}
static bool get_type(void *ctx,const MarvelSourceScalarController *c,int32_t *out){Fixture*f=ctx;assert(c==&controller);if(!visit(f,'T'))return false;*out=f->type;return true;}
static bool get_handle(void *ctx,const MarvelSourceScalarController *c,uint64_t *out){Fixture*f=ctx;assert(c==&controller);if(!visit(f,'H'))return false;*out=f->handle;return true;}
static bool activate_body(void *ctx,const MarvelSourceInputManager *m,MarvelSourceInputActivateSetBody *out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'D'))return false;*out=f->activate_body;return true;}
static bool initialized(void *ctx,const MarvelSourceInputManager *m,bool *out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'I'))return false;*out=f->initialized;return true;}
static bool ready(void *ctx,const MarvelSourceInputManager *m,bool *out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'R'))return false;*out=f->ready;return true;}
static bool handles(void *ctx,const MarvelSourceInputManager *m,const MarvelSourceInputPlatformHandleArray **out){Fixture*f=ctx;assert(m==&manager&&f->handle_reads<5);if(!visit(f,'A'))return false;*out=&handle_arrays[f->handle_reads++];f->last_handles=*out;return true;}
static bool length(void *ctx,const MarvelSourceInputPlatformHandleArray *a,int32_t *out){Fixture*f=ctx;assert(a==f->last_handles);if(!visit(f,'L'))return false;*out=f->length;return true;}
static bool match(void *ctx,const MarvelSourceInputPlatformHandleArray *a,int32_t i,uint64_t h,bool *out){Fixture*f=ctx;assert(a==f->last_handles&&i==(int32_t)f->comparisons&&i<f->length&&h==f->handle);if(!visit(f,'E'))return false;++f->comparisons;*out=i==f->match;return true;}
static bool read_active(void *ctx,const MarvelSourceInputManager *m,MarvelSourceInputActiveSetArray **out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'B'))return false;*out=&active_sets;return true;}
static bool write_active(void *ctx,MarvelSourceInputActiveSetArray *a,int32_t i,const MarvelSourceInputSetName *s){Fixture*f=ctx;assert(a==&active_sets&&i==f->match&&s==(f->null_name?0:&name));if(!visit(f,'W'))return false;++f->active_writes;return true;}
static bool read_sets(void *ctx,const MarvelSourceInputActionManager *m,const MarvelSourceInputActionSetList **out){Fixture*f=ctx;assert(m==&action_manager);if(!visit(f,'L'))return false;*out=f->null_set_list?0:&set_list;return true;}
static bool begin_sets(void *ctx,const MarvelSourceInputActionSetList *l,MarvelSourceInputSetEnumerator **out){Fixture*f=ctx;assert(l==&set_list);if(!visit(f,'B'))return false;*out=&set_enum;return true;}
static bool next_set(void *ctx,MarvelSourceInputSetEnumerator *e,bool *out){Fixture*f=ctx;assert(e==&set_enum);if(!visit(f,'N'))return false;*out=f->set_next<f->set_count;return true;}
static bool current_set(void *ctx,MarvelSourceInputSetEnumerator *e,const MarvelSourceInputActionSet **out){Fixture*f=ctx;assert(e==&set_enum&&f->set_next<f->set_count);if(!visit(f,'C'))return false;f->active_set_index=f->set_next++;*out=f->null_current_set?0:&sets[f->active_set_index];return true;}
static bool dispose_sets(void *ctx,MarvelSourceInputSetEnumerator *e){Fixture*f=ctx;assert(e==&set_enum&&!f->set_disposes);++f->set_disposes;return visit(f,'X');}
static bool get_actions(void *ctx,const MarvelSourceInputActionSet *s,const MarvelSourceInputActionCollection **out){Fixture*f=ctx;assert(s==&sets[f->active_set_index]);if(!visit(f,'a'))return false;*out=f->null_actions?0:&collections[f->active_set_index];return true;}
static bool begin_actions(void *ctx,const MarvelSourceInputActionCollection *c,MarvelSourceInputActionEnumerator **out){Fixture*f=ctx;assert(c==&collections[f->active_set_index]);if(!visit(f,'b'))return false;f->action_next=0;*out=f->null_action_enum?0:&action_enums[f->active_set_index];return true;}
static bool next_action(void *ctx,MarvelSourceInputActionEnumerator *e,bool *out){Fixture*f=ctx;assert(e==&action_enums[f->active_set_index]);if(!visit(f,'n'))return false;*out=f->action_next<f->action_counts[f->active_set_index];return true;}
static bool current_action(void *ctx,MarvelSourceInputActionEnumerator *e,const MarvelSourceScalarAction **out){Fixture*f=ctx;assert(e==&action_enums[f->active_set_index]&&f->action_next<f->action_counts[f->active_set_index]);if(!visit(f,'c'))return false;*out=f->null_current_action?0:&actions[2*f->active_set_index+f->action_next];++f->action_next;return true;}
static bool dispose_actions(void *ctx,MarvelSourceInputActionEnumerator *e){Fixture*f=ctx;assert(e==&action_enums[f->active_set_index]);++f->action_disposes;return visit(f,'x');}
static bool action_body(void *ctx,const MarvelSourceScalarAction *a,MarvelSourceScalarActionTickBody *out){Fixture*f=ctx;assert(a&&a->id<4);if(!visit(f,'v'))return false;*out=f->tick_body;return true;}
static bool get_reset(void *ctx,const MarvelSourceScalarAction *a,bool *out){Fixture*f=ctx;assert(a&&a->id<4);if(!visit(f,'r'))return false;*out=f->resets[a->id];return true;}
static bool set_reset(void *ctx,const MarvelSourceScalarAction *a,bool v){Fixture*f=ctx;assert(a&&a->id<4&&!v);if(!visit(f,'w'))return false;f->resets[a->id]=false;++f->reset_writes;return true;}
static MarvelSourceInputScalarOps scalar_ops(Fixture*f){MarvelSourceInputScalarOps s={0};s.ctx=f;s.get_controller_type=get_type;s.get_was_just_reset=get_reset;return s;}
static MarvelSourceInputRepeatLifecycleOps life_ops(const MarvelSourceInputScalarOps*s){MarvelSourceInputRepeatLifecycleOps o={s,0,action_body,set_reset,0,0};return o;}
static MarvelSourceControllerActionSetOps ops_for(const MarvelSourceInputRepeatLifecycleOps*l){MarvelSourceControllerActionSetOps o={l,set_handle,set_type,singleton,get_set_name,get_handle,activate_body,initialized,ready,handles,length,match,read_active,write_active,read_sets,begin_sets,next_set,current_set,dispose_sets,get_actions,begin_actions,next_action,current_action,dispose_actions};return o;}
static Fixture fixture(void){Fixture f={0};f.type=2;f.handle=UINT64_C(1234567890123);f.activate_body=MARVEL_SOURCE_INPUT_ACTIVATE_BASE;f.tick_body=MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE;f.match=-1;f.length=2;f.set_count=2;f.action_counts[0]=2;f.action_counts[1]=1;return f;}
static unsigned checks;
static unsigned completed(const Fixture*f,const char*trace,char code){unsigned n=0;for(unsigned i=0;trace[i];++i)if(trace[i]==code&&f->fail_at!=i+1)++n;return n;}
static unsigned count(const char*trace,char code){unsigned n=0;for(;*trace;++trace)if(*trace==code)++n;return n;}
static void check_controller(Fixture f,const char*trace,bool ok){for(unsigned i=0;i<2;++i){Fixture x=f;MarvelSourceInputScalarOps s=scalar_ops(&x);MarvelSourceInputRepeatLifecycleOps l=life_ops(&s);MarvelSourceControllerActionSetOps o=ops_for(&l);assert(marvel_source_controller_base_tick(&o,&controller,i?0.5f:-1.0f)==ok);assert(!strcmp(x.trace,trace));assert(x.active_writes==completed(&x,trace,'W'));++checks;}}
static void controller_failures(Fixture f,const char*trace){check_controller(f,trace,true);for(unsigned i=1;trace[i-1];++i){char p[128]={0};memcpy(p,trace,i);f.fail_at=i;check_controller(f,p,false);}}
static void check_set_type(Fixture f,const char*trace,bool ok){MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=life_ops(&s);MarvelSourceControllerActionSetOps o=ops_for(&l);assert(marvel_source_controller_base_set_input_type(&o,&controller,f.type,f.handle)==ok);assert(!strcmp(f.trace,trace));assert(f.handle_writes==completed(&f,trace,'h')&&f.type_writes==completed(&f,trace,'t'));++checks;}
static void check_manager(Fixture f,const char*trace,bool ok){MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=life_ops(&s);MarvelSourceControllerActionSetOps o=ops_for(&l);assert(marvel_source_input_action_manager_tick(&o,&action_manager,0.125f)==ok);assert(!strcmp(f.trace,trace));assert(f.set_disposes==count(trace,'X')&&f.action_disposes==count(trace,'x'));assert(f.reset_writes==completed(&f,trace,'w'));++checks;}
static void manager_failures(Fixture f,const char*trace){check_manager(f,trace,true);for(unsigned i=1;trace[i-1];++i){char p[128]={0};bool set_open=false,action_open=false;for(unsigned j=0;j<i;++j){const char c=trace[j];const bool failed=j+1==i;p[j]=c;if(c=='B'&&!failed)set_open=true;if(c=='b'&&!failed)action_open=true;if(c=='x')action_open=false;if(c=='X')set_open=false;}if(action_open)strcat(p,"x");if(set_open)strcat(p,"X");f.fail_at=i;check_manager(f,p,false);}}
int main(void)
{
    Fixture f=fixture();check_set_type(f,"ht",true);f.fail_at=1;check_set_type(f,"h",false);f.fail_at=2;check_set_type(f,"ht",false);
    f=fixture();{MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=life_ops(&s);MarvelSourceControllerActionSetOps o=ops_for(&l);assert(marvel_source_controller_base_reset(&o,&controller)&&!f.calls);++checks;}
    f=fixture();controller_failures(f,"MSTHD");f.null_name=true;controller_failures(f,"MSTHD");
    f.null_manager=true;check_controller(f,"MSTH",false);
    f=fixture();f.activate_body=(MarvelSourceInputActivateSetBody)0;check_controller(f,"MSTHD",false);
    f=fixture();f.activate_body=MARVEL_SOURCE_INPUT_ACTIVATE_STANDARD;controller_failures(f,"MSTHDI");
    f.initialized=true;controller_failures(f,"MSTHDI");f.type=13;f.initialized=false;controller_failures(f,"MSTHDI");
    f.initialized=true;controller_failures(f,"MSTHDIR");
    f.ready=true;f.match=0;controller_failures(f,"MSTHDIRALAEBW");
    f.match=1;controller_failures(f,"MSTHDIRALAEALAEBW");
    f.null_name=true;controller_failures(f,"MSTHDIRALAEALAEBW");
    f.match=-1;controller_failures(f,"MSTHDIRALAEALAEAL");
    f.length=0;controller_failures(f,"MSTHDIRAL");
    f.length=-1;check_controller(f,"MSTHDIRAL",false);

    f=fixture();f.set_count=0;manager_failures(f,"LBNX");
    f=fixture();f.set_count=1;f.action_counts[0]=0;manager_failures(f,"LBNCabnxNX");
    f=fixture();manager_failures(f,"LBNCabncvrncvrnxNCabncvrnxNX");
    f.resets[0]=true;f.resets[2]=true;manager_failures(f,"LBNCabncvrwncvrnxNCabncvrwnxNX");
    f.reset_writes=0; /* fixtures count only actual successful setter callbacks */
    f=fixture();f.null_set_list=true;check_manager(f,"L",false);
    f=fixture();f.null_current_set=true;check_manager(f,"LBNCX",false);
    f=fixture();f.null_actions=true;check_manager(f,"LBNCaX",false);
    f=fixture();f.null_action_enum=true;check_manager(f,"LBNCabX",false);
    f=fixture();f.null_current_action=true;check_manager(f,"LBNCabncxX",false);
    f=fixture();f.tick_body=(MarvelSourceScalarActionTickBody)0;check_manager(f,"LBNCabncvxX",false);
    printf("PASS %u abstract controller/action-set lifecycle branch/order/failure checks\n",checks);return 0;
}
