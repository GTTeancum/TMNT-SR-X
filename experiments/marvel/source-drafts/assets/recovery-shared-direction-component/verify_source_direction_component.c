#include "marvel_source_input_direction.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionId { int n; };
struct MarvelSourceDirectionAction { int n; };
struct MarvelSourceDirectionScalarId { int n; };
static const MarvelSourceDirectionId id={1};
static const MarvelSourceDirectionAction action={2};
static const MarvelSourceDirectionScalarId axes[]={{0},{1},{2},{3}};
typedef struct F {
    int type, action_type, selector, body;
    bool just, smooth;
    unsigned refs, null_ref, calls, fail;
    bool null_axis;
    float value;
    char trace[20];
} F;
static bool visit(F *f,char c) { f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool read_action(void *ctx,const MarvelSourceDirectionId *i,const MarvelSourceDirectionAction **a){
    F *f=ctx;assert(i==&id); if(!visit(f,'A'))return false;
    *a=(++f->refs==f->null_ref)?0:&action;return true;
}
static bool resolve(void *ctx,const MarvelSourceDirectionId *i,MarvelSourceDirectionIdBody *body){
    F *f=ctx;assert(i==&id);if(!visit(f,'B'))return false;
    *body=(MarvelSourceDirectionIdBody)f->body;return true;
}
static bool axis(void *ctx,const MarvelSourceDirectionAction *a,MarvelSourceDirectionAxis which,const MarvelSourceDirectionScalarId **i){
    F *f=ctx;const MarvelSourceDirectionAxis wanted[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
    assert(a==&action&&f->selector>=0&&f->selector<4&&which==wanted[f->selector]);
    if(!visit(f,'X'))return false;
    *i=f->null_axis?0:&axes[f->selector];return true;
}
static bool scalar(void *ctx,const MarvelSourceDirectionScalarId *i,int32_t type,bool just,bool smooth,float *v){
    F *f=ctx;assert(i==&axes[f->selector]&&type==f->type&&just==f->just&&smooth==f->smooth);
    if(!visit(f,'V'))return false;
    *v=f->value;return true;
}
static bool kind(void *ctx,const MarvelSourceDirectionAction *a,int32_t *k){
    F *f=ctx;assert(a==&action);
    if(!visit(f,'K'))return false;
    *k=f->action_type;return true;
}
static unsigned checks;
static void test(F f,int route,const char *trace,bool ok,float expected){
    MarvelSourceInputDirectionOps ops={0}; float result=91.5f;
    ops.ctx=&f;ops.read_direction_action=read_action;ops.resolve_id_body=resolve;
    ops.get_axis_id=axis;ops.get_scalar_value=scalar;ops.get_action_type=kind;
    bool got=route==0?marvel_source_direction_action_component(&ops,&action,f.type,f.selector,f.just,f.smooth,&result):
        route==1?marvel_source_direction_id_base_component(&ops,&id,f.type,f.selector,f.just,f.smooth,&result):
        marvel_source_direction_id_virtual_component(&ops,&id,f.type,f.selector,f.just,f.smooth,&result);
    assert(got==ok&&!strcmp(f.trace,trace));
    assert(ok?(isnan(expected)?isnan(result):result==expected):result==91.5f);
    ++checks;
}
static void all(F f,int route,const char *trace,float v){
    test(f,route,trace,true,v);
    for(unsigned i=1;trace[i-1];++i){
        char prefix[20]={0};memcpy(prefix,trace,i);f.fail=i;test(f,route,prefix,false,0);
    }
}
int main(void){
    const float vals[]={0,-0.0f,.25f,-.25f,2.5f,-2.5f,INFINITY,-INFINITY,NAN};
    const char *traces[]={"XVK","AAXVK","BAAXVK"},*defaults[]={"K","AAK","BAAK"};
    for(int route=0;route<3;route++)for(int selector=-1;selector<=5;selector++)for(int kind=0;kind<2;kind++)
    for(int just=0;just<2;just++)for(int smooth=0;smooth<2;smooth++)for(unsigned i=0;i<sizeof vals/sizeof vals[0];i++){
        F f={0};f.selector=selector;f.action_type=kind;f.type=smooth?13:8;
        f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;f.just=just;f.smooth=smooth;f.value=vals[i];
        bool valid=selector>=0&&selector<4;
        const char *trace=valid?traces[route]:defaults[route];
        float v=valid?vals[i]:0;
        if(!kind&&isnan(v)){test(f,route,trace,false,0);continue;}
        if(!kind)v=(float)ceil(fabs(v))*(v>0?1:v<0?-1:0);
        all(f,route,trace,v);
    }
    F f={0};f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;f.null_ref=1;all(f,1,"A",0);all(f,2,"BA",0);
    f.null_ref=2;test(f,1,"AA",false,0);test(f,2,"BAA",false,0);
    f.null_ref=0;f.null_axis=true;test(f,0,"X",false,0);test(f,2,"BAAX",false,0);
    f.null_axis=false;
    for(int t=-1;t<14;t++)for(int s=-1;s<=5;s++){
        f.type=t;f.selector=s;f.body=MARVEL_SOURCE_DIRECTION_ID_STANDARD;test(f,2,"B",false,0);
        f.body=0;test(f,2,"B",false,0);
    }
    printf("PASS %u abstract direction component checks\n",checks);
}
