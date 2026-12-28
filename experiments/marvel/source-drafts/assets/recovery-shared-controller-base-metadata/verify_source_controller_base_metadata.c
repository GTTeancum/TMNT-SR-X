#include "marvel_source_controller_base_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarController{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceScalarController controller={1};
static const MarvelSourceInputSetName menu={1},other={2};
typedef struct F{const MarvelSourceInputSetName *set;int32_t type;char trace[8];unsigned n,fail;bool null_literal;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool literal(void*x,const MarvelSourceInputSetName**p){F*f=x;if(!v(f,'M'))return false;*p=f->null_literal?0:&menu;return true;}
static bool store(void*x,const MarvelSourceScalarController*c,const MarvelSourceInputSetName*p){F*f=x;assert(c==&controller);if(!v(f,'S'))return false;f->set=p;return true;}
static bool object(void*x,const MarvelSourceScalarController*c){F*f=x;assert(c==&controller);return v(f,'O');}
static bool get(void*x,const MarvelSourceScalarController*c,const MarvelSourceInputSetName**p){F*f=x;assert(c==&controller);if(!v(f,'G'))return false;*p=f->set;return true;}
static bool type(void*x,const MarvelSourceScalarController*c,int32_t*p){F*f=x;assert(c==&controller);if(!v(f,'T'))return false;*p=f->type;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,const MarvelSourceInputSetName *input,const MarvelSourceInputSetName *retained,int32_t returned){
    F old=f;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_active_set=get;
    MarvelSourceControllerBaseMetadataOps b={&o,literal,store,object,type};
    const MarvelSourceInputSetName *out=&other;
    int32_t t=-99;
    bool ok=route==0?marvel_source_controller_base_ctor(&b,&controller):
        route==1?marvel_source_controller_get_active_set(&b,&controller,&out):
        route==2?marvel_source_controller_set_active_set(&b,&controller,input):
        route==3?marvel_source_controller_base_get_type(&b,&controller,&t):
                 marvel_source_controller_base_get_button_type(&b,&controller,&t);
    assert(ok==expected&&!strcmp(trace,f.trace)&&f.set==retained&&t==returned);
    assert(out==(ok&&route==1?old.set:&other));++checks;
}
int main(void){
    F f={0};run(f,0,"MSO",true,0,&menu,-99);
    f.fail=3;run(f,0,"MSO",false,0,&menu,-99);
    f.fail=2;run(f,0,"MS",false,0,0,-99);
    f.fail=0;f.null_literal=true;run(f,0,"M",false,0,0,-99);f.null_literal=false;
    run(f,1,"G",true,0,0,-99);
    run(f,2,"S",true,&other,&other,-99);
    f.set=&other;run(f,1,"G",true,0,&other,-99);run(f,2,"S",true,0,0,-99);
    f.type=17;run(f,3,"T",true,0,&other,17);run(f,4,"",true,0,&other,0);
    f.fail=1;run(f,3,"T",false,0,&other,-99);run(f,1,"G",false,0,&other,-99);
    printf("PASS %u original BaseController metadata checks\n",checks);
}
