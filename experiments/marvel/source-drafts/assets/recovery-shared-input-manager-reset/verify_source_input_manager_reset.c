#include "marvel_source_input_manager_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputManager{int n;};
struct MarvelSourceKeyboardStateValue{int n;};
static const MarvelSourceInputManager manager={1};
static const MarvelSourceKeyboardStateValue snapshots[]={{1},{2}};
typedef struct F {
    bool current,previous,null_snapshot;
    const MarvelSourceKeyboardStateValue *actual,*old,*captured;
    unsigned visits,fail;
    char trace[16];
} F;
static bool visit(F*f,char c){f->trace[f->visits++]=c;return f->visits!=f->fail;}
static bool read_keyboard(void*ctx,const MarvelSourceInputManager*m,const MarvelSourceKeyboardStateValue**v){
    F*f=ctx;assert(m==&manager);if(!visit(f,'K'))return false;
    f->captured=f->actual;*v=f->null_snapshot?0:f->captured;
    /* Abstract complete-value token remains captured even if next source state changes. */
    f->actual=&snapshots[1];return true;
}
static bool write_old(void*ctx,const MarvelSourceInputManager*m,const MarvelSourceKeyboardStateValue*v){
    F*f=ctx;assert(m==&manager&&v==f->captured&&v!=f->actual);if(!visit(f,'O'))return false;f->old=v;return true;
}
static bool read_full(void*ctx,const MarvelSourceInputManager*m,bool*b){
    F*f=ctx;assert(m==&manager);if(!visit(f,'F'))return false;*b=f->current;return true;
}
static bool read_was(void*ctx,const MarvelSourceInputManager*m,bool*b){
    F*f=ctx;assert(m==&manager);if(!visit(f,'P'))return false;*b=f->previous;return true;
}
static bool write_was(void*ctx,const MarvelSourceInputManager*m,bool b){
    F*f=ctx;assert(m==&manager&&b==f->current);if(!visit(f,'W'))return false;f->previous=b;return true;
}
static unsigned checks;
static void run(F f,bool reset,const char*trace,bool ok,bool expected,bool keyboard_write,bool fullscreen_write){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceInputManagerResetOps r={&o,read_keyboard,write_old,read_full,read_was,write_was};
    bool initial_previous=f.previous;f.actual=&snapshots[0];f.old=&snapshots[1];
    bool result=!expected;
    bool got=reset?marvel_source_input_manager_reset(&r,&manager):
        marvel_source_input_manager_fullscreen_just_pressed(&r,&manager,&result);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.old==&snapshots[keyboard_write?0:1]);
    assert(f.previous==(fullscreen_write?f.current:initial_previous));
    assert(result==(!reset&&ok?expected:!expected));++checks;
}
int main(void){
    F f={0};f.previous=true;run(f,true,"KOFW",true,false,true,true);
    f.current=true;f.previous=false;run(f,true,"KOFW",true,false,true,true);
    f.fail=1;run(f,true,"K",false,false,false,false);
    f.fail=2;run(f,true,"KO",false,false,false,false);
    f.fail=3;run(f,true,"KOF",false,false,true,false);
    f.fail=4;run(f,true,"KOFW",false,false,true,false);
    f.fail=0;f.null_snapshot=true;run(f,true,"K",false,false,false,false);f.null_snapshot=false;
    run(f,false,"FP",true,true,false,false);
    f.previous=true;run(f,false,"FP",true,false,false,false);
    f.current=false;run(f,false,"F",true,false,false,false);
    f.fail=1;run(f,false,"F",false,false,false,false);
    f.fail=2;f.current=true;run(f,false,"FP",false,false,false,false);
    printf("PASS %u representative original retained reset checks\n",checks);
}
