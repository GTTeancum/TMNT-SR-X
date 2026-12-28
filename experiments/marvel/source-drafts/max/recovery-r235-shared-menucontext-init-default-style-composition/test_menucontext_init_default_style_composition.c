#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_init_default_style_composition.h"
typedef struct F {char trace[64];unsigned n,fail,reads,setup_calls;bool bad_visit,deny_receipt,changed_final,null_display,cache_null;MarvelOriginalAnimatorRef cache;} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
static bool parent_own(A,unsigned m){assert(m==13924);return H('O');}
static bool base_visit(A,MarvelOriginalAnimatedObjectCall*out){*out=(MarvelOriginalAnimatedObjectCall){10,12};return H('b');}
static bool base_own(A,unsigned m){assert(a->object==10&&a->source_visit==12&&m==19966);return hit(v,'B');}
static bool getter_visit(A,MarvelOriginalAnimatedObjectCall*out){*out=(MarvelOriginalAnimatedObjectCall){10,13};return H('g');}
static bool getter_own(A,unsigned m){assert(a->object==10&&a->source_visit==13&&m==13913);return hit(v,'q');}
static bool display_field(A,MarvelOriginalAnimatorRef*out){F*f=v;assert(a->object==10&&a->source_visit==13);*out=f->null_display?0:20;return hit(v,'D');}
static bool forbidden(A,MarvelOriginalAnimatorRef*out,uint64_t*q){(void)v;(void)a;(void)out;(void)q;assert(0&&"must call direct canonical R234");return false;}
static bool claim(A,const MarvelOriginalMenuHelperDefaultStyleOps*o,uint64_t*out){F*f=v;assert(o);*out=f->bad_visit?13:14;return H('C');}
static bool owns_static(void*v,uint64_t q,unsigned m){assert(q==14&&m==13868);return hit(v,'h');}
static bool cache(void*v,uint64_t q,MarvelOriginalAnimatorRef*out){F*f=v;assert(q==14);++f->reads;*out=f->cache_null|| (f->reads==2&&f->changed_final)?0:f->cache;return hit(v,'r');}
static bool receipt(A,const MarvelOriginalMenuHelperDefaultStyleOps*o,uint64_t q,MarvelOriginalAnimatorRef r){F*f=v;assert(o&&q==14&&f->reads==2&&r==(f->changed_final?0:f->cache));return H('R')&&!f->deny_receipt;}
static bool setup_visit(A,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef s,uint64_t q,MarvelOriginalAnimatedObjectCall*dc,MarvelOriginalAnimatedObjectCall*sc){F*f=v;assert(d==20&&s==f->cache&&q==14);*dc=(MarvelOriginalAnimatedObjectCall){20,15};*sc=(MarvelOriginalAnimatedObjectCall){s,16};return H('v');}
static bool setup_own(A,unsigned m){F*f=v;assert(a->object==20&&a->source_visit==15&&m==14622);++f->setup_calls;return hit(v,'X')&&false;}
static bool run(F*f){
    MarvelOriginalContextBaseInitOps b={f,base_own};
    MarvelOriginalMenuContextButtonMetadataOps menu={.ctx=f,.owns_method=getter_own,.button_display_field=display_field};
    MarvelOriginalButtonDisplayStyleOps style={0};
    MarvelOriginalButtonDisplaySetupStyleOps setup={.ctx=f,.style=&style,.owns_method=setup_own};
    MarvelOriginalFontIdOps font={0};
    MarvelOriginalButtonStyleFontCompositionOps comp={.ctx=f,.style=&style,.display=&setup,.font=&font};
    MarvelOriginalMenuContextInitStylePrefixOps p={f,&b,&menu,&comp,parent_own,base_visit,getter_visit,forbidden,setup_visit};
    MarvelOriginalMenuHelperDefaultStyleOps helper={.ctx=f,.owns_static_method=owns_static,.default_style_static_field=cache};
    MarvelOriginalMenuContextInitDefaultStyleOps o={f,&p,&helper,claim,receipt};
    return marvel_original_menu_context_init_style_with_default_helper(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
int main(void){
    unsigned n=0;F f={.cache=30};const char*all="ObBgqDChrrRvX";
    /* Abstract preexisting token, exact static source reads and source
     * receipt gate, then deny actual SetupStyle source at first owner.
     * Never a completed MenuContext.Init or successful prefix fixture. */
    assert(!run(&f)&&!strcmp(f.trace,all)&&f.reads==2&&f.setup_calls==1);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.cache=30,.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i));++n;}
    f=(F){.cache=30,.bad_visit=true};assert(!run(&f)&&!strcmp(f.trace,"ObBgqDC")&&!f.reads);++n;
    f=(F){.cache=30,.deny_receipt=true};assert(!run(&f)&&!strcmp(f.trace,"ObBgqDChrrR")&&!f.setup_calls);++n;
    f=(F){.cache=30,.changed_final=true};assert(!run(&f)&&!strcmp(f.trace,"ObBgqDChrrR")&&!f.setup_calls);++n;
    f=(F){.cache=30,.null_display=true};assert(!run(&f)&&!strcmp(f.trace,"ObBgqDChrrR")&&!f.setup_calls);++n;
    f=(F){.cache_null=true};assert(!run(&f)&&!strcmp(f.trace,"ObBgqDChr")&&f.reads==1&&!f.setup_calls);++n;
    printf("PASS %u structural original MenuContext.Init/default style composition cases\n",n);
}
