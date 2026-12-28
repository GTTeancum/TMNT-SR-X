#include "marvel_source_actionset_scalar_enumerator.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int id;};
struct MarvelSourceScalarId{int id;};
static const MarvelSourceScalarId id={0};
struct MarvelSourceInputActionSet{int id;};
struct MarvelSourceInputSetName{int id;};
struct MarvelSourceInputActionSetList{int id;};
struct MarvelSourceInputSetEnumerator{int id;};
struct MarvelSourceInputActionCollection{int id;};
struct MarvelSourceInputActionEnumerator{int id;};
struct MarvelSourceScalarAction{int id;};
struct MarvelSourceObservableCollectionType{int id;};
struct MarvelSourceObservableCollection{int id;};
struct MarvelSourceObservableList{int id;};
struct MarvelSourceObservableListInterfaceEnumerator{int id;};
static const MarvelSourceInputActionManager manager={0};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputSetName name={0};
static const MarvelSourceInputActionSetList registry={0};
static MarvelSourceInputSetEnumerator reg_enum={0};
static const MarvelSourceInputActionCollection collections[]={{0},{1}};
static MarvelSourceInputActionEnumerator typed[]={{0},{1}};
static const MarvelSourceScalarAction actions[]={{0},{1},{2}};
static const MarvelSourceObservableCollectionType type={0};
static const MarvelSourceObservableCollection wrappers[]={{0},{1}};
static const MarvelSourceObservableList lists[]={{0},{1}};
static const MarvelSourceObservableListInterfaceEnumerator generic[]={{0},{1}};
typedef struct F{char trace[96];unsigned calls,fail,outer,active,inner,children,disposed,retired;bool no_match,bad_context,bad_owner,null_member;}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool read_registry(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**o){F*f=x;assert(m==&manager);if(!v(f,'R'))return false;*o=&registry;return true;}
static bool begin_registry(void*x,const MarvelSourceInputActionSetList*r,MarvelSourceInputSetEnumerator**o){F*f=x;assert(r==&registry);if(!v(f,'B'))return false;*o=&reg_enum;return true;}
static bool move_registry(void*x,MarvelSourceInputSetEnumerator*e,bool*o){F*f=x;assert(e==&reg_enum);if(!v(f,'N'))return false;*o=f->outer<2;return true;}
static bool current_registry(void*x,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**o){F*f=x;assert(e==&reg_enum&&f->outer<2);if(!v(f,'C'))return false;f->active=f->outer++;*o=&sets[f->active];return true;}
static bool dispose_registry(void*x,MarvelSourceInputSetEnumerator*e){F*f=x;assert(e==&reg_enum);return v(f,'X');}
static bool get_dirs(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**o){F*f=x;assert(s==&sets[f->active]);if(!v(f,'d'))return false;*o=&collections[f->active];return true;}
static bool qualify(void*x,const MarvelSourceInputActionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**o){F*f=x;assert(c==&collections[f->active]&&t==&type);if(!v(f,'q'))return false;*o=&wrappers[f->active];return true;}
static bool read_list(void*x,const MarvelSourceObservableCollection*w,const MarvelSourceObservableList**o){F*f=x;assert(w==&wrappers[f->active]);if(!v(f,'l'))return false;*o=&lists[f->active];return true;}
static bool enum_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableListInterfaceEnumerator**o){F*f=x;assert(l==&lists[f->active]);if(!v(f,'e'))return false;*o=&generic[f->active];return true;}
static bool project(void*x,const MarvelSourceObservableListInterfaceEnumerator*e,const MarvelSourceObservableCollectionType*t,MarvelSourceInputActionEnumerator**o){F*f=x;assert(e==&generic[f->active]&&t==&type);if(!v(f,'p'))return false;f->inner=0;*o=&typed[f->active];return true;}
static bool retire(void*x,const MarvelSourceObservableListInterfaceEnumerator*e){F*f=x;assert(e==&generic[f->active]);++f->retired;return v(f,'!');}
static bool move(void*x,MarvelSourceInputActionEnumerator*e,bool*o){F*f=x;assert(e==&typed[f->active]);if(!v(f,'n'))return false;*o=f->inner<1;return true;}
static bool current(void*x,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**o){F*f=x;assert(e==&typed[f->active]&&f->inner==0);if(!v(f,'c'))return false;++f->inner;*o=f->null_member?0:&actions[f->active];return true;}
static bool dispose(void*x,MarvelSourceInputActionEnumerator*e){F*f=x;assert(e==&typed[f->active]);++f->disposed;return v(f,'x');}
static bool get_name(void*x,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**o){F*f=x;assert(a==&actions[f->active]);if(!v(f,'s'))return false;*o=&name;return true;}
static bool compare(void*x,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*o){F*f=x;assert(a==&name&&b==&name&&ignore);if(!v(f,'m'))return false;*o=f->no_match||f->active==0?1:0;return true;}
static bool id_name(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**o){F*f=x;assert(i==&id);if(!v(f,'I'))return false;*o=&name;return true;}
static unsigned checks;
static void run(F f,unsigned mode,const char*trace,bool ok,unsigned disposed,unsigned retired,const void*expected){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_registry;owner.begin_sets=begin_registry;owner.move_next_set=move_registry;owner.current_set=current_registry;owner.dispose_sets=dispose_registry;
    owner.get_actions=get_dirs;owner.move_next_action=move;owner.current_action=current;owner.dispose_actions=dispose;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_scalar_name=get_name;lookup.compare_name=compare;lookup.read_id_name=id_name;
    MarvelSourceActionSetMembershipOps mem={0};mem.lookup=&lookup;MarvelSourceActionSetCtorOps ctor={0};ctor.membership=f.bad_owner?0:&mem;
    MarvelSourceJsonObservableCollectionOps g={0};g.ctx=f.bad_context?0:&f;g.type=&type;g.read_list=read_list;g.get_list_interface_enumerator=enum_list;
    MarvelSourceInputWrapperGenericCompositionOps wrap={0};wrap.set=&ctor;wrap.scalar_actions=&g;wrap.qualify_scalar_actions=qualify;
    MarvelSourceActionSetScalarEnumeratorOps o={&lookup,&wrap,project,retire};
    const MarvelSourceScalarAction*out=&actions[2];const MarvelSourceInputActionSet *set_out=0;
    bool ret=mode==0?marvel_source_input_set_get_action_name_generic(&o,&sets[0],&name,&out):
        mode==1?marvel_source_input_manager_get_action_name_generic(&o,&manager,&name,&out):
        mode==2?marvel_source_input_manager_get_action_id_generic(&o,&manager,&id,&out):
        marvel_source_input_manager_get_set_action_generic(&o,&manager,f.null_member?0:&actions[1],&set_out);
    assert(ret==ok&&!strcmp(trace,f.trace)&&f.disposed==disposed&&f.retired==retired);
    assert((mode==3?(const void*)set_out:(const void*)out)==(ok?expected:mode==3?0:(const void*)&actions[2]));
    ++checks;
}
int main(void){
    F f={0};
    run(f,0,"dqlepncsmnx",true,1,0,0);
    run(f,1,"RBNCdqlepncsmnxNCdqlepncsmxX",true,2,0,&actions[1]);
    run(f,2,"IRBNCdqlepncsmnxNCdqlepncsmxX",true,2,0,&actions[1]);
    run(f,3,"RBNCdqlepncnxNCdqlepncxX",true,2,0,&sets[1]);
    f.null_member=true;run(f,3,"RBNCdqlepncxX",true,1,0,&sets[0]);f.null_member=false;
    f.no_match=true;run(f,1,"RBNCdqlepncsmnxNCdqlepncsmnxNX",true,2,0,0);f.no_match=false;
    f.bad_owner=true;run(f,1,"",false,0,0,0);f.bad_owner=false;
    f.bad_context=true;run(f,1,"RBNCdX",false,0,0,0);f.bad_context=false;
    f.fail=9;run(f,1,"RBNCdqlep!X",false,0,1,0);
    f.fail=10;run(f,1,"RBNCdqlepnxX",false,1,0,0);
    f.fail=11;run(f,1,"RBNCdqlepncxX",false,1,0,0);
    f.fail=12;run(f,1,"RBNCdqlepncsxX",false,1,0,0);
    f.fail=13;run(f,1,"RBNCdqlepncsmxX",false,1,0,0);
    f.fail=1;run(f,2,"I",false,0,0,0);
    assert(checks==14);puts("PASS 14 generic scalar enumeration composition checks");return 0;
}
