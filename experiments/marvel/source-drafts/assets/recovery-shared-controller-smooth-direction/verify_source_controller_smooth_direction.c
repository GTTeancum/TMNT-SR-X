#include "marvel_source_input_direction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionController{int n;};
struct MarvelSourceDirectionId{int n;};
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{int n;};
static const MarvelSourceDirectionController ctl={1};static const MarvelSourceDirectionId id={1};
static const MarvelSourceDirectionAction actions[]={{0},{1},{2}};
static const MarvelSourceDirectionScalarId axes[]={{0},{1},{2},{3}};
typedef struct F{int32_t type,kind;MarvelSourceDirectionIdBody body;unsigned calls,fail,reads,null_at;char trace[32];}F;
static bool visit(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool action(void*ctx,const MarvelSourceDirectionId*i,const MarvelSourceDirectionAction**a){F*f=ctx;assert(i==&id&&f->reads<3);if(!visit(f,'A'))return false;*a=&actions[f->reads++];if(f->reads==f->null_at)*a=0;return true;}
static bool type(void*ctx,const MarvelSourceDirectionController*c,int32_t*t){F*f=ctx;assert(c==&ctl);if(!visit(f,'T'))return false;*t=f->type;return true;}
static bool body(void*ctx,const MarvelSourceDirectionId*i,MarvelSourceDirectionIdBody*b){F*f=ctx;assert(i==&id);if(!visit(f,'B'))return false;*b=f->body;return true;}
static bool axis(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis d,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(a==&actions[2]&&(unsigned)d<4);if(!visit(f,"RLUD"[d]))return false;*i=&axes[d];return true;}
static bool val(void*ctx,const MarvelSourceDirectionScalarId*i,int32_t t,bool just,bool smooth,float*v){F*f=ctx;assert(i==&axes[i->n]&&t==f->type&&!just&&smooth);if(!visit(f,"rlud"[i->n]))return false;const float values[]={.75f,.25f,.125f,.5f};*v=values[i->n];return true;}
static bool kind(void*ctx,const MarvelSourceDirectionAction*a,int32_t*k){F*f=ctx;assert(a==&actions[2]);if(!visit(f,'K'))return false;*k=f->kind;return true;}
static bool current(void*ctx,const MarvelSourceDirectionId*i,MarvelSourceDirectionVector*v){F*f=ctx;assert(i==&id);if(!visit(f,'C'))return false;*v=(MarvelSourceDirectionVector){2.25f,-3.5f};return true;}
static unsigned checks;
static void test(F f,const char*trace,bool ok,float x,float y){
    MarvelSourceInputDirectionOps ops={0};ops.ctx=&f;ops.read_direction_action=action;ops.get_controller_type=type;ops.resolve_id_body=body;
    ops.get_axis_id=axis;ops.get_scalar_value=val;ops.get_action_type=kind;ops.read_current_direction=current;
    /* Deliberately no IsSmooth scan, previous-state or input collection providers. */
    MarvelSourceDirectionVector out={91,-91};assert(marvel_source_controller_get_smooth_direction(&ops,&ctl,&id,&out)==ok);
    assert(!strcmp(trace,f.trace)&&out.x==(ok?x:91)&&out.y==(ok?y:-91));++checks;
}
static void all(F f,const char*trace,float x,float y){
    test(f,trace,true,x,y);
    for(unsigned i=0;trace[i];++i){char prefix[32]={0};memcpy(prefix,trace,i+1);f.fail=i+1;test(f,prefix,false,0,0);}
}
int main(void){
    F f={0};f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;f.type=5;f.kind=1;
    all(f,"ATBAARrLlUuDdK",.5f,-.375f);f.kind=0;all(f,"ATBAARrLlUuDdK",1,-1);
    f.null_at=1;all(f,"A",0,0);f.null_at=2;all(f,"ATBA",0,0);f.null_at=3;test(f,"ATBAA",false,0,0);f.null_at=0;
    f.body=MARVEL_SOURCE_DIRECTION_ID_STANDARD;f.type=5;all(f,"ATBAARrLlUuDdK",1,-1);
    f.type=13;all(f,"ATBC",2.25f,-3.5f);
    f.body=MARVEL_SOURCE_DIRECTION_ID_BASE;all(f,"ATBAARrLlUuDdK",1,-1);
    f.body=0;test(f,"ATB",false,0,0);
    printf("PASS %u representative original controller smooth-direction checks\n",checks);
}
