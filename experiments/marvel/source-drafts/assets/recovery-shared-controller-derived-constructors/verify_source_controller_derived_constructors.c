#include "marvel_source_controller_derived_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarController{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceScalarController controller={1};
static const MarvelSourceInputSetName menu={1};
typedef struct F{const MarvelSourceInputSetName *set;int32_t type;char trace[32];unsigned n,fail;bool null_literal,test;int32_t next_type;unsigned reads,zero_reads,writes,last_writes;}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool literal(void*x,const MarvelSourceInputSetName**p){F*f=x;if(!v(f,'M'))return false;*p=f->null_literal?0:&menu;return true;}
static bool store(void*x,const MarvelSourceScalarController*c,const MarvelSourceInputSetName*p){F*f=x;assert(c==&controller);if(!v(f,'S'))return false;f->set=p;return true;}
static bool object(void*x,const MarvelSourceScalarController*c){F*f=x;assert(c==&controller);return v(f,'O');}
static bool get(void*x,const MarvelSourceScalarController*c,const MarvelSourceInputSetName**p){F*f=x;assert(c==&controller);if(!v(f,'G'))return false;*p=f->set;return true;}
static bool type(void*x,const MarvelSourceScalarController*c,int32_t*p){F*f=x;assert(c==&controller);if(!v(f,'T'))return false;*p=f->reads++?f->next_type:f->type;return true;}

static bool wt(void*x,const MarvelSourceScalarController*c,bool b){F*f=x;assert(c==&controller);if(!v(f,'D'))return false;f->test=b;return true;}
static bool rt(void*x,const MarvelSourceScalarController*c,bool*b){F*f=x;assert(c==&controller);if(!v(f,'d'))return false;*b=f->test;return true;}
static bool zero(void*x,MarvelSourceDirectionVector*p){F*f=x;if(!v(f,'Z'))return false;++f->zero_reads;p->x=0;p->y=0;return true;}
static bool mouse(void*x,const MarvelSourceScalarController*c,MarvelSourceDirectionVector p){F*f=x;assert(c==&controller&&p.x==0&&p.y==0&&f->zero_reads==1);if(!v(f,'X'))return false;++f->writes;return true;}
static bool last(void*x,const MarvelSourceScalarController*c,MarvelSourceDirectionVector p){F*f=x;assert(c==&controller&&p.x==0&&p.y==0&&f->zero_reads==2);if(!v(f,'Y'))return false;++f->last_writes;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,int32_t returned,bool test,unsigned writes,unsigned last_writes,const MarvelSourceInputSetName *retained){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_active_set=get;
    MarvelSourceControllerBaseMetadataOps b={&o,literal,store,object,type};
    MarvelSourceControllerDerivedCtorOps p={&b,wt,rt,zero,mouse,last};
    int32_t t=-99;bool out=true;
    bool ok=route==0?marvel_source_menu_controller_ctor(&p,&controller):
        route==1?marvel_source_main_controller_ctor(&p,&controller):
        route==2?marvel_source_player_controller_ctor(&p,&controller):
        route==3?marvel_source_menu_controller_set_test_disconnection(&p,&controller,false):
        route==4?marvel_source_menu_controller_get_test_disconnection(&p,&controller,&out):
        route==5?marvel_source_main_controller_get_player_index(&p,&controller,&t):
        route==6?marvel_source_menu_controller_get_controller_index(&p,&controller,&t):
                 marvel_source_player_controller_get_player_index(&p,&controller,&t);
    assert(ok==expected&&!strcmp(trace,f.trace)&&t==returned&&f.test==test&&f.writes==writes&&f.last_writes==last_writes&&f.set==retained);
    assert(out==(ok&&route==4?test:true));++checks;
}
int main(void){
    F f={0};run(f,0,"DMSO",true,-99,true,0,0,&menu);run(f,1,"DMSO",true,-99,true,0,0,&menu);
    run(f,2,"ZXZYDMSO",true,-99,true,1,1,&menu);
    f.fail=3;run(f,2,"ZXZ",false,-99,false,1,0,0);
    f.fail=8;run(f,2,"ZXZYDMSO",false,-99,true,1,1,&menu);
    f.fail=0;run(f,4,"d",true,-99,false,0,0,0);
    f.test=true;run(f,3,"D",true,-99,false,0,0,0);
    run(f,5,"",true,0,true,0,0,0);
    f.type=2;f.next_type=4;run(f,6,"TT",true,4,true,0,0,0);run(f,7,"TT",true,4,true,0,0,0);
    f.type=9;run(f,6,"T",true,0,true,0,0,0);run(f,7,"T",true,0,true,0,0,0);
    f.type=1;f.fail=2;run(f,7,"TT",false,-99,true,0,0,0);
    printf("PASS %u original derived controller metadata checks\n",checks);
}
