#include "marvel_source_input_button_mapping.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputManager{int id;};
struct MarvelSourceDirectionInputData{int id;};
static const MarvelSourceInputManager managers[]={{0},{1},{2}};
static const MarvelSourceDirectionInputData row={4};
typedef struct F{
    unsigned visits,fail,reads;int32_t type,style,id;bool japanese,swap;
    const MarvelSourceInputManager *singleton[2],*japanese_receiver,*button_receiver;
    char trace[32];
}F;
static bool visit(F*f,char c){f->trace[f->visits++]=c;return f->visits!=f->fail;}
static bool singleton(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;assert(f->reads<2);if(!visit(f,'S'))return false;*m=f->singleton[f->reads++];return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==f->button_receiver&&t==f->type);if(!visit(f,'B'))return false;*b=f->style;return true;}
static bool jp(void*ctx,const MarvelSourceInputManager*m,bool*b){F*f=ctx;assert(m==f->japanese_receiver);if(!visit(f,'J'))return false;*b=f->japanese;return true;}
static bool id(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*i){F*f=ctx;assert(d==&row);if(!visit(f,'I'))return false;*i=f->id;return true;}
static bool swap(void*ctx,const MarvelSourceDirectionInputData*d,bool*b){F*f=ctx;assert(d==&row);if(!visit(f,'W'))return false;*b=f->swap;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,int32_t expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=singleton;
    MarvelSourceActionInputBindingsOps b={0};b.owner=&o;b.get_button_type=button;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&o;edge.get_input_id=id;
    MarvelSourceInputButtonMappingOps map={&b,&edge,jp,swap};
    int32_t result=99; bool decision=true;
    bool got=route==0?marvel_source_input_manager_should_swap(&map,&managers[2],f.type,&decision):
        route==1?marvel_source_input_manager_apply_swap(&map,&managers[2],f.type,f.id,&result):
        marvel_source_input_data_get_preswapped_id(&map,&row,f.type,&result);
    assert(got==ok&&!strcmp(f.trace,trace));
    if(route==0)assert(decision==(ok?expected!=0:true));
    else assert(result==(ok?expected:99));
    ++checks;
}
static void all(F f,int route,const char*trace,int32_t expected){
    run(f,route,trace,true,expected);
    for(unsigned i=0;trace[i];++i){char prefix[32]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,route,prefix,false,0);}
}
static void mapping(int32_t fna,int32_t paris){assert(marvel_source_fna_button_to_paris(fna)==paris);assert(marvel_source_paris_button_to_fna(paris)==fna);++checks;}
int main(void){
    mapping(1,21);mapping(2,22);mapping(4,23);mapping(8,24);mapping(16,4);mapping(32,5);
    mapping(64,10);mapping(128,11);mapping(256,6);mapping(512,7);mapping(2048,12);
    mapping(4096,0);mapping(8192,1);mapping(16384,2);mapping(32768,3);mapping(2097152,15);
    mapping(4194304,9);mapping(8388608,8);mapping(16777216,17);mapping(33554432,18);
    mapping(67108864,20);mapping(134217728,19);mapping(268435456,13);mapping(536870912,14);mapping(1073741824,16);
    const int32_t invalid[]={INT_MIN,-1,0,3,1024,INT_MAX};
    for(unsigned i=0;i<sizeof invalid/sizeof invalid[0];i++){assert(marvel_source_fna_button_to_paris(invalid[i])==28);++checks;}
    for(int p=25;p<29;p++){assert(marvel_source_paris_button_to_fna(p)==0);++checks;}
    assert(marvel_source_paris_button_to_fna(-1)==0);
    assert(!marvel_source_input_type_is_controller(INT_MIN)&&!marvel_source_input_type_is_controller(INT_MAX));
    for(int p=-1;p<=29;p++){assert(marvel_source_paris_is_directional_button(p)==(p==25||p==26||p==27));
        assert(marvel_source_paris_is_axis(p)==(p==8||p==9||(p>=13&&p<=20)));assert(marvel_source_input_type_is_controller(p)==(p>=0&&p<=5));++checks;}
    F f={0};f.type=13;f.id=0;f.singleton[0]=&managers[0];f.singleton[1]=&managers[1];f.button_receiver=&managers[0];f.japanese_receiver=&managers[2];
    const bool japan_swap[]={false,true,true,true,false,true,true,true,true,false};
    for(int t=0;t<10;t++){f.style=t;f.japanese=true;run(f,0,"SBJ",true,japan_swap[t]);f.japanese=false;run(f,0,"SBJ",true,t>=5&&t<=8);}
    f.style=2;f.japanese=true;all(f,0,"SBJ",1);all(f,1,"SBJ",1);
    f.id=1;all(f,1,"SBJ",0);f.id=28;all(f,1,"SBJ",28);
    f.singleton[0]=0;run(f,1,"S",false,0);f.singleton[0]=&managers[0];
    f.swap=false;all(f,2,"IW",28);f.swap=true;f.id=0;f.button_receiver=&managers[1];f.japanese_receiver=&managers[0];
    all(f,2,"IWSSBJ",1);f.japanese=false;all(f,2,"IWSSBJ",0);f.style=7;all(f,2,"IWSSBJ",1);
    f.singleton[1]=0;run(f,2,"IWSS",false,0);f.singleton[0]=0;run(f,2,"IWS",false,0);
    printf("PASS %u representative original button mapping checks\n",checks);
}
