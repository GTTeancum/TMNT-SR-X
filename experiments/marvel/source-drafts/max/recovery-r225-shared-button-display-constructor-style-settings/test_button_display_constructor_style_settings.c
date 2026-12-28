#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "marvel_original_button_display_constructor_style_settings.h"
typedef struct F {char trace[80];unsigned n,fail,reads,visits,getters,writes,colors,null_setting,null_color,bad_receiver,bad_visit;bool denied;int32_t text_case;MarvelOriginalButtonStyleColor values[4];} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
#define S(c) (assert(a->object==20&&a->source_visit>=31&&a->source_visit<=35),hit(v,c))
static const unsigned getters[]={18526,18532,18528,18530};
static const unsigned methods[]={14572,14585,14589,14587,14597};
static bool own(A,unsigned m){assert(m==14581);return H('O');}
static bool prior(A){F*f=v;return H('P')&&!f->denied;}
static bool settings(A,MarvelOriginalAnimatorRef*out){F*f=v;++f->reads;*out=f->null_setting==f->reads?0:40+f->reads;return H('E');}
static bool text(A,MarvelOriginalAnimatorRef s,int32_t*out){assert(s==41);*out=INT32_MIN;return H('T');}
static bool colorid(A,MarvelOriginalAnimatorRef s,unsigned m,MarvelOriginalAnimatorRef*out){F*f=v;assert(f->getters<4&&s==42+f->getters&&m==getters[f->getters]);++f->getters;*out=f->null_color==f->getters?0:50+f->getters;return H('g');}
static bool color(A,MarvelOriginalAnimatorRef id,MarvelOriginalButtonStyleColor*out){F*f=v;assert(id==51+f->colors);*out=(MarvelOriginalButtonStyleColor){100+f->colors++};return H('c');}
static bool visit(A,unsigned m,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(f->visits<5&&m==methods[f->visits]);++f->visits;*out=(MarvelOriginalAnimatedObjectCall){f->bad_receiver==f->visits?99:20,f->bad_visit==f->visits?31:30+f->visits};return H('v');}
static bool sown(A,unsigned m){F*f=v;assert(m==methods[f->writes]&&a->source_visit==31+f->writes);return S('q');}
static bool storetext(A,int32_t x){F*f=v;assert(!f->writes&&x==INT32_MIN);if(!S('W'))return false;f->text_case=x;++f->writes;return true;}
static bool storecolor(A,MarvelOriginalButtonStyleColorField field,MarvelOriginalButtonStyleColor x){F*f=v;assert(f->writes&&field==f->writes-1&&x.packed==99+f->writes);if(!S('w'))return false;f->values[field]=x;++f->writes;return true;}
static bool run(F*f){
    MarvelOriginalButtonDisplayStyleSetterOps s={f,sown,storetext,storecolor};
    MarvelOriginalButtonDisplayCtorStyleSettingsOps o={f,&s,own,prior,settings,text,colorid,color,visit};
    return marvel_original_button_display_constructor_style_settings(&o,&(MarvelOriginalAnimatedObjectCall){20,21});
}
int main(void){
    unsigned n=0;F f={0};const char*all="OPETvqWEgcvqwEgcvqwEgcvqwEgcvqw";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.reads==5&&f.getters==4&&f.visits==5&&f.colors==4&&f.writes==5&&f.text_case==INT32_MIN&&f.values[0].packed==100&&f.values[3].packed==103);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i));++n;}
    for(unsigned i=1;i<=5;++i){f=(F){.null_setting=i};assert(!run(&f)&&f.reads==i&&f.writes==i-1);++n;}
    for(unsigned i=1;i<=4;++i){f=(F){.null_color=i};assert(!run(&f)&&f.getters==i&&f.colors==i-1&&f.writes==i);++n;}
    for(unsigned i=1;i<=5;++i){f=(F){.bad_receiver=i};assert(!run(&f)&&f.visits==i&&f.writes==i-1);++n;}
    for(unsigned i=2;i<=5;++i){f=(F){.bad_visit=i};assert(!run(&f)&&f.visits==i&&f.writes==i-1);++n;}
    f=(F){.denied=true};assert(!run(&f)&&!strcmp(f.trace,"OP"));++n;
    assert(!marvel_original_button_display_set_style_color(NULL,NULL,(MarvelOriginalButtonStyleColorField)99,(MarvelOriginalButtonStyleColor){0}));++n;
    printf("PASS %u original ButtonDisplay logical style settings cases\n",n);
}
