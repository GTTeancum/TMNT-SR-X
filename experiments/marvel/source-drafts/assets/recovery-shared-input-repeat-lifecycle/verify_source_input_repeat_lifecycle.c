#include "marvel_source_input_repeat_lifecycle.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identity sentinels only, not actual game input/timers. */
struct MarvelSourceScalarController { unsigned identity; };
struct MarvelSourceScalarId { unsigned identity; };
struct MarvelSourceScalarAction { unsigned identity; };
struct MarvelSourceScalarRepeatMap { unsigned identity; };
static const MarvelSourceScalarId id={1};
static const MarvelSourceScalarAction actions[]={{1},{2},{3},{4}};
static MarvelSourceScalarRepeatMap maps[]={{1},{2},{3}};

typedef struct Fixture {
    int32_t type;
    MarvelSourceScalarActionTickBody tick_body;
    MarvelSourceScalarIdBody trigger_body;
    bool contains, triggered, current_pressed, reset[4], shared_action;
    MarvelSourceScalarNullableFloat items[2], expected_set;
    float dt;
    unsigned calls, fail_at, action_reads, map_reads, item_reads, reset_writes, repeat_writes, clears, null_action_at, null_map_at;
    const MarvelSourceScalarAction *last_action;
    MarvelSourceScalarRepeatMap *last_map;
    char trace[64];
} Fixture;
static bool visit(Fixture *f,char c)
{
    assert(f->calls+1<sizeof f->trace); f->trace[f->calls++]=c; f->trace[f->calls]=0;
    return f->fail_at!=f->calls;
}
static bool read_action(void *ctx,const MarvelSourceScalarId *i,const MarvelSourceScalarAction **out)
{
    Fixture *f=ctx; assert(i==&id && f->action_reads<4);
    if (!visit(f,'A')) return false;
    ++f->action_reads;
    *out=f->action_reads==f->null_action_at?0:&actions[f->shared_action?0:f->action_reads-1];
    f->last_action=*out; return true;
}
static bool read_map(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarRepeatMap **out)
{
    Fixture *f=ctx; assert(i==&id && f->map_reads<3);
    if (!visit(f,'M')) return false;
    ++f->map_reads; *out=f->map_reads==f->null_map_at?0:&maps[f->map_reads-1];
    f->last_map=*out; return true;
}
static bool contains(void *ctx,MarvelSourceScalarRepeatMap *map,int32_t type,bool *out)
{
    Fixture *f=ctx; assert(map && map==f->last_map && type==f->type);
    if (!visit(f,'K')) return false;
    *out=f->contains; return true;
}
static bool get(void *ctx,MarvelSourceScalarRepeatMap *map,int32_t type,MarvelSourceScalarNullableFloat *out)
{
    Fixture *f=ctx; assert(map && map==f->last_map && type==f->type && f->item_reads<2);
    if (!visit(f,'G')) return false;
    *out=f->items[f->item_reads++]; return true;
}
static bool fequal(float a,float b){return (isnan(a)&&isnan(b)) || a==b;}
static bool set(void *ctx,MarvelSourceScalarRepeatMap *map,int32_t type,MarvelSourceScalarNullableFloat value)
{
    Fixture *f=ctx; assert(map && map==f->last_map && type==f->type);
    assert(value.has_value==f->expected_set.has_value);
    if(value.has_value)assert(fequal(value.value,f->expected_set.value));
    if(!visit(f,'S'))return false;
    ++f->repeat_writes; return true;
}
static bool clear(void *ctx,MarvelSourceScalarRepeatMap *map)
{
    Fixture *f=ctx; assert(map && map==f->last_map);
    if(!visit(f,'C'))return false;
    ++f->clears; return true;
}
static bool tick_body(void *ctx,const MarvelSourceScalarAction *a,MarvelSourceScalarActionTickBody *out)
{
    Fixture *f=ctx; assert(a && a==f->last_action);
    if(!visit(f,'B'))return false;
    *out=f->tick_body; return true;
}
static bool get_reset(void *ctx,const MarvelSourceScalarAction *a,bool *out)
{
    Fixture *f=ctx; assert(a && a==f->last_action && a->identity>=1 && a->identity<=4);
    if(!visit(f,'R'))return false;
    *out=f->reset[a->identity-1]; return true;
}
static bool set_reset(void *ctx,const MarvelSourceScalarAction *a,bool reset)
{
    Fixture *f=ctx; assert(a && a==f->last_action && a->identity>=1 && a->identity<=4 && !reset);
    if(!visit(f,'W'))return false;
    f->reset[a->identity-1]=false; ++f->reset_writes; return true;
}
static bool trigger_body(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarIdBody *out)
{
    Fixture *f=ctx; assert(i==&id);
    if(!visit(f,'I'))return false;
    *out=f->trigger_body; return true;
}
static bool action_triggered(void *ctx,const MarvelSourceScalarAction *a,int32_t type,int32_t combo,bool *out)
{
    Fixture *f=ctx; assert(a && a==f->last_action && type==f->type && combo==-1);
    if(!visit(f,'H'))return false;
    *out=f->triggered; return true;
}
static bool current_pressed(void *ctx,const MarvelSourceScalarId *i,bool *out)
{
    Fixture *f=ctx; assert(i==&id);
    if(!visit(f,'P'))return false;
    *out=f->current_pressed; return true;
}
static MarvelSourceInputScalarOps scalar_ops(Fixture *f)
{
    MarvelSourceInputScalarOps o={0}; o.ctx=f; o.read_id_action=read_action; o.read_repeat_map=read_map;
    o.repeat_contains=contains; o.repeat_get=get; o.repeat_set=set; o.get_was_just_reset=get_reset;
    o.read_id_current_pressed=current_pressed; return o;
}
static MarvelSourceInputRepeatLifecycleOps lifecycle_ops(const MarvelSourceInputScalarOps *s)
{
    MarvelSourceInputRepeatLifecycleOps o={s,clear,tick_body,set_reset,trigger_body,action_triggered};
    return o;
}
static MarvelSourceScalarNullableFloat some(float v){return (MarvelSourceScalarNullableFloat){true,v};}
static Fixture fixture(void)
{
    Fixture f={0}; f.type=4; f.tick_body=MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE;
    f.trigger_body=MARVEL_SOURCE_SCALAR_ID_BASE; f.dt=0.125f;
    return f;
}
static unsigned checks;
static unsigned completed(const Fixture *f,const char *trace,char code)
{
    unsigned count=0;
    for(unsigned i=0;trace[i];++i)if(trace[i]==code&&f->fail_at!=i+1)++count;
    return count;
}
static void check_tick(Fixture f,const char *trace,bool ok)
{
    /* Base method's UInt64 handle is unused. Exercise two exact abstract
     * values without interpreting either as a real platform handle. */
    for(unsigned handle=0;handle<2;++handle){
        Fixture local=f; MarvelSourceInputScalarOps s=scalar_ops(&local);
        MarvelSourceInputRepeatLifecycleOps ops=lifecycle_ops(&s);
        assert(marvel_source_scalar_id_base_tick(&ops,&id,local.type,handle?UINT64_MAX:0,local.dt)==ok);
        assert(!strcmp(local.trace,trace));
        assert(local.reset_writes==completed(&local,trace,'W')&&local.repeat_writes==completed(&local,trace,'S'));
        assert(local.clears==0); ++checks;
    }
}
static void tick_failures(Fixture f,const char *trace)
{
    check_tick(f,trace,true);
    for(unsigned i=1;trace[i-1];++i){char p[64]={0};memcpy(p,trace,i);f.fail_at=i;check_tick(f,p,false);}
}
static void check_trigger(Fixture f,const char *trace,bool ok,bool result)
{
    for(unsigned init=0;init<2;++init){
        Fixture local=f; MarvelSourceInputScalarOps s=scalar_ops(&local);MarvelSourceInputRepeatLifecycleOps o=lifecycle_ops(&s);bool out=init!=0;
        assert(marvel_source_scalar_id_virtual_is_triggered(&o,&id,local.type,&out)==ok);
        assert(out==(ok?result:init!=0));assert(!strcmp(local.trace,trace));
        assert(!local.repeat_writes&&!local.reset_writes&&!local.clears);++checks;
    }
}
static void trigger_failures(Fixture f,const char *trace,bool result)
{
    check_trigger(f,trace,true,result);
    for(unsigned i=1;trace[i-1];++i){char p[64]={0};memcpy(p,trace,i);f.fail_at=i;check_trigger(f,p,false,false);}
}
static void check_reset(Fixture f,const char *trace,bool ok)
{
    MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps o=lifecycle_ops(&s);
    assert(marvel_source_scalar_id_base_reset(&o,&id)==ok);
    assert(!strcmp(f.trace,trace));assert(f.clears==completed(&f,trace,'C'));
    assert(!f.repeat_writes&&!f.reset_writes&&!f.action_reads);++checks;
}

