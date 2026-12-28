#include "marvel_source_controller_actionset_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identity and callback contracts only, not actual game
 * input, timers, devices, or original runtime objects. */
struct MarvelSourceScalarAction{unsigned identity;};
struct MarvelSourceInputActionManager{unsigned identity;};
struct MarvelSourceInputActionSet{unsigned identity;};
struct MarvelSourceInputActionSetList{unsigned identity;};
struct MarvelSourceInputActionCollection{unsigned identity;};
struct MarvelSourceInputSetEnumerator{unsigned identity;};
struct MarvelSourceInputActionEnumerator{unsigned identity;};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSetList list={2};
static MarvelSourceInputSetEnumerator sets_enum={3};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputActionCollection collections[]={{0},{1}};
static MarvelSourceInputActionEnumerator action_enums[]={{0},{1}};
static const MarvelSourceScalarAction actions[]={{0},{1},{2},{3}};

typedef struct Fixture {
    unsigned set_count, action_counts[2], set_next, current_set_index, action_next;
    bool states[4], null_list, null_set, null_collection, null_action_enum, null_action;
    bool tick_phase;
    MarvelSourceInputActionResetBody reset_body;
    unsigned calls, fail_at, set_disposes, action_disposes, set_true, set_false;
    char trace[128];
} Fixture;
static bool visit(Fixture *f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool read_sets(void *ctx,const MarvelSourceInputActionManager *m,const MarvelSourceInputActionSetList **out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'L'))return false;*out=f->null_list?0:&list;return true;}
static bool begin_sets(void *ctx,const MarvelSourceInputActionSetList *l,MarvelSourceInputSetEnumerator **out){Fixture*f=ctx;assert(l==&list);if(!visit(f,'B'))return false;*out=&sets_enum;return true;}
static bool move_set(void *ctx,MarvelSourceInputSetEnumerator *e,bool *out){Fixture*f=ctx;assert(e==&sets_enum);if(!visit(f,'N'))return false;*out=f->set_next<f->set_count;return true;}
static bool current_set(void *ctx,MarvelSourceInputSetEnumerator *e,const MarvelSourceInputActionSet **out){Fixture*f=ctx;assert(e==&sets_enum&&f->set_next<f->set_count);if(!visit(f,'C'))return false;f->current_set_index=f->set_next++;*out=f->null_set?0:&sets[f->current_set_index];return true;}
static bool dispose_sets(void *ctx,MarvelSourceInputSetEnumerator *e){Fixture*f=ctx;assert(e==&sets_enum);++f->set_disposes;return visit(f,'X');}
static bool get_actions(void *ctx,const MarvelSourceInputActionSet *s,const MarvelSourceInputActionCollection **out){Fixture*f=ctx;assert(s==&sets[f->current_set_index]);if(!visit(f,'a'))return false;*out=f->null_collection?0:&collections[f->current_set_index];return true;}
static bool begin_actions(void *ctx,const MarvelSourceInputActionCollection *c,MarvelSourceInputActionEnumerator **out){Fixture*f=ctx;assert(c==&collections[f->current_set_index]);if(!visit(f,'b'))return false;f->action_next=0;*out=f->null_action_enum?0:&action_enums[f->current_set_index];return true;}
static bool move_action(void *ctx,MarvelSourceInputActionEnumerator *e,bool *out){Fixture*f=ctx;assert(e==&action_enums[f->current_set_index]);if(!visit(f,'n'))return false;*out=f->action_next<f->action_counts[f->current_set_index];return true;}
static bool current_action(void *ctx,MarvelSourceInputActionEnumerator *e,const MarvelSourceScalarAction **out){Fixture*f=ctx;assert(e==&action_enums[f->current_set_index]&&f->action_next<f->action_counts[f->current_set_index]);if(!visit(f,'c'))return false;*out=f->null_action?0:&actions[2*f->current_set_index+f->action_next];++f->action_next;return true;}
static bool dispose_actions(void *ctx,MarvelSourceInputActionEnumerator *e){Fixture*f=ctx;assert(e==&action_enums[f->current_set_index]);++f->action_disposes;return visit(f,'x');}
static bool resolve_reset(void *ctx,const MarvelSourceScalarAction *a,MarvelSourceInputActionResetBody *out){Fixture*f=ctx;assert(a&&a->identity<4&&!f->tick_phase);if(!visit(f,'r'))return false;*out=f->reset_body;return true;}
static bool resolve_tick(void *ctx,const MarvelSourceScalarAction *a,MarvelSourceScalarActionTickBody *out){Fixture*f=ctx;assert(a&&a->identity<4&&f->tick_phase);if(!visit(f,'t'))return false;*out=MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE;return true;}
static bool get_reset(void *ctx,const MarvelSourceScalarAction *a,bool *out){Fixture*f=ctx;assert(a&&a->identity<4&&f->tick_phase);if(!visit(f,'G'))return false;*out=f->states[a->identity];return true;}
static bool set_reset(void *ctx,const MarvelSourceScalarAction *a,bool reset){Fixture*f=ctx;assert(a&&a->identity<4&&reset!=f->tick_phase);if(!visit(f,reset?'W':'w'))return false;f->states[a->identity]=reset;if(reset)++f->set_true;else ++f->set_false;return true;}
static Fixture fixture(void){Fixture f={0};f.set_count=2;f.action_counts[0]=2;f.action_counts[1]=1;f.reset_body=MARVEL_SOURCE_INPUT_ACTION_RESET_BASE;return f;}
static MarvelSourceInputScalarOps scalar_ops(Fixture*f){MarvelSourceInputScalarOps o={0};o.ctx=f;o.get_was_just_reset=get_reset;return o;}
static MarvelSourceInputRepeatLifecycleOps lifecycle_ops(const MarvelSourceInputScalarOps*s){MarvelSourceInputRepeatLifecycleOps o={0};o.scalar=s;o.resolve_action_tick_body=resolve_tick;o.set_was_just_reset=set_reset;return o;}
static MarvelSourceControllerActionSetOps actionset_ops(const MarvelSourceInputRepeatLifecycleOps*l){MarvelSourceControllerActionSetOps o={0};o.lifecycle=l;o.read_action_sets=read_sets;o.begin_sets=begin_sets;o.move_next_set=move_set;o.current_set=current_set;o.dispose_sets=dispose_sets;o.get_actions=get_actions;o.begin_actions=begin_actions;o.move_next_action=move_action;o.current_action=current_action;o.dispose_actions=dispose_actions;return o;}
static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static unsigned completed(const Fixture*f,const char*s,char c){unsigned n=0;for(unsigned i=0;s[i];++i)if(s[i]==c&&f->fail_at!=i+1)++n;return n;}
static void check_manager(Fixture f,const char*trace,bool ok)
{
    MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,resolve_reset};
    assert(marvel_source_input_action_manager_reset(&o,&manager)==ok);assert(!strcmp(f.trace,trace));assert(f.set_disposes==count(trace,'X')&&f.action_disposes==count(trace,'x'));assert(f.set_true==completed(&f,trace,'W')&&!f.set_false);++checks;
}
static void manager_failures(Fixture f,const char*trace)
{
    check_manager(f,trace,true);
    for(unsigned i=1;trace[i-1];++i){char p[128]={0};bool set_open=false,action_open=false;for(unsigned j=0;j<i;++j){char c=trace[j];bool failed=j+1==i;p[j]=c;if(c=='B'&&!failed)set_open=true;if(c=='b'&&!failed)action_open=true;if(c=='x')action_open=false;if(c=='X')set_open=false;}if(action_open)strcat(p,"x");if(set_open)strcat(p,"X");f.fail_at=i;check_manager(f,p,false);}
}
static void check_direct(Fixture f,const char*trace,bool ok)
{
    MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,0};
    assert(marvel_source_input_action_base_reset(&o,&actions[0])==ok);assert(!strcmp(f.trace,trace));assert(f.set_true==completed(&f,trace,'W')&&!f.set_false);++checks;
}
int main(void)
{
    Fixture f=fixture();check_direct(f,"W",true);f.states[0]=true;check_direct(f,"W",true); /* original always writes true */
    f.fail_at=1;check_direct(f,"W",false);
    f=fixture();f.set_count=0;manager_failures(f,"LBNX");
    f=fixture();f.set_count=1;f.action_counts[0]=0;manager_failures(f,"LBNCabnxNX");
    f=fixture();manager_failures(f,"LBNCabncrWncrWnxNCabncrWnxNX");
    f.states[0]=true;f.states[1]=true;f.states[2]=true;manager_failures(f,"LBNCabncrWncrWnxNCabncrWnxNX");
    f=fixture();f.null_list=true;check_manager(f,"L",false);
    f=fixture();f.null_set=true;check_manager(f,"LBNCX",false);
    f=fixture();f.null_collection=true;check_manager(f,"LBNCaX",false);
    f=fixture();f.null_action_enum=true;check_manager(f,"LBNCabX",false);
    f=fixture();f.null_action=true;check_manager(f,"LBNCabncxX",false);
    f=fixture();f.reset_body=(MarvelSourceInputActionResetBody)0;check_manager(f,"LBNCabncrxX",false);
    /* Set.Reset direct entry uses the same actual retained collection without
     * an invented manager enumeration. Unknown/missing provider is failure. */
    {f=fixture();MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,resolve_reset};assert(marvel_source_input_action_set_reset(&o,&sets[0]));assert(!strcmp(f.trace,"abncrWncrWnx")&&f.set_true==2&&f.action_disposes==1&&!f.set_disposes);++checks;}
    {f=fixture();MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,0};assert(!marvel_source_input_action_set_reset(&o,&sets[0]));assert(!strcmp(f.trace,"abncx")&&!f.set_true);++checks;}
    {f=fixture();MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);l.set_was_just_reset=0;MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,resolve_reset};assert(!marvel_source_input_action_set_reset(&o,&sets[0]));assert(!strcmp(f.trace,"abncrx")&&!f.set_true);++checks;}
    /* Same abstract retained action identities and owner across manager Reset
     * then existing Tick; Reset never reads reset state, Tick later reads and
     * clears actual same backing flag. No ID timer Clear was invoked. */
    {f=fixture();MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps l=lifecycle_ops(&s);MarvelSourceControllerActionSetOps a=actionset_ops(&l);MarvelSourceInputActionSetResetOps o={&a,resolve_reset};assert(marvel_source_input_action_manager_reset(&o,&manager));assert(f.states[0]&&f.states[1]&&f.states[2]&&!f.states[3]&&f.set_true==3);++checks;f.tick_phase=true;f.set_next=0;f.calls=0;f.trace[0]=0;assert(marvel_source_input_action_manager_tick(&a,&manager,0.25f));assert(!strcmp(f.trace,"LBNCabnctGwnctGwnxNCabnctGwnxNX"));assert(!f.states[0]&&!f.states[1]&&!f.states[2]&&!f.states[3]&&f.set_false==3);++checks;}
    printf("PASS %u abstract shared action-set reset/order/failure/compose checks\n",checks);return 0;
}
