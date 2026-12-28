#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_projection_metadata.h"
typedef struct F {char trace[48];unsigned n,fail;bool bad_matrix,bad_receiver,bad_setter_visit,bad_static_visit,deny_prior;MarvelOriginalRepresentativeRef matrix;MarvelOriginalAnimatorRef target;} F;
static const int literal=1,other=2;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
#define S(c) (assert(a->object==20&&a->source_visit==22),hit(v,c))
static bool own(A,unsigned m){assert(m==13895);return H('O');}
static bool prior(A){F*f=v;return H('P')&&!f->deny_prior;}
static bool matrix(A,MarvelOriginalRepresentativeRef*out){F*f=v;*out=f->bad_matrix?R(NULL):R(&literal);return H('M');}
static bool visit(A,MarvelOriginalAnimatedObjectCall*out){F*f=v;*out=(MarvelOriginalAnimatedObjectCall){f->bad_receiver?99:20,f->bad_setter_visit?21:22};return H('v');}
static bool pown(A,unsigned m){assert(m==13901||m==13902);return S(m==13901?'g':'s');}
static bool store(A,MarvelOriginalRepresentativeRef r){F*f=v;if(!S('W'))return false;f->matrix=r;return true;}
static bool get(A,MarvelOriginalRepresentativeRef*out){F*f=v;*out=f->matrix;return S('R');}
static bool static_visit(A,uint64_t*out){F*f=v;*out=f->bad_static_visit?22:23;return H('V');}
static bool static_own(void*v,uint64_t q,unsigned m){assert(q==23&&(m==13903||m==13904));return hit(v,m==13903?'q':'Q');}
static bool target_get(void*v,uint64_t q,MarvelOriginalAnimatorRef*out){F*f=v;assert(q==23);*out=f->target;return hit(v,'T');}
static bool target_set(void*v,uint64_t q,MarvelOriginalAnimatorRef r){F*f=v;assert(q==23);if(!hit(v,'t'))return false;f->target=r;return true;}
static MarvelOriginalMenuContextProjectionBranch run(F*f){
    MarvelOriginalMenuProjectionOps p={f,pown,get,store};
    MarvelOriginalMenuSecondaryTargetOps t={f,static_own,target_get,target_set};
    MarvelOriginalMenuContextCtorProjectionOps o={f,&p,&t,own,prior,matrix,visit,static_visit};
    return marvel_original_menu_context_constructor_projection(&o,&(MarvelOriginalAnimatedObjectCall){20,21});
}
int main(void){
    unsigned n=0;F f={0};const char*all="OPMvsWVqT";
    assert(run(&f)==MARVEL_MENU_CONTEXT_PROJECTION_NEEDS_RENDERER_AT_00A7&&!strcmp(f.trace,all)&&same(f.matrix,R(&literal))&&!f.target);++n;
    f=(F){.target=45};assert(run(&f)==MARVEL_MENU_CONTEXT_PROJECTION_EXISTING_TARGET_RET_AT_00DB&&!strcmp(f.trace,all)&&f.target==45&&same(f.matrix,R(&literal)));++n;
    for(unsigned i=1;i<=strlen(all);++i){f=(F){.fail=i,.target=45};assert(run(&f)==MARVEL_MENU_CONTEXT_PROJECTION_UNAVAILABLE&&f.n==i&&!strncmp(f.trace,all,i)&&f.target==45);++n;}
    f=(F){.bad_matrix=true};assert(!run(&f)&&!strcmp(f.trace,"OPM"));++n;
    f=(F){.bad_receiver=true};assert(!run(&f)&&!strcmp(f.trace,"OPMv"));++n;
    f=(F){.bad_setter_visit=true};assert(!run(&f)&&!strcmp(f.trace,"OPMv"));++n;
    f=(F){.bad_static_visit=true};assert(!run(&f)&&!strcmp(f.trace,"OPMvsWV"));++n;
    f=(F){.deny_prior=true};assert(!run(&f)&&!strcmp(f.trace,"OP"));++n;
    f=(F){0};MarvelOriginalMenuProjectionOps p={&f,pown,get,store};MarvelOriginalAnimatedObjectCall a={20,22};MarvelOriginalRepresentativeRef r={0};
    assert(marvel_original_menu_context_set_render_projection(&p,&a,R(&other))&&marvel_original_menu_context_get_render_projection(&p,&a,&r)&&same(r,R(&other))&&!strcmp(f.trace,"sWgR"));++n;
    f=(F){0};MarvelOriginalMenuSecondaryTargetOps t={&f,static_own,target_get,target_set};MarvelOriginalAnimatorRef out=99;
    assert(marvel_original_menu_context_get_secondary_target(&t,23,&out)&&!out&&marvel_original_menu_context_set_secondary_target(&t,23,55)&&marvel_original_menu_context_get_secondary_target(&t,23,&out)&&out==55&&marvel_original_menu_context_set_secondary_target(&t,23,0)&&!f.target&&!strcmp(f.trace,"qTQtqTQt"));++n;
    printf("PASS %u original MenuContext logical projection and target branch cases\n",n);
}
