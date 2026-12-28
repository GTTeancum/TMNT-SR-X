#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveInfo{int token;};static const MarvelOriginalWaveInfo wave={1};
struct MarvelOriginalWaveList{int token;};static const MarvelOriginalWaveList list={1};
typedef struct F{char trace[64];size_t n,fail;int32_t index,first_count,later_count;unsigned counts;bool intro,played;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool get_intro(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveInfo**out){F*f=v;assert(s==&self);if(!visit(f,'t'))return false;*out=f->intro?&wave:NULL;return true;}
static bool get_played(void*v,const MarvelOriginalCamBlock*s,bool*out){F*f=v;assert(s==&self);if(!visit(f,'p'))return false;*out=f->played;return true;}
static bool get_index(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;assert(s==&self);if(!visit(f,'i'))return false;*out=f->index;return true;}
static bool diff(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;assert(s==&self);if(!visit(f,'d'))return false;*out=1;return true;}
static bool waves(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);if(!visit(f,'w'))return false;*out=&list;return true;}
static bool count(void*v,const MarvelOriginalWaveList*l,int32_t*out){F*f=v;assert(l==&list);if(!visit(f,'c'))return false;*out=f->counts++?f->later_count:f->first_count;return true;}
static bool item(void*v,const MarvelOriginalWaveList*l,int32_t i,const MarvelOriginalWaveInfo**out){F*f=v;assert(l==&list&&i==0);if(!visit(f,'a'))return false;*out=&wave;return true;}
static bool available(void*v,const MarvelOriginalWaveInfo*w,int32_t*out){F*f=v;assert(w==&wave);if(!visit(f,'v'))return false;*out=1;return true;}
static bool disabled(void*v,const MarvelOriginalWaveInfo*w,bool*out){F*f=v;assert(w==&wave);if(!visit(f,'x'))return false;*out=false;return true;}
static bool check_assert(void*v,bool cond,const char*s){F*f=v;assert(cond&&!strcmp(s,"Difficulty not set."));return visit(f,'!');}
static const MarvelOriginalCamBlockWaveOps ops={.read_current_index=get_index,.read_difficulty=diff,.get_waves=waves,.list_count=count,.list_item=item,.read_available_difficulty=available,.read_disabled=disabled,.source_assert=check_assert,.get_intro_wave=get_intro,.read_intro_played=get_played};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,bool initial,bool result){MarvelOriginalCamBlockWaveOps o=ops;o.ctx=&f;bool out=initial;assert(marvel_original_camblock_has_next_wave(&o,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&out==result);++checks;}
int main(void){
    const char*full="tpiwcd!wavdwaxwc";F f={.intro=true,.played=true,.index=-1,.first_count=1,.later_count=1};
    expect(f,full,true,false,true);
    f.later_count=0;expect(f,full,true,true,false);
    f=(F){.index=-1,.first_count=1,.later_count=1};expect(f,"tiwcd!wavdwaxwc",true,false,true);
    expect((F){.intro=true},"tp",true,false,true);
    expect((F){.index=-1},"tiwcwc",true,true,false);
    expect((F){.index=-1,.later_count=1},"tiwcwc",true,false,true);
    expect((F){.index=5,.first_count=1,.later_count=2},"tiwcwc",true,true,false);
    f=(F){.intro=true,.played=true,.index=-1,.first_count=1,.later_count=1};
    for(size_t i=1;i<=strlen(full);++i){char prefix[64]={0};memcpy(prefix,full,i);f.fail=i;expect(f,prefix,false,true,true);expect(f,prefix,false,false,false);}
    printf("PASS %u shared has-next-wave checks\n",checks);return 0;
}
