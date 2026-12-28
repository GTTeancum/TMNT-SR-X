#include "marvel_source_actionset_generic_index.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSet{int id;};
struct MarvelSourceScalarAction{int id;};
struct MarvelSourceDirectionAction{int id;};
struct MarvelSourceInputActionCollection{int id;};
struct MarvelSourceInputDirectionCollection{int id;};
struct MarvelSourceObservableCollectionType{int id;};
struct MarvelSourceObservableCollection{int id;};
struct MarvelSourceObservableList{int id;};
struct MarvelSourceObservableValue{int id;};
static const MarvelSourceInputActionSet set={0};
static const MarvelSourceScalarAction actions[]={{0},{1}};
static const MarvelSourceDirectionAction directions[]={{0},{1}};
static const MarvelSourceInputActionCollection scalar_wrappers[]={{0},{1}};
static const MarvelSourceInputDirectionCollection direction_wrapper={2};
static const MarvelSourceObservableCollectionType types[]={{0},{1}};
static const MarvelSourceObservableCollection wrappers[]={{0},{1},{2}};
static const MarvelSourceObservableList lists[]={{0},{1},{2}};
static const MarvelSourceObservableValue values[]={{0},{1}};
typedef struct F{char trace[32];unsigned calls,fail,reads;int32_t count,dir_count,index;bool null_value,bad_owner,bad_ctx;} F;
static bool visit(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_a(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**o){F*f=x;assert(s==&set&&f->reads<2);if(!visit(f,'a'))return false;*o=&scalar_wrappers[f->reads++];return true;}
static bool get_d(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**o){F*f=x;assert(s==&set&&f->reads==1);if(!visit(f,'d'))return false;*o=&direction_wrapper;return true;}
static bool qual_a(void*x,const MarvelSourceInputActionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**o){F*f=x;assert(c==&scalar_wrappers[f->reads-1]&&t==&types[0]);if(!visit(f,'q'))return false;*o=&wrappers[c->id];return true;}
static bool qual_d(void*x,const MarvelSourceInputDirectionCollection*c,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableCollection**o){F*f=x;assert(c==&direction_wrapper&&t==&types[1]);if(!visit(f,'Q'))return false;*o=&wrappers[2];return true;}
static bool list(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableList**o){F*f=x;assert(c==&wrappers[c->id]);if(!visit(f,'l'))return false;*o=&lists[c->id];return true;}
static bool count(void*x,const MarvelSourceObservableList*l,int32_t*o){F*f=x;assert(l==&lists[0]);if(!visit(f,'c'))return false;*o=f->count;return true;}
static bool item(void*x,const MarvelSourceObservableList*l,int32_t i,const MarvelSourceObservableValue**o){F*f=x;assert(i==f->index&&(l==&lists[1]||l==&lists[2]));if(!visit(f,'i')||(l==&lists[2]&&i>=f->dir_count))return false;*o=f->null_value?0:&values[l->id==2];return true;}
static bool proj_a(void*x,const MarvelSourceObservableValue*v,const MarvelSourceObservableCollectionType*t,const MarvelSourceScalarAction**o){F*f=x;assert(v==&values[0]&&t==&types[0]);if(!visit(f,'p'))return false;*o=&actions[0];return true;}
static bool proj_d(void*x,const MarvelSourceObservableValue*v,const MarvelSourceObservableCollectionType*t,const MarvelSourceDirectionAction**o){F*f=x;assert(v==&values[1]&&t==&types[1]);if(!visit(f,'P'))return false;*o=&directions[0];return true;}
static unsigned checks;
static void run(F f,bool dir,const char*trace,bool ok,const void*expected){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_actions=get_a;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_d;
    MarvelSourceActionSetMembershipOps mem={0};mem.lookup=&lookup;
    MarvelSourceActionSetCtorOps ctor={0};ctor.membership=f.bad_owner?0:&mem;
    MarvelSourceJsonObservableCollectionOps g={0};g.ctx=&f;g.type=&types[0];g.read_list=list;g.list_count=count;g.list_get_item=item;
    MarvelSourceJsonObservableCollectionOps gd=g;gd.type=&types[1];if(f.bad_ctx)gd.ctx=0;
    MarvelSourceInputWrapperGenericCompositionOps wrappers_ops={0};wrappers_ops.set=&ctor;wrappers_ops.scalar_actions=&g;wrappers_ops.direction_actions=&gd;wrappers_ops.qualify_scalar_actions=qual_a;wrappers_ops.qualify_direction_actions=qual_d;
    MarvelSourceActionSetGenericIndexOps o={&lookup,&wrappers_ops,proj_a,proj_d};
    const MarvelSourceScalarAction*a=&actions[1];const MarvelSourceDirectionAction*d=&directions[1];
    bool ret=dir?marvel_source_input_set_get_direction_index_generic(&o,&set,f.index,&d):marvel_source_input_set_get_action_index_generic(&o,&set,f.index,&a);
    assert(ret==ok&&!strcmp(trace,f.trace));
    assert((dir?(const void*)d:(const void*)a)==(ok?expected:dir?(const void*)&directions[1]:(const void*)&actions[1]));++checks;
}
int main(void){
    F f={0};f.count=2;f.dir_count=1;run(f,false,"aqlcaqlip",true,&actions[0]);run(f,true,"aqlcdQliP",true,&directions[0]);
    f.index=-1;run(f,false,"",true,0);run(f,true,"",true,0);
    f.index=2;run(f,true,"aqlc",true,0);run(f,false,"aqlc",true,0);
    f.index=1;run(f,true,"aqlcdQli",false,0);run(f,false,"aqlcaqlip",true,&actions[0]);
    f.null_value=true;run(f,false,"aqlcaqli",true,0);f.index=0;run(f,true,"aqlcdQli",true,0);f.null_value=false;
    f.bad_owner=true;run(f,false,"",false,0);f.bad_owner=false;f.bad_ctx=true;run(f,true,"aqlcd",false,0);f.bad_ctx=false;
    const char*seq="aqlcdQliP";for(unsigned n=1;n<=strlen(seq);++n){char prefix[32]={0};memcpy(prefix,seq,n);f.fail=n;run(f,true,prefix,false,0);}
    puts("PASS 21 generic index source composition checks");assert(checks==21);return 0;
}
