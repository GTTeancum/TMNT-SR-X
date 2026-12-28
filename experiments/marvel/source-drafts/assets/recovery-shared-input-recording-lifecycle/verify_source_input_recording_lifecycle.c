#include "marvel_source_input_recording_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceRecordedInputData{int n;};
struct MarvelSourceRecordedHeldInputData{int n;};
static const MarvelSourceScalarAction action={1};
static const MarvelSourceRecordedInputData owned[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9}};
static const MarvelSourceRecordedInputData supplied={11};
static const MarvelSourceRecordedHeldInputData held_dest={1},held_from={2};
typedef struct F{
    int own_type, supplied_type,route;
    unsigned visits,fail,owned_reads,null_owned_at,writes;
    bool null_held,hit;
    const MarvelSourceRecordedInputData *last;
    char trace[72];
}F;
static bool v(F*f,char c){assert(f->visits+1<sizeof f->trace);f->trace[f->visits++]=c;return f->visits!=f->fail;}
static bool own(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedInputData**d){F*f=ctx;assert(a==&action&&f->owned_reads<10);if(!v(f,'O'))return false;
    f->last=&owned[f->owned_reads++];*d=f->owned_reads==f->null_owned_at?0:f->last;return true;}
static bool data_type(void*ctx,const MarvelSourceRecordedInputData*d,int32_t*t){F*f=ctx;assert(d==&supplied||d==f->last);if(!v(f,d==&supplied?'t':'T'))return false;*t=d==&supplied?f->supplied_type:f->own_type;return true;}
static bool resolve(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceActionHeldBody*b){F*f=ctx;assert(a==&action);if(!v(f,'D'))return false;*b=MARVEL_SOURCE_ACTION_HELD_RECORDABLE;return true;}
static bool use(void*ctx,const MarvelSourceScalarAction*a,bool*b){F*f=ctx;assert(a==&action);if(!v(f,'U'))return false;*b=true;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool*b){F*f=ctx;assert(a==&action);if(!v(f,'R'))return false;*b=false;return true;}
static bool held_value(void*ctx,const MarvelSourceRecordedInputData*d,bool*b){F*f=ctx;assert(d==(f->route==0?f->last:&supplied));if(!v(f,'H'))return false;*b=f->hit;return true;}
static bool fresh(void*ctx,const MarvelSourceRecordedInputData*d,bool*b){F*f=ctx;assert(d==&supplied);if(!v(f,'J'))return false;*b=false;return true;}
static bool value(void*ctx,const MarvelSourceRecordedInputData*d,float*x){F*f=ctx;assert(d==&supplied);if(!v(f,'V'))return false;*x=.25f;return true;}
static bool value_just(void*ctx,const MarvelSourceRecordedInputData*d,float*x){F*f=ctx;assert(d==&supplied);if(!v(f,'Q'))return false;*x=.75f;return true;}
static bool set_hit(void*ctx,const MarvelSourceRecordedInputData*d,bool b){F*f=ctx;assert(d==(f->route==0?&supplied:f->last)&&b==f->hit);if(!v(f,'h'))return false;++f->writes;return true;}
static bool set_fresh(void*ctx,const MarvelSourceRecordedInputData*d,bool b){F*f=ctx;assert(d==(f->route==0?&supplied:f->last)&&!b);if(!v(f,'j'))return false;++f->writes;return true;}
static bool set_value(void*ctx,const MarvelSourceRecordedInputData*d,float x){F*f=ctx;assert(d==(f->route==0?&supplied:f->last)&&x==(f->route==0?0:.25f));if(!v(f,'v'))return false;++f->writes;return true;}
static bool set_value_just(void*ctx,const MarvelSourceRecordedInputData*d,float x){F*f=ctx;assert(d==(f->route==0?&supplied:f->last)&&x==(f->route==0?0:.75f));if(!v(f,'q'))return false;++f->writes;return true;}
static bool get_held(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceRecordedHeldInputData**d){F*f=ctx;assert(a==&action);if(!v(f,'G'))return false;*d=f->null_held?0:&held_dest;return true;}
static bool held_fresh(void*ctx,const MarvelSourceRecordedHeldInputData*d,bool*b){F*f=ctx;assert(d==&held_from);if(!v(f,'F'))return false;*b=f->hit;return true;}
static bool set_held(void*ctx,const MarvelSourceRecordedHeldInputData*d,bool b){F*f=ctx;assert(d==&held_dest&&b==(f->route==2?false:f->hit));if(!v(f,'f'))return false;++f->writes;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool ok,unsigned writes){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_was_just_reset=reset;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.get_recorded_data=own;
    e.get_use_recorded_data=use;e.get_recorded_just_triggered=fresh;e.get_held_recorded_data=get_held;e.get_held_recorded_just_triggered=held_fresh;
    MarvelSourceInputActionHeldOps h={0};h.edge=&e;h.resolve_action_held_body=resolve;h.get_recorded_triggered=held_value;
    MarvelSourceInputActionValueOps a={0};a.edge=&e;a.get_recorded_value=value;a.get_recorded_value_just_pressed=value_just;
    MarvelSourceInputRecordingLifecycleOps p={&h,&a,data_type,set_hit,set_fresh,set_value,set_value_just,set_held};
    bool got=f.route==0?marvel_source_recordable_action_record(&p,&action,8,&supplied):
        f.route==1?marvel_source_recordable_action_playback(&p,&action,&supplied):
        f.route==2?marvel_source_recordable_held_record(&p,&action,8):
        marvel_source_recordable_held_playback(&p,&action,&held_from);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.writes==writes);++checks;
}
static void all(F f,const char*trace){
    unsigned writes=0;for(unsigned i=0;trace[i];++i)if(strchr("hjvqf",trace[i]))++writes;
    run(f,trace,true,writes);writes=0;
    for(unsigned i=0;trace[i];++i){char prefix[72]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,prefix,false,writes);if(strchr("hjvqf",trace[i]))++writes;}
}
int main(void){
    F f={0};f.own_type=3;f.supplied_type=1;f.hit=true;
    all(f,"OTtOTDUOHhRjOTRvRq");
    f.route=1;all(f,"OTtOTOHhOJjOTOVvOQq");
    f.own_type=2;all(f,"OTtOTOTOHhOJjOTOT");
    f.own_type=1;all(f,"OTtOTOTOTOTOVvOQq");
    f.own_type=0;all(f,"OTtOTOTOTOT");
    f.own_type=3;f.null_owned_at=3;run(f,"OTtOTOH",false,0);f.null_owned_at=0;
    f.route=2;all(f,"GRf");f.null_held=true;run(f,"GR",false,0);f.null_held=false;
    f.route=3;all(f,"GFf");f.null_held=true;run(f,"GF",false,0);
    printf("PASS %u representative original recording lifecycle checks\n",checks);
}
