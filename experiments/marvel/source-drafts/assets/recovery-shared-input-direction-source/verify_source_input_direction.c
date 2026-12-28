#include "marvel_source_input_direction.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identity sentinels and provider results; no runtime input
 * or controller objects, gameplay, or source authority are instantiated. */
struct MarvelSourceDirectionController { int identity; };
struct MarvelSourceDirectionId { int identity; };
struct MarvelSourceDirectionAction { int identity; };
struct MarvelSourceDirectionScalarId { int identity; };
struct MarvelSourceDirectionScalarAction { int identity; };
struct MarvelSourceDirectionInputs { int identity; };
struct MarvelSourceDirectionEnumerator { int identity; };
struct MarvelSourceDirectionInputData { int identity; };
static const MarvelSourceDirectionController controller = {1};
static const MarvelSourceDirectionId direction_id = {2};
static const MarvelSourceDirectionAction actions[] = {{3},{4},{5},{6}};
static const MarvelSourceDirectionScalarId axis_ids[] = {{0},{1},{2},{3}};
static const MarvelSourceDirectionScalarId first_up = {4}, second_up = {5};
static const MarvelSourceDirectionScalarAction up_action = {7};
static const MarvelSourceDirectionInputs inputs = {8};
static MarvelSourceDirectionEnumerator enumerator = {9};
static const MarvelSourceDirectionInputData data[] = {{0},{1},{2}};