/* Compose a distinct abstract callback-backed map with *same* scalar owner
 * across one lifecycle tick and one value method. Tests exact cross-module
 * API identity, not a production software timer or fabricated live input. */
typedef struct Shared {
    MarvelSourceScalarNullableFloat item;
    bool reset;
    unsigned writes, value_reads, clears;
} Shared;
static bool shared_action(void *ctx,const MarvelSourceScalarId *i,const MarvelSourceScalarAction **out){(void)ctx;assert(i==&id);*out=&actions[0];return true;}
static bool shared_map(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarRepeatMap **out){(void)ctx;assert(i==&id);*out=&maps[0];return true;}
static bool shared_contains(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t t,bool *out){(void)ctx;assert(m==&maps[0]&&t==4);*out=true;return true;}
static bool shared_get(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t t,MarvelSourceScalarNullableFloat *out){Shared *s=ctx;assert(m==&maps[0]&&t==4);*out=s->item;return true;}
static bool shared_set(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t t,MarvelSourceScalarNullableFloat value){Shared *s=ctx;assert(m==&maps[0]&&t==4);s->item=value;++s->writes;return true;}
static bool shared_clear(void *ctx,MarvelSourceScalarRepeatMap *m){Shared *s=ctx;assert(m==&maps[0]);s->item.has_value=false;++s->clears;return true;}
static bool shared_get_reset(void *ctx,const MarvelSourceScalarAction *a,bool *out){Shared *s=ctx;assert(a==&actions[0]);*out=s->reset;return true;}
static bool shared_set_reset(void *ctx,const MarvelSourceScalarAction *a,bool v){Shared *s=ctx;assert(a==&actions[0]&&!v);s->reset=v;return true;}
static bool shared_tick_body(void *ctx,const MarvelSourceScalarAction *a,MarvelSourceScalarActionTickBody *out){(void)ctx;assert(a==&actions[0]);*out=MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE;return true;}
static bool shared_trigger_body(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarIdBody *out){(void)ctx;assert(i==&id);*out=MARVEL_SOURCE_SCALAR_ID_BASE;return true;}
static bool shared_trigger(void *ctx,const MarvelSourceScalarAction *a,int32_t t,int32_t combo,bool *out){Shared *s=ctx;assert(a==&actions[0]&&t==4&&combo==-1&&!s->reset);*out=true;return true;}
static bool shared_delay(void *ctx,const MarvelSourceScalarAction *a,float *out){(void)ctx;assert(a==&actions[0]);*out=0.5f;return true;}
static bool shared_value(void *ctx,const MarvelSourceScalarAction *a,int32_t t,bool just,bool smooth,float *out){Shared *s=ctx;assert(a==&actions[0]&&t==4&&!just&&smooth);++s->value_reads;*out=0.75f;return true;}
static void composed_contract(void)
{
    Shared f={some(0.125f),true,0,0,0};MarvelSourceInputScalarOps s={0};
    s.ctx=&f;s.read_id_action=shared_action;s.read_repeat_map=shared_map;
    s.repeat_contains=shared_contains;s.repeat_get=shared_get;s.repeat_set=shared_set;
    s.get_was_just_reset=shared_get_reset;s.get_held_repeat_delay=shared_delay;s.action_get_value=shared_value;
    MarvelSourceInputRepeatLifecycleOps o={&s,shared_clear,shared_tick_body,shared_set_reset,shared_trigger_body,shared_trigger};
    float value=-9.0f;
    assert(marvel_source_scalar_id_base_tick(&o,&id,4,0,0.25f));
    assert(f.item.has_value&&f.item.value==-0.125f&&f.writes==1&&!f.reset);++checks;
    assert(marvel_source_scalar_id_base_get_value(&s,&id,4,true,true,&value));
    assert(f.item.has_value&&f.item.value==0.375f&&f.writes==2&&f.value_reads==1&&value==0.75f);++checks;
    assert(marvel_source_scalar_id_base_reset(&o,&id));assert(!f.item.has_value&&f.clears==1);++checks;
}
int main(void)
{
    Fixture f=fixture();check_reset(f,"MC",true);f.fail_at=1;check_reset(f,"M",false);f.fail_at=2;check_reset(f,"MC",false);
    f=fixture();f.null_map_at=1;check_reset(f,"M",false);
    f=fixture();f.type=MARVEL_SOURCE_SCALAR_NETWORK;tick_failures(f,"");
    f=fixture();f.null_action_at=1;tick_failures(f,"A");
    f=fixture();f.null_action_at=2;check_tick(f,"AA",false);
    f=fixture();f.tick_body=(MarvelSourceScalarActionTickBody)0;check_tick(f,"AAB",false);
    f=fixture();tick_failures(f,"AABRMK");
    f.reset[1]=true;tick_failures(f,"AABRWMK");
    f=fixture();f.type=9;tick_failures(f,"AABRMK"); /* Debug not skipped */
    f.contains=true;tick_failures(f,"AABRMKMG");
    f.items[0]=some(1.0f);f.items[1]=some(0.25f);f.triggered=true;f.expected_set=some(0.125f);
    tick_failures(f,"AABRMKMGIAAHMGS");
    f.items[0]=some(NAN);f.items[1]=some(-0.25f);f.expected_set=some(-0.375f);
    tick_failures(f,"AABRMKMGIAAHMGS"); /* no eligibility <=0 or NaN filter in Tick */
    f.dt=-0.5f;f.expected_set=some(0.25f);tick_failures(f,"AABRMKMGIAAHMGS");
    f.dt=NAN;f.expected_set=some(NAN);tick_failures(f,"AABRMKMGIAAHMGS");
    f.items[1]=(MarvelSourceScalarNullableFloat){false,42};f.expected_set.has_value=false;
    tick_failures(f,"AABRMKMGIAAHMGS");
    f.triggered=false;tick_failures(f,"AABRMKMGIAAHMS");
    f.null_action_at=3;tick_failures(f,"AABRMKMGIAMS");
    f.null_action_at=4;check_tick(f,"AABRMKMGIAA",false);
    f.null_action_at=0;f.trigger_body=(MarvelSourceScalarIdBody)0;check_tick(f,"AABRMKMGI",false);
    f=fixture();f.reset[1]=true;f.null_map_at=1;check_tick(f,"AABRWM",false); /* prior write retained */
    f=fixture();f.type=13;f.trigger_body=MARVEL_SOURCE_SCALAR_ID_STANDARD;f.shared_action=true;f.reset[0]=true;f.contains=true;
    f.items[0]=some(0.5f);f.items[1]=some(0.25f);f.expected_set=some(0.125f);f.current_pressed=true;
    tick_failures(f,"AABRWMKMGIAARPMGS"); /* actual reset cleared first, same source action */
    f.shared_action=false;f.reset[0]=false;f.reset[3]=true;f.expected_set.has_value=false;
    tick_failures(f,"AABRMKMGIAARMS");
    f.null_action_at=3;f.expected_set=some(0.125f);tick_failures(f,"AABRMKMGIAPMGS");
    f.null_action_at=4;check_tick(f,"AABRMKMGIAA",false);

    /* Standalone original virtual trigger results, not just timer branch. */
    f=fixture();f.null_action_at=1;trigger_failures(f,"IA",false);
    f=fixture();trigger_failures(f,"IAAH",false);f.triggered=true;trigger_failures(f,"IAAH",true);
    f.trigger_body=MARVEL_SOURCE_SCALAR_ID_STANDARD;trigger_failures(f,"IAAH",true);
    f.type=13;f.current_pressed=true;trigger_failures(f,"IAARP",true);
    f.current_pressed=false;trigger_failures(f,"IAARP",false);
    f.reset[1]=true;trigger_failures(f,"IAAR",false);
    f.current_pressed=true;f.null_action_at=1;trigger_failures(f,"IAP",true);
    f.null_action_at=2;check_trigger(f,"IAA",false,false);

    /* Unreached callback absence stays legal; reached failure is not no-op. */
    {f=fixture();f.type=8;MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps o={0};o.scalar=&s;assert(marvel_source_scalar_id_base_tick(&o,&id,8,0,0)&&!f.calls);++checks;}
    {f=fixture();MarvelSourceInputScalarOps s=scalar_ops(&f);MarvelSourceInputRepeatLifecycleOps o=lifecycle_ops(&s);o.resolve_action_tick_body=0;assert(!marvel_source_scalar_id_base_tick(&o,&id,4,0,0)&&!strcmp(f.trace,"AA"));++checks;}
    composed_contract();
    printf("PASS %u abstract repeat lifecycle/trigger/order/failure/compose checks\n",checks);
    return 0;
}
