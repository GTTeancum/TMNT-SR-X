#include "marvel_source_input_action_base_constructors.h"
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
    char trace[80];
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
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,unsigned lists_made,unsigned stored,bool default_written,bool subscribed){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceActionInputBindingsOps bindings={0};bindings.owner=&o;bindings.read_custom_array=read_array;bindings.get_default_inputs=get_default;
    MarvelSourceBaseInputActionCtorOps b={&o,loc_ctor,loc_store,object,notify};
    MarvelSourceInputActionCtorOps ops={&bindings,&b,qualify,new_array,write_array,make_list,store_list,make_default,store_default,get_collection,make_handler,subscribe};
    bool got=route==0?marvel_source_base_input_action_ctor(&b,&base):
        route==1?marvel_source_input_action_base_ctor(&ops,&action):
        marvel_source_input_action_on_collection_changed(&ops,&action);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.lists==lists_made&&f.stores==stored&&f.published_default==default_written&&f.subscribed==subscribed);++checks;
}
int main(void){
    const char *full="AWQLFORCSRCSRCSRCSRCSRCSRCSRCSRCSRCS DPGKHU";
    char completed[80];strcpy(completed,full);char *space=strchr(completed,' ');memmove(space,space+1,strlen(space));
    F f={0};run(f,0,"LFO",true,0,0,false,false);run(f,2,"QN",true,0,0,false,false);
    run(f,1,completed,true,10,10,true,true);
    f.missing_loc=true;run(f,1,"AWQL",false,0,0,false,false);f.missing_loc=false;
    f.null_array_at=2;run(f,1,"AWQLFORCSRC",false,2,1,false,false);f.null_array_at=0;
    f.fail=10;run(f,1,"AWQLFORCSR",false,1,1,false,false);f.fail=0;
    f.fail=12;run(f,1,"AWQLFORCSRCS",false,2,1,false,false);f.fail=0;
    char prefix[80]={0};size_t n=strlen(completed);
    f.null_default=true;memcpy(prefix,completed,n-3);run(f,1,prefix,false,10,10,true,false);f.null_default=false;
    memset(prefix,0,sizeof prefix);memcpy(prefix,completed,n-1);f.null_collection=true;run(f,1,prefix,false,10,10,true,false);f.null_collection=false;
    f.fail=(unsigned)n;run(f,1,completed,false,10,10,true,false);
    printf("PASS %u representative original InputAction base constructor checks\n",checks);
}
