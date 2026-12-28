#include "marvel_source_input_wrapper_generic_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputActionLocId{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
struct MarvelSourceActionObservableInputCollection{int n;};
struct MarvelSourceInputCollectionChangedDelegate{int n;};
static const MarvelSourceScalarAction action={1};
static const MarvelSourceBaseInputAction base={1};
static const MarvelSourceInputActionLocId loc={1};
static const MarvelSourceActionCustomInputArray arrays[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10}};
static const MarvelSourceDirectionInputs lists[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9}};
static const MarvelSourceActionDefaultInputCollection defaults[]={{0},{1}};
static const MarvelSourceActionObservableInputCollection collection={1};
static const MarvelSourceInputCollectionChangedDelegate handler={1};
typedef struct F{
    unsigned calls,fail,reads,lists,stores;
    unsigned null_array_at;
    bool null_default,null_collection,missing_loc,published_default,subscribed;
    const MarvelSourceActionCustomInputArray *last_array;
    const MarvelSourceDirectionInputs *last_list;
    char trace[160]; unsigned kind,constructs[3],inner_subs[3],outer_subs[3],set_handlers; bool set_scalar_written,set_dir_written,named,bad_generic,replace_view,null_inner_view;
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool qualify(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceBaseInputAction**b){F*f=ctx;assert(a==&action);if(!v(f,'Q'))return false;*b=&base;return true;}
static bool loc_ctor(void*ctx,const MarvelSourceInputActionLocId**l){F*f=ctx;if(!v(f,'L'))return false;*l=f->missing_loc?0:&loc;return true;}
static bool loc_store(void*ctx,const MarvelSourceBaseInputAction*b,const MarvelSourceInputActionLocId*l){F*f=ctx;assert(b==&base&&l==&loc);return v(f,'F');}
static bool object(void*ctx,const MarvelSourceBaseInputAction*b){F*f=ctx;assert(b==&base);return v(f,'O');}
static bool notify(void*ctx,const MarvelSourceBaseInputAction*b){F*f=ctx;assert(b==&base);return v(f,'N');}
static bool new_array(void*ctx,int32_t n,const MarvelSourceActionCustomInputArray**a){F*f=ctx;assert(n==10);if(!v(f,'A'))return false;*a=&arrays[0];return true;}
static bool write_array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray*p){F*f=ctx;assert(a==&action&&p==&arrays[0]);return v(f,'W');}
static bool read_array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&action&&f->reads<10);if(!v(f,'R'))return false;
    f->last_array=&arrays[++f->reads];*p=f->reads==f->null_array_at?0:f->last_array;return true;}
static bool make_list(void*ctx,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(f->lists<10);if(!v(f,'C'))return false;f->last_list=*p=&lists[f->lists++];return true;}
static bool store_list(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t i,const MarvelSourceDirectionInputs*p){F*f=ctx;assert(a==f->last_array&&p==f->last_list&&i==(int32_t)f->stores);if(!v(f,'S'))return false;++f->stores;return true;}
static bool make_default(void*ctx,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;if(!v(f,'D'))return false;*p=&defaults[0];return true;}
static bool store_default(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection*p){F*f=ctx;assert(a==&action&&p==&defaults[0]);if(!v(f,'P'))return false;f->published_default=true;return true;}
static bool get_default(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection**p){F*f=ctx;assert(a==&action&&f->published_default);if(!v(f,'G'))return false;*p=f->null_default?0:&defaults[1];return true;}
static bool make_handler(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputCollectionChangedDelegate**h){F*f=ctx;assert(a==&action);if(!v(f,'H'))return false;*h=&handler;return true;}
static bool subscribe(void*ctx,const MarvelSourceActionObservableInputCollection*c,const MarvelSourceInputCollectionChangedDelegate*h){F*f=ctx;assert(c==&collection&&h==&handler);if(!v(f,'U'))return false;f->subscribed=true;return true;}

