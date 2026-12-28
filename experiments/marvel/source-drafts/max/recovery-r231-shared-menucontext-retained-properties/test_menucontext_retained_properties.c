#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_retained_properties.h"
typedef struct F {char trace[24];unsigned n,fail,expected;MarvelOriginalAnimatorRef refs[4],target;MarvelOriginalRepresentativeRef values[2];bool invert;} F;
static const int tokens[2]={0,1};
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool hit(F*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){F*f=v;assert(m==f->expected);return H('O');}
static bool get_ref(A,MarvelOriginalMenuContextRefField f,MarvelOriginalAnimatorRef*out){F*t=v;*out=t->refs[f];return H('r');}
static bool set_ref(A,MarvelOriginalMenuContextRefField f,MarvelOriginalAnimatorRef value){F*t=v;if(!H('W'))return false;t->refs[f]=value;return true;}
static bool get_value(A,MarvelOriginalMenuContextValueField f,MarvelOriginalRepresentativeRef*out){F*t=v;*out=t->values[f];return H('v');}
static bool set_value(A,MarvelOriginalMenuContextValueField f,MarvelOriginalRepresentativeRef value){F*t=v;if(!H('V'))return false;t->values[f]=value;return true;}
static bool get_invert(A,bool*out){F*f=v;*out=f->invert;return H('i');}
static bool set_invert(A,bool val){F*f=v;if(!H('I'))return false;f->invert=val;return true;}
static bool static_own(void*v,uint64_t visit,unsigned m){F*f=v;assert(visit==31&&m==f->expected);return hit(v,'S');}
static bool target_get(void*v,uint64_t visit,MarvelOriginalAnimatorRef*out){F*f=v;assert(visit==31);*out=f->target;return hit(v,'t');}
static bool target_set(void*v,uint64_t visit,MarvelOriginalAnimatorRef val){F*f=v;assert(visit==31);if(!hit(v,'T'))return false;f->target=val;return true;}
static MarvelOriginalMenuContextRetainedOps ops(F*f){return(MarvelOriginalMenuContextRetainedOps){f,own,get_ref,set_ref,get_value,set_value,get_invert,set_invert};}
int main(void){
    unsigned cases=0;const MarvelOriginalAnimatedObjectCall a={20,21};
    const unsigned methods[]={13905,13907,13911,13916},vm[]={13899,13918};
    for(unsigned i=0;i<4;++i){
        F f={.expected=methods[i]};MarvelOriginalMenuContextRetainedOps o=ops(&f);MarvelOriginalAnimatorRef out=99;
        assert(marvel_original_menu_context_get_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)i,&out)&&!out&&!strcmp(f.trace,"Or"));++cases;
        f=(F){.expected=methods[i]+1};o=ops(&f);assert(marvel_original_menu_context_set_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)i,50+i)&&f.refs[i]==50+i&&!strcmp(f.trace,"OW"));++cases;
        f.expected=methods[i];assert(marvel_original_menu_context_get_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)i,&out)&&out==50+i);++cases;
        f.expected=methods[i]+1;assert(marvel_original_menu_context_set_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)i,0)&&!f.refs[i]);++cases;
        for(unsigned j=1;j<=2;++j){f=(F){.expected=methods[i]+1,.fail=j};o=ops(&f);assert(!marvel_original_menu_context_set_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)i,70)&&f.n==j&&!f.refs[i]);++cases;}
    }
    for(unsigned i=0;i<2;++i){
        F f={.expected=vm[i]+1};MarvelOriginalMenuContextRetainedOps o=ops(&f);MarvelOriginalRepresentativeRef out={0};
        assert(marvel_original_menu_context_set_retained_value(&o,&a,(MarvelOriginalMenuContextValueField)i,R(&tokens[i]))&&same(f.values[i],R(&tokens[i]))&&!strcmp(f.trace,"OV"));++cases;
        f.expected=vm[i];assert(marvel_original_menu_context_get_retained_value(&o,&a,(MarvelOriginalMenuContextValueField)i,&out)&&same(out,R(&tokens[i])));++cases;
        f=(F){.expected=vm[i]+1};o=ops(&f);assert(!marvel_original_menu_context_set_retained_value(&o,&a,(MarvelOriginalMenuContextValueField)i,R(NULL))&&!f.n);++cases;
        f=(F){.expected=vm[i]};o=ops(&f);assert(!marvel_original_menu_context_get_retained_value(&o,&a,(MarvelOriginalMenuContextValueField)i,&out)&&!strcmp(f.trace,"Ov"));++cases;
    }
    F f={.expected=13896};MarvelOriginalMenuContextRetainedOps o=ops(&f);bool b=true;
    assert(marvel_original_menu_context_get_base_is_popup(&o,&a,&b)&&!b&&!strcmp(f.trace,"O"));++cases;
    f=(F){.expected=9810};o=ops(&f);assert(marvel_original_popup_get_is_popup(&o,&a,&b)&&b&&!strcmp(f.trace,"O"));++cases;
    f=(F){.expected=9810,.fail=1};o=ops(&f);b=false;assert(!marvel_original_popup_get_is_popup(&o,&a,&b)&&!b);++cases;
    f=(F){.expected=13921};o=ops(&f);assert(marvel_original_menu_context_set_alpha_mask_invert(&o,&a,true)&&f.invert);++cases;
    f.expected=13920;assert(marvel_original_menu_context_get_alpha_mask_invert(&o,&a,&b)&&b&&!strcmp(f.trace,"OIOi"));++cases;
    f=(F){.expected=13897};MarvelOriginalMenuContextRenderTargetOps t={&f,static_own,target_get,target_set};MarvelOriginalAnimatorRef out=99;assert(marvel_original_menu_context_get_render_target(&t,31,&out)&&!out&&!strcmp(f.trace,"St"));++cases;
    f.expected=13898;assert(marvel_original_menu_context_set_render_target(&t,31,60)&&f.target==60);++cases;
    f.expected=13897;assert(marvel_original_menu_context_get_render_target(&t,31,&out)&&out==60);++cases;
    f.expected=13898;assert(marvel_original_menu_context_set_render_target(&t,31,0)&&!f.target&&!strcmp(f.trace,"StSTStST"));++cases;
    f=(F){0};o=ops(&f);assert(!marvel_original_menu_context_get_retained_ref(&o,&a,(MarvelOriginalMenuContextRefField)99,&out)&&!f.n);++cases;
    printf("PASS %u original MenuContext retained logical property cases\n",cases);
}
