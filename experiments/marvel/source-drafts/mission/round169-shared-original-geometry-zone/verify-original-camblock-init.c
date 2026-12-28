#include "marvel_original_geometry.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalWaveList,one);static const MarvelOriginalWaveList target={2};O(MarvelOriginalWaveInfo,wave);O(MarvelOriginalContextManager,cm);
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveEnumerator{int token;};struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
struct MarvelOriginalCamBlockStateDelegate{MarvelOriginalCamBlockStateMethod method;};
static const MarvelOriginalCamBlockStateMethod methods[]={MARVEL_ORIGINAL_STATE_IDLE_METHOD,MARVEL_ORIGINAL_STATE_ACTIVATING_METHOD,MARVEL_ORIGINAL_STATE_ACTIVE_METHOD,MARVEL_ORIGINAL_STATE_DONE_METHOD};
typedef struct F{char trace[128];size_t n,fail;unsigned i,count,added,disposed,cleared,delegates,states;bool null_fsm;MarvelOriginalWaveEnumerator e;MarvelOriginalCamBlockStateDelegate state[4];}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool base(void*v,MarvelOriginalCamBlock*s){F*f=v;assert(s==&self);return visit(f,'B');}
static bool get_one(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);FAIL('o');*out=&one;return true;}
static bool get_waves(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);FAIL('w');*out=&target;return true;}
static bool open(void*v,const MarvelOriginalWaveList*l,MarvelOriginalWaveEnumerator**out){F*f=v;assert(l==&one);FAIL('E');*out=&f->e;return true;}
static bool move(void*v,MarvelOriginalWaveEnumerator*e,bool*out){F*f=v;assert(e==&f->e);FAIL('m');*out=f->i++<f->count;return true;}
static bool current(void*v,MarvelOriginalWaveEnumerator*e,const MarvelOriginalWaveInfo**out){F*f=v;assert(e==&f->e);FAIL('c');*out=f->i==2?NULL:&wave;return true;}
static bool dispose(void*v,MarvelOriginalWaveEnumerator*e){F*f=v;assert(e==&f->e);++f->disposed;return visit(f,'D');}
static bool add(void*v,const MarvelOriginalWaveList*l,const MarvelOriginalWaveInfo*w){F*f=v;assert(l==&target&&w==(f->i==2?NULL:&wave));FAIL('A');++f->added;return true;}
static bool clear(void*v,const MarvelOriginalWaveList*l){F*f=v;assert(l==&one&&f->disposed==1);FAIL('Z');++f->cleared;return true;}
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self);FAIL('f');*out=f->null_fsm?NULL:&fsm;return true;}
static bool state_ctor(void*v,MarvelOriginalCamBlock*s,MarvelOriginalCamBlockStateMethod method,const MarvelOriginalCamBlockStateDelegate**out){F*f=v;assert(s==&self&&f->delegates<4&&method==methods[f->delegates]);FAIL('d');f->state[f->delegates].method=method;*out=&f->state[f->delegates++];return true;}
static bool state_add(void*v,MarvelOriginalSourceFSM*p,const MarvelOriginalCamBlockStateDelegate*d){F*f=v;assert(p==&fsm&&d==&f->state[f->states]&&d->method==methods[f->states]);FAIL('a');++f->states;return true;}
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;assert(f->cleared==1&&f->states==4);FAIL('C');*out=&cm;return true;}
static bool serial(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);FAIL('S');*out=true;return true;}
static const MarvelOriginalCamBlockInitOps ops={.path={.get_context_manager=context,.get_serializing=serial},.wave_iter={.get_waves=get_waves,.open_waves=open,.move_wave=move,.current_wave=current,.dispose_waves=dispose},.states={get_fsm,state_ctor,state_add},.base_game_object_init=base,.get_waves_for_one_player=get_one,.waves_add=add,.waves_clear=clear};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,unsigned added,unsigned disposed,unsigned cleared,unsigned states){assert(marvel_original_camblock_init(&ops,&f,&self)==ok);assert(!strcmp(f.trace,trace)&&f.added==added&&f.disposed==disposed&&f.cleared==cleared&&f.states==states);++checks;}
int main(void){
    const char*full="BoEmcwAmcwAmcwAmDoZfdafdafdafdaCS";
    expect((F){.count=3},full,true,3,1,1,4);
    expect((F){0},"BoEmDoZfdafdafdafdaCS",true,0,1,1,4);
    expect((F){.count=3,.null_fsm=true},"BoEmcwAmcwAmcwAmDoZfd",false,3,1,1,0);
    for(size_t i=1;i<=strlen(full);++i){char p[128]={0};memcpy(p,full,i);unsigned added=0,disposed=0,cleared=0,states=0;bool opened=false;for(size_t j=0;j<i;++j){bool completed=j+1<i;char c=full[j];if(c=='E'&&completed)opened=true;if(c=='D'){opened=false;++disposed;}if(completed){added+=c=='A';cleared+=c=='Z';states+=c=='a';}}if(opened){strcat(p,"D");++disposed;}expect((F){.count=3,.fail=i},p,false,added,disposed,cleared,states);}
    F f={0};assert(marvel_original_camblock_add_states(&ops.states,&f,&self)&&!strcmp(f.trace,"fdafdafdafda")&&f.states==4);++checks;
    printf("PASS %u shared camera-block Init/AddStates checks\n",checks);return 0;
}
