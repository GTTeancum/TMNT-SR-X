#include "marvel_source_input_data_ctor.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionInputData{int n;};
static const MarvelSourceDirectionInputData data={1};
typedef struct F {
    unsigned calls,fail,defaults_written;
    int32_t axis,source,id,combo,defaults[4];
    uint32_t deadzone_bits;
    bool smooth,swap;
    char trace[20];
}F;
static uint32_t bits(float x){uint32_t u;memcpy(&u,&x,sizeof u);return u;}
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool axis(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataEditorField field,int32_t x){F*f=ctx;assert(d==&data&&field==MARVEL_SOURCE_INPUT_DATA_AXIS&&x==2);if(!v(f,'A'))return false;f->axis=x;return true;}
static bool source(void*ctx,const MarvelSourceDirectionInputData*d,int32_t x){F*f=ctx;assert(d==&data&&x==4);if(!v(f,'S'))return false;f->source=x;return true;}
static bool id(void*ctx,const MarvelSourceDirectionInputData*d,int32_t x){F*f=ctx;assert(d==&data&&x==-1);if(!v(f,'I'))return false;f->id=x;return true;}
static bool smooth(void*ctx,const MarvelSourceDirectionInputData*d,bool x){F*f=ctx;assert(d==&data);if(!v(f,'M'))return false;f->smooth=x;return true;}
static bool deadzone(void*ctx,const MarvelSourceDirectionInputData*d,float x){F*f=ctx;assert(d==&data);if(!v(f,'D'))return false;f->deadzone_bits=bits(x);return true;}
static bool combo(void*ctx,const MarvelSourceDirectionInputData*d,int32_t x){F*f=ctx;assert(d==&data);if(!v(f,'G'))return false;f->combo=x;return true;}
static bool swap(void*ctx,const MarvelSourceDirectionInputData*d,bool x){F*f=ctx;assert(d==&data);if(!v(f,'X'))return false;f->swap=x;return true;}
static bool write_default(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataDefaultBinding field,int32_t x){F*f=ctx;assert(d==&data&&(unsigned)field<4);if(!v(f,"abcd"[field]))return false;f->defaults[field]=x;++f->defaults_written;return true;}
static bool read_default(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataDefaultBinding field,int32_t*x){F*f=ctx;assert(d==&data&&(unsigned)field<4);if(!v(f,"ABCD"[field]))return false;*x=f->defaults[field];return true;}
static bool object(void*ctx,const MarvelSourceDirectionInputData*d){F*f=ctx;assert(d==&data&&f->axis==2&&f->source==4&&f->id==-1&&f->deadzone_bits==UINT32_C(0x3e99999a)&&f->combo==-1&&f->defaults_written==4);return v(f,'O');}
static unsigned checks;
static void check(int route,unsigned fail,const char*trace,bool ok,int32_t value,MarvelSourceInputDataDefaultBinding field){
    F f={0};f.fail=fail;f.axis=f.source=f.id=f.combo=99;f.deadzone_bits=UINT32_C(0xdeadbeef);
    for(unsigned i=0;i<4;++i)f.defaults[i]=99;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;
    MarvelSourceActionInputBindingsOps bindings={0};bindings.owner=&owner;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;
    MarvelSourceInputButtonMappingOps map={0};map.bindings=&bindings;map.edges=&edge;
    MarvelSourceInputActionManagerCtorOps mgr={0};mgr.owner=&owner;
    MarvelSourceInputDataMetadataOps metadata={0};metadata.mapping=&map;metadata.manager=&mgr;metadata.write_editor_field=axis;metadata.write_source=source;metadata.write_input_id=id;
    MarvelSourceInputDataCtorOps ops={&metadata,smooth,deadzone,combo,swap,read_default,write_default,object};
    int32_t out=123;
    bool got=route==0?marvel_source_input_data_ctor(&ops,&data):
        route==1?marvel_source_input_data_set_smooth(&ops,&data,true):
        route==2?marvel_source_input_data_set_deadzone(&ops,&data,-2.5f):
        route==3?marvel_source_input_data_set_combo_group(&ops,&data,value):
        route==4?marvel_source_input_data_set_swap_a_and_b(&ops,&data,true):
        route==5?marvel_source_input_data_set_default_binding(&ops,&data,field,value):
        marvel_source_input_data_get_default_binding(&ops,&data,field,&out);
    assert(got==ok&&!strcmp(trace,f.trace));
    if(route==0){
        unsigned completed=ok?10:fail?fail-1:0;
        assert(f.axis==(completed>=1?2:99)&&f.source==(completed>=2?4:99)&&f.id==(completed>=3?-1:99));
        assert(f.deadzone_bits==(completed>=4?UINT32_C(0x3e99999a):UINT32_C(0xdeadbeef))&&f.combo==(completed>=5?-1:99));
        for(unsigned i=0;i<4;++i)assert(f.defaults[i]==(completed>=6+i?(i<2?17:10):99));
        assert(!f.smooth&&!f.swap); /* no explicit ctor writes to absent source fields */
    } else if(route==1)assert(f.smooth==ok);
    else if(route==2)assert(f.deadzone_bits==(ok?bits(-2.5f):UINT32_C(0xdeadbeef)));
    else if(route==3)assert(f.combo==(ok?value:99));
    else if(route==4)assert(f.swap==ok);
    else if(route==5&&ok)assert(f.defaults[field]==value);
    else if(route==6)assert(out==(ok?99:123));
    ++checks;
}
int main(void){
    const char *full="ASIDGabcdO";check(0,0,full,true,0,0);
    for(unsigned i=0;full[i];++i){char p[20]={0};memcpy(p,full,i+1);check(0,i+1,p,false,0,0);}
    check(1,0,"M",true,0,0);check(2,0,"D",true,0,0);check(3,0,"G",true,INT_MIN,0);check(4,0,"X",true,0,0);
    for(int i=0;i<4;++i){char w[2]={"abcd"[i],0},r[2]={"ABCD"[i],0};check(5,0,w,true,INT_MAX,(MarvelSourceInputDataDefaultBinding)i);check(6,0,r,true,0,(MarvelSourceInputDataDefaultBinding)i);}
    check(6,1,"A",false,0,0);check(5,0,"",false,0,(MarvelSourceInputDataDefaultBinding)-1);
    printf("PASS %u representative original InputData ctor/default metadata checks\n",checks);
}
