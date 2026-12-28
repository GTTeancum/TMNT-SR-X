#include "marvel_original_camblock_flight.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
typedef struct F{char trace[16];size_t n,fail;float elapsed,first,second,source_result,written;unsigned reads,writes,ticks;bool null_fsm;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool same(float a,float b){return !memcmp(&a,&b,sizeof a);}
static bool base(void*v,MarvelOriginalCamBlock*s,float elapsed){F*f=v;assert(s==&self&&same(elapsed,f->elapsed));return visit(f,'B');}
static bool timer(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self);if(!visit(f,'r'))return false;*out=f->reads++?f->second:f->first;return true;}
static bool subtract(void*v,float a,float b,float*out){F*f=v;assert(same(a,f->second)&&same(b,f->elapsed));if(!visit(f,'s'))return false;*out=f->source_result;return true;}
static bool write_timer(void*v,MarvelOriginalCamBlock*s,float x){F*f=v;assert(s==&self&&same(x,f->source_result));if(!visit(f,'w'))return false;++f->writes;f->written=x;return true;}
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self);if(!visit(f,'F'))return false;*out=f->null_fsm?NULL:&fsm;return true;}
static bool tick(void*v,MarvelOriginalSourceFSM*p,float x){F*f=v;assert(p==&fsm&&same(x,f->elapsed));if(!visit(f,'T'))return false;++f->ticks;return true;}
static const MarvelOriginalCamBlockTickOps ops={.flight={.read_allowed_to_fly_timer=timer},.base_game_object_tick=base,.source_subtract_single_store=subtract,.write_allowed_to_fly_timer=write_timer,.get_fsm=get_fsm,.fsm_tick=tick};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,unsigned writes,unsigned ticks){assert(marvel_original_camblock_tick(&ops,&f,&self,f.elapsed)==ok);assert(!strcmp(f.trace,trace)&&f.writes==writes&&f.ticks==ticks);if(writes)assert(same(f.written,f.source_result));++checks;}
int main(void){
    const char*full="BrrswFT";
    F f={.elapsed=0.5f,.first=3.0f,.second=0.25f,.source_result=-0.25f};expect(f,full,true,1,1);
    f.second=NAN;f.source_result=NAN;expect(f,full,true,1,1);
    expect((F){.elapsed=NAN,.first=NAN},"BrFT",true,0,1);
    expect((F){.elapsed=-1.0f,.first=0.0f},"BrFT",true,0,1);
    expect((F){.first=-1.0f},"BrFT",true,0,1);
    expect((F){.first=-INFINITY},"BrFT",true,0,1);
    f=(F){.elapsed=1.0f,.first=INFINITY,.second=INFINITY,.source_result=INFINITY};expect(f,full,true,1,1);
    f.null_fsm=true;expect(f,"BrrswF",false,1,0);
    f.null_fsm=false;for(size_t i=1;i<=strlen(full);++i){char p[16]={0};memcpy(p,full,i);f.fail=i;expect(f,p,false,i>5,0);}
    printf("PASS %u shared camera-block Tick checks\n",checks);return 0;
}
