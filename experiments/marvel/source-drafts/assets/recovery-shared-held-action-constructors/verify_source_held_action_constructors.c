#include "marvel_source_held_action_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputActionLocId{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
struct MarvelSourceActionObservableInputCollection{int n;};
struct MarvelSourceInputCollectionChangedDelegate{int n;};
static const MarvelSourceScalarAction action={1};
static const MarvelSourceBaseInputAction base={1};
static const MarvelSourceInputActionLocId loc={1};
static const MarvelSourceActionCustomInputArray arrays[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10}};
static const MarvelSourceDirectionInputs lists[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9}};
static const MarvelSourceActionDefaultInputCollection defaults[]={{0},{1}};
static const MarvelSourceActionObservableInputCollection collection={1};
static const MarvelSourceInputCollectionChangedDelegate handler={1};
typedef struct F{
    unsigned calls,fail,reads,lists,stores;
    unsigned null_array_at;
    bool null_default,null_collection,missing_loc,published_default,subscribed;
    const MarvelSourceActionCustomInputArray *last_array;
    const MarvelSourceDirectionInputs *last_list;
    char trace[96]; float initial,repeat; bool held_data;
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool qualify(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceBaseInputAction**b){F*f=ctx;assert(a==&action);if(!v(f,'Q'))return false;*b=&base;return true;}
static bool loc_ctor(void*ctx,const MarvelSourceInputActionLocId**l){F*f=ctx;if(!v(f,'L'))return false;*l=f->missing_loc?0:&loc;return true;}
static bool loc_store(void*ctx,const MarvelSourceBaseInputAction*b,const MarvelSourceInputActionLocId*l){F*f=ctx;assert(b==&base&&l==&loc);return v(f,'F');}
static bool object(void*ctx,const MarvelSourceBaseInputAction*b){F*f=ctx;assert(b==&base);return v(f,'O');}
static bool notify(void*ctx,const MarvelSourceBaseInputAction*b){F*f=ctx;assert(b==&base);return v(f,'N');}
static bool new_array(void*ctx,int32_t n,const MarvelSourceActionCustomInputArray**a){F*f=ctx;assert(n==10);if(!v(f,'A'))return false;*a=&arrays[0];return true;}
static bool write_array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray*p){F*f=ctx;assert(a==&action&&p==&arrays[0]);return v(f,'W');}
static bool read_array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&action&&f->reads<10);if(!v(f,'R'))return false;
    f->last_array=&arrays[++f->reads];*p=f->reads==f->null_array_at?0:f->last_array;return true;}
static bool make_list(void*ctx,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(f->lists<10);if(!v(f,'C'))return false;f->last_list=*p=&lists[f->lists++];return true;}
static bool store_list(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t i,const MarvelSourceDirectionInputs*p){F*f=ctx;assert(a==f->last_array&&p==f->last_list&&i==(int32_t)f->stores);if(!v(f,'S'))return false;++f->stores;return true;}
static bool make_default(void*ctx,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;if(!v(f,'D'))return false;*p=&defaults[0];return true;}
static bool store_default(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection*p){F*f=ctx;assert(a==&action&&p==&defaults[0]);if(!v(f,'P'))return false;f->published_default=true;return true;}
static bool get_default(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;assert(a==&action&&f->published_default);if(!v(f,'G'))return false;*p=f->null_default?0:&defaults[1];return true;}
static bool get_collection(void*ctx,const MarvelSourceActionDefaultInputCollection*d,const MarvelSourceActionObservableInputCollection**p){F*f=ctx;assert(d==&defaults[1]);if(!v(f,'K'))return false;*p=f->null_collection?0:&collection;return true;}
static bool make_handler(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputCollectionChangedDelegate**h){F*f=ctx;assert(a==&action);if(!v(f,'H'))return false;*h=&handler;return true;}
static bool subscribe(void*ctx,const MarvelSourceActionObservableInputCollection*c,const MarvelSourceInputCollectionChangedDelegate*h){F*f=ctx;assert(c==&collection&&h==&handler);if(!v(f,'U'))return false;f->subscribed=true;return true;}

