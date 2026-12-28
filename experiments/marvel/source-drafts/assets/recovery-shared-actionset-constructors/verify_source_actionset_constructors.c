#include "marvel_source_actionset_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceActionSetScalarObservable{int n;};
struct MarvelSourceActionSetDirectionObservable{int n;};
struct MarvelSourceInputCollectionChangedDelegate{int n;};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputSetName name={1};
static const MarvelSourceInputActionCollection scalar[]={{0},{1}};
static const MarvelSourceInputDirectionCollection direction[]={{0},{1}};
static const MarvelSourceActionSetScalarObservable so={1};
static const MarvelSourceActionSetDirectionObservable d_o={1};
static const MarvelSourceInputCollectionChangedDelegate handlers[]={{0},{1}};
typedef struct F{
    unsigned calls,fail,handlers;
    bool null_scalar_wrapper,null_direction_wrapper,null_scalar_observable,null_direction_observable,null_name;
    bool scalar_written,direction_written,scalar_subscribed,direction_subscribed,name_written;
    char trace[24];
}F;
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool make_actions(void*ctx,const MarvelSourceInputActionCollection**a){F*f=ctx;if(!v(f,'A'))return false;*a=&scalar[0];return true;}
static bool store_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection*a){F*f=ctx;assert(s==&set&&a==&scalar[0]);if(!v(f,'W'))return false;f->scalar_written=true;return true;}
static bool make_dirs(void*ctx,const MarvelSourceInputDirectionCollection**d){F*f=ctx;assert(f->scalar_written);if(!v(f,'D'))return false;*d=&direction[0];return true;}
static bool store_dirs(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection*d){F*f=ctx;assert(s==&set&&d==&direction[0]);if(!v(f,'V'))return false;f->direction_written=true;return true;}
static bool object(void*ctx,const MarvelSourceInputActionSet*s){F*f=ctx;assert(s==&set&&f->scalar_written&&f->direction_written);return v(f,'O');}
static bool read_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**a){F*f=ctx;assert(s==&set&&f->scalar_written);if(!v(f,'R'))return false;*a=f->null_scalar_wrapper?0:&scalar[1];return true;}
static bool read_dirs(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**d){F*f=ctx;assert(s==&set&&f->scalar_subscribed);if(!v(f,'T'))return false;*d=f->null_direction_wrapper?0:&direction[1];return true;}
static bool get_so(void*ctx,const MarvelSourceInputActionCollection*a,const MarvelSourceActionSetScalarObservable**c){F*f=ctx;assert(a==&scalar[1]);if(!v(f,'C'))return false;*c=f->null_scalar_observable?0:&so;return true;}
static bool get_do(void*ctx,const MarvelSourceInputDirectionCollection*d,const MarvelSourceActionSetDirectionObservable**c){F*f=ctx;assert(d==&direction[1]);if(!v(f,'K'))return false;*c=f->null_direction_observable?0:&d_o;return true;}
static bool make_handler(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputCollectionChangedDelegate**h){F*f=ctx;assert(s==&set&&f->handlers<2);if(!v(f,'H'))return false;*h=&handlers[f->handlers++];return true;}
static bool sub_scalar(void*ctx,const MarvelSourceActionSetScalarObservable*c,const MarvelSourceInputCollectionChangedDelegate*h){F*f=ctx;assert(c==&so&&h==&handlers[0]);if(!v(f,'S'))return false;f->scalar_subscribed=true;return true;}
static bool sub_direction(void*ctx,const MarvelSourceActionSetDirectionObservable*c,const MarvelSourceInputCollectionChangedDelegate*h){F*f=ctx;assert(c==&d_o&&h==&handlers[1]);if(!v(f,'U'))return false;f->direction_subscribed=true;return true;}
static bool write_name(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputSetName*n){F*f=ctx;assert(s==&set&&n==(f->null_name?0:&name));if(!v(f,'N'))return false;f->name_written=true;return true;}
static bool notify(void*ctx,const MarvelSourceInputActionSet*s,MarvelSourceActionSetMembershipProperty p){F*f=ctx;assert(s==&set&&p==MARVEL_SOURCE_ACTION_SET_ACTIONS);return v(f,'X');}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,bool sw,bool dw,bool ss,bool ds,bool nw,unsigned nh){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.get_actions=read_actions;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=read_dirs;
    MarvelSourceActionSetMembershipOps membership={0};membership.lookup=&lookup;membership.notify_set_property=notify;
    MarvelSourceActionSetCtorOps ops={&membership,make_actions,store_actions,make_dirs,store_dirs,object,get_so,get_do,make_handler,sub_scalar,sub_direction,write_name};
    bool got=route==0?marvel_source_input_action_set_ctor(&ops,&set):
        route==1?marvel_source_input_action_set_ctor_name(&ops,&set,f.null_name?0:&name):
        route==2?marvel_source_input_action_set_set_name(&ops,&set,f.null_name?0:&name):
        marvel_source_input_action_set_collection_changed(&ops,&set);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.scalar_written==sw&&f.direction_written==dw&&f.scalar_subscribed==ss&&f.direction_subscribed==ds&&f.name_written==nw&&f.handlers==nh);++checks;
}
int main(void){
    F f={0};run(f,0,"AWDVORCHSTKHU",true,true,true,true,true,false,2);
    run(f,1,"AWDVORCHSTKHUN",true,true,true,true,true,true,2);
    f.null_name=true;run(f,1,"AWDVORCHSTKHUN",true,true,true,true,true,true,2);run(f,2,"N",true,false,false,false,false,true,0);f.null_name=false;
    run(f,3,"X",true,false,false,false,false,false,0);
    f.fail=4;run(f,0,"AWDV",false,true,false,false,false,false,0);f.fail=5;run(f,0,"AWDVO",false,true,true,false,false,false,0);
    f.fail=9;run(f,0,"AWDVORCHS",false,true,true,false,false,false,1);f.fail=13;run(f,0,"AWDVORCHSTKHU",false,true,true,true,false,false,2);
    f.fail=14;run(f,1,"AWDVORCHSTKHUN",false,true,true,true,true,false,2);f.fail=0;
    f.null_scalar_wrapper=true;run(f,0,"AWDVOR",false,true,true,false,false,false,0);f.null_scalar_wrapper=false;
    f.null_scalar_observable=true;run(f,0,"AWDVORCH",false,true,true,false,false,false,1);f.null_scalar_observable=false;
    f.null_direction_wrapper=true;run(f,0,"AWDVORCHST",false,true,true,true,false,false,1);f.null_direction_wrapper=false;
    f.null_direction_observable=true;run(f,0,"AWDVORCHSTKH",false,true,true,true,false,false,2);
    printf("PASS %u representative original action set constructor checks\n",checks);
}
