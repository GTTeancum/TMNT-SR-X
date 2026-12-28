#include "marvel_original_menucontext_button_constructor_composition.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main original_r221_fixture_main
#include "../recovery-r221-shared-menucontext-button-construction/test_menucontext_button_construction.c"
#undef main
#pragma GCC diagnostic pop
typedef struct F {T parent;unsigned reserve,owns,claim,child_owns,first,receipts,completed;bool deny_reserve,deny_owns,duplicate_child,bad_visit,deny_claim;} F;
static bool reserve_child(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,MarvelOriginalAnimatedObjectCall*out)
{F*f=v;assert(a->object==10&&a->source_visit==11&&p.x==631.25f&&p.y==471.75f);++f->reserve;*out=(MarvelOriginalAnimatedObjectCall){f->duplicate_child?10:20,f->bad_visit?11:21};return !f->deny_reserve;}
static bool qualify_child(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,const MarvelOriginalAnimatedObjectCall*c,const MarvelOriginalButtonDisplayCtorCompositionOps*o)
{F*f=v;assert(a->object==10&&a->source_visit==11&&c->object==20&&c->source_visit==21&&o&&p.x==631.25f&&p.y==471.75f);++f->owns;return !f->deny_owns;}
static bool completed_child(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,const MarvelOriginalAnimatedObjectCall*c,const MarvelOriginalButtonDisplayCtorCompositionOps*o,const MarvelOriginalButtonDisplayCtorReceipt*r)
{F*f=v;(void)a;(void)p;(void)c;(void)o;(void)r;++f->completed;return false;}
static bool claim_child(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,const MarvelOriginalButtonDisplayCtorCompositionOps*o,MarvelOriginalButtonDisplayCtorLease*out)
{F*f=v;assert(a->object==20&&a->source_visit==21&&p.x==631.25f&&p.y==471.75f&&o);++f->claim;*out=(MarvelOriginalButtonDisplayCtorLease){*a,30,31};return !f->deny_claim;}
static bool receipt_child(void*v,const MarvelOriginalButtonDisplayCtorLease*l,const MarvelOriginalButtonDisplayCtorCompositionOps*o,unsigned offset,uint64_t predecessor,MarvelOriginalButtonDisplayCtorReceipt*out)
{F*f=v;(void)l;(void)o;(void)offset;(void)predecessor;(void)out;++f->receipts;return false;}
static bool child_own(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m)
{F*f=v;assert(a->object==20&&a->source_visit==21&&m==14581);++f->child_owns;return true;}
static bool child_first(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2*out)
{F*f=v;assert(a->object==20&&a->source_visit==21);(void)out;++f->first;return false;}
static bool unexpected_old(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,MarvelOriginalAnimatedObjectCall*out)
{(void)v;(void)a;(void)p;(void)out;assert(0&&"R221 original transport must be replaced with canonical R228 body");return false;}
static F fresh_f(void){F f={0};f.parent=fresh();return f;}
static bool run_composed(F*f){
    T*t=&f->parent;
    MarvelOriginalButtonDisplayMetadataOps d={.ctx=t,.owns_method=down,.store_active_buttons=active,.store_layout_dirty=dirty};
    MarvelOriginalMenuContextButtonConstructionOps menu={t,&d,own,prior,settings,resolution,vec,add,unexpected_old,store,field,visit};
    MarvelOriginalButtonDisplayCtorPrefixOps prefix={.ctx=f,.owns_method=child_own,.vector2_zero=child_first};
    MarvelOriginalButtonDisplayCtorDefaultsOps defaults={0};
    MarvelOriginalButtonDisplayCtorIconsOps icons={0};
    MarvelOriginalButtonDisplayCtorStyleSettingsOps style={0};
    MarvelOriginalButtonDisplayCtorArrayOps arrays={0};
    MarvelOriginalButtonDisplayCtorIdLoopOps ids={0};
    MarvelOriginalButtonDisplayCtorCompositionOps button={f,&prefix,&defaults,&icons,&style,&arrays,&ids,claim_child,receipt_child};
    MarvelOriginalMenuContextButtonCtorCompositionOps o={f,&menu,&button,reserve_child,qualify_child,completed_child};
    return marvel_original_menu_context_button_construct_with_shared_ctor(&o,&(MarvelOriginalAnimatedObjectCall){10,11},INT32_MIN);
}
int main(void){
    unsigned cases=0;F f=fresh_f();
    assert(!run_composed(&f)&&!strcmp(f.parent.trace,"OPERva")&&f.reserve==1&&f.owns==1&&f.claim==1&&f.child_owns==1&&f.first==1&&!f.receipts&&!f.completed&&!f.parent.display&&!f.parent.dirty);++cases;
    for(unsigned i=1;i<=strlen("OPERva");++i){f=fresh_f();f.parent.fail=i;assert(!run_composed(&f)&&f.parent.n==i&&!f.reserve&&!f.claim&&!f.receipts&&!f.parent.display);++cases;}
    f=fresh_f();f.deny_reserve=true;assert(!run_composed(&f)&&f.reserve==1&&!f.owns&&!f.claim);++cases;
    f=fresh_f();f.duplicate_child=true;assert(!run_composed(&f)&&f.reserve==1&&!f.owns&&!f.claim);++cases;
    f=fresh_f();f.bad_visit=true;assert(!run_composed(&f)&&f.reserve==1&&!f.owns&&!f.claim);++cases;
    f=fresh_f();f.deny_owns=true;assert(!run_composed(&f)&&f.owns==1&&!f.claim&&!f.completed);++cases;
    f=fresh_f();f.deny_claim=true;assert(!run_composed(&f)&&f.claim==1&&!f.child_owns&&!f.receipts&&!f.completed&&!f.parent.display);++cases;
    assert(!marvel_original_menu_context_button_construct_with_shared_ctor(NULL,NULL,0));++cases;
    printf("PASS %u structural original MenuContext/ButtonDisplay direct constructor composition cases\n",cases);
}
