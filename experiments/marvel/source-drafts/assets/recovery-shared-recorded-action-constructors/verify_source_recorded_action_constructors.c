#include "marvel_source_recorded_action_constructors.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceRecordedInputData{int n;};
struct MarvelSourceScalarAction{int n;};
static const MarvelSourceRecordedInputData data={1};
static const MarvelSourceScalarAction action={1};
typedef struct F{
    unsigned calls,fail,writes;
    int32_t type,stored_type;
    bool null_reservation,direct_set;
    const MarvelSourceRecordedInputData *published;
    char trace[16];
}F;
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool write_type(void*ctx,const MarvelSourceRecordedInputData*d,int32_t t){
    F*f=ctx;assert(d==&data&&t==(f->direct_set||f->writes?f->type:3));if(!v(f,'T'))return false;
    f->stored_type=t;++f->writes;return true;}
static bool object(void*ctx,const MarvelSourceRecordedInputData*d){
    F*f=ctx;assert(d==&data&&f->writes==1&&f->stored_type==3);return v(f,'O');}
static bool reserve(void*ctx,const MarvelSourceRecordedInputData**d){
    F*f=ctx;if(!v(f,'R'))return false;*d=f->null_reservation?0:&data;return true;}
static bool publish(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData*d){
    F*f=ctx;assert(a==&action&&d==&data&&f->stored_type==2&&f->writes==2);if(!v(f,'P'))return false;f->published=d;return true;}
static bool base(void*ctx,const MarvelSourceScalarAction*a){F*f=ctx;assert(a==&action&&f->published==&data);return v(f,'B');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,unsigned writes,bool published,int32_t stored){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&life;MarvelSourceInputActionEdgeOps edge={0};edge.owner=&o;
    MarvelSourceRecordedActionCtorOps ops={&edge,write_type,object,reserve,publish,base};
    f.stored_type=99;f.direct_set=route==0;
    bool got=route==0?marvel_source_recorded_action_data_set_type(&ops,&data,f.type):
        route==1?marvel_source_recorded_action_data_ctor(&ops,&data,f.type):
        marvel_source_recordable_action_ctor(&ops,&action);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.writes==writes&&f.published==(published?&data:0)&&f.stored_type==stored);++checks;
}
int main(void){
    F f={0};f.type=INT_MIN;run(f,0,"T",true,1,false,INT_MIN);run(f,1,"TOT",true,2,false,INT_MIN);
    f.type=3;run(f,1,"TOT",true,2,false,3);
    f.type=2;run(f,2,"RTOTPB",true,2,true,2);
    f.fail=1;run(f,2,"R",false,0,false,99);f.fail=2;run(f,2,"RT",false,0,false,99);
    f.fail=3;run(f,2,"RTO",false,1,false,3);f.fail=4;run(f,2,"RTOT",false,1,false,3);
    f.fail=5;run(f,2,"RTOTP",false,2,false,2);f.fail=6;run(f,2,"RTOTPB",false,2,true,2);
    f.fail=0;f.null_reservation=true;run(f,2,"R",false,0,false,99);
    printf("PASS %u representative original ordinary recorded action constructor checks\n",checks);
}
