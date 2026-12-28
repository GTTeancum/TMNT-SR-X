#include "marvel_source_action_input_bindings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputPlayerManager{int n;};
struct MarvelSourceInputPlayerList{int n;};
struct MarvelSourceInputPlayerInfo{int n;};
struct MarvelSourceScalarController{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceInputManager{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
static const MarvelSourceInputPlayerManager pm={1};
static const MarvelSourceInputPlayerList pl[]={{0},{1},{2},{3},{4},{5},{6},{7}};
static const MarvelSourceInputPlayerInfo players[]={{0},{1},{2},{3}};
static const MarvelSourceScalarController ctl={1};
static const MarvelSourceScalarAction act={1};
static const MarvelSourceInputManager im={1};
static const MarvelSourceActionCustomInputArray arr={1};
static const MarvelSourceDirectionInputs list={1},sentinel={2};
typedef struct F{
    unsigned calls,fail,reads,items,local_reads,count_reads,cleared;
    int32_t counts[4],expected_type;
    const MarvelSourceInputPlayerInfo *item[4];
    bool local[4],null_manager,null_list,null_controller;
    unsigned null_list_at;
    const MarvelSourceInputPlayerList *last;
    char trace[48];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool player_manager(void*ctx,const MarvelSourceInputPlayerManager**p){F*f=ctx;if(!v(f,'S'))return false;*p=f->null_manager?0:&pm;return true;}
static bool get_players(void*ctx,const MarvelSourceInputPlayerManager*m,const MarvelSourceInputPlayerList**p){F*f=ctx;assert(m==&pm&&f->reads<8);if(!v(f,'P'))return false;f->last=*p=(&pl[f->reads]);++f->reads;if(f->null_list&&f->reads==f->null_list_at)*p=0;return true;}
static bool count(void*ctx,const MarvelSourceInputPlayerList*p,int32_t*c){F*f=ctx;assert(p==f->last&&f->count_reads<4);if(!v(f,'C'))return false;*c=f->counts[f->count_reads++];return true;}
static bool item(void*ctx,const MarvelSourceInputPlayerList*p,int32_t index,const MarvelSourceInputPlayerInfo**i){F*f=ctx;assert(p==f->last&&f->items<4&&index==(int32_t)(f->count_reads-1));if(!v(f,'I'))return false;*i=f->item[f->items++];return true;}
static bool is_local(void*ctx,const MarvelSourceInputPlayerInfo*i,bool*b){F*f=ctx;assert(i==f->item[f->items-1]&&i);if(!v(f,'L'))return false;*b=f->local[f->local_reads++];return true;}
static bool get_controller(void*ctx,const MarvelSourceInputPlayerInfo*i,const MarvelSourceScalarController**c){F*f=ctx;assert(i==f->item[f->items-1]&&i);if(!v(f,'H'))return false;*c=f->null_controller?0:&ctl;return true;}
static bool type(void*ctx,const MarvelSourceScalarController*c,int32_t*t){F*f=ctx;assert(c==&ctl);if(!v(f,'T'))return false;*t=f->expected_type;return true;}
static bool input_manager(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&im;return true;}
static bool button(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==&im&&t==f->expected_type);if(!v(f,'B'))return false;*b=7;return true;}
static bool array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**r){F*f=ctx;assert(a==&act);if(!v(f,'A'))return false;*r=&arr;return true;}
static bool at(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t b,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&arr&&b==7);if(!v(f,'E'))return false;*p=&list;return true;}
static bool list_count(void*ctx,const MarvelSourceDirectionInputs*p,int32_t*n){F*f=ctx;assert(p==&list);if(!v(f,'N'))return false;*n=1;return true;}
static bool clear(void*ctx,const MarvelSourceDirectionInputs*p){F*f=ctx;assert(p==&list);if(!v(f,'X'))return false;++f->cleared;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool b){F*f=ctx;assert(a==&act&&b&&f->cleared==1);return v(f,'R');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,const MarvelSourceInputPlayerInfo*host,const MarvelSourceScalarController*c){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_controller_type=type;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;l.set_was_just_reset=reset;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=input_manager;
    MarvelSourceActionInputBindingsOps b={&o,button,array,at,list_count,0,0,0,clear};
    MarvelSourceActionDefaultControllerOps d={&b,player_manager,get_players,count,item,is_local,get_controller};
    const MarvelSourceInputPlayerInfo *actual_host=&players[3];
    const MarvelSourceScalarController *actual_ctl=&ctl;
    const MarvelSourceDirectionInputs *inputs=&sentinel;
    bool ok=route==0?marvel_source_player_manager_get_local_host(&d,&pm,&actual_host):
        route==1?marvel_source_action_get_default_controller(&d,&actual_ctl):
        route==2?marvel_source_action_get_inputs_default(&d,&act,&inputs):
        marvel_source_action_clear_custom_inputs_default(&d,&act);
    assert(ok==expected&&!strcmp(f.trace,trace));
    assert(actual_host==(expected&&route==0?host:&players[3]));
    assert(actual_ctl==(expected&&route==1?c:&ctl));
    assert(inputs==(expected&&route==2?&list:&sentinel));
    ++checks;
}
static void all(F f,int route,const char*trace,const MarvelSourceInputPlayerInfo*host,const MarvelSourceScalarController*c){
    run(f,route,trace,true,host,c);
    for(unsigned i=0;trace[i];i++){char prefix[48]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,route,prefix,false,0,0);}
}
int main(void){
    F f={0};f.counts[0]=3;f.counts[1]=2;f.item[0]=&players[0];f.item[1]=&players[1];f.item[2]=&players[2];f.local[1]=true;f.expected_type=4;
    all(f,0,"PCPILPCPILPI",&players[2],0);all(f,1,"SPCPILPCPILPIH",0,&ctl);
    all(f,2,"SPCPILPCPILPIHTMBAEN",0,0);all(f,3,"SPCPILPCPILPIHTMBAEXR",0,0);
    f.item[2]=0;f.expected_type=11;all(f,0,"PCPILPCPILPI",0,0);all(f,1,"SPCPILPCPILPI",0,0);
    all(f,2,"SPCPILPCPILPIMBAEN",0,0);all(f,3,"SPCPILPCPILPI",0,0);
    f.item[2]=&players[2];f.null_controller=true;all(f,1,"SPCPILPCPILPIH",0,0);
    all(f,2,"SPCPILPCPILPIHMBAEN",0,0);all(f,3,"SPCPILPCPILPIH",0,0);
    f.counts[1]=1;all(f,1,"SPCPILPC",0,0);
    f.counts[0]=0;all(f,2,"SPCMBAEN",0,0);all(f,3,"SPC",0,0);
    f.null_manager=true;run(f,1,"S",false,0,0);f.null_manager=false;
    f.null_list=true;f.null_list_at=1;run(f,1,"SP",false,0,0);f.null_list=false;
    f.counts[0]=2;f.item[0]=0;run(f,1,"SPCPI",false,0,0);
    printf("PASS %u representative original local-host/controller checks\n",checks);
}
