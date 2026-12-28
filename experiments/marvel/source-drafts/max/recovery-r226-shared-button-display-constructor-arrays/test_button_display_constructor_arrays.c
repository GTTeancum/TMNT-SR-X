#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_button_display_constructor_arrays.h"
typedef struct F {char trace[80];unsigned n,fail,allocations,stores,alias,bad_visit,deny;bool prior_denied;int32_t timer;MarvelOriginalAnimatorRef order,fields[MARVEL_BUTTON_DISPLAY_ARRAY_FIELD_COUNT];} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){assert(m==14581);return H('O');}
static bool prior(A){F*f=v;return H('P')&&!f->prior_denied;}
static bool order(A,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->order;return H('D');}
static bool length(A,MarvelOriginalAnimatorRef o,int32_t*out){F*f=v;assert(o==40);*out=f->timer;return H('L');}
static bool new_array(A,MarvelOriginalButtonDisplayArrayField field,int32_t count,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert((unsigned)field==f->allocations&&count==(field==MARVEL_BUTTON_DISPLAY_HELD_TIMER?f->timer:28));++f->allocations;*out=(MarvelOriginalAnimatedObjectCall){f->alias==f->allocations?50:50+field,f->bad_visit==f->allocations?60:60+field};return H('n');}
static bool array_owns(A,MarvelOriginalButtonDisplayArrayField field,int32_t count,const MarvelOriginalAnimatedObjectCall*c){F*f=v;assert((unsigned)field==f->stores&&count==(field==MARVEL_BUTTON_DISPLAY_HELD_TIMER?f->timer:28)&&c->object==50+field&&c->source_visit==60+field);return H('q')&&f->deny!=f->allocations;}
static bool store(A,MarvelOriginalButtonDisplayArrayField field,MarvelOriginalAnimatorRef r){F*f=v;assert((unsigned)field==f->stores&&r==50+field);if(!H((char)('0'+field)))return false;f->fields[field]=r;++f->stores;return true;}
static F fresh(void){return(F){.order=40,.timer=17};}
static bool run(F*f){MarvelOriginalButtonDisplayCtorArrayOps o={f,own,prior,order,length,new_array,array_owns,store};return marvel_original_button_display_constructor_arrays(&o,&(MarvelOriginalAnimatedObjectCall){20,21});}
int main(void){
    unsigned n=0;F f=fresh();const char*all="OPDLnq0nq1nq2nq3nq4nq5nq6nq7nq8";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.allocations==9&&f.stores==9&&f.fields[0]==50&&f.fields[8]==58);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=fresh();f.fail=i;assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i));++n;}
    f=fresh();f.timer=0;assert(run(&f)&&f.stores==9);++n;
    f=fresh();f.timer=-1;assert(!run(&f)&&!strcmp(f.trace,"OPDL")&&!f.allocations);++n;
    f=fresh();f.order=0;assert(!run(&f)&&!strcmp(f.trace,"OPD"));++n;
    f=fresh();f.prior_denied=true;assert(!run(&f)&&!strcmp(f.trace,"OP"));++n;
    for(unsigned i=2;i<=9;++i){f=fresh();f.alias=i;assert(!run(&f)&&f.allocations==i&&f.stores==i-1);++n;}
    for(unsigned i=2;i<=9;++i){f=fresh();f.bad_visit=i;assert(!run(&f)&&f.allocations==i&&f.stores==i-1);++n;}
    for(unsigned i=1;i<=9;++i){f=fresh();f.deny=i;assert(!run(&f)&&f.allocations==i&&f.stores==i-1);++n;}
    printf("PASS %u original ButtonDisplay logical typed array construction cases\n",n);
}
