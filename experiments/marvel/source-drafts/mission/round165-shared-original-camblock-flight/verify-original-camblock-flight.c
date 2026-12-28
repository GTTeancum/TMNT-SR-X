#include "marvel_original_camblock_flight.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalInFlightSet{int token;};static const MarvelOriginalInFlightSet set={1};
typedef struct F{char trace[16];size_t n,fail;float timer;int32_t first_max,second_max,count;unsigned max_reads;bool null_set;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool timer(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self);if(!visit(f,'t'))return false;*out=f->timer;return true;}
static bool max(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;assert(s==&self);if(!visit(f,'m'))return false;*out=f->max_reads++?f->second_max:f->first_max;return true;}
static bool get_set(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalInFlightSet**out){F*f=v;assert(s==&self);if(!visit(f,'s'))return false;*out=f->null_set?NULL:&set;return true;}
static bool count(void*v,const MarvelOriginalInFlightSet*s,int32_t*out){F*f=v;assert(s==&set);if(!visit(f,'c'))return false;*out=f->count;return true;}
static const MarvelOriginalCamBlockFlightOps ops={timer,max,get_set,count};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,bool initial,bool value){bool out=initial;assert(marvel_original_camblock_can_enemy_switch_to_flying(&ops,&f,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&out==value);++checks;}
int main(void){
    expect((F){.timer=1.0f},"t",true,true,false);
    expect((F){.timer=INFINITY},"t",true,true,false);
    expect((F){.timer=NAN},"t",true,true,false);
    expect((F){.timer=-INFINITY},"tm",true,false,true);
    expect((F){.timer=-0.0f,.first_max=-1},"tm",true,false,true);
    expect((F){.first_max=0,.null_set=true},"tm",true,false,true);
    F f={.first_max=1,.second_max=3,.count=2};const char*full="tmscm";
    expect(f,full,true,false,true);
    f.second_max=2;expect(f,full,true,true,false);
    f.second_max=0;expect(f,full,true,true,false);
    f.null_set=true;expect(f,"tms",false,true,true);
    f.null_set=false;f.count=-1;expect(f,"tmsc",false,true,true);
    f=(F){.first_max=1,.second_max=3,.count=2};
    for(size_t i=1;i<=strlen(full);++i){char p[16]={0};memcpy(p,full,i);f.fail=i;expect(f,p,false,true,true);expect(f,p,false,false,false);}
    printf("PASS %u shared flight-gate checks\n",checks);return 0;
}
