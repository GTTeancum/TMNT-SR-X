#include "marvel_original_geometry.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveContent{int token;};static MarvelOriginalWaveContent wave={1},post={2};
typedef struct F{char trace[16];size_t n,fail;unsigned clears,writes;bool null_wave,null_post,alias;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool base(void*v,MarvelOriginalCamBlock*s){F*f=v;assert(s==&self);return visit(f,'B');}
static bool waypoint(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaypointContainer*w){F*f=v;assert(s==&self&&!w);if(!visit(f,'W'))return false;++f->writes;return true;}
static bool get_wave(void*v,const MarvelOriginalCamBlock*s,MarvelOriginalWaveContent**out){F*f=v;assert(s==&self&&f->writes==1);if(!visit(f,'w'))return false;*out=f->null_wave?NULL:&wave;return true;}
static bool get_post(void*v,MarvelOriginalCamBlock*s,MarvelOriginalWaveContent**out){F*f=v;assert(s==&self&&f->clears==1);if(!visit(f,'p'))return false;*out=f->null_post?NULL:f->alias?&wave:&post;return true;}
static bool clear(void*v,MarvelOriginalWaveContent*p){F*f=v;assert(p==(f->clears==0||f->alias?&wave:&post));if(!visit(f,'C'))return false;++f->clears;return true;}
static const MarvelOriginalCamBlockUninitOps ops={base,waypoint,get_wave,get_post,clear};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,unsigned writes,unsigned clears){assert(marvel_original_camblock_uninit(&ops,&f,&self)==ok);assert(!strcmp(f.trace,trace)&&f.writes==writes&&f.clears==clears);++checks;}
int main(void){
    const char*full="BWwCpC";
    expect((F){0},full,true,1,2);
    expect((F){.alias=true},full,true,1,2);
    expect((F){.null_wave=true},"BWw",false,1,0);
    expect((F){.null_post=true},"BWwCp",false,1,1);
    for(size_t i=1;i<=strlen(full);++i){char p[16]={0};memcpy(p,full,i);unsigned c=0;for(size_t j=0;j+1<i;++j)c+=full[j]=='C';expect((F){.fail=i},p,false,i>2,c);}
    assert(!marvel_original_camblock_uninit(NULL,NULL,&self));++checks;
    printf("PASS %u shared camera-block Uninit checks\n",checks);return 0;
}
