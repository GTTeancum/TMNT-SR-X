#include "marvel_original_menucontext_button_constructor_composition.h"
typedef struct Bridge {const MarvelOriginalMenuContextButtonCtorCompositionOps *o;} Bridge;
#define P(b,m,...) ((b)->o->menu->m && (b)->o->menu->m((b)->o->menu->ctx,__VA_ARGS__))
#define C(b,m,...) ((b)->o->m && (b)->o->m((b)->o->ctx,__VA_ARGS__))
static bool own(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){const Bridge*b=v;return P(b,owns_method,a,m);}
static bool prior(void*v,const MarvelOriginalAnimatedObjectCall*a){const Bridge*b=v;return P(b,completed_resource_request,a);}
static bool settings(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out){const Bridge*b=v;return P(b,engine_settings,a,out);}
static bool resolution(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef s,MarvelOriginalButtonStyleVec2*out){const Bridge*b=v;return P(b,game_resolution,a,s,out);}
static bool vec(void*v,const MarvelOriginalAnimatedObjectCall*a,float x,float y,MarvelOriginalButtonStyleVec2*out){const Bridge*b=v;return P(b,vector2_ctor,a,x,y,out);}
static bool add(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 x,MarvelOriginalButtonStyleVec2 y,MarvelOriginalButtonStyleVec2*out){const Bridge*b=v;return P(b,vector2_add,a,x,y,out);}
static bool child(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 origin,MarvelOriginalAnimatedObjectCall*out)
{
    const Bridge*b=v;
    MarvelOriginalAnimatedObjectCall c={0};
    MarvelOriginalButtonDisplayCtorReceipt r={0};
    *out=(MarvelOriginalAnimatedObjectCall){0};
    if (!C(b,reserve_button_display,a,origin,&c) ||
        !c.object || c.object==a->object || !c.source_visit || c.source_visit==a->source_visit ||
        !C(b,owns_child_constructor,a,origin,&c,b->o->button) ||
        !marvel_original_button_display_constructor_compose(b->o->button,&c,origin,&r) ||
        r.call.object!=c.object || r.call.source_visit!=c.source_visit ||
        r.method!=14581 || r.next_offset!=0x212 || !r.chain || !r.receipt || !r.predecessor ||
        !C(b,owns_completed_child,a,origin,&c,b->o->button,&r)) return false;
    /* Only actual completed child receipt can return from newobj. */
    *out=c;return true;
}
static bool store(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){const Bridge*b=v;return P(b,store_button_display,a,r);}
static bool field(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out){const Bridge*b=v;return P(b,button_display_field,a,out);}
static bool visit(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalAnimatedObjectCall*c,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatedObjectCall*out){const Bridge*b=v;return P(b,display_setter_visit,a,c,r,out);}
bool marvel_original_menu_context_button_construct_with_shared_ctor(const MarvelOriginalMenuContextButtonCtorCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t active_buttons)
{
    if (!o || !o->menu || !o->button) return false;
    Bridge b={o};
    const MarvelOriginalMenuContextButtonConstructionOps p={&b,o->menu->display,own,prior,settings,resolution,vec,add,child,store,field,visit};
    return marvel_original_menu_context_button_construction(&p,a,active_buttons);
}
#undef P
#undef C