struct MarvelSourceRecordedHeldInputData{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceRecordedHeldInputData held={1};
static const MarvelSourceInputSetName properties[]={{1},{2}};
static bool wi(void*x,const MarvelSourceScalarAction*a,float t){F*f=x;assert(a==&action);if(!v(f,'i'))return false;f->initial=t;return true;}
static bool wr(void*x,const MarvelSourceScalarAction*a,float t){F*f=x;assert(a==&action);if(!v(f,'r'))return false;f->repeat=t;return true;}
static bool ri(void*x,const MarvelSourceScalarAction*a,float*t){F*f=x;assert(a==&action);if(!v(f,'j'))return false;*t=f->initial;return true;}
static bool rr(void*x,const MarvelSourceScalarAction*a,float*t){F*f=x;assert(a==&action);if(!v(f,'k'))return false;*t=f->repeat;return true;}
static bool literal(void*x,MarvelSourceHeldDelayProperty p,const MarvelSourceInputSetName**q){F*f=x;assert(p==0||p==1);if(!v(f,'P'))return false;*q=&properties[p];return true;}
static bool event(void*x,const MarvelSourceBaseInputAction*a,const MarvelSourceInputActionChangedHandler**h){F*f=x;assert(a==&base);if(!v(f,'E'))return false;*h=0;return true;}
static bool reserve(void*x,const MarvelSourceRecordedHeldInputData**p){F*f=x;if(!v(f,'d'))return false;*p=&held;return true;}
static bool ctor(void*x,const MarvelSourceRecordedHeldInputData*p){F*f=x;assert(p==&held);return v(f,'o');}
static bool store(void*x,const MarvelSourceScalarAction*a,const MarvelSourceRecordedHeldInputData*p){F*f=x;assert(a==&action&&p==&held);if(!v(f,'s'))return false;f->held_data=true;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,float initial,float repeat,bool hd){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceActionInputBindingsOps bindings={0};bindings.owner=&o;bindings.read_custom_array=read_array;bindings.get_default_inputs=get_default;
    MarvelSourceBaseInputActionCtorOps b={&o,loc_ctor,loc_store,object,notify};
    MarvelSourceInputActionCtorOps base_ops={&bindings,&b,qualify,new_array,write_array,make_list,store_list,make_default,store_default,get_collection,make_handler,subscribe};
    MarvelSourceBaseInputActionMetadataOps md={0};md.base=&b;md.read_property_changed=event;
    MarvelSourceHeldActionCtorOps ops={&base_ops,&md,wi,wr,ri,rr,literal,reserve,ctor,store};
    float out=-99.0f;
    bool got=route==0?marvel_source_held_action_ctor(&ops,&action):
        route==1?marvel_source_recordable_held_action_ctor(&ops,&action):
        route==2?marvel_source_recorded_held_data_ctor(&ops,&held):
        route==3?marvel_source_held_set_initial_delay(&ops,&action,-2.5f):
        route==4?marvel_source_held_set_repeat_delay(&ops,&action,2.75f):
        route==5?marvel_source_held_get_initial_delay(&ops,&action,&out):
                 marvel_source_held_get_repeat_delay(&ops,&action,&out);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.initial==initial&&f.repeat==repeat&&f.held_data==hd);
    if(route==5)assert(out==initial);
    if(route==6)assert(out==repeat);
    if(ok&&route<2)assert(f.subscribed&&f.stores==10);
    ++checks;
}
int main(void){
    char body[]="AWQLFORCSRCSRCSRCSRCSRCSRCSRCSRCSRCS DPGKHU";
    char *space=strchr(body,' ');memmove(space,space+1,strlen(space));
    char full[96];snprintf(full,sizeof full,"ir%s",body);
    F f={0};run(f,0,full,true,.25f,.08f,false);
    snprintf(full,sizeof full,"dosir%s",body);
    run(f,1,full,true,.25f,.08f,true);
    run(f,2,"o",true,0,0,false);
    f.fail=2;run(f,0,"ir",false,.25f,0,false);run(f,1,"do",false,0,0,false);
    f.fail=4;run(f,1,"dosi",false,0,0,true);
    f.fail=6;run(f,1,"dosirA",false,.25f,.08f,true);
    f.fail=0;run(f,3,"iPQE",true,-2.5f,0,false);
    run(f,4,"rPQE",true,0,2.75f,false);
    f.fail=4;run(f,3,"iPQE",false,-2.5f,0,false);
    f.fail=0;f.initial=1.0f;f.repeat=-3.0f;run(f,5,"j",true,1,-3,false);run(f,6,"k",true,1,-3,false);
    printf("PASS %u original held action constructor/metadata checks\n",checks);
}