typedef struct Fixture {
    int32_t direction_type, smooth_type, action_type;
    MarvelSourceDirectionIdBody body;
    const MarvelSourceDirectionAction *refs[4];
    const MarvelSourceDirectionScalarId *smooth_up[2];
    const MarvelSourceDirectionScalarId *axis[4];
    const MarvelSourceDirectionScalarAction *smooth_ref;
    bool smooth_rows[3];
    unsigned rows;
    float axis_values[4];
    float previous_length_squared;
    MarvelSourceDirectionVector current;
    bool just, expected_smooth;
    unsigned calls, fail_at, ref_reads, type_reads, up_reads, next_row, dispositions;
    char trace[64];
} Fixture;
static bool visit(Fixture *f, char c)
{
    assert(f->calls + 1 < sizeof f->trace);
    f->trace[f->calls++] = c;
    f->trace[f->calls] = 0;
    return f->calls != f->fail_at;
}
static bool controller_type(void *ctx, const MarvelSourceDirectionController *c, int32_t *t)
{
    Fixture *f=ctx; assert(c==&controller && f->type_reads<2);
    if (!visit(f,'T')) return false;
    *t=f->type_reads++ ? f->smooth_type : f->direction_type;
    return true;
}
static bool direction_action(void *ctx, const MarvelSourceDirectionId *i, const MarvelSourceDirectionAction **a)
{
    Fixture *f=ctx; assert(i==&direction_id && f->ref_reads<4);
    if (!visit(f,'A')) return false;
    *a=f->refs[f->ref_reads++];
    return true;
}
static bool id_body(void *ctx, const MarvelSourceDirectionId *i, MarvelSourceDirectionIdBody *b)
{
    Fixture *f=ctx; assert(i==&direction_id);
    if (!visit(f,'I')) return false;
    *b=f->body; return true;
}
static bool axis_id(void *ctx, const MarvelSourceDirectionAction *a, MarvelSourceDirectionAxis axis, const MarvelSourceDirectionScalarId **id)
{
    Fixture *f=ctx; assert((unsigned)axis<4);
    const char ids[]="RLUD";
    if (a==&actions[1]) {
        assert(axis==MARVEL_SOURCE_DIRECTION_UP && f->up_reads<2);
        if (!visit(f,'U')) return false;
        *id=f->smooth_up[f->up_reads++]; return true;
    }
    assert(a==&actions[3]);
    if (!visit(f,ids[axis])) return false;
    *id=f->axis[axis]; return true;
}
static bool scalar_value(void *ctx, const MarvelSourceDirectionScalarId *id, int32_t type, bool just, bool smooth, float *value)
{
    Fixture *f=ctx; const char ids[]="rlud";
    assert(id->identity>=0 && id->identity<4 && id==f->axis[id->identity]);
    assert(type==f->direction_type && just==f->just && smooth==f->expected_smooth);
    if (!visit(f,ids[id->identity])) return false;
    *value=f->axis_values[id->identity]; return true;
}
static bool action_type(void *ctx, const MarvelSourceDirectionAction *a, int32_t *type)
{
    Fixture *f=ctx; assert(a==&actions[3]);
    if (!visit(f,'K')) return false;
    *type=f->action_type; return true;
}
static bool scalar_action(void *ctx, const MarvelSourceDirectionScalarId *id, const MarvelSourceDirectionScalarAction **a)
{
    Fixture *f=ctx; assert(id==&second_up);
    if (!visit(f,'F')) return false;
    *a=f->smooth_ref; return true;
}
static bool get_inputs(void *ctx, const MarvelSourceDirectionScalarAction *a, int32_t type, const MarvelSourceDirectionInputs **out)
{
    Fixture *f=ctx; assert(a==&up_action);
    const int32_t expected=f->smooth_type==8 || f->smooth_type==9 ? 0 : f->smooth_type;
    assert(type==expected);
    if (!visit(f,'G')) return false;
    *out=&inputs; return true;
}
static bool begin_inputs(void *ctx, const MarvelSourceDirectionInputs *i, MarvelSourceDirectionEnumerator **out)
{
    Fixture *f=ctx; assert(i==&inputs);
    if (!visit(f,'E')) return false;
    *out=&enumerator; return true;
}
static bool move_next(void *ctx, MarvelSourceDirectionEnumerator *e, bool *next)
{
    Fixture *f=ctx; assert(e==&enumerator);
    if (!visit(f,'M')) return false;
    *next=f->next_row<f->rows;
    return true;
}
static bool current(void *ctx, MarvelSourceDirectionEnumerator *e, const MarvelSourceDirectionInputData **out)
{
    Fixture *f=ctx; assert(e==&enumerator && f->next_row<f->rows);
    if (!visit(f,'C')) return false;
    *out=&data[f->next_row]; return true;
}
static bool get_smooth(void *ctx, const MarvelSourceDirectionInputData *i, bool *out)
{
    Fixture *f=ctx; assert(i==&data[f->next_row]);
    if (!visit(f,'S')) return false;
    *out=f->smooth_rows[f->next_row++]; return true;
}
static bool dispose(void *ctx, MarvelSourceDirectionEnumerator *e)
{
    Fixture *f=ctx; assert(e==&enumerator && f->dispositions==0);
    ++f->dispositions;
    return visit(f,'X');
}
static bool previous_length(void *ctx, const MarvelSourceDirectionId *id, float *out)
{
    Fixture *f=ctx; assert(id==&direction_id);
    if (!visit(f,'P')) return false;
    *out=f->previous_length_squared; return true;
}
static bool current_direction(void *ctx, const MarvelSourceDirectionId *id, MarvelSourceDirectionVector *out)
{
    Fixture *f=ctx; assert(id==&direction_id);
    if (!visit(f,'V')) return false;
    *out=f->current; return true;
}
static MarvelSourceInputDirectionOps ops_for(Fixture *f)
{
    MarvelSourceInputDirectionOps ops={f,controller_type,direction_action,id_body,axis_id,scalar_value,action_type,scalar_action,get_inputs,begin_inputs,move_next,current,get_smooth,dispose,previous_length,current_direction};
    return ops;
}
static Fixture fixture(void)
{
    Fixture f={0};
    f.direction_type=2; f.smooth_type=9; f.action_type=1;
    f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;
    for (unsigned i=0;i<4;++i) {f.refs[i]=&actions[i]; f.axis[i]=&axis_ids[i];}
    f.smooth_up[0]=&first_up; f.smooth_up[1]=&second_up; f.smooth_ref=&up_action;
    f.rows=2; f.smooth_rows[1]=true; f.expected_smooth=true;
    f.axis_values[0]=1.25f; f.axis_values[1]=0.5f; f.axis_values[2]=-0.25f; f.axis_values[3]=0.5f;
    f.current.x=-3.0f; f.current.y=2.5f;
    return f;
}
static bool equal(float a,float b) { return (isnan(a)&&isnan(b)) || (a==b && (!a ? signbit(a)==signbit(b) : true)); }
static unsigned checks;
static void check(Fixture f,const char *trace,bool ok,float x,float y)
{
    for (int mouse=0;mouse<2;++mouse) {
        Fixture local=f; MarvelSourceInputDirectionOps ops=ops_for(&local);
        MarvelSourceDirectionVector result={42.25f,-42.25f};
        assert(marvel_source_controller_get_direction(&ops,&controller,&direction_id,local.just,mouse!=0,&result)==ok);
        assert(equal(result.x,ok?x:42.25f) && equal(result.y,ok?y:-42.25f));
        assert(!strcmp(local.trace,trace));
        assert(local.dispositions==(strchr(trace,'X')!=0));
        ++checks;
    }
}
static void with_failures(Fixture f,const char *trace,float x,float y)
{
    check(f,trace,true,x,y);
    /* A failed callback after successful enumerator begin but before dispose
     * still visits source finally. Other failures stop at the callback. */
    const char *begin=strchr(trace,'E'), *finish=strchr(trace,'X');
    for (unsigned i=1;trace[i-1];++i) {
        char prefix[64]={0}; memcpy(prefix,trace,i);
        if (begin && finish && trace+i-1>begin && trace+i-1<finish) prefix[i]='X';
        f.fail_at=i; check(f,prefix,false,0,0);
    }
}
int main(void)
{
    const char *full="ATATUUFGEMCSMCSXIAARrLlUuDdK";
    Fixture f=fixture();
    with_failures(f,full,0.75f,-0.75f);
    f.action_type=0; f.just=true;
    with_failures(f,full,1.0f,-1.0f);
    f.axis_values[0]=3.25f; f.axis_values[1]=0.0f;
    f.axis_values[2]=0.0f; f.axis_values[3]=2.125f;
    with_failures(f,full,4.0f,-3.0f); /* no clamping/normalization */
    f.axis_values[0]=-0.0f; f.axis_values[1]=0.0f;
    f.axis_values[2]=0.0f; f.axis_values[3]=0.0f;
    check(f,full,true,0.0f,0.0f);
    f.axis_values[0]=INFINITY; f.axis_values[1]=0.0f;
    check(f,full,true,INFINITY,0.0f);
    f.axis_values[0]=NAN;
    check(f,full,false,0,0);
    f.action_type=1;
    check(f,full,true,NAN,0.0f);

    /* Actual controller type lookup is repeated. Smooth's network/debug map
     * affects only its own underlying GetInputs, not scalar value arguments. */
    f=fixture(); f.smooth_type=8; f.direction_type=9;
    with_failures(f,full,0.75f,-0.75f);
    f=fixture(); f.smooth_type=7; f.direction_type=4;
    with_failures(f,full,0.75f,-0.75f);
    f.body=MARVEL_SOURCE_DIRECTION_ID_STANDARD;
    with_failures(f,full,0.75f,-0.75f);
    f=fixture(); f.smooth_rows[0]=true;
    with_failures(f,"ATATUUFGEMCSXIAARrLlUuDdK",0.75f,-0.75f);
    f=fixture(); f.smooth_rows[1]=false; f.expected_smooth=false;
    with_failures(f,"ATATUUFGEMCSMCSMXIAARrLlUuDdK",0.75f,-0.75f);
    f.rows=0;
    with_failures(f,"ATATUUFGEMXIAARrLlUuDdK",0.75f,-0.75f);
    f=fixture(); f.smooth_up[0]=0; f.expected_smooth=false;
    with_failures(f,"ATATUIAARrLlUuDdK",0.75f,-0.75f);
    f=fixture(); f.refs[0]=0;
    with_failures(f,"A",0.0f,0.0f);
    f=fixture(); f.refs[1]=0;
    check(f,"ATAT",false,0,0); /* both type getters before null callvirt */
    f=fixture(); f.refs[2]=0;
    with_failures(f,"ATATUUFGEMCSMCSXIA",0.0f,0.0f);
    f=fixture(); f.refs[3]=0;
    check(f,"ATATUUFGEMCSMCSXIAA",false,0,0);
    f=fixture(); f.smooth_up[1]=0;
    check(f,"ATATUU",false,0,0);
    f=fixture(); f.smooth_ref=0;
    check(f,"ATATUUF",false,0,0);
    f=fixture(); f.axis[2]=0;
    check(f,"ATATUUFGEMCSMCSXIAARrLlU",false,0,0);
    f=fixture(); f.body=(MarvelSourceDirectionIdBody)0;
    check(f,"ATATUUFGEMCSMCSXI",false,0,0);

    f=fixture(); f.direction_type=13; f.body=MARVEL_SOURCE_DIRECTION_ID_STANDARD;
    with_failures(f,"ATATUUFGEMCSMCSXIV",-3.0f,2.5f);
    f.just=true;
    with_failures(f,"ATATUUFGEMCSMCSXIPV",-3.0f,2.5f);
    f.previous_length_squared=0.25f;
    with_failures(f,"ATATUUFGEMCSMCSXIP",0.0f,0.0f);
    f.previous_length_squared=NAN; /* IL bne.un: unordered also goes zero */
    check(f,"ATATUUFGEMCSMCSXIP",true,0.0f,0.0f);
    f=fixture(); f.direction_type=13; f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;
    with_failures(f,full,0.75f,-0.75f);

    /* Unreached provider absence must not be mistaken for a real zero. */
    {
        f=fixture(); f.refs[0]=0; MarvelSourceInputDirectionOps ops=ops_for(&f);
        MarvelSourceDirectionVector out={9,9};
        ops.get_controller_type=0; ops.get_axis_id=0; ops.resolve_id_body=0;
        assert(marvel_source_controller_get_direction(&ops,&controller,&direction_id,false,false,&out)&&out.x==0&&out.y==0&&!strcmp(f.trace,"A")); ++checks;
    }
    {
        f=fixture(); MarvelSourceInputDirectionOps ops=ops_for(&f);
        MarvelSourceDirectionVector out={9,9}; ops.get_controller_type=0;
        assert(!marvel_source_controller_get_direction(&ops,&controller,&direction_id,false,false,&out)&&out.x==9&&out.y==9&&!strcmp(f.trace,"A")); ++checks;
    }
    printf("PASS %u abstract direction branch/order/failure checks\n",checks);
    return 0;
}
