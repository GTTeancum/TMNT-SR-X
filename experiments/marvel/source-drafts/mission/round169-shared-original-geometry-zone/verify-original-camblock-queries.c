#include "marvel_original_geometry.h"
#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalContextManager,cm);O(MarvelOriginalWaveInfo,intro);O(MarvelOriginalWaveList,waves);
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
typedef struct F{char trace[32];size_t n,fail;unsigned reads;bool done,never,null_fsm,has_intro,played;float first,last;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self);FAIL('F');*out=f->null_fsm?NULL:&fsm;return true;}
static bool in_state(void*v,MarvelOriginalSourceFSM*p,int32_t state,bool*out){F*f=v;assert(p==&fsm&&state==3);FAIL('S');*out=f->done;return true;}
static bool never(void*v,const MarvelOriginalCamBlock*s,bool*out){F*f=v;assert(s==&self);FAIL('N');*out=f->never;return true;}
static bool ratio(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self);FAIL('r');*out=f->reads++?f->last:f->first;return true;}
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;FAIL('C');*out=&cm;return true;}
static bool serial(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);FAIL('Y');*out=true;return true;}
static bool get_intro(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveInfo**out){F*f=v;assert(s==&self);FAIL('t');*out=f->has_intro?&intro:NULL;return true;}
static bool intro_played(void*v,const MarvelOriginalCamBlock*s,bool*out){F*f=v;assert(s==&self);FAIL('p');*out=f->played;return true;}
static bool index_get(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;assert(s==&self);FAIL('i');*out=-1;return true;}
static bool get_waves(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);FAIL('w');*out=&waves;return true;}
static bool count(void*v,const MarvelOriginalWaveList*l,int32_t*out){F*f=v;assert(l==&waves);FAIL('c');*out=0;return true;}
static const MarvelOriginalCamBlockDoneOps done_ops={get_fsm,in_state,never};
static const MarvelOriginalCamBlockPathRatioOps path_ops={.path={.get_context_manager=context,.get_serializing=serial},.read_path_ratio=ratio};
static const MarvelOriginalCamBlockWaveOps wave_ops={.get_intro_wave=get_intro,.read_intro_played=intro_played,.read_current_index=index_get,.get_waves=get_waves,.list_count=count};
static unsigned checks;
static void done_expect(F f,const char*trace,bool ok,bool initial,bool value){bool out=initial;assert(marvel_original_camblock_get_done(&done_ops,&f,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&out==value);++checks;}
static void path_expect(F f,const char*trace,bool ok,float initial,float value){float out=initial;assert(marvel_original_camblock_get_path_pos_ratio(&path_ops,&f,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&!memcmp(&out,&value,sizeof out));++checks;}
static void threshold_expect(F f,const char*trace,bool ok,bool initial,bool value){MarvelOriginalCamBlockWaveOps o=wave_ops;o.ctx=&f;bool out=initial;assert(marvel_original_camblock_should_ignore_wave_threshold(&o,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&out==value);++checks;}
int main(void){
    done_expect((F){0},"FS",true,true,false);
    done_expect((F){.done=true},"FSN",true,false,true);
    done_expect((F){.done=true,.never=true},"FSN",true,true,false);
    done_expect((F){.null_fsm=true},"F",false,true,true);
    const char*d="FSN";for(size_t i=1;i<=strlen(d);++i){char p[16]={0};memcpy(p,d,i);F f={.fail=i,.done=true};done_expect(f,p,false,true,true);done_expect(f,p,false,false,false);}
    path_expect((F){.first=0.5f,.last=-0.2f},"rr",true,77.0f,-0.2f);
    path_expect((F){.first=NAN,.last=0.3f},"rr",true,77.0f,0.3f);
    path_expect((F){.first=-0.0f,.last=0.75f},"rCYr",true,77.0f,0.75f);
    path_expect((F){.first=-INFINITY,.last=-0.0f},"rCYr",true,77.0f,-0.0f);
    const char*r="rCYr";for(size_t i=1;i<=strlen(r);++i){char p[16]={0};memcpy(p,r,i);path_expect((F){.first=-1.0f,.fail=i},p,false,77.0f,77.0f);}
    threshold_expect((F){.has_intro=true},"tp",true,true,false);
    threshold_expect((F){0},"tiwcwc",true,false,true);
    threshold_expect((F){.has_intro=true,.played=true},"tpiwcwc",true,false,true);
    const char*t="tpiwcwc";for(size_t i=1;i<=strlen(t);++i){char p[16]={0};memcpy(p,t,i);F f={.has_intro=true,.played=true,.fail=i};threshold_expect(f,p,false,true,true);threshold_expect(f,p,false,false,false);}
    printf("PASS %u shared camera-block queries\n",checks);return 0;
}
