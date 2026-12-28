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
    bool null_action,missing_tick,missing_read,missing_get,duplicate;
    unsigned mask, calls, fail, axis_visits, ticks;
    int32_t type;
    uint64_t handle;
    float dt;
    char trace[32];
    const MarvelSourceDirectionScalarId *last;
} F;
static bool visit(F *f,char c){assert(f->calls<31);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
static bool getter(void *ctx,const MarvelSourceDirectionAction *a,MarvelSourceDirectionAxis axis,const MarvelSourceDirectionScalarId **i){
    F *f=ctx;assert(a==&action&&f->axis_visits<4&&axis==order[f->axis_visits]);
    unsigned n=f->axis_visits++;
    if(!visit(f,"UDLR"[n]))return false;
    f->last=*i=(f->mask&(1u<<n))?&axes[f->duplicate?0:n]:0;
    return true;
}
static bool action_get(void *ctx,const MarvelSourceDirectionId *i,const MarvelSourceDirectionAction **a){
    F *f=ctx;assert(i==&id);if(!visit(f,'A'))return false;
    *a=f->null_action?0:&action;return true;
}
static bool scalar_tick(void *ctx,const MarvelSourceDirectionScalarId *i,int32_t t,uint64_t h,float dt){
    F *f=ctx;assert(i&&i==f->last&&t==f->type&&h==f->handle);
    assert(memcmp(&dt,&f->dt,sizeof dt)==0);
    if(!visit(f,"udlr"[f->axis_visits-1]))return false;
    ++f->ticks;return true;
}
static unsigned checks;
static void run(F f,bool id_route,const char *trace,bool ok,unsigned ticks){
    MarvelSourceInputDirectionOps d={0};MarvelSourceInputDirectionTickOps o={&d,f.missing_tick?0:scalar_tick};
    d.ctx=&f;d.get_axis_id=f.missing_get?0:getter;d.read_direction_action=f.missing_read?0:action_get;
    bool got=id_route?marvel_source_direction_id_base_tick(&o,&id,f.type,f.handle,f.dt):
        marvel_source_direction_action_tick(&o,&action,f.type,f.handle,f.dt);
    assert(got==ok&&!strcmp(trace,f.trace)&&ticks==f.ticks);++checks;
}
static void all(F f,bool id_route){
    char trace[32]={0};unsigned n=0,ticks=0;
    if(id_route&&f.type==MARVEL_SOURCE_DIRECTION_NETWORK){run(f,true,"",true,0);return;}
    if(id_route)trace[n++]='A';
    for(unsigned i=0;i<4;i++){trace[n++]="UDLR"[i];if(f.mask&(1u<<i)){trace[n++]="udlr"[i];++ticks;}}
    run(f,id_route,trace,true,ticks);
    ticks=0;
    for(unsigned i=0;i<n;i++){char prefix[32]={0};memcpy(prefix,trace,i+1);f.fail=i+1;
        run(f,id_route,prefix,false,ticks);
        if(strchr("udlr",trace[i]))++ticks;
    }
}
int main(void){
    const float times[]={0,-.0f,.03125f,-.125f,INFINITY,NAN};
    for(int t=-1;t<=13;t++)for(unsigned m=0;m<16;m++)for(unsigned i=0;i<sizeof times/sizeof times[0];i++)
    for(int duplicate=0;duplicate<2;duplicate++)for(int route=0;route<2;route++){
        F f={0};f.type=t;f.mask=m;f.dt=times[i];f.handle=duplicate?UINT64_C(0xfedcba9876543210):0;f.duplicate=duplicate;
        all(f,route);
    }
    F f={0};f.null_action=true;run(f,true,"A",false,0);
    f.type=8;f.missing_get=true;f.missing_read=true;f.missing_tick=true;run(f,true,"",true,0);
    f.type=0;run(f,true,"",false,0);run(f,false,"",false,0);
    f.missing_get=f.missing_read=f.null_action=false;run(f,true,"AUDLR",true,0);
    f.mask=8;run(f,true,"AUDLR",false,0);
    printf("PASS %u abstract direction tick checks\n",checks);
}
