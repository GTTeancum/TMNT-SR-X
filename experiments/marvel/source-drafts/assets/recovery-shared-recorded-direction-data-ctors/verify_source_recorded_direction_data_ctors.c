#include "marvel_source_recorded_direction_data_ctors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceRecordedInputData{int n;};
struct MarvelSourceRecordedDirectionData{int n;};
static const MarvelSourceDirectionAction dir={1};
static const MarvelSourceRecordedDirectionData root={1};
static const MarvelSourceDirectionScalarId axis_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarAction actions[]={{0},{1},{2},{3},{4},{5},{6},{7}};
static const MarvelSourceRecordedInputData records[]={{0},{1},{2},{3},{4},{5},{6},{7}};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F{
    unsigned calls,fail,assert_limit,axis_visits,index,stores,type_reads,type_writes,constructs;
    unsigned miss_at,null_action_at,null_axis_at,null_record_at,cast_fail_at;
    bool changed_types,default_ctor,null_new;
    const MarvelSourceScalarAction *current_action;
    const MarvelSourceRecordedInputData *current_data,*stored[4],*type_target;
    char trace[96];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool object(void*ctx,const MarvelSourceRecordedDirectionData*d){F*f=ctx;assert(d==&root);return v(f,'O');}
static bool axis(void*ctx,const MarvelSourceDirectionAction*d,MarvelSourceDirectionAxis a,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(d==&dir);unsigned n=f->axis_visits;
    unsigned expected=n<f->assert_limit?n:n-f->assert_limit;assert(expected<4&&a==order[expected]);if(!v(f,'A'))return false;++f->axis_visits;f->index=expected;*i=f->axis_visits==f->null_axis_at?0:&axis_ids[expected];return true;}
static bool qualify(void*ctx,const MarvelSourceDirectionScalarId*d,const MarvelSourceScalarId**i){F*f=ctx;assert(d==&axis_ids[f->index]);if(!v(f,'Q'))return false;*i=&scalar_ids[d->n];return true;}
static bool read_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&scalar_ids[f->index]);if(!v(f,'R'))return false;
    f->current_action=*a=f->axis_visits==f->null_action_at?0:&actions[f->index+(f->axis_visits<=f->assert_limit?0:4)];return true;}
static bool cast(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceScalarAction**r){F*f=ctx;assert(a==f->current_action&&a);if(!v(f,'I'))return false;
    *r=f->axis_visits==f->miss_at?0:f->axis_visits==f->cast_fail_at?&actions[(a->n+1)%8]:a;return true;}
static bool get_data(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData**d){F*f=ctx;assert(a==f->current_action&&a==&actions[f->index+4]);if(!v(f,'G'))return false;
    f->current_data=*d=f->index+1==f->null_record_at?0:&records[f->index+4];return true;}
static bool store(void*ctx,const MarvelSourceRecordedDirectionData*d,MarvelSourceDirectionAxis a,const MarvelSourceRecordedInputData*r){F*f=ctx;assert(d==&root&&a==order[f->stores]&&r==f->current_data);if(!v(f,'S'))return false;f->stored[f->stores++]=r;return true;}
static bool read_axis_data(void*ctx,const MarvelSourceRecordedDirectionData*d,MarvelSourceDirectionAxis a,const MarvelSourceRecordedInputData**r){F*f=ctx;assert(d==&root&&f->stores==4&&a==order[f->type_reads]);if(!v(f,'D'))return false;
    unsigned i=f->type_reads++;f->type_target=*r=f->changed_types?&records[0]:f->stored[i];return true;}
static bool type(void*ctx,const MarvelSourceRecordedInputData*r,int32_t t){F*f=ctx;assert(r==f->type_target&&r&&t==1);if(!v(f,'T'))return false;++f->type_writes;return true;}
static bool construct(void*ctx,int32_t t,const MarvelSourceRecordedInputData**r){F*f=ctx;assert(t==1&&f->constructs<4);if(!v(f,'C'))return false;f->current_data=*r=f->null_new?0:&records[f->constructs];++f->constructs;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool ok,unsigned stores,unsigned types){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputIdBindingOps id={0};id.lookup=&lookup;MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;direction.get_axis_id=axis;
    MarvelSourceDirectionActionSetBindingOps bind={&direction,&id,0,0,qualify};
    MarvelSourceInputActionEdgeOps edges={0};edges.owner=&owner;edges.get_recorded_data=get_data;
    MarvelSourceRecordedDirectionDataCtorOps ops={&bind,&edges,object,cast,store,read_axis_data,type,construct};
    bool got=f.default_ctor?marvel_source_recorded_direction_data_ctor(&ops,&root):
        marvel_source_recorded_direction_data_ctor_from_action(&ops,&root,&dir);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.stores==stores&&f.type_writes==types);++checks;
}
int main(void){
    const char *full="OAQRIAQRIAQRIAQRIAQRIGSAQRIGSAQRIGSAQRIGSDTDTDTDT";
    F f={0};f.assert_limit=4;run(f,full,true,4,4);
    f.changed_types=true;run(f,full,true,4,4);f.changed_types=false;
    f.assert_limit=2;f.miss_at=2;run(f,"OAQRIAQRIAQRIGSAQRIGSAQRIGSAQRIGSDTDTDTDT",true,4,4);
    f.miss_at=0;f.null_action_at=2;run(f,"OAQRIAQRAQRIGSAQRIGSAQRIGSAQRIGSDTDTDTDT",true,4,4);
    f.null_action_at=0;f.assert_limit=4;f.null_record_at=1;run(f,"OAQRIAQRIAQRIAQRIAQRIGSAQRIGSAQRIGSAQRIGSD",false,4,0);
    f.changed_types=true;run(f,full,true,4,4);f.changed_types=false;f.null_record_at=0;
    f.null_axis_at=5;run(f,"OAQRIAQRIAQRIAQRIA",false,0,0);f.null_axis_at=0;
    f.miss_at=5;run(f,"OAQRIAQRIAQRIAQRIAQRI",false,0,0);f.miss_at=0;
    f.cast_fail_at=1;run(f,"OAQRI",false,0,0);f.cast_fail_at=0;
    f.fail=23;run(f,"OAQRIAQRIAQRIAQRIAQRIGS",false,0,0);f.fail=0;
    f.default_ctor=true;run(f,"OCSCSCSCS",true,4,0);
    f.null_new=true;run(f,"OC",false,0,0);f.null_new=false;
    f.fail=7;run(f,"OCSCSCS",false,2,0);
    printf("PASS %u representative original recorded direction data constructor checks\n",checks);
}
