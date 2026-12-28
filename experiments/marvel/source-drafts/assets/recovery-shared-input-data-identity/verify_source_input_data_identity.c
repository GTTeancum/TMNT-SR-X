#include "marvel_source_input_button_mapping.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionInputData { int n; };
static const MarvelSourceDirectionInputData rows[]={{1},{2}};
typedef struct F{unsigned calls,fail,source_reads,id_reads;int32_t s[2],i[2];bool same,null_other;char trace[8];}F;
static bool visit(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool source(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*s){
    F*f=ctx;assert(f->source_reads<2&&d==&rows[f->same?0:f->source_reads]);
    if(!visit(f,'S'))return false;
    *s=f->s[f->source_reads++];return true;
}
static bool id(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*i){
    F*f=ctx;assert(f->id_reads<2&&d==&rows[f->same?0:f->id_reads]);
    if(!visit(f,'I'))return false;
    *i=f->i[f->id_reads++];return true;
}
static unsigned checks;
static void run(F f,const char*trace,bool ok,bool expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceActionInputBindingsOps b={0};b.owner=&o;
    MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.get_input_source=source;e.get_input_id=id;
    MarvelSourceInputButtonMappingOps m={&b,&e,0,0};
    bool result=true;assert(marvel_source_input_data_matches(&m,&rows[0],f.null_other?0:&rows[f.same?0:1],&result)==ok);
    assert(result==(ok?expected:true)&&!strcmp(trace,f.trace));++checks;
}
static void all(F f,const char*trace,bool expected){
    run(f,trace,true,expected);
    for(unsigned i=0;trace[i];++i){char prefix[8]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,prefix,false,false);}
}
int main(void){
    F f={0};f.null_other=true;all(f,"",false);f.null_other=false;
    f.s[0]=0;f.s[1]=1;all(f,"SS",false);
    f.s[1]=0;f.i[0]=0;f.i[1]=1;all(f,"SSII",false);
    f.i[1]=0;all(f,"SSII",true);
    f.same=true;all(f,"SSII",true);
    /* Same reference is NOT a shortcut; actual successive reads may differ. */
    f.i[1]=1;all(f,"SSII",false);f.s[1]=1;all(f,"SS",false);
    f.same=false;f.s[0]=f.s[1]=INT_MIN;f.i[0]=f.i[1]=INT_MAX;all(f,"SSII",true);
    puts("Original InputData raw source/id comparison, no physical state.");
    printf("PASS %u representative original InputData identity checks\n",checks);
}
