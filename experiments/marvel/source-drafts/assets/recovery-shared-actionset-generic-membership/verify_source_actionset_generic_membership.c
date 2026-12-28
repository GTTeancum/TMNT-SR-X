#include "marvel_source_actionset_generic_membership.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceInputActionEnumerator{int n;};
struct MarvelSourceInputDirectionEnumerator{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceScalarId{int n;};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputSetName name={1};
static const MarvelSourceScalarAction acts[]={{0},{1}};
static const MarvelSourceDirectionAction dirs[]={{0},{1}};
static const MarvelSourceInputActionCollection actions[]={{0},{1}};
static const MarvelSourceInputDirectionCollection directions[]={{0},{1}};
static MarvelSourceInputActionEnumerator ae={1};
static MarvelSourceInputDirectionEnumerator de={1};
static const MarvelSourceDirectionScalarId axis={1};
static const MarvelSourceScalarId sid={1};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F {
    unsigned calls,fail,collections,axis_reads,adds,notifies;
    bool duplicate,null_member,remove_result,collection_remove_result,bad_owner; unsigned kind,list_mutations,view_mutations;
    char trace[64];
} F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool scalar_name(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**n){F*f=ctx;assert(a==&acts[0]||a==&acts[1]);if(!v(f,'N'))return false;*n=&name;return true;}
static bool dir_name(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputSetName**n){F*f=ctx;assert(a==&dirs[0]||a==&dirs[1]);if(!v(f,'N'))return false;*n=&name;return true;}
static bool get_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**a){F*f=ctx;assert(s==&set&&f->collections<2);if(!v(f,'C'))return false;*a=&actions[f->collections++];return true;}
static bool get_dirs(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**a){F*f=ctx;assert(s==&set&&f->collections<2);if(!v(f,'D'))return false;*a=&directions[f->collections++];return true;}
static bool begin_a(void*ctx,const MarvelSourceInputActionCollection*a,MarvelSourceInputActionEnumerator**e){F*f=ctx;assert(a==&actions[0]);if(!v(f,'B'))return false;*e=&ae;return true;}
static bool begin_d(void*ctx,const MarvelSourceInputDirectionCollection*a,MarvelSourceInputDirectionEnumerator**e){F*f=ctx;assert(a==&directions[0]);if(!v(f,'B'))return false;*e=&de;return true;}
static bool next_a(void*ctx,MarvelSourceInputActionEnumerator*e,bool*b){F*f=ctx;assert(e==&ae);if(!v(f,'J'))return false;*b=f->duplicate;return true;}
static bool next_d(void*ctx,MarvelSourceInputDirectionEnumerator*e,bool*b){F*f=ctx;assert(e==&de);if(!v(f,'J'))return false;*b=f->duplicate;return true;}
static bool current_a(void*ctx,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**a){F*f=ctx;assert(e==&ae);if(!v(f,'R'))return false;*a=&acts[1];return true;}
static bool current_d(void*ctx,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**a){F*f=ctx;assert(e==&de);if(!v(f,'R'))return false;*a=&dirs[1];return true;}
static bool dispose_a(void*ctx,MarvelSourceInputActionEnumerator*e){F*f=ctx;assert(e==&ae);return v(f,'X');}
static bool dispose_d(void*ctx,MarvelSourceInputDirectionEnumerator*e){F*f=ctx;assert(e==&de);return v(f,'X');}
static bool compare(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ic,int32_t*c){F*f=ctx;assert(a==&name&&b==&name&&ic);if(!v(f,'E'))return false;*c=0;return true;}
static bool direction_write(void*ctx,const MarvelSourceDirectionAction*d,const MarvelSourceInputActionSet*s){F*f=ctx;assert(d==&dirs[0]&&s==&set);return v(f,'S');}
static bool direction_read(void*ctx,const MarvelSourceDirectionAction*d,const MarvelSourceInputActionSet**s){F*f=ctx;assert(d==&dirs[0]);if(!v(f,'T'))return false;*s=&set;return true;}
static bool axis_get(void*ctx,const MarvelSourceDirectionAction*d,MarvelSourceDirectionAxis a,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(d==&dirs[0]&&a==order[f->axis_reads++]);if(!v(f,'A'))return false;*i=&axis;return true;}
static bool qualify(void*ctx,const MarvelSourceDirectionScalarId*a,const MarvelSourceScalarId**i){F*f=ctx;assert(a==&axis);if(!v(f,'Q'))return false;*i=&sid;return true;}
static bool set_id(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=ctx;assert(i==&sid&&s==&set);return v(f,'W');}
static bool raise(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*b){F*f=ctx;assert(i==&sid&&p==MARVEL_SOURCE_INPUT_PROPERTY_SET);if(!v(f,'P'))return false;*b=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool subscribe_a(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputActionSet*s){F*f=ctx;assert(a==&acts[0]&&s==&set);return v(f,'!');}
static bool subscribe_d(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputActionSet*s){F*f=ctx;assert(a==&dirs[0]&&s==&set);return v(f,'!');}
static bool notify(void*ctx,const MarvelSourceInputActionSet*s,MarvelSourceActionSetMembershipProperty p){F*f=ctx;assert(s==&set);if(!v(f,p==MARVEL_SOURCE_ACTION_SET_ACTIONS?'a':'d'))return false;++f->notifies;return true;}

struct MarvelSourceObservableCollectionType{unsigned n;};
struct MarvelSourceObservableCollection{unsigned n;};
struct MarvelSourceObservableList{unsigned n;};
struct MarvelSourceObservableView{unsigned n;};
struct MarvelSourceObservableValue{unsigned n;};
static const MarvelSourceObservableCollectionType types[]={{0},{1}};
static const MarvelSourceObservableCollection wrappers[]={{0},{1},{2},{3}};
static const MarvelSourceObservableList list_views[]={{0},{1},{2},{3}};
static const MarvelSourceObservableView coll_views[]={{0},{1},{2},{3}};
static const MarvelSourceObservableValue values[]={{0},{1}};
static bool qualify_scalar_wrapper(void*x,const MarvelSourceInputActionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**out){F*f=x;assert(t==&types[0]&&c==&actions[f->collections-1]);f->kind=0;if(!v(f,'q'))return false;*out=&wrappers[f->collections-1];return true;}
static bool qualify_direction_wrapper(void*x,const MarvelSourceInputDirectionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**out){F*f=x;assert(t==&types[1]&&c==&directions[f->collections-1]);f->kind=1;if(!v(f,'q'))return false;*out=&wrappers[2+f->collections-1];return true;}
static bool qualify_scalar_value(void*x,const MarvelSourceScalarAction*a,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableValue**out){F*f=x;assert(a==&acts[0]&&t==&types[0]&&f->kind==0);if(!v(f,'v'))return false;*out=&values[0];return true;}
static bool qualify_direction_value(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableValue**out){F*f=x;assert(a==&dirs[0]&&t==&types[1]&&f->kind==1);if(!v(f,'v'))return false;*out=&values[1];return true;}
static unsigned ordinal(F*f){return f->kind*2+f->collections-1;}
static bool read_list(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableList**out){F*f=x;assert(c==&wrappers[ordinal(f)]);if(!v(f,'l'))return false;*out=&list_views[ordinal(f)];return true;}
static bool read_collection(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableView**out){F*f=x;assert(c==&wrappers[ordinal(f)]);if(!v(f,'c'))return false;*out=&coll_views[ordinal(f)];return true;}
static bool add_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*a){F*f=x;assert(l==&list_views[ordinal(f)]&&a==&values[f->kind]);if(!v(f,'+'))return false;++f->list_mutations;return true;}
static bool add_view(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableValue*a){F*f=x;assert(w==&coll_views[ordinal(f)]&&a==&values[f->kind]&&f->list_mutations==1);if(!v(f,'*'))return false;++f->view_mutations;return true;}
static bool remove_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*a,bool*out){F*f=x;assert(l==&list_views[ordinal(f)]&&a==(f->null_member?0:&values[f->kind]));if(!v(f,'-'))return false;++f->list_mutations;*out=f->remove_result;return true;}
static bool remove_view(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableValue*a,bool*out){F*f=x;assert(w==&coll_views[ordinal(f)]&&a==(f->null_member?0:&values[f->kind])&&f->list_mutations==1);if(!v(f,'='))return false;++f->view_mutations;*out=f->collection_remove_result;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,unsigned list_ops,unsigned view_ops,unsigned notices){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.get_actions=get_actions;owner.begin_actions=begin_a;owner.move_next_action=next_a;owner.current_action=current_a;owner.dispose_actions=dispose_a;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_scalar_name=scalar_name;lookup.get_direction_name=dir_name;lookup.compare_name=compare;lookup.get_directions=get_dirs;lookup.begin_directions=begin_d;lookup.move_next_direction=next_d;lookup.current_direction=current_d;lookup.dispose_directions=dispose_d;
    MarvelSourceInputIdBindingOps binding={0};binding.lookup=&lookup;binding.write_id_set=set_id;binding.resolve_raise_body=raise;
    MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;direction.get_axis_id=axis_get;
    MarvelSourceDirectionActionSetBindingOps db={&direction,&binding,direction_write,direction_read,qualify};
    MarvelSourceActionSetMembershipOps source={&lookup,&db,0,0,0,0,subscribe_a,subscribe_d,notify};
    MarvelSourceActionSetCtorOps setops={0};setops.membership=f.bad_owner?0:&source;
    MarvelSourceJsonObservableCollectionOps g={0};g.ctx=&f;g.type=&types[0];g.read_list=read_list;g.read_collection=read_collection;g.list_add=add_list;g.collection_add=add_view;g.list_remove=remove_list;g.collection_remove=remove_view;
    MarvelSourceJsonObservableCollectionOps gd=g;gd.type=&types[1];
    MarvelSourceInputWrapperGenericCompositionOps wrappers={0};wrappers.set=&setops;wrappers.scalar_actions=&g;wrappers.direction_actions=&gd;wrappers.qualify_scalar_actions=qualify_scalar_wrapper;wrappers.qualify_direction_actions=qualify_direction_wrapper;
    MarvelSourceActionSetGenericMembershipOps o={&source,&wrappers,qualify_scalar_value,qualify_direction_value};
    bool ok=route==0?marvel_source_input_set_add_action_generic(&o,&set,f.null_member?0:&acts[0]):
        route==1?marvel_source_input_set_add_direction_generic(&o,&set,f.null_member?0:&dirs[0]):
        route==2?marvel_source_input_set_remove_action_generic(&o,&set,f.null_member?0:&acts[0]):
                 marvel_source_input_set_remove_direction_generic(&o,&set,f.null_member?0:&dirs[0]);
    assert(ok==expected&&!strcmp(trace,f.trace)&&f.list_mutations==list_ops&&f.view_mutations==view_ops&&f.notifies==notices);++checks;
}
int main(void){
    F f={0};run(f,0,"NCBJXCqvl+c*!a",true,1,1,1);
    run(f,1,"NDBJXSATQWPATQWPATQWPATQWPDqvl+c*!d",true,1,1,1);
    f.duplicate=true;run(f,0,"NCBJRNEX",true,0,0,0);run(f,1,"NDBJRNEX",true,0,0,0);f.duplicate=false;
    run(f,2,"Cqvl-a",true,1,0,1);run(f,3,"Dqvl-d",true,1,0,1);
    f.remove_result=true;run(f,2,"Cqvl-c=a",true,1,1,1);run(f,3,"Dqvl-c=d",true,1,1,1);
    f.collection_remove_result=true;f.null_member=true;run(f,2,"Cql-c=a",true,1,1,1);
    run(f,3,"Dql-c=d",true,1,1,1);f.null_member=false;
    f.fail=12;run(f,0,"NCBJXCqvl+c*",false,1,0,0);f.fail=0;
    f.bad_owner=true;run(f,0,"",false,0,0,0);
    printf("PASS %u direct generic ActionSet membership checks\n",checks);
}
