#include "marvel_original_geometry.h"
#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalContextManager,cm);O(MarvelOriginalScene2d,scene);O(MarvelOriginalWaypointSequence,seq);O(MarvelOriginalGameObject2d,obj);O(MarvelOriginalWaveList,waves);
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveContent{int token;};static MarvelOriginalWaveContent post={1};
struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
struct MarvelOriginalDuplicateClosure{MarvelOriginalCamBlock*self;int32_t i;};
struct MarvelOriginalDuplicateIndexList{int token;};struct MarvelOriginalWaveDuplicateList{int token;};struct MarvelOriginalWaveDuplicateEnumerator{int token;};
typedef struct F{char trace[128];size_t n,fail;bool first_editor,second_editor;unsigned editors,contexts,clears,disposed,writes;MarvelOriginalDuplicateClosure closure;MarvelOriginalDuplicateIndexList idx;MarvelOriginalWaveDuplicateList needs;MarvelOriginalWaveDuplicateEnumerator en;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool base(void*v,MarvelOriginalCamBlock*s){F*f=v;assert(s==&self);return visit(f,'B');}
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;FAIL('C');++f->contexts;*out=&cm;return true;}
static bool editor(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);FAIL('E');*out=f->editors++?f->second_editor:f->first_editor;return true;}
static bool serial(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);FAIL('S');*out=true;return true;}
static bool active(void*v,const MarvelOriginalScene2d**out){F*f=v;FAIL('a');*out=&scene;return true;}
static bool auto_objects(void*v,const MarvelOriginalScene2d*p,const MarvelOriginalGameObjectSequence**out){F*f=v;assert(p==&scene);FAIL('g');*out=&seq;return true;}
static bool first(void*v,const MarvelOriginalWaypointSequence*p,const MarvelOriginalGameObject2d**out){F*f=v;assert(p==&seq);FAIL('f');*out=&obj;return true;}
static bool auto_write(void*v,MarvelOriginalCamBlock*s,bool x){F*f=v;assert(s==&self&&x);return visit(f,'A');}
static bool intro(void*v,MarvelOriginalCamBlock*s,bool x){F*f=v;assert(s==&self&&!x);return visit(f,'I');}
static bool get_post(void*v,MarvelOriginalCamBlock*s,MarvelOriginalWaveContent**out){F*f=v;assert(s==&self);FAIL('p');*out=&post;return true;}
static bool clear(void*v,MarvelOriginalWaveContent*p){F*f=v;assert(p==&post);FAIL('Z');++f->clears;return true;}
static bool old_duplicate(void*v,MarvelOriginalCamBlock*s){(void)v;(void)s;assert(0&&"composed source must not call old #736 callback");return false;}
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self&&f->contexts==3&&f->editors==2);FAIL('F');*out=&fsm;return true;}
static bool set_fsm(void*v,MarvelOriginalSourceFSM*p,int32_t i){F*f=v;assert(p==&fsm&&i==0);FAIL('T');++f->writes;return true;}
static bool new_closure(void*v,MarvelOriginalDuplicateClosure**out){F*f=v;assert(f->contexts==2&&f->clears==1);FAIL('N');*out=&f->closure;return true;}
static bool self_write(void*v,MarvelOriginalDuplicateClosure*c,MarvelOriginalCamBlock*s){F*f=v;assert(c==&f->closure&&s==&self);FAIL('X');c->self=s;return true;}
static bool new_list(void*v,MarvelOriginalWaveDuplicateList**out){F*f=v;FAIL('L');*out=&f->needs;return true;}
static bool write_i(void*v,MarvelOriginalDuplicateClosure*c,int32_t i){F*f=v;assert(c==&f->closure);FAIL('W');c->i=i;return true;}
static bool read_i(void*v,const MarvelOriginalDuplicateClosure*c,int32_t*out){F*f=v;assert(c==&f->closure);FAIL('i');*out=c->i;return true;}
static bool get_waves(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);FAIL('w');*out=&waves;return true;}
static bool count(void*v,const MarvelOriginalWaveList*l,int32_t*out){F*f=v;assert(l==&waves);FAIL('c');*out=1;return true;}
static bool get_indexes(void*v,MarvelOriginalCamBlock*s,MarvelOriginalDuplicateIndexList**out){F*f=v;assert(s==&self);FAIL('x');*out=&f->idx;return true;}
static bool contains(void*v,MarvelOriginalDuplicateIndexList*l,int32_t i,bool*out){F*f=v;assert(l==&f->idx&&i==0);FAIL('k');*out=false;return true;}
static bool open(void*v,MarvelOriginalWaveDuplicateList*l,MarvelOriginalWaveDuplicateEnumerator**out){F*f=v;assert(l==&f->needs);FAIL('O');*out=&f->en;return true;}
static bool move(void*v,MarvelOriginalWaveDuplicateEnumerator*e,bool*out){F*f=v;assert(e==&f->en);FAIL('m');*out=false;return true;}
static bool dispose(void*v,MarvelOriginalWaveDuplicateEnumerator*e){F*f=v;assert(e==&f->en);++f->disposed;return visit(f,'!');}
static const MarvelOriginalCamBlockResetOps reset={.path={.get_context_manager=context,.get_serializing=serial,.get_active_scene=active,.first_or_default=first},.base_game_object_reset=base,.get_editor_mode=editor,.get_auto_scroll_objects=auto_objects,.write_is_auto_scroll_level=auto_write,.write_intro_played=intro,.get_post_reset_list=get_post,.clear_object_list=clear,.handle_multiple_instance_of_groups=old_duplicate,.get_fsm=get_fsm,.fsm_set_state=set_fsm};
static const MarvelOriginalWaveDuplicateGroupOps dup={.duplicate={.wave={.get_waves=get_waves,.list_count=count}},.new_closure=new_closure,.closure_write_self=self_write,.closure_write_i=write_i,.closure_read_i=read_i,.get_context_manager=context,.get_editor_mode=editor,.new_needs_list=new_list,.get_duplicate_indexes=get_indexes,.indexes_contains=contains,.open_needs=open,.move_need=move,.dispose_needs=dispose};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,unsigned disposed){MarvelOriginalWaveDuplicateGroupOps d=dup;d.duplicate.wave.ctx=&f;assert(marvel_original_camblock_reset_composed(&reset,&d,&f,&self)==ok);assert(!strcmp(f.trace,trace)&&f.disposed==disposed&&f.writes==(ok?1u:0u));++checks;}
int main(void){
    const char*full="BCEagfAIpZCSNXCELWiwcxikiwciWiwcOm!FT";
    expect((F){0},full,true,1);
    expect((F){.second_editor=true},"BCEagfAIpZCSNXCEFT",true,0);
    expect((F){.first_editor=true,.second_editor=true},"BCEIpZCSNXCEFT",true,0);
    for(size_t i=1;i<=strlen(full);++i){char p[128]={0};memcpy(p,full,i);unsigned disposed=0;bool opened=false;for(size_t j=0;j<i;++j){if(full[j]=='O'&&j+1<i)opened=true;if(full[j]=='!'){opened=false;++disposed;}}if(opened){strcat(p,"!");++disposed;}expect((F){.fail=i},p,false,disposed);}
    F f={0},other={0};MarvelOriginalWaveDuplicateGroupOps d=dup;d.duplicate.wave.ctx=&other;assert(!marvel_original_camblock_reset_composed(&reset,&d,&f,&self)&&f.n==0);++checks;
    d.duplicate.wave.ctx=&f;d.get_context_manager=NULL;assert(!marvel_original_camblock_reset_composed(&reset,&d,&f,&self)&&f.n==0);++checks;
    d=dup;d.duplicate.wave.ctx=&f;d.get_editor_mode=NULL;assert(!marvel_original_camblock_reset_composed(&reset,&d,&f,&self)&&f.n==0);++checks;
    printf("PASS %u shared reset+duplicate composition checks\n",checks);return 0;
}
