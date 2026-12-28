#include "marvel_source_input_scalar.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identities, callback outcomes and visitation only; no real
 * input, selected controller, game actor, runtime timer, or user state. */
struct MarvelSourceScalarController { unsigned identity; };
struct MarvelSourceScalarId { unsigned identity; };
struct MarvelSourceScalarAction { unsigned identity; };
struct MarvelSourceScalarRepeatMap { unsigned identity; };
static const MarvelSourceScalarController controller={1};
static const MarvelSourceScalarId id={2};
static const MarvelSourceScalarAction actions[]={{1},{2},{3},{4},{5},{6},{7},{8}};
static MarvelSourceScalarRepeatMap maps[]={{1},{2},{3},{4},{5},{6},{7},{8}};

typedef struct Fixture {
    int32_t type;
    MarvelSourceScalarIdBody value_body, just_body;
    bool just_input, smooth, expected_value_just, source_just, held, cast_ok, reset, current, previous;
    bool contains[4];
    MarvelSourceScalarNullableFloat gets[8], expected_set;
    float initial_delay, repeat_delay, returned_value;
    unsigned calls, fail_at, reads, map_reads, contain_reads, gets_read, sets, null_action_at, null_map_at;
    const MarvelSourceScalarAction *last_action;
    MarvelSourceScalarRepeatMap *last_map;
    char trace[80];
} Fixture;
static bool visit(Fixture *f,char c)
{
    assert(f->calls+1<sizeof f->trace);
    f->trace[f->calls++]=c; f->trace[f->calls]=0;
    return f->calls!=f->fail_at;
}
static bool controller_type(void *ctx,const MarvelSourceScalarController *c,int32_t *out)
{
    Fixture *f=ctx; assert(c==&controller);
    if (!visit(f,'C')) return false;
    *out=f->type; return true;
}
static bool value_body(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarIdBody *out)
{
    Fixture *f=ctx; assert(i==&id);
    if (!visit(f,'V')) return false;
    *out=f->value_body; return true;
}
static bool just_body(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarIdBody *out)
{
    Fixture *f=ctx; assert(i==&id);
    if (!visit(f,'J')) return false;
    *out=f->just_body; return true;
}
static bool action(void *ctx,const MarvelSourceScalarId *i,const MarvelSourceScalarAction **out)
{
    Fixture *f=ctx; assert(i==&id && f->reads<8);
    if (!visit(f,'A')) return false;
    ++f->reads; *out=f->reads==f->null_action_at ? 0 : &actions[f->reads-1];
    f->last_action=*out; return true;
}
static bool map(void *ctx,const MarvelSourceScalarId *i,MarvelSourceScalarRepeatMap **out)
{
    Fixture *f=ctx; assert(i==&id && f->map_reads<8);
    if (!visit(f,'M')) return false;
    ++f->map_reads; *out=f->map_reads==f->null_map_at ? 0 : &maps[f->map_reads-1];
    f->last_map=*out; return true;
}
static bool contains(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t type,bool *out)
{
    Fixture *f=ctx; assert(m==f->last_map && m && type==f->type && f->contain_reads<4);
    if (!visit(f,'K')) return false;
    *out=f->contains[f->contain_reads++]; return true;
}
static bool get(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t type,MarvelSourceScalarNullableFloat *out)
{
    Fixture *f=ctx; assert(m==f->last_map && m && type==f->type && f->gets_read<8);
    if (!visit(f,'G')) return false;
    *out=f->gets[f->gets_read++]; return true;
}
static bool fequal(float a,float b){return (isnan(a)&&isnan(b)) || a==b;}
static bool set(void *ctx,MarvelSourceScalarRepeatMap *m,int32_t type,MarvelSourceScalarNullableFloat value)
{
    Fixture *f=ctx; assert(m==f->last_map && m && type==f->type);
    assert(value.has_value==f->expected_set.has_value);
    if (value.has_value) assert(fequal(value.value,f->expected_set.value));
    if (!visit(f,'S')) return false;
    ++f->sets; return true;
}
static bool held(void *ctx,const MarvelSourceScalarAction *a,bool *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a);
    if (!visit(f,'H')) return false;
    *out=f->held; return true;
}
static bool initial_delay(void *ctx,const MarvelSourceScalarAction *a,float *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a);
    if (!visit(f,'I') || !f->cast_ok) return false;
    *out=f->initial_delay; return true;
}
static bool repeat_delay(void *ctx,const MarvelSourceScalarAction *a,float *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a);
    if (!visit(f,'D') || !f->cast_ok) return false;
    *out=f->repeat_delay; return true;
}
static bool action_just(void *ctx,const MarvelSourceScalarAction *a,int32_t type,bool *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a && type==f->type);
    if (!visit(f,'E')) return false;
    *out=f->source_just; return true;
}
static bool action_value(void *ctx,const MarvelSourceScalarAction *a,int32_t type,bool just,bool smooth,float *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a && type==f->type && just==f->expected_value_just && smooth==f->smooth);
    if (!visit(f,'X')) return false;
    *out=f->returned_value; return true;
}
static bool reset(void *ctx,const MarvelSourceScalarAction *a,bool *out)
{
    Fixture *f=ctx; assert(a==f->last_action && a);
    if (!visit(f,'R')) return false;
    *out=f->reset; return true;
}
static bool current(void *ctx,const MarvelSourceScalarId *i,bool *out)
{
    Fixture *f=ctx; assert(i==&id);
    if (!visit(f,'P')) return false;
    *out=f->current; return true;
}
static bool previous(void *ctx,const MarvelSourceScalarId *i,bool *out)
{
    Fixture *f=ctx; assert(i==&id);
    if (!visit(f,'Q')) return false;
    *out=f->previous; return true;
}
static MarvelSourceInputScalarOps ops_for(Fixture *f)
{
    MarvelSourceInputScalarOps ops={f,controller_type,value_body,just_body,action,map,contains,get,set,held,initial_delay,repeat_delay,action_just,action_value,reset,current,previous};
    return ops;
}
static MarvelSourceScalarNullableFloat some(float v){return (MarvelSourceScalarNullableFloat){true,v};}
static Fixture fixture(void)
{
    Fixture f={0}; f.type=4; f.value_body=MARVEL_SOURCE_SCALAR_ID_BASE; f.just_body=MARVEL_SOURCE_SCALAR_ID_BASE;
    f.cast_ok=true; f.held=true;
    f.initial_delay=0.625f; f.repeat_delay=0.125f; f.returned_value=0.375f;
    return f;
}
static unsigned checks;
static unsigned expected_writes(const Fixture *f,const char *trace)
{
    unsigned count=0;
    for (unsigned i=0;trace[i];++i) if(trace[i]=='S' && f->fail_at!=i+1)++count;
    return count;
}
static void check_value(Fixture f,const char *trace,bool ok,float result)
{
    for (unsigned smooth=0;smooth<2;++smooth) {
        Fixture local=f; local.smooth=smooth!=0;
        MarvelSourceInputScalarOps ops=ops_for(&local); float value=-9.75f;
        assert(marvel_source_scalar_controller_get_value(&ops,&controller,&id,local.just_input,local.smooth,&value)==ok);
        assert(fequal(value,ok?result:-9.75f)); assert(!strcmp(local.trace,trace));
        assert(local.sets==expected_writes(&local,trace)); ++checks;
    }
}
static void value_failures(Fixture f,const char *trace,float result)
{
    check_value(f,trace,true,result);
    for (unsigned i=1;trace[i-1];++i){
        char prefix[80]={0}; memcpy(prefix,trace,i); f.fail_at=i;
        check_value(f,prefix,false,0);
    }
}
static void check_just(Fixture f,const char *trace,bool ok,bool result)
{
    for (unsigned init=0;init<2;++init) {
        Fixture local=f; MarvelSourceInputScalarOps ops=ops_for(&local); bool out=init!=0;
        assert(marvel_source_scalar_id_virtual_is_just_triggered(&ops,&id,local.type,&out)==ok);
        assert(out==(ok?result:init!=0)); assert(!strcmp(local.trace,trace));
        assert(local.sets==expected_writes(&local,trace)); ++checks;
    }
}
static void just_failures(Fixture f,const char *trace,bool result)
{
    check_just(f,trace,true,result);
    for (unsigned i=1;trace[i-1];++i){char p[80]={0};memcpy(p,trace,i);f.fail_at=i;check_just(f,p,false,false);}
}
int main(void)
{
    Fixture f=fixture();
    value_failures(f,"CVAAX",f.returned_value);
    f.returned_value=0.0f; value_failures(f,"CVAAX",0.0f);
    f.value_body=MARVEL_SOURCE_SCALAR_ID_STANDARD; f.type=13;
    value_failures(f,"CVAAX",0.0f); /* override GetValue always direct base */
    f=fixture(); f.null_action_at=1; f.just_input=true;
    value_failures(f,"CVA",0.0f);
    f=fixture(); f.null_action_at=2;
    check_value(f,"CVAA",false,0.0f);

    /* Outer #11837 repeat branch: no isinst or virtual edge; three item
     * visits, fourth map captured for last item and same retained setter. */
    const char *repeat="CVAMKMGMGMGADSAX";
    f=fixture(); f.just_input=true; f.contains[0]=true;
    f.gets[0]=some(5.0f); f.gets[1]=some(-2.0f); f.gets[2]=some(-0.5f);
    f.expected_set=some(-0.375f); f.expected_value_just=false;
    value_failures(f,repeat,f.returned_value);
    f.gets[1]=some(-0.0f); value_failures(f,repeat,f.returned_value);
    f.gets[2]=(MarvelSourceScalarNullableFloat){false,123.0f}; f.expected_set.has_value=false;
    value_failures(f,repeat,f.returned_value); /* delay still reached */
    f.gets[2]=some(-INFINITY); f.repeat_delay=INFINITY; f.expected_set=some(NAN);
    value_failures(f,repeat,f.returned_value);
    f.cast_ok=false;
    check_value(f,"CVAMKMGMGMGAD",false,0.0f); /* cast failure, no synthesized delay */

    /* No repeat eligibility: virtual IsJustTriggered result is discarded,
     * even false; actual scalar value still queried with justPressed=true. */
    f=fixture(); f.just_input=true; f.expected_value_just=true;
    value_failures(f,"CVAMKJAAEMKAX",f.returned_value);
    f.source_just=true; f.expected_set=some(f.initial_delay);
    value_failures(f,"CVAMKJAAEAHMAISAX",f.returned_value);
    f.held=false; value_failures(f,"CVAMKJAAEAHAX",f.returned_value);
    f.null_action_at=4; value_failures(f,"CVAMKJAAEAAX",f.returned_value);
    f=fixture(); f.just_input=true; f.expected_value_just=true; f.contains[0]=true;
    f.gets[0].has_value=false;
    value_failures(f,"CVAMKMGJAAEMKAX",f.returned_value);
    f.gets[0]=some(-1.0f); f.gets[1]=some(0.125f);
    value_failures(f,"CVAMKMGMGJAAEMKAX",f.returned_value);
    f.gets[1]=some(NAN); value_failures(f,"CVAMKMGMGJAAEMKAX",f.returned_value);
    f.gets[1]=(MarvelSourceScalarNullableFloat){false,-999.0f};
    value_failures(f,"CVAMKMGMGJAAEMKAX",f.returned_value);

    /* Fallback virtual source just-trigger can itself enter repeat branch.
     * Its source true is discarded; outer GetValue still uses justPressed. */
    f=fixture(); f.just_input=true; f.expected_value_just=true;
    f.contains[1]=true; f.gets[0]=some(1.0f); f.gets[1]=some(0.0f); f.gets[2]=some(-1.0f);
    f.expected_set=some(-0.875f);
    value_failures(f,"CVAMKJAAEMKMGMGAHMGADSAX",f.returned_value);
    f.held=false; value_failures(f,"CVAMKJAAEMKMGMGAHAX",f.returned_value);
    f.null_action_at=4; value_failures(f,"CVAMKJAAEMKMGMGAAX",f.returned_value);

    /* Specialized virtual edge at type13. Source current/previous reads only
     * on reached branches. Outer GetValue still original direct base. */
    f=fixture(); f.type=13; f.value_body=MARVEL_SOURCE_SCALAR_ID_STANDARD; f.just_body=MARVEL_SOURCE_SCALAR_ID_STANDARD;
    f.just_input=true; f.expected_value_just=true; f.current=true;
    value_failures(f,"CVAMKJAARPQAX",f.returned_value);
    f.previous=true; value_failures(f,"CVAMKJAARPQAX",f.returned_value);
    f.current=false; value_failures(f,"CVAMKJAARPAX",f.returned_value);
    f.reset=true; value_failures(f,"CVAMKJAARAX",f.returned_value);
    f.reset=false; f.current=true; f.null_action_at=2;
    value_failures(f,"CVAMKJAPQAX",f.returned_value);
    f.null_action_at=3; check_value(f,"CVAMKJAA",false,0.0f);
    f=fixture(); f.just_input=true; f.expected_value_just=true;
    f.just_body=(MarvelSourceScalarIdBody)0; check_value(f,"CVAMKJ",false,0.0f);
    f.just_body=MARVEL_SOURCE_SCALAR_ID_BASE; f.value_body=(MarvelSourceScalarIdBody)0;
    check_value(f,"CV",false,0.0f);
    f=fixture(); f.just_input=true; f.expected_value_just=true; f.source_just=true;
    f.null_map_at=2; f.expected_set=some(f.initial_delay);
    check_value(f,"CVAMKJAAEAHMAI",false,0.0f); /* null map fails only set callvirt */

    /* Standalone reusable virtual just-trigger body returns actual bool,
     * rather than the discarded query result above. */
    f=fixture(); f.null_action_at=1;
    just_failures(f,"JA",false);
    f=fixture(); f.source_just=true; f.expected_set=some(f.initial_delay);
    just_failures(f,"JAAEAHMAIS",true);
    f.held=false; just_failures(f,"JAAEAH",true);
    f=fixture(); just_failures(f,"JAAEMK",false);
    f.contains[0]=true; f.gets[0]=some(1.0f); f.gets[1]=some(-1.0f); f.gets[2]=some(-0.25f);
    f.expected_set=some(-0.125f);
    just_failures(f,"JAAEMKMGMGAHMGADS",true);
    f.held=false; just_failures(f,"JAAEMKMGMGAH",true);
    f=fixture(); f.type=13; f.just_body=MARVEL_SOURCE_SCALAR_ID_STANDARD; f.current=true;
    just_failures(f,"JAARPQ",true);
    f.previous=true; just_failures(f,"JAARPQ",false);
    f.current=false; just_failures(f,"JAARP",false);
    f.reset=true; just_failures(f,"JAAR",false);
    f.reset=false; f.current=true; f.previous=false; f.null_action_at=1;
    just_failures(f,"JAPQ",true);

    /* No unneeded callback is required, and committed source mutation is not
     * rolled back if a later actual provider fails (checked per prefix above). */
    {
        f=fixture(); f.null_action_at=1; f.just_input=true; MarvelSourceInputScalarOps ops=ops_for(&f);
        float value=9; ops.read_repeat_map=0; ops.action_get_value=0; ops.resolve_id_just_body=0;
        assert(marvel_source_scalar_controller_get_value(&ops,&controller,&id,true,false,&value)&&value==0&&!strcmp(f.trace,"CVA")); ++checks;
    }
    {
        f=fixture(); MarvelSourceInputScalarOps ops=ops_for(&f); float value=9;
        ops.read_repeat_map=0; ops.resolve_id_just_body=0;
        assert(marvel_source_scalar_controller_get_value(&ops,&controller,&id,false,false,&value)&&value==f.returned_value&&!strcmp(f.trace,"CVAAX")); ++checks;
    }
    printf("PASS %u abstract scalar/repeat edge branch/order/failure checks\n",checks);
    return 0;
}
