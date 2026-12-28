#include "marvel_source_base_input_action_metadata.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionLocId{int n;};
struct MarvelSourceInputActionChangedHandler{int n;};
struct MarvelSourceInputActionChangedArgs{int n;};
static const MarvelSourceBaseInputAction a={1};
static const MarvelSourceInputSetName name={1},concat={2},props[]={{3},{4},{5}};
static const MarvelSourceInputActionLocId loc={1};
static const MarvelSourceInputActionChangedHandler handler={1};
static const MarvelSourceInputActionChangedArgs args={1};
typedef struct F{char trace[16];unsigned n,fail;bool null_loc,null_handler;const MarvelSourceInputSetName *value,*arg,*alt;int32_t type;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool read_name(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputSetName**r){F*f=x;assert(p==&a);if(!v(f,'n'))return false;*r=f->value;return true;}
static bool write_name(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputSetName*r){F*f=x;assert(p==&a);if(!v(f,'N'))return false;f->value=r;return true;}
static bool id(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputActionLocId**r){F*f=x;assert(p==&a);if(!v(f,'L'))return false;*r=f->null_loc?0:&loc;return true;}
static bool cat(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName**r){F*f=x;assert(p==f->value);if(!v(f,'C'))return false;*r=&concat;return true;}
static bool set(void*x,const MarvelSourceInputActionLocId*p,const MarvelSourceInputSetName*r){F*f=x;assert(p==&loc&&r==&concat);return v(f,'S');}
static bool rt(void*x,const MarvelSourceBaseInputAction*p,int32_t*r){F*f=x;assert(p==&a);if(!v(f,'t'))return false;*r=f->type;return true;}
static bool wt(void*x,const MarvelSourceBaseInputAction*p,int32_t r){F*f=x;assert(p==&a);if(!v(f,'T'))return false;f->type=r;return true;}
static bool ra(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputSetName**r){F*f=x;assert(p==&a);if(!v(f,'g'))return false;*r=f->alt;return true;}
static bool wa(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputSetName*r){F*f=x;assert(p==&a);if(!v(f,'G'))return false;f->alt=r;return true;}
static bool event(void*x,const MarvelSourceBaseInputAction*p,const MarvelSourceInputActionChangedHandler**r){F*f=x;assert(p==&a);if(!v(f,'E'))return false;*r=f->null_handler?0:&handler;return true;}
static bool literal(void*x,MarvelSourceBaseInputProperty p,const MarvelSourceInputSetName**r){F*f=x;assert(p>=0&&p<3);if(!v(f,'P'))return false;*r=&props[p];return true;}
static bool arg(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputActionChangedArgs**r){F*f=x;if(!v(f,'A'))return false;f->arg=p;*r=&args;return true;}
static bool invoke(void*x,const MarvelSourceInputActionChangedHandler*h,const MarvelSourceBaseInputAction*p,const MarvelSourceInputActionChangedArgs*r){F*f=x;assert(h==&handler&&p==&a&&r==&args);return v(f,'I');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,const MarvelSourceInputSetName*input,const MarvelSourceInputSetName*result){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceBaseInputActionCtorOps b={0};b.owner=&o;
    MarvelSourceBaseInputActionMetadataOps m={&b,read_name,write_name,id,cat,set,rt,wt,ra,wa,event,literal,arg,invoke};
    const MarvelSourceInputSetName *n=&concat;
    const MarvelSourceInputActionLocId *li=0;
    int32_t t=-99;
    bool ok=route==0?marvel_source_base_input_action_set_name(&m,&a,input):
        route==1?marvel_source_base_input_action_set_type(&m,&a,17):
        route==2?marvel_source_base_input_action_set_alternate(&m,&a,input):
        route==3?marvel_source_base_input_action_notify(&m,&a,input):
        route==4?marvel_source_base_input_action_get_name(&m,&a,&n):
        route==5?marvel_source_base_input_action_get_name_loc_id(&m,&a,&li):
        route==6?marvel_source_base_input_action_get_type(&m,&a,&t):
        marvel_source_base_input_action_get_alternate(&m,&a,&n);
    assert(ok==expected&&!strcmp(f.trace,trace));
    if(route<=3)assert(f.arg==result);
    if(route==0&&f.fail!=1)assert(f.value==input);
    if(route==1&&f.fail!=1)assert(f.type==17);
    if(route==2&&f.fail!=1)assert(f.alt==input);
    if(route==4||route==7)assert(n==result);
    if(route==5)assert(li==(f.null_loc?0:&loc));
    if(route==6)assert(t==f.type);
    ++checks;
}
int main(void){
    F f={0};
    run(f,0,"NLCSPEAI",true,&name,&props[0]);
    run(f,0,"NLCSPEAI",true,0,&props[0]);
    run(f,1,"TPEAI",true,0,&props[1]);
    run(f,2,"GPEAI",true,&name,&props[2]);
    run(f,3,"EAI",true,0,0);
    f.null_handler=true;run(f,0,"NLCSPE",true,&name,0);run(f,3,"E",true,&name,0);
    f.null_handler=false;f.null_loc=true;run(f,0,"NLC",false,&name,0);
    f.null_loc=false;f.fail=4;run(f,0,"NLCS",false,&name,0);
    f.fail=8;run(f,0,"NLCSPEAI",false,&name,&props[0]);
    f.fail=0;run(f,4,"n",true,0,0);run(f,5,"L",true,0,0);
    f.type=-5;run(f,6,"t",true,0,0);f.alt=&name;run(f,7,"g",true,0,&name);
    printf("PASS %u original base input metadata checks\n",checks);
}
