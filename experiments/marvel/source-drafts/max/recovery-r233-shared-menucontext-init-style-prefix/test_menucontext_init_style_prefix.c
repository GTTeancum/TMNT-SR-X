#include "marvel_original_menucontext_init_style_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Direct R218 source is reached and denied at actual initial method
 * ownership rather than fabricating FontID or completed Style source. */
typedef struct F {char trace[48];unsigned n,fail;bool wrong_base,wrong_getter,wrong_style_visit,wrong_setup,null_display,null_style;unsigned setup_owns;} F;
static bool hit2(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A2 void*v,const MarvelOriginalAnimatedObjectCall*a
#define H2(c) (assert(a->object==10&&a->source_visit==11),hit2(v,c))
static bool own2(A2,unsigned m){assert(m==13924);return H2('O');}
static bool base_visit(A2,MarvelOriginalAnimatedObjectCall*out){F*f=v;*out=(MarvelOriginalAnimatedObjectCall){f->wrong_base?99:10,12};return H2('b');}
static bool base_own(A2,unsigned m){assert(a->object==10&&a->source_visit==12&&m==19966);return hit2(v,'B');}
static bool getter_visit(A2,MarvelOriginalAnimatedObjectCall*out){F*f=v;*out=(MarvelOriginalAnimatedObjectCall){10,f->wrong_getter?12:13};return H2('g');}
static bool getter_own(A2,unsigned m){assert(a->object==10&&a->source_visit==13&&m==13913);return hit2(v,'q');}
static bool display_field(A2,MarvelOriginalAnimatorRef*out){F*f=v;assert(a->object==10&&a->source_visit==13);*out=f->null_display?0:20;return hit2(v,'D');}
static bool get_style(A2,MarvelOriginalAnimatorRef*out,uint64_t*visit){F*f=v;*out=f->null_style?0:30;*visit=f->wrong_style_visit?13:14;return H2('s');}
static bool setup_visit(A2,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef s,uint64_t visit,MarvelOriginalAnimatedObjectCall*display,MarvelOriginalAnimatedObjectCall*style){F*f=v;assert(d==20&&s==30&&visit==14);*display=(MarvelOriginalAnimatedObjectCall){20,f->wrong_setup?14:15};*style=(MarvelOriginalAnimatedObjectCall){30,16};return H2('v');}
static bool setup_own(A2,unsigned m){F*f=v;assert(a->object==20&&a->source_visit==15&&m==14622);++f->setup_owns;return hit2(v,'X')&&false;}
static bool run2(F*f){
    MarvelOriginalContextBaseInitOps base={f,base_own};
    MarvelOriginalMenuContextButtonMetadataOps menu={.ctx=f,.owns_method=getter_own,.button_display_field=display_field};
    MarvelOriginalButtonDisplayStyleOps style={0};
    MarvelOriginalButtonDisplaySetupStyleOps setup={.ctx=f,.style=&style,.owns_method=setup_own};
    MarvelOriginalFontIdOps font={0};
    MarvelOriginalButtonStyleFontCompositionOps comp={.ctx=f,.style=&style,.display=&setup,.font=&font};
    MarvelOriginalMenuContextInitStylePrefixOps o={f,&base,&menu,&comp,own2,base_visit,getter_visit,get_style,setup_visit};
    return marvel_original_menu_context_init_style_prefix(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
int main(void){
    unsigned n=0;F f={0};const char*all="ObBgqDsvX";
    assert(!run2(&f)&&!strcmp(f.trace,all)&&f.setup_owns==1);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.fail=i};assert(!run2(&f)&&f.n==i&&!strncmp(f.trace,all,i));++n;}
    f=(F){.wrong_base=true};assert(!run2(&f)&&!strcmp(f.trace,"Ob"));++n;
    f=(F){.wrong_getter=true};assert(!run2(&f)&&!strcmp(f.trace,"ObBg"));++n;
    f=(F){.wrong_style_visit=true};assert(!run2(&f)&&!strcmp(f.trace,"ObBgqDs"));++n;
    f=(F){.wrong_setup=true};assert(!run2(&f)&&!strcmp(f.trace,"ObBgqDsv"));++n;
    f=(F){.null_display=true};assert(!run2(&f)&&!strcmp(f.trace,"ObBgqDs")&&!f.setup_owns);++n;
    f=(F){.null_style=true};assert(!run2(&f)&&!strcmp(f.trace,"ObBgqDs")&&!f.setup_owns);++n;
    f=(F){0};MarvelOriginalContextBaseInitOps base={&f,base_own};assert(marvel_original_context_base_init(&base,&(MarvelOriginalAnimatedObjectCall){10,12})&&!strcmp(f.trace,"B"));++n;
    printf("PASS %u structural original MenuContext.Init style prefix cases\n",n);
}
