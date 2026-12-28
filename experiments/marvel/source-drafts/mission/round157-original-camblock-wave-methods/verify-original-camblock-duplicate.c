#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveList{int token;};static const MarvelOriginalWaveList list={1};
struct MarvelOriginalSourceString{const char *text;};static const MarvelOriginalSourceString s1={"Group"},s2={"Group"},s3={"group"};
struct MarvelOriginalGroupId{const MarvelOriginalSourceString *s;};
struct MarvelOriginalWaveInfo{const MarvelOriginalGroupId *g;int32_t mask;};
typedef struct F{char trace[128];size_t n,fail;int32_t count;MarvelOriginalGroupId g[3];MarvelOriginalWaveInfo w[3];bool null_original;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool list_get(void*v,const MarvelOriginalCamBlock*p,const MarvelOriginalWaveList**out){F*f=v;assert(p==&self);if(!visit(f,'w'))return false;*out=&list;return true;}
static bool count_get(void*v,const MarvelOriginalWaveList*p,int32_t*out){F*f=v;assert(p==&list);if(!visit(f,'c'))return false;*out=f->count;return true;}
static bool item_get(void*v,const MarvelOriginalWaveList*p,int32_t i,const MarvelOriginalWaveInfo**out){F*f=v;assert(p==&list);if(!visit(f,'a'))return false;if(i<0||i>=3)return false;*out=(i==1&&f->null_original)?NULL:&f->w[i];return true;}
static bool group_get(void*v,const MarvelOriginalWaveInfo*p,const MarvelOriginalGroupId**out){F*f=v;assert(p>=f->w&&p<f->w+3);if(!visit(f,'g'))return false;*out=p->g;return true;}
static bool name_get(void*v,const MarvelOriginalGroupId*p,const MarvelOriginalSourceString**out){F*f=v;assert(p>=f->g&&p<f->g+3);if(!visit(f,'n'))return false;*out=p->s;return true;}
static bool equal(void*v,const MarvelOriginalSourceString*a,const MarvelOriginalSourceString*b,bool*out){F*f=v;if(!visit(f,'e'))return false;*out=(a==b)||(a&&b&&!strcmp(a->text,b->text));return true;}
static bool available(void*v,const MarvelOriginalWaveInfo*p,int32_t*out){F*f=v;assert(p>=f->w&&p<f->w+3);if(!visit(f,'d'))return false;*out=p->mask;return true;}
static const MarvelOriginalCamBlockDuplicateOps ops={.wave={.get_waves=list_get,.list_count=count_get,.list_item=item_get,.read_available_difficulty=available},.get_group_id=group_get,.get_id=name_get,.source_string_equal=equal};
static unsigned checks;
static void expect(F f,int32_t selected,bool match,const char*trace,bool ok,bool initial,bool result){MarvelOriginalCamBlockDuplicateOps o=ops;o.wave.ctx=&f;for(int j=0;j<3;++j)f.w[j].g=&f.g[j];bool out=initial;assert(marvel_original_camblock_has_duplicate(&o,&self,selected,match,&out)==ok);assert(!strcmp(f.trace,trace)&&out==result);++checks;}
int main(void){
    const char*full="wawcwagngneddwcwcwagngnedd";
    F f={.count=3,.g={{&s1},{&s2},{&s1}},.w={{NULL,2},{NULL,1},{NULL,1}}};
    expect(f,1,true,full,true,false,true);
    expect(f,1,false,"wawcwagngne",true,false,true);
    f.g[2].s=&s3;expect(f,1,true,"wawcwagngneddwcwcwagngnewc",true,true,false);
    f.g[0].s=f.g[1].s=NULL;expect(f,1,false,"wawcwagngne",true,false,true);
    f.count=0;f.null_original=true;expect(f,1,true,"wawc",true,true,false);
    f.count=3;expect(f,1,true,"wawcwagn",false,true,true);
    expect(f,-1,true,"wa",false,true,true);
    f=(F){.count=3,.g={{&s1},{&s2},{&s1}},.w={{NULL,2},{NULL,1},{NULL,1}}};
    for(size_t i=1;i<=strlen(full);++i){char prefix[128]={0};memcpy(prefix,full,i);f.fail=i;expect(f,1,true,prefix,false,true,true);expect(f,1,true,prefix,false,false,false);}
    printf("PASS %u shared duplicate-wave checks\n",checks);return 0;
}
