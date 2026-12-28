#include "marvel_original_camblock_cleanup.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock { int token; };
static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalCameraBlockWaveObject { bool can_block,blocking; };
struct MarvelOriginalGameObject2d { bool active; const MarvelOriginalCameraBlockWaveObject *typed; };
static const MarvelOriginalCameraBlockWaveObject yes={true,true}, no={false,true};
static const MarvelOriginalGameObject2d nontyped={true,NULL}, active_keep={true,&yes}, inactive_keep={false,&yes}, inactive_skip={false,&no};
struct MarvelOriginalWaveContent { const MarvelOriginalGameObject2d *rows[8]; int32_t n; };
typedef struct F { MarvelOriginalWaveContent list; char trace[128]; size_t n,fail_at; unsigned removed; bool force_delay; bool null_list; } F;
static bool visit(F *f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail_at;}
static bool field(void *v,const MarvelOriginalCamBlock *s,MarvelOriginalWaveContent **out){F*f=v;assert(s==&self);if(!visit(f,'L'))return false;*out=f->null_list?NULL:&f->list;return true;}
static bool count(void *v,MarvelOriginalWaveContent *p,int32_t *out){F*f=v;assert(p==&f->list);if(!visit(f,'C'))return false;*out=p->n;return true;}
static bool item(void *v,MarvelOriginalWaveContent *p,int32_t i,const MarvelOriginalGameObject2d **out){F*f=v;assert(p==&f->list && i>=0 && i<p->n);if(!visit(f,'I'))return false;*out=p->rows[i];return true;}
static bool remove_at(void *v,MarvelOriginalWaveContent *p,int32_t i){F*f=v;assert(p==&f->list && i>=0 && i<p->n);if(!visit(f,'R'))return false;for(int32_t j=i+1;j<p->n;++j)p->rows[j-1]=p->rows[j];--p->n;++f->removed;return true;}
static bool set_delay(void *v,const MarvelOriginalCamBlock *s,bool d){F*f=v;assert(s==&self && !d);if(!visit(f,'F'))return false;f->force_delay=d;return true;}
static bool cast(void *v,const MarvelOriginalGameObject2d *p,const MarvelOriginalCameraBlockWaveObject **out){F*f=v;assert(p);if(!visit(f,'T'))return false;*out=p->typed;return true;}
static bool is_active(void *v,const MarvelOriginalGameObject2d *p,bool *out){F*f=v;assert(p && p->typed);if(!visit(f,'A'))return false;*out=p->active;return true;}
static bool can_block(void *v,const MarvelOriginalCameraBlockWaveObject *p,bool *out){F*f=v;assert(p);if(!visit(f,'N'))return false;*out=p->can_block;return true;}
static bool blocking(void *v,const MarvelOriginalCameraBlockWaveObject *p,bool *out){F*f=v;assert(p);if(!visit(f,'B'))return false;*out=p->blocking;return true;}
static const MarvelOriginalCamBlockCleanupOps ops={field,count,item,remove_at,set_delay,{cast,is_active,can_block,blocking}};
static unsigned checks;
static const char *full="LCLITANLRLITANBLITABLITLRLILRF";
int main(void){
    F original={.list={{NULL,&nontyped,&active_keep,&inactive_keep,&inactive_skip},5},.force_delay=true};
    F f=original;
    assert(marvel_original_camblock_cleanup_wave(&ops,&f,&self));
    assert(strcmp(f.trace,full)==0 && f.removed==3 && f.list.n==2 && f.list.rows[0]==&active_keep && f.list.rows[1]==&inactive_keep && !f.force_delay);++checks;
    for(size_t i=1;i<=strlen(full);++i){f=original;f.fail_at=i;assert(!marvel_original_camblock_cleanup_wave(&ops,&f,&self));assert(f.n==i && memcmp(f.trace,full,i)==0 && f.force_delay);unsigned r=0;for(size_t j=0;j+1<i;++j)r+=full[j]=='R';assert(f.removed==r && f.list.n==5-(int32_t)r);++checks;}
    f=(F){.force_delay=true};assert(marvel_original_camblock_cleanup_wave(&ops,&f,&self));assert(strcmp(f.trace,"LCF")==0 && !f.force_delay && f.removed==0);++checks;
    f=(F){.list={{&active_keep,&active_keep,&inactive_skip,&inactive_skip},4},.force_delay=true};assert(marvel_original_camblock_cleanup_wave(&ops,&f,&self));assert(strcmp(f.trace,"LCLITANLRLITANLRLITABLITABF")==0 && f.list.n==2 && f.list.rows[0]==&active_keep && f.list.rows[1]==&active_keep && f.removed==2);++checks;
    f=(F){.list={{NULL},1},.force_delay=true};MarvelOriginalCamBlockCleanupOps opt=ops;memset(&opt.wave_object,0,sizeof opt.wave_object);assert(marvel_original_camblock_cleanup_wave(&opt,&f,&self));assert(strcmp(f.trace,"LCLILRF")==0 && f.list.n==0);++checks;
    f=(F){.null_list=true,.force_delay=true};assert(!marvel_original_camblock_cleanup_wave(&ops,&f,&self));assert(strcmp(f.trace,"L")==0 && f.force_delay);++checks;
    f=(F){.list={.n=-1},.force_delay=true};assert(!marvel_original_camblock_cleanup_wave(&ops,&f,&self));assert(strcmp(f.trace,"LC")==0 && f.force_delay);++checks;
    assert(!marvel_original_camblock_cleanup_wave(NULL,&f,&self));assert(!marvel_original_camblock_cleanup_wave(&ops,&f,NULL));checks+=2;
    printf("PASS %u shared cleanup-wave checks\n",checks);return 0;
}
