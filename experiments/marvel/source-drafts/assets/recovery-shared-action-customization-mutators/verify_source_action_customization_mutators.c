#include "marvel_source_action_customization_mutators.h"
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
static const MarvelSourceDirectionInputs list={1};
typedef struct F{
    unsigned calls,fail,reads,items,local_reads,count_reads,cleared;
    int32_t counts[4],expected_type;
    const MarvelSourceInputPlayerInfo *item[4];
    bool local[4],null_manager,null_list,null_controller;
    unsigned null_list_at,added,moved,disposed;
    const MarvelSourceInputPlayerList *last;
    char trace[80];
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
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool b){F*f=ctx;assert(a==&act&&b);return v(f,'R');}

struct MarvelSourceInputEnumerable{int n;};
struct MarvelSourceInputCustomizationEnumerator{int n;};
struct MarvelSourceDirectionInputData{int n;};
static const MarvelSourceInputEnumerable seq={1};
static MarvelSourceInputCustomizationEnumerator en={1};
static const MarvelSourceDirectionInputData data={1};
static bool add(void*ctx,const MarvelSourceDirectionInputs*p,const MarvelSourceDirectionInputData*i){F*f=ctx;assert(p==&list&&(i==&data||!i));if(!v(f,'+'))return false;++f->added;return true;}
static bool begin(void*ctx,const MarvelSourceInputEnumerable*p,MarvelSourceInputCustomizationEnumerator**e){F*f=ctx;assert(p==&seq);if(!v(f,'G'))return false;*e=&en;return true;}
static bool move(void*ctx,MarvelSourceInputCustomizationEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'>'))return false;*b=f->moved++<2;return true;}
static bool current(void*ctx,MarvelSourceInputCustomizationEnumerator*e,const MarvelSourceDirectionInputData**i){F*f=ctx;assert(e==&en);if(!v(f,'i'))return false;*i=f->moved==1?&data:0;return true;}
static bool dispose(void*ctx,MarvelSourceInputCustomizationEnumerator*e){F*f=ctx;assert(e==&en);++f->disposed;return v(f,'D');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,unsigned added,unsigned cleared,unsigned disposed){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_controller_type=type;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;l.set_was_just_reset=reset;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.get_manager_singleton=input_manager;
    MarvelSourceActionInputBindingsOps b={&o,button,array,at,list_count,0,0,0,clear};
    MarvelSourceActionDefaultControllerOps d={&b,player_manager,get_players,count,item,is_local,get_controller};
    MarvelSourceActionCustomizationMutatorOps x={&d,add,begin,move,current,dispose};
    bool ok=route==0?marvel_source_action_add_customization(&x,&act,7,&data):
            route==1?marvel_source_action_add_customizations(&x,&act,7,&seq):
            route==2?marvel_source_action_replace_customization(&x,&act,&data):
            marvel_source_action_replace_customizations(&x,&act,&seq);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.added==added&&f.cleared==cleared&&f.disposed==disposed);++checks;
}
int main(void){
    F f={0};f.counts[0]=1;f.item[0]=&players[0];f.item[1]=&players[0];f.local[0]=true;f.expected_type=4;
    run(f,0,"AE+R",true,1,0,0);
    run(f,1,"G>iAE+R>iAE+R>D",true,2,0,1);
    run(f,2,"SPCPILPIHTMBAEXRAE+R",true,1,1,0);
    run(f,3,"SPCPILPIHTMBAEXRG>iAE+R>iAE+R>D",true,2,1,1);
    f.fail=4;run(f,0,"AE+R",false,1,0,0);f.fail=7;run(f,1,"G>iAE+RD",false,1,0,1);
    f.fail=8;run(f,1,"G>iAE+R>D",false,1,0,1);
    f.fail=14;run(f,1,"G>iAE+R>iAE+R>D",false,2,0,1);
    f.fail=16;run(f,2,"SPCPILPIHTMBAEXR",false,0,1,0);
    f.fail=0;f.null_controller=true;run(f,2,"SPCPILPIH",true,0,0,0);run(f,3,"SPCPILPIH",true,0,0,0);
    printf("PASS %u original customization method checks\n",checks);
}
