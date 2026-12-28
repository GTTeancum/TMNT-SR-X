#include "marvel_source_input_action_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceInputDirectionEnumerator{int n;};
struct MarvelSourceDirectionAction{int n;};
static const MarvelSourceInputActionManager mgr={1};
static const MarvelSourceInputActionSetList list={1};
static MarvelSourceInputSetEnumerator se={1};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputDirectionCollection collections[]={{0},{1}};
static MarvelSourceInputDirectionEnumerator de[]={{0},{1}};
static const MarvelSourceDirectionAction directions[]={{0},{1},{2}};
typedef struct F {
    unsigned calls,fail,set_count,set_pos,dir_counts[2],dir_pos,set_index,inits;
    bool null_set,null_direction,missing_init;
    char trace[48];
}F;
static bool visit(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&mgr);if(!visit(f,'L'))return false;*l=&list;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**e){F*f=ctx;assert(l==&list);if(!visit(f,'B'))return false;*e=&se;return true;}
static bool next_set(void*ctx,MarvelSourceInputSetEnumerator*e,bool*b){F*f=ctx;assert(e==&se);if(!visit(f,'M'))return false;*b=f->set_pos<f->set_count;return true;}
static bool current_set(void*ctx,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**s){F*f=ctx;assert(e==&se&&f->set_pos<f->set_count);if(!visit(f,'S'))return false;*s=f->null_set?0:&sets[f->set_pos++];return true;}
static bool dispose_sets(void*ctx,MarvelSourceInputSetEnumerator*e){F*f=ctx;assert(e==&se);return visit(f,'Z');}
static bool get_dirs(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**c){F*f=ctx;assert(s==&sets[s->n]);if(!visit(f,'D'))return false;f->set_index=(unsigned)s->n;*c=&collections[s->n];return true;}
static bool begin_dirs(void*ctx,const MarvelSourceInputDirectionCollection*c,MarvelSourceInputDirectionEnumerator**e){F*f=ctx;assert(c==&collections[f->set_index]);if(!visit(f,'E'))return false;f->dir_pos=0;*e=&de[f->set_index];return true;}
static bool next_dir(void*ctx,MarvelSourceInputDirectionEnumerator*e,bool*b){F*f=ctx;assert(e==&de[f->set_index]);if(!visit(f,'N'))return false;*b=f->dir_pos<f->dir_counts[f->set_index];return true;}
static bool current_dir(void*ctx,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**d){F*f=ctx;assert(e==&de[f->set_index]&&f->dir_pos<f->dir_counts[f->set_index]);if(!visit(f,'C'))return false;*d=f->null_direction?0:&directions[f->set_index?2:f->dir_pos++];if(f->set_index)++f->dir_pos;return true;}
static bool dispose_dirs(void*ctx,MarvelSourceInputDirectionEnumerator*e){F*f=ctx;assert(e==&de[f->set_index]);return visit(f,'X');}
static bool child_init(void*ctx,const MarvelSourceDirectionAction*d){F*f=ctx;assert(d==&directions[f->set_index?2:f->dir_pos-1]);if(!visit(f,'I'))return false;++f->inits;return true;}
static unsigned checks;
static void run(F f,bool manager_route,const char*trace,bool ok,unsigned inits){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.read_action_sets=get_sets;owner.begin_sets=begin_sets;owner.move_next_set=next_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;
    /* No scalar Action collection callbacks: exact Init does not visit scalar actions. */
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_directions=get_dirs;lookup.begin_directions=begin_dirs;lookup.move_next_direction=next_dir;lookup.current_direction=current_dir;lookup.dispose_directions=dispose_dirs;
    MarvelSourceInputActionInitOps ops={&lookup,f.missing_init?0:child_init};
    bool got=manager_route?marvel_source_input_action_manager_init(&ops,&mgr):marvel_source_input_action_set_init(&ops,&sets[0]);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.inits==inits);++checks;
}
int main(void){
    F f={0};f.set_count=2;f.dir_counts[0]=2;f.dir_counts[1]=1;
    run(f,true,"LBMSDENCINCINXMSDENCINXMZ",true,3);
    run(f,false,"DENCINCINX",true,2);
    f.set_count=0;run(f,true,"LBMZ",true,0);f.set_count=2;
    f.dir_counts[0]=0;run(f,true,"LBMSDENXMSDENCINXMZ",true,1);f.dir_counts[0]=2;
    f.null_set=true;run(f,true,"LBMSZ",false,0);f.null_set=false;
    f.null_direction=true;run(f,true,"LBMSDENCXZ",false,0);f.null_direction=false;
    f.missing_init=true;run(f,true,"LBMSDENCXZ",false,0);f.missing_init=false;
    f.fail=1;run(f,true,"L",false,0);
    f.fail=2;run(f,true,"LB",false,0);
    f.fail=4;run(f,true,"LBMSZ",false,0);
    f.fail=6;run(f,true,"LBMSDEZ",false,0);
    f.fail=9;run(f,true,"LBMSDENCIXZ",false,0);
    f.fail=12;run(f,true,"LBMSDENCINCIXZ",false,1);
    f.fail=14;run(f,true,"LBMSDENCINCINXZ",false,2);
    f.fail=21;run(f,true,"LBMSDENCINCINXMSDENCIXZ",false,2);
    f.fail=24;run(f,true,"LBMSDENCINCINXMSDENCINXMZ",false,3);
    printf("PASS %u representative original InputActionManager Init checks\n",checks);
}
