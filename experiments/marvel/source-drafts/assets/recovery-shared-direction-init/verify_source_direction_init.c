#include "marvel_source_direction_init.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionActionNameArray{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceRecordedDirectionData{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceInputDirectionEnumerator{int n;};
static const MarvelSourceDirectionAction action={1};
static const MarvelSourceDirectionActionNameArray arrays[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11}};
static const MarvelSourceInputSetName names[]={{0},{1},{2}};
static const MarvelSourceDirectionScalarId dir_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1},{2},{3}};
static const MarvelSourceDirectionContextManager context={1};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceRecordedDirectionData recorded={1};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputActionSetList sets={1};
static MarvelSourceInputSetEnumerator set_enum={1};
static const MarvelSourceInputDirectionCollection dirs={1};
static MarvelSourceInputDirectionEnumerator dir_enum={1};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F {
    unsigned calls,fail,array_reads,name_reads[4],constructs,writes,sets,notices,set_visits,dir_visits;
    int32_t idx;
    bool editor,serializing,null_array,direct,missing_ctor;
    const MarvelSourceInputSetName *source[4][2],*captured,*actual_id_name;
    const MarvelSourceDirectionActionNameArray *last_array;
    const MarvelSourceDirectionScalarId *axis;
    MarvelSourceDirectionActionInitBody body;
    const MarvelSourceDirectionInitOps *new_owner;
    char trace[80];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool read_array(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray**p){F*f=ctx;assert(a==&action&&f->array_reads<12);if(!v(f,'A'))return false;f->last_array=&arrays[f->array_reads++];*p=f->null_array?0:f->last_array;return true;}
static bool get_name(void*ctx,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName**n){F*f=ctx;assert(a==f->last_array&&i>=0&&i<4&&f->name_reads[i]<2);if(!v(f,'N'))return false;f->idx=i;f->captured=*n=f->source[i][f->name_reads[i]++];return true;}
static bool make_id(void*ctx,const MarvelSourceInputSetName*n,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(n==f->captured&&f->idx>=0&&f->idx<4);if(!v(f,'C'))return false;*i=&dir_ids[f->idx];++f->constructs;return true;}
static bool write_axis(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis axis,const MarvelSourceDirectionScalarId*i){F*f=ctx;assert(a==&action&&axis==order[f->idx]&&i==&dir_ids[f->idx]);if(!v(f,'W'))return false;f->axis=i;++f->writes;return true;}
static bool get_context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;if(!v(f,'Q'))return false;*c=&context;return true;}
static bool get_editor(void*ctx,const MarvelSourceDirectionContextManager*c,bool*b){F*f=ctx;assert(c==&context);if(!v(f,'E'))return false;*b=f->editor;return true;}
static bool get_manager(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&manager;return true;}
static bool serializing(void*ctx,const MarvelSourceInputActionManager*m,bool*b){F*f=ctx;assert(m==&manager);if(!v(f,'T'))return false;*b=f->serializing;return true;}
static bool get_axis(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis axis,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(a==&action&&axis==order[f->idx]);if(!v(f,'R'))return false;*i=f->axis;return true;}
static bool qualify(void*ctx,const MarvelSourceDirectionScalarId*d,const MarvelSourceScalarId**i){F*f=ctx;assert(d==f->axis);if(!v(f,'P'))return false;*i=&scalar_ids[d->n];return true;}
static bool id_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**n){F*f=ctx;assert(i==&scalar_ids[f->idx]);if(!v(f,'I'))return false;*n=f->actual_id_name;return true;}
static bool store_name(void*ctx,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName*n){F*f=ctx;assert(a==f->last_array&&i==f->idx&&n==f->actual_id_name);if(!v(f,'S'))return false;++f->sets;return true;}
static bool notify(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis axis){F*f=ctx;assert(a==&action&&axis==order[f->idx]);if(!v(f,'V'))return false;++f->notices;return true;}
static bool resolve(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionActionInitBody*b){F*f=ctx;assert(a==&action);if(!v(f,'D'))return false;*b=f->body;return true;}
static bool construct_recorded(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData**d){F*f=ctx;assert(a==&action);if(!v(f,'G'))return false;*d=&recorded;return true;}
static bool set_recorded(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData*d){F*f=ctx;assert(a==&action&&d==&recorded);return v(f,'H');}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&manager);if(!v(f,'l'))return false;*l=&sets;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**e){F*f=ctx;assert(l==&sets);if(!v(f,'b'))return false;*e=&set_enum;return true;}
static bool next_set(void*ctx,MarvelSourceInputSetEnumerator*e,bool*b){F*f=ctx;assert(e==&set_enum);if(!v(f,'n'))return false;*b=f->set_visits++==0;return true;}
static bool current_set(void*ctx,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**s){F*f=ctx;assert(e==&set_enum);if(!v(f,'t'))return false;*s=&set;return true;}
static bool dispose_set(void*ctx,MarvelSourceInputSetEnumerator*e){F*f=ctx;assert(e==&set_enum);return v(f,'z');}
static bool get_dirs(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**c){F*f=ctx;assert(s==&set);if(!v(f,'d'))return false;*c=&dirs;return true;}
static bool begin_dirs(void*ctx,const MarvelSourceInputDirectionCollection*c,MarvelSourceInputDirectionEnumerator**e){F*f=ctx;assert(c==&dirs);if(!v(f,'e'))return false;*e=&dir_enum;return true;}
static bool next_dir(void*ctx,MarvelSourceInputDirectionEnumerator*e,bool*b){F*f=ctx;assert(e==&dir_enum);if(!v(f,'m'))return false;*b=f->dir_visits++==0;return true;}
static bool current_dir(void*ctx,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**a){F*f=ctx;assert(e==&dir_enum);if(!v(f,'c'))return false;*a=&action;return true;}
static bool dispose_dir(void*ctx,MarvelSourceInputDirectionEnumerator*e){F*f=ctx;assert(e==&dir_enum);return v(f,'x');}
static bool child_init(void*ctx,const MarvelSourceDirectionAction*a){F*f=ctx;assert(a==&action);return marvel_source_direction_action_virtual_init(f->new_owner,a);}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,unsigned constructs,unsigned writes,unsigned stores,unsigned notices){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin_sets;owner.move_next_set=next_set;owner.current_set=current_set;owner.dispose_sets=dispose_set;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=id_name;lookup.get_directions=get_dirs;lookup.begin_directions=begin_dirs;lookup.move_next_direction=next_dir;lookup.current_direction=current_dir;lookup.dispose_directions=dispose_dir;
    MarvelSourceInputIdBindingOps id={0};id.lookup=&lookup;id.get_action_manager_singleton=get_manager;
    MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;direction.get_axis_id=get_axis;
    MarvelSourceDirectionActionSetBindingOps bind={&direction,&id,0,0,qualify};
    MarvelSourceDirectionInitOps ops={&bind,read_array,get_name,store_name,f.missing_ctor?0:make_id,write_axis,get_context,get_editor,serializing,notify,resolve,construct_recorded,set_recorded};
    f.new_owner=&ops;
    MarvelSourceInputActionInitOps init={&lookup,child_init};
    bool got=route==0?marvel_source_direction_action_init_base(&ops,&action):
        route==1?marvel_source_direction_action_set_axis(&ops,&action,order[f.idx],&dir_ids[f.idx]):
        route==2?marvel_source_direction_action_virtual_init(&ops,&action):
        marvel_source_input_action_manager_init(&init,&manager);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.constructs==constructs&&f.writes==writes&&f.sets==stores&&f.notices==notices);++checks;
}
int main(void){
    const char *base="ANANCWQEANANANCWQEAN";
    F f={0};f.source[0][0]=&names[0];f.source[0][1]=&names[1];f.source[2][0]=&names[2];f.source[2][1]=0;
    run(f,0,base,true,2,2,0,0);
    f.missing_ctor=true;run(f,0,"ANAN",false,0,0,0,0);f.missing_ctor=false;
    f.fail=5;run(f,0,"ANANC",false,0,0,0,0);f.fail=7;run(f,0,"ANANCWQ",false,1,1,0,0);f.fail=0;
    f.body=MARVEL_SOURCE_DIRECTION_ACTION_INIT_BASE;run(f,2,"DANANCWQEANANANCWQEAN",true,2,2,0,0);
    f.body=MARVEL_SOURCE_DIRECTION_ACTION_INIT_RECORDED;run(f,2,"DANANCWQEANANANCWQEANGH",true,2,2,0,0);
    run(f,3,"lbntdemcDANANCWQEANANANCWQEANGHmxnz",true,2,2,0,0);
    f.body=0;run(f,2,"D",false,0,0,0,0);
    f.editor=true;f.idx=1;f.serializing=true;run(f,1,"WQEMT",true,0,1,0,0);
    f.serializing=false;f.actual_id_name=0;run(f,1,"WQEMTARPISV",true,0,1,1,1);
    f.null_array=true;run(f,1,"WQEMTARPI",false,0,1,0,0);f.null_array=false;
    f.fail=10;run(f,1,"WQEMTARPIS",false,0,1,0,0);
    f.fail=11;run(f,1,"WQEMTARPISV",false,0,1,1,0);f.fail=0;
    f.editor=false;f.idx=3;run(f,1,"WQE",true,0,1,0,0);
    printf("PASS %u representative original direction Init checks\n",checks);
}
