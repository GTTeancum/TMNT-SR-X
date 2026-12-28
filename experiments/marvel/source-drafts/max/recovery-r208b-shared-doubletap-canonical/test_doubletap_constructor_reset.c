#include "marvel_original_doubletap_constructor_reset.h"
#pragma GCC diagnostic push
/* Frozen canonical fixture uses implicit main return; renamed original
 * fixture entry never called. Reuse existing canonical callback suite. */
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main canonical_input_id_fixture_main
#include "../../assets/recovery-shared-input-action-id-constructors/verify_source_input_action_id_constructors.c"
#undef main
#pragma GCC diagnostic pop
#include <float.h>
typedef struct T {F canonical;char trace[64];unsigned calls,fail;bool wrong_child,wrong_visit,wrong_ref,wrong_scalar,bridge_fail;MarvelOriginalAnimatorRef retained;float last,current;} T;
static const MarvelSourceScalarId other={2};
static bool hit(T*t,char c){assert(t->calls+1<sizeof(t->trace));t->trace[t->calls++]=c;return t->calls!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
static bool own(A,unsigned m){assert(m==11581||m==11582);return H(m==11581?'O':'R');}
static bool last(A,float f){T*t=v;assert(f==FLT_MAX);t->last=f;return H('L');}
static bool current(A,float f){T*t=v;assert(f==FLT_MAX);t->current=f;return H('C');}
static bool reserve(A,MarvelOriginalDoubleTapInputChild*out){T*t=v;*out=(MarvelOriginalDoubleTapInputChild){{t->wrong_child?10:20,t->wrong_visit?11:21},&id};return H('n');}
static bool bridge(A,const MarvelOriginalDoubleTapInputChild*c,const MarvelSourceInputActionIdCtorOps*o,unsigned m){T*t=v;assert(c->call.object==20&&c->call.source_visit==21&&c->scalar==&id&&o&&o->base&&o->base->binding&&(m==11585||m==11836));return H(m==11585?'q':'v')&&!t->bridge_fail;}
static bool store(A,MarvelOriginalAnimatorRef r){T*t=v;assert(r==20&&t->canonical.map_written&&t->canonical.handle_written&&t->canonical.action_writes==1);t->retained=r;return H('S');}
static bool obj(A){return H('B');}
static bool field(A,MarvelOriginalAnimatorRef*out,const MarvelSourceScalarId**s){T*t=v;*out=t->wrong_ref?99:t->retained;*s=t->wrong_scalar?&other:&id;return H('a');}
static bool runtracker(T*t,bool reset,const MarvelSourceInputSetName*name)
{
    F*f=&t->canonical;
    MarvelSourceInputScalarOps s={0};s.ctx=f;s.read_id_action=read_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin;owner.move_next_set=next;owner.dispose_sets=dispose;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_name;
    MarvelSourceInputIdBindingOps binding={&lookup,write_name,raise,empty,set_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps base={&binding,construct_map,write_map,object,default_body};
    MarvelSourceInputActionIdCtorOps input={&base,convert,write_handle,0}; /* no named/Steam tail */
    MarvelOriginalDoubleTapCtorOps o={t,&input,own,last,current,reserve,bridge,store,obj,field};
    MarvelOriginalAnimatedObjectCall a={10,11};
    return reset?marvel_original_doubletap_track_action_reset(&o,&a):marvel_original_doubletap_track_action_ctor(&o,&a,name);
}
int main(void){
    unsigned cases=0;T t={0};
    const char *outer="OLCnqSBav",*normal="HPnmodZVWIGEMKGLBNXAMJLBNXSPIGVWIGEMKGLBNXAMJLBNXSPIG";
    assert(runtracker(&t,false,&names[1])&&!strcmp(t.trace,outer)&&!strcmp(t.canonical.trace,normal)&&t.canonical.name==&names[1]&&t.canonical.action_writes==2&&t.canonical.set_writes==2&&!t.canonical.tail_called&&t.last==FLT_MAX&&t.current==FLT_MAX);++cases;
    for(unsigned i=1;i<=strlen(outer);++i){t=(T){.fail=i};assert(!runtracker(&t,false,&names[1])&&t.calls==i&&!strncmp(t.trace,outer,i));++cases;}
    /* Canonical source failure after ctor or during explicit final ID
     * binding must not claim tracker success. Canonical first 7 + base
     * source callbacks precede source field publication. */
    for(unsigned i=1;i<=strlen(normal);++i){t=(T){.canonical={.fail=i}};assert(!runtracker(&t,false,&names[1])&&t.canonical.calls>=i);++cases;}
    t=(T){0};assert(runtracker(&t,false,0)&&t.canonical.name==&names[0]&&t.canonical.action_writes==3&&!t.canonical.tail_called);++cases;
    t=(T){.wrong_child=true};assert(!runtracker(&t,false,&names[1])&&!strcmp(t.trace,"OLCn")&&!t.canonical.calls);++cases;
    t=(T){.wrong_visit=true};assert(!runtracker(&t,false,&names[1])&&!strcmp(t.trace,"OLCn")&&!t.canonical.calls);++cases;
    t=(T){.wrong_ref=true};assert(!runtracker(&t,false,&names[1])&&!strcmp(t.trace,"OLCnqSBa")&&t.canonical.action_writes==1);++cases;
    t=(T){.wrong_scalar=true};assert(!runtracker(&t,false,&names[1])&&!strcmp(t.trace,"OLCnqSBa")&&t.canonical.action_writes==1);++cases;
    t=(T){.bridge_fail=true};assert(!runtracker(&t,false,&names[1])&&!strcmp(t.trace,"OLCnq")&&!t.canonical.calls);++cases;
    t=(T){.retained=20};assert(runtracker(&t,true,0)&&!strcmp(t.trace,"RCL")&&t.retained==20&&!t.canonical.calls);++cases;
    for(unsigned i=1;i<=3;++i){t=(T){.retained=20,.fail=i};assert(!runtracker(&t,true,0)&&t.calls==i&&t.retained==20&&!t.canonical.calls);++cases;}
    printf("PASS %u original DoubleTap constructor/reset with canonical InputActionID source cases\n",cases);
}
