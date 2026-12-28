#include "marvel_original_menucontext_init_default_style_composition.h"
typedef struct Bridge {
    const MarvelOriginalMenuContextInitDefaultStyleOps *o;
    uint64_t base_visit,getter_visit;
} Bridge;
#define M(b,n,...) ((b)->o->menu->n && (b)->o->menu->n((b)->o->menu->ctx,__VA_ARGS__))
#define C(b,n,...) ((b)->o->n && (b)->o->n((b)->o->ctx,__VA_ARGS__))
static bool owns(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){const Bridge*b=v;return M(b,owns_method,a,m);}
static bool base(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatedObjectCall*out){Bridge*b=v;if(!M(b,base_init_visit,a,out))return false;b->base_visit=out->source_visit;return true;}
static bool getter(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatedObjectCall*out){Bridge*b=v;if(!M(b,button_display_getter_visit,a,out))return false;b->getter_visit=out->source_visit;return true;}
static bool helper(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out,uint64_t*visit)
{
    const Bridge*b=v;uint64_t q=0;MarvelOriginalAnimatorRef result=0;
    *out=0;*visit=0;
    if (!C(b,claim_style_getter_visit,a,b->o->helper,&q) || !q ||
        q==a->source_visit || q==b->base_visit || q==b->getter_visit ||
        !marvel_original_menu_helper_get_button_display_style(b->o->helper,q,&result) ||
        !C(b,owns_completed_style_getter,a,b->o->helper,q,result)) return false;
    *out=result;*visit=q;return true;
}
static bool setup(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef display,MarvelOriginalAnimatorRef style,uint64_t visit,MarvelOriginalAnimatedObjectCall*d,MarvelOriginalAnimatedObjectCall*s)
{const Bridge*b=v;return M(b,setup_style_visit,a,display,style,visit,d,s);}
bool marvel_original_menu_context_init_style_with_default_helper(const MarvelOriginalMenuContextInitDefaultStyleOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !o->menu || !o->helper) return false;
    Bridge b={.o=o};
    const MarvelOriginalMenuContextInitStylePrefixOps p={&b,o->menu->base,o->menu->menu,o->menu->style,owns,base,getter,helper,setup};
    /* Direct original source parent, including original static helper
     * evaluation even if display operand is null. */
    return marvel_original_menu_context_init_style_prefix(&p,a);
}
#undef M
#undef C