struct MarvelSourceObservableCollectionType{unsigned n;};
struct MarvelSourceObservableCollection{unsigned n;};
struct MarvelSourceObservableList{unsigned n;};
struct MarvelSourceObservableView{unsigned n;};
struct MarvelSourceObservableChangedDelegate{unsigned n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceActionSetScalarObservable{int n;};
struct MarvelSourceActionSetDirectionObservable{int n;};
static const MarvelSourceObservableCollectionType types[]={{0},{1},{2}};
static const MarvelSourceObservableCollection generic[]={{0},{1},{2},{3},{4},{5}};
static const MarvelSourceObservableList gl[]={{0},{1},{2}};
static const MarvelSourceObservableView gv[]={{0},{1},{2},{3},{4},{5}};
static const MarvelSourceObservableChangedDelegate gd[]={{0},{1},{2}};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputSetName name={1};
static const MarvelSourceInputActionCollection actions[]={{0},{1}};
static const MarvelSourceInputDirectionCollection dirs[]={{0},{1}};
static const MarvelSourceActionSetScalarObservable so={1};
static const MarvelSourceActionSetDirectionObservable d_o={1};
static const MarvelSourceInputCollectionChangedDelegate set_handlers[]={{1},{2}};
static bool new_glist(void*x,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableList**out){F*f=x;assert(t==&types[f->kind]);if(!v(f,'l'))return false;*out=&gl[f->kind];return true;}
static bool write_glist(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableList*l){F*f=x;assert(c==&generic[f->kind*2]&&l==&gl[f->kind]);return v(f,'w');}
static bool new_gview(void*x,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableView**out){F*f=x;assert(t==&types[f->kind]);if(!v(f,'v'))return false;*out=&gv[f->kind*2];return true;}
static bool write_gview(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableView*w){F*f=x;assert(c==&generic[f->kind*2]&&w==&gv[f->kind*2]);return v(f,'x');}
static bool write_sync(void*x,const MarvelSourceObservableCollection*c,bool b){F*f=x;assert(c==&generic[f->kind*2]&&b);return v(f,'t');}
static bool generic_object(void*x,const MarvelSourceObservableCollection*c){F*f=x;assert(c==&generic[f->kind*2]);if(!v(f,'o'))return false;++f->constructs[f->kind];return true;}
static bool generic_read(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableView**out){
    F*f=x;assert(c==&generic[f->kind*2]||c==&generic[f->kind*2+1]);if(!v(f,'g'))return false;
    *out=f->null_inner_view&&!f->inner_subs[f->kind]?0:f->null_collection&&f->inner_subs[f->kind]?0:&gv[c->n];return true;
}
static bool generic_delegate(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableChangedDelegate**out){F*f=x;assert(c==&generic[f->kind*2]);if(!v(f,'h'))return false;*out=&gd[f->kind];return true;}
static bool generic_subscribe(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableChangedDelegate*h){F*f=x;assert(w==&gv[f->kind*2]&&h==&gd[f->kind]);if(!v(f,'u'))return false;++f->inner_subs[f->kind];return true;}
static bool reserve_data(void*x,const MarvelSourceActionDefaultInputCollection**out){F*f=x;f->kind=0;return make_default(x,out);}
static bool qualify_data(void*x,const MarvelSourceActionDefaultInputCollection*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**out){F*f=x;assert(t==&types[0]&&(w==&defaults[0]||w==&defaults[1]));f->kind=0;if(!v(f,'q'))return false;*out=&generic[w==&defaults[1]?1:0];return true;}
static bool qualify_data_view(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceActionObservableInputCollection**out){F*f=x;assert(t==&types[0]&&w==&gv[1]&&f->inner_subs[0]==1);if(!v(f,'z'))return false;*out=&collection;return true;}
static bool reserve_scalar(void*x,const MarvelSourceInputActionCollection**out){F*f=x;f->kind=1;if(!v(f,'A'))return false;*out=&actions[0];return true;}
static bool qualify_scalar(void*x,const MarvelSourceInputActionCollection*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**out){F*f=x;assert(t==&types[1]&&(w==&actions[0]||w==&actions[1]));f->kind=1;if(!v(f,'q'))return false;*out=&generic[2+(w==&actions[1])];return true;}
static bool qualify_scalar_view(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceActionSetScalarObservable**out){F*f=x;assert(t==&types[1]&&w==&gv[3]&&f->inner_subs[1]==1);if(!v(f,'z'))return false;*out=&so;return true;}
static bool reserve_direction(void*x,const MarvelSourceInputDirectionCollection**out){F*f=x;assert(f->set_scalar_written);f->kind=2;if(!v(f,'D'))return false;*out=&dirs[0];return true;}
static bool qualify_direction(void*x,const MarvelSourceInputDirectionCollection*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**out){F*f=x;assert(t==&types[2]&&(w==&dirs[0]||w==&dirs[1]));f->kind=2;if(!v(f,'q'))return false;*out=&generic[4+(w==&dirs[1])];return true;}
static bool qualify_direction_view(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableCollectionType*t,const MarvelSourceActionSetDirectionObservable**out){F*f=x;assert(t==&types[2]&&w==&gv[5]&&f->inner_subs[2]==1);if(!v(f,'z'))return false;*out=&d_o;return true;}
static bool store_scalar(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection*w){F*f=x;assert(s==&set&&w==&actions[0]&&f->inner_subs[1]==1);if(!v(f,'W'))return false;f->set_scalar_written=true;return true;}
static bool store_direction(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection*w){F*f=x;assert(s==&set&&w==&dirs[0]&&f->inner_subs[2]==1);if(!v(f,'V'))return false;f->set_dir_written=true;return true;}
static bool set_object(void*x,const MarvelSourceInputActionSet*s){F*f=x;assert(s==&set&&f->set_scalar_written&&f->set_dir_written);return v(f,'O');}
static bool read_scalar(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){F*f=x;assert(s==&set&&f->set_scalar_written);if(!v(f,'R'))return false;*out=&actions[1];return true;}
static bool read_direction(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**out){F*f=x;assert(s==&set&&f->outer_subs[1]==1);if(!v(f,'T'))return false;*out=&dirs[1];return true;}
static bool set_handler(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputCollectionChangedDelegate**out){F*f=x;assert(s==&set&&f->set_handlers<2);if(!v(f,'H'))return false;*out=&set_handlers[f->set_handlers++];return true;}
static bool sub_scalar(void*x,const MarvelSourceActionSetScalarObservable*w,const MarvelSourceInputCollectionChangedDelegate*h){F*f=x;assert(w==&so&&h==&set_handlers[0]);if(!v(f,'S'))return false;++f->outer_subs[1];return true;}
static bool sub_direction(void*x,const MarvelSourceActionSetDirectionObservable*w,const MarvelSourceInputCollectionChangedDelegate*h){F*f=x;assert(w==&d_o&&h==&set_handlers[1]);if(!v(f,'U'))return false;++f->outer_subs[2];return true;}
static bool write_name(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputSetName*n){F*f=x;assert(s==&set&&n==&name&&f->outer_subs[2]);if(!v(f,'N'))return false;f->named=true;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,unsigned ctor_count,unsigned inner_count,unsigned outer_count,bool named){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.get_actions=read_scalar;
    MarvelSourceActionInputBindingsOps bindings={0};bindings.owner=&owner;bindings.read_custom_array=read_array;bindings.get_default_inputs=get_default;
    MarvelSourceBaseInputActionCtorOps b={&owner,loc_ctor,loc_store,object,notify};
    MarvelSourceInputActionCtorOps action_ops={&bindings,&b,qualify,new_array,write_array,make_list,store_list,0,store_default,0,make_handler,subscribe};
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=read_direction;
    MarvelSourceActionSetMembershipOps membership={0};membership.lookup=&lookup;
    MarvelSourceActionSetCtorOps set_ops={&membership,0,store_scalar,0,store_direction,set_object,0,0,set_handler,sub_scalar,sub_direction,write_name};
    MarvelSourceJsonObservableCollectionOps generic_ops={0};generic_ops.ctx=&f;generic_ops.type=&types[0];
    generic_ops.new_list=new_glist;generic_ops.write_list=write_glist;generic_ops.new_collection=new_gview;generic_ops.write_collection=write_gview;generic_ops.read_collection=generic_read;generic_ops.write_should_sync=write_sync;generic_ops.object_ctor=generic_object;generic_ops.construct_changed_delegate=generic_delegate;generic_ops.subscribe_changed=generic_subscribe;
    MarvelSourceJsonObservableCollectionOps gs=generic_ops,gr=generic_ops;gs.type=&types[1];gr.type=f.bad_generic?&types[1]:&types[2];
    MarvelSourceInputWrapperGenericCompositionOps o={&action_ops,&set_ops,&generic_ops,&gs,&gr,reserve_data,qualify_data,qualify_data_view,reserve_scalar,qualify_scalar,qualify_scalar_view,reserve_direction,qualify_direction,qualify_direction_view};
    bool ok=route==0?marvel_source_input_action_ctor_generic(&o,&action):
         route==1?marvel_source_input_action_set_ctor_generic(&o,&set):
                  marvel_source_input_action_set_ctor_name_generic(&o,&set,&name);
    assert(ok==expected&&!strcmp(trace,f.trace)&&f.constructs[0]+f.constructs[1]+f.constructs[2]==ctor_count&&f.inner_subs[0]+f.inner_subs[1]+f.inner_subs[2]==inner_count&&f.outer_subs[1]+f.outer_subs[2]+(f.subscribed?1u:0u)==outer_count&&f.named==named);
    if(route==0&&expected)assert(f.stores==10&&f.published_default);
    ++checks;
}
int main(void){
    F f={0};
    char action_trace[160]="AWQLFORCSRCSRCSRCSRCSRCSRCSRCSRCSRCS";
    strcat(action_trace,"DqlwvxtoghuPGqgzHU");
    run(f,0,action_trace,true,1,1,1,false);
    const char *set_trace="AqlwvxtoghuWDqlwvxtoghuVORqgzHSTqgzHU";
    run(f,1,set_trace,true,2,2,2,false);
    char named[160];strcpy(named,set_trace);strcat(named,"N");run(f,2,named,true,2,2,2,true);
    f.bad_generic=true;run(f,1,"",false,0,0,0,false);f.bad_generic=false;
    f.null_inner_view=true;run(f,1,"Aqlwvxtogh",false,1,0,0,false);f.null_inner_view=false;
    f.null_collection=true;run(f,1,"AqlwvxtoghuWDqlwvxtoghuVORqgH",false,2,2,0,false);f.null_collection=false;
    f.fail=12;run(f,1,"AqlwvxtoghuW",false,1,1,0,false);
    f.fail=0;f.null_default=true;char prefix[160];strcpy(prefix,action_trace);*strrchr(prefix,'q')=0;
    run(f,0,prefix,false,1,1,0,false);
    printf("PASS %u direct generic input-wrapper constructor composition checks\n",checks);
}
