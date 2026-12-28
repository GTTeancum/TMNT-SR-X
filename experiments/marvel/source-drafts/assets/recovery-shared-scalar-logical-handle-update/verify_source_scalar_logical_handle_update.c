#include "marvel_source_scalar_logical_handle_update.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarId{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionNameModifierMap{int n;};
struct MarvelSourceLogicalSteamInputHandle{int n;};
static const MarvelSourceScalarId id={1};
static const MarvelSourceScalarAction acts[]={{1},{2},{3}};
static const MarvelSourceInputSetName raw={1},lower={2},alternate={3},alt_lower={4},mapped={5},final={6};
static const MarvelSourceInputActionNameModifierMap maps[]={{1},{2}};
static const MarvelSourceLogicalSteamInputHandle handle={1};
typedef struct F{
    char trace[64];unsigned n,fail,action_reads,alt_reads,map_reads;
    bool existing,empty,no_action,no_alt,has_map,null_map_value,published;
    int32_t match,modifier,source;
    const MarvelSourceInputSetName *handle_name;
}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool read_handle(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;assert(i==&id);if(!v(f,'H'))return false;*out=f->existing?&handle:0;return true;}
static bool isempty(void*x,const MarvelSourceScalarId*i,bool*out){F*f=x;assert(i==&id);if(!v(f,'E'))return false;*out=f->empty;return true;}
static bool name(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){F*f=x;assert(i==&id);if(!v(f,'N'))return false;*out=&raw;return true;}
static bool to_lower(void*x,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName**out){F*f=x;if(!v(f,'L'))return false;if(a==&raw)*out=&lower;else if(a==&alternate)*out=&alt_lower;else {assert(a==&lower||a==&alt_lower||a==&mapped);*out=&final;}return true;}
static bool action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){F*f=x;assert(i==&id&&f->action_reads<3);if(!v(f,'A'))return false;*out=f->no_action?0:&acts[f->action_reads];++f->action_reads;return true;}
static bool alt(void*x,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**out){F*f=x;assert(f->action_reads>=2&&a==&acts[f->action_reads-1]);if(!v(f,'a'))return false;++f->alt_reads;*out=f->no_alt?0:&alternate;return true;}
static bool null_empty(void*x,const MarvelSourceInputSetName*p,bool*out){F*f=x;assert(p==0||p==&alternate);if(!v(f,'e'))return false;*out=!p;return true;}
static bool map(void*x,const MarvelSourceInputActionNameModifierMap**out){F*f=x;assert(f->map_reads<2);if(!v(f,'M'))return false;*out=&maps[f->map_reads++];return true;}
static bool contains(void*x,const MarvelSourceInputActionNameModifierMap*p,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(p==&maps[0]&&n==&lower);if(!v(f,'C'))return false;*out=f->has_map;return true;}
static bool substring(void*x,const MarvelSourceInputSetName*p,MarvelSourceInputModifierLiteral i,bool*out){F*f=x;assert(p==&lower&&i>=0&&i<4);if(!v(f,"lrud"[i]))return false;*out=(int32_t)i==f->match;return true;}
static bool modifier(void*x,const MarvelSourceScalarId*i,int32_t m){F*f=x;assert(i==&id&&m==f->match+1);if(!v(f,'W'))return false;f->modifier=m;return true;}
static bool item(void*x,const MarvelSourceInputActionNameModifierMap*p,const MarvelSourceInputSetName*n,const MarvelSourceInputSetName**out){F*f=x;assert(p==&maps[1]&&n==&lower);if(!v(f,'I'))return false;*out=f->null_map_value?0:&mapped;return true;}
static bool reserve(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;if(!v(f,'R'))return false;*out=&handle;return true;}
static bool object(void*x,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(h==&handle);return v(f,'O');}
static bool set_name(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*n){F*f=x;assert(h==&handle&&n==&final);if(!v(f,'n'))return false;f->handle_name=n;return true;}
static bool set_source(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t src){F*f=x;assert(h==&handle&&src==3);if(!v(f,'s'))return false;f->source=src;return true;}
static bool publish(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(i==&id&&h==&handle);if(!v(f,'P'))return false;f->published=true;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool expected,bool pub,int32_t mod,const MarvelSourceInputSetName *hname,int32_t src){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=action;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&owner;q.read_id_name=name;
    MarvelSourceInputIdBindingOps b={0};b.lookup=&q;
    MarvelSourceLogicalSteamInputHandleOps h={&owner,object,to_lower,0,set_name,0,set_source};
    MarvelSourceScalarLogicalHandleUpdateOps o={&b,&h,read_handle,isempty,alt,null_empty,map,contains,substring,modifier,item,reserve,publish};
    bool ok=marvel_source_scalar_update_logical_handle(&o,&id);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.published==pub&&f.modifier==mod&&f.handle_name==hname&&f.source==src);++checks;
}
int main(void){
    F f={0};f.modifier=12;f.match=-1;
    f.existing=true;run(f,"H",true,false,12,0,0);f.existing=false;
    f.empty=true;run(f,"HE",true,false,12,0,0);f.empty=false;
    run(f,"HENLAAaeAaLROLnsP",true,true,12,&final,3);
    f.no_alt=true;run(f,"HENLAAaeMCROLnsP",true,true,12,&final,3);
    f.no_action=true;run(f,"HENLAMCROLnsP",true,true,12,&final,3);
    f.has_map=true;f.match=0;run(f,"HENLAMClWMIROLnsP",true,true,1,&final,3);
    f.match=2;run(f,"HENLAMClruWMIROLnsP",true,true,3,&final,3);
    f.match=3;run(f,"HENLAMClrudWMIROLnsP",true,true,4,&final,3);
    f.match=-1;run(f,"HENLAMClrudMIROLnsP",true,true,12,&final,3);
    f.null_map_value=true;run(f,"HENLAMClrudMIRO",false,false,12,0,0);f.null_map_value=false;
    f.match=1;f.fail=11;run(f,"HENLAMClrWM",false,false,2,0,0);
    f.fail=0;run(f,"HENLAMClrWMIROLnsP",true,true,2,&final,3);
    printf("PASS %u original scalar logical-handle metadata checks\n",checks);
}
