#include "marvel_source_actionset_generic_enumerator.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int id;};
struct MarvelSourceInputActionSet{int id;};
struct MarvelSourceInputSetName{int id;};
struct MarvelSourceInputActionSetList{int id;};
struct MarvelSourceInputSetEnumerator{int id;};
struct MarvelSourceInputDirectionCollection{int id;};
struct MarvelSourceInputDirectionEnumerator{int id;};
struct MarvelSourceDirectionAction{int id;};
struct MarvelSourceObservableCollectionType{int id;};
struct MarvelSourceObservableCollection{int id;};
struct MarvelSourceObservableList{int id;};
struct MarvelSourceObservableListInterfaceEnumerator{int id;};
static const MarvelSourceInputActionManager manager={0};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputSetName name={0};
static const MarvelSourceInputActionSetList registry={0};
static MarvelSourceInputSetEnumerator reg_enum={0};
static const MarvelSourceInputDirectionCollection collections[]={{0},{1}};
static MarvelSourceInputDirectionEnumerator typed[]={{0},{1}};
static const MarvelSourceDirectionAction actions[]={{0},{1},{2}};
static const MarvelSourceObservableCollectionType type={0};
static const MarvelSourceObservableCollection wrappers[]={{0},{1}};
static const MarvelSourceObservableList lists[]={{0},{1}};
static const MarvelSourceObservableListInterfaceEnumerator generic[]={{0},{1}};
typedef struct F{char trace[96];unsigned calls,fail,outer,active,inner,children,disposed,retired;bool no_match,bad_context,bad_owner;}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool read_registry(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**o){F*f=x;assert(m==&manager);if(!v(f,'R'))return false;*o=&registry;return true;}
static bool begin_registry(void*x,const MarvelSourceInputActionSetList*r,MarvelSourceInputSetEnumerator**o){F*f=x;assert(r==&registry);if(!v(f,'B'))return false;*o=&reg_enum;return true;}
static bool move_registry(void*x,MarvelSourceInputSetEnumerator*e,bool*o){F*f=x;assert(e==&reg_enum);if(!v(f,'N'))return false;*o=f->outer<2;return true;}
static bool current_registry(void*x,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**o){F*f=x;assert(e==&reg_enum&&f->outer<2);if(!v(f,'C'))return false;f->active=f->outer++;*o=&sets[f->active];return true;}
static bool dispose_registry(void*x,MarvelSourceInputSetEnumerator*e){F*f=x;assert(e==&reg_enum);return v(f,'X');}
static bool get_dirs(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**o){F*f=x;assert(s==&sets[f->active]);if(!v(f,'d'))return false;*o=&collections[f->active];return true;}
static bool qualify(void*x,const MarvelSourceInputDirectionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**o){F*f=x;assert(c==&collections[f->active]&&t==&type);if(!v(f,'q'))return false;*o=&wrappers[f->active];return true;}
static bool read_list(void*x,const MarvelSourceObservableCollection*w,const MarvelSourceObservableList**o){F*f=x;assert(w==&wrappers[f->active]);if(!v(f,'l'))return false;*o=&lists[f->active];return true;}
static bool enum_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableListInterfaceEnumerator**o){F*f=x;assert(l==&lists[f->active]);if(!v(f,'e'))return false;*o=&generic[f->active];return true;}
static bool project(void*x,const MarvelSourceObservableListInterfaceEnumerator*e,const MarvelSourceObservableCollectionType*t,MarvelSourceInputDirectionEnumerator**o){F*f=x;assert(e==&generic[f->active]&&t==&type);if(!v(f,'p'))return false;f->inner=0;*o=&typed[f->active];return true;}
static bool retire(void*x,const MarvelSourceObservableListInterfaceEnumerator*e){F*f=x;assert(e==&generic[f->active]);++f->retired;return v(f,'!');}
static bool move(void*x,MarvelSourceInputDirectionEnumerator*e,bool*o){F*f=x;assert(e==&typed[f->active]);if(!v(f,'n'))return false;*o=f->inner<1;return true;}
static bool current(void*x,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**o){F*f=x;assert(e==&typed[f->active]&&f->inner==0);if(!v(f,'c'))return false;++f->inner;*o=&actions[f->active];return true;}
static bool dispose(void*x,MarvelSourceInputDirectionEnumerator*e){F*f=x;assert(e==&typed[f->active]);++f->disposed;return v(f,'x');}
static bool get_name(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceInputSetName**o){F*f=x;assert(a==&actions[f->active]);if(!v(f,'s'))return false;*o=&name;return true;}
static bool compare(void*x,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*o){F*f=x;assert(a==&name&&b==&name&&ignore);if(!v(f,'m'))return false;*o=f->no_match?1:0;return true;}
static bool child(void*x,const MarvelSourceDirectionAction*a){F*f=x;assert(a==&actions[f->active]);if(!v(f,'i'))return false;++f->children;return true;}
static unsigned checks;
static void run(F f,unsigned mode,const char*trace,bool ok,unsigned children,unsigned disposed,unsigned retired,const MarvelSourceDirectionAction*expected){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_registry;owner.begin_sets=begin_registry;owner.move_next_set=move_registry;owner.current_set=current_registry;owner.dispose_sets=dispose_registry;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_dirs;lookup.move_next_direction=move;lookup.current_direction=current;lookup.dispose_directions=dispose;lookup.get_direction_name=get_name;lookup.compare_name=compare;
    MarvelSourceActionSetMembershipOps mem={0};mem.lookup=&lookup;MarvelSourceActionSetCtorOps ctor={0};ctor.membership=f.bad_owner?0:&mem;
    MarvelSourceJsonObservableCollectionOps g={0};g.ctx=f.bad_context?0:&f;g.type=&type;g.read_list=read_list;g.get_list_interface_enumerator=enum_list;
    MarvelSourceInputWrapperGenericCompositionOps wrap={0};wrap.set=&ctor;wrap.direction_actions=&g;wrap.qualify_direction_actions=qualify;
    MarvelSourceActionSetGenericEnumeratorOps o={&lookup,&wrap,project,retire};
    MarvelSourceInputActionInitOps init={&lookup,0};
    const MarvelSourceDirectionAction*out=&actions[2];
    bool ret=mode==0?marvel_source_input_set_get_direction_name_generic(&o,&sets[0],&name,&out):
        mode==1?marvel_source_input_set_init_generic_enumerator(&o,&init,&sets[0],&f,child):marvel_source_input_manager_init_generic_enumerator(&o,&init,&manager,&f,child);
    assert(ret==ok&&!strcmp(trace,f.trace)&&f.children==children&&f.disposed==disposed&&f.retired==retired);
    if(mode==0){assert(out==(ok?expected:&actions[2]));}
    ++checks;
}
int main(void){
    F f={0};
    run(f,0,"dqlepncsmx",true,0,1,0,&actions[0]);
    f.no_match=true;run(f,0,"dqlepncsmnx",true,0,1,0,0);f.no_match=false;
    run(f,1,"dqlepncinx",true,1,1,0,0);
    run(f,2,"RBNCdqlepncinxNCdqlepncinxNX",true,2,2,0,0);
    f.bad_owner=true;run(f,1,"",false,0,0,0,0);f.bad_owner=false;f.bad_context=true;run(f,1,"d",false,0,0,0,0);f.bad_context=false;
    f.fail=5;run(f,1,"dqlep!",false,0,0,1,0);
    f.fail=6;run(f,1,"dqlepnx",false,0,1,0,0);
    f.fail=7;run(f,1,"dqlepncx",false,0,1,0,0);
    f.fail=8;run(f,1,"dqlepncix",false,0,1,0,0);
    f.fail=9;run(f,1,"dqlepncinx",false,1,1,0,0);
    f.fail=10;run(f,1,"dqlepncinx",false,1,1,0,0);
    f.fail=12;run(f,2,"RBNCdqlepncixX",false,0,1,0,0);
    assert(checks==13);puts("PASS 13 generic direction enumeration composition checks");return 0;
}
