#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_static_metadata.h"
typedef struct F {char trace[16];unsigned n,fail;MarvelOriginalAnimatorRef source_logger,logger,pixel;} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define S void*v,uint64_t q
#define H(c) (assert(q==11),hit(v,c))
static bool own(S,unsigned m){assert(m==13954);return H('O');}
static bool get(S,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->source_logger;return H('g');}
static bool logger(S,MarvelOriginalAnimatorRef r){F*f=v;assert(r==f->source_logger);if(!H('L'))return false;f->logger=r;return true;}
static bool pixel(S,MarvelOriginalAnimatorRef r){F*f=v;assert(!r);if(!H('P'))return false;f->pixel=r;return true;}
static bool run(F*f){MarvelOriginalMenuContextStaticMetadataOps o={f,own,get,logger,pixel};return marvel_original_menu_context_construct_static_metadata(&o,11);}
int main(void){
    unsigned n=0;F f={.source_logger=20,.logger=21,.pixel=30};const char*all="OgLP";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.logger==20&&!f.pixel);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.source_logger=20,.logger=21,.pixel=30,.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i)&&f.logger==(i>3?20u:21u)&&f.pixel==30);++n;}
    f=(F){.logger=21,.pixel=30};assert(run(&f)&&!strcmp(f.trace,all)&&!f.logger&&!f.pixel);++n;
    assert(!marvel_original_menu_context_construct_static_metadata(NULL,0));++n;
    printf("PASS %u original MenuContext logical static metadata cases\n",n);
}
