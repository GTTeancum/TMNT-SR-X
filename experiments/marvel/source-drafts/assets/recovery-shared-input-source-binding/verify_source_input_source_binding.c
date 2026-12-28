#include "marvel_source_input_button_mapping.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputEngineSettings{int n;};
static const MarvelSourceInputEngineSettings settings={1};
typedef struct F{bool mouse,null_settings;unsigned calls,fail;char trace[8];}F;
static bool visit(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_settings(void*ctx,const MarvelSourceInputEngineSettings**s){F*f=ctx;if(!visit(f,'S'))return false;*s=f->null_settings?0:&settings;return true;}
static bool get_mouse(void*ctx,const MarvelSourceInputEngineSettings*s,bool*m){F*f=ctx;assert(s==&settings);if(!visit(f,'M'))return false;*m=f->mouse;return true;}
static unsigned checks;
static void run(F f,int32_t source,int32_t type,const char*trace,bool ok,bool expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceActionInputBindingsOps b={0};b.owner=&o;
    MarvelSourceInputSourceBindingOps bind={&b,get_settings,get_mouse};
    bool result=true;assert(marvel_source_input_source_supported(&bind,source,type,&result)==ok);
    assert(result==(ok?expected:true)&&!strcmp(f.trace,trace));++checks;
}
static void axis(int32_t a,int32_t p){assert(marvel_source_gamepad_axis_to_paris(a)==p&&marvel_source_paris_to_gamepad_axis(p)==a);++checks;}
static void button(int32_t b,int32_t p){assert(marvel_source_gamepad_button_to_paris(b)==p&&marvel_source_paris_to_gamepad_button(p)==b);++checks;}
int main(void){
    axis(3,14);axis(4,15);axis(5,16);axis(2,13);axis(0,8);axis(7,18);axis(8,19);axis(9,20);axis(6,17);axis(1,9);
    button(0,0);button(1,1);button(5,5);button(12,12);button(14,22);button(15,23);button(16,24);button(13,21);
    button(6,6);button(8,8);button(10,10);button(7,7);button(9,9);button(11,11);button(4,4);button(2,2);button(3,3);
    const int32_t invalid[]={INT_MIN,-1,25,26,27,28,INT_MAX};
    for(unsigned i=0;i<sizeof invalid/sizeof invalid[0];i++){
        assert(marvel_source_paris_to_gamepad_axis(invalid[i])==10&&marvel_source_paris_to_gamepad_button(invalid[i])==17);
        assert(marvel_source_gamepad_axis_to_paris(invalid[i])==28&&marvel_source_gamepad_button_to_paris(invalid[i])==28);
        assert(marvel_source_input_source_from_paris(invalid[i])==4);++checks;
    }
    assert(marvel_source_gamepad_axis_to_paris(10)==28&&marvel_source_gamepad_button_to_paris(17)==28);++checks;
    for(int p=0;p<=24;p++){
        int expect=p==8||p==9||(p>=13&&p<=20)?1:0;assert(marvel_source_input_source_from_paris(p)==expect);++checks;
    }
    F f={0};run(f,2,6,"",true,true);run(f,3,6,"SM",true,false);run(f,0,6,"SM",true,false);
    f.mouse=true;run(f,3,6,"SM",true,true);run(f,1,6,"SM",true,false);run(f,4,6,"SM",true,false);
    f.fail=1;run(f,3,6,"S",false,false);f.fail=2;run(f,3,6,"SM",false,false);f.fail=0;
    f.null_settings=true;run(f,3,6,"S",false,false);run(f,2,6,"",true,true);
    run(f,0,0,"",true,true);run(f,1,5,"",true,true);run(f,2,5,"",true,false);
    run(f,0,8,"",true,false);run(f,1,13,"",true,false);run(f,3,0,"",true,false);
    bool v=false;assert(marvel_source_input_source_supported(0,2,6,&v)&&v);++checks;
    assert(!marvel_source_input_source_supported(0,3,6,&v)&&v);++checks;
    printf("PASS %u representative original input-source binding checks\n",checks);
}
