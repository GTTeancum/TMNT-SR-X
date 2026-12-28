#include "marvel_original_menucontext_init_style_prefix.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_context_base_init(const MarvelOriginalContextBaseInitOps *o,const MarvelOriginalAnimatedObjectCall *a)
{return o && a && a->object && a->source_visit && CALL(o,owns_base_init,a,19966);}
static bool same_receiver(const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *b)
{return b->object==a->object && b->source_visit && b->source_visit!=a->source_visit;}
bool marvel_original_menu_context_init_style_prefix(const MarvelOriginalMenuContextInitStylePrefixOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatedObjectCall base={0},getter={0},display={0},style={0};
    MarvelOriginalAnimatorRef display_ref=0,style_ref=0;uint64_t style_get=0;
    if (!o || !a || !a->object || !a->source_visit ||
        !CALL(o,owns_method,a,13924) || !CALL(o,base_init_visit,a,&base) ||
        !same_receiver(a,&base) || !marvel_original_context_base_init(o->base,&base) ||
        !CALL(o,button_display_getter_visit,a,&getter) || !same_receiver(a,&getter) || getter.source_visit==base.source_visit ||
        !marvel_original_menu_context_get_button_display(o->menu,&getter,&display_ref) ||
        !CALL(o,get_button_display_style,a,&style_ref,&style_get) || !style_get ||
        style_get==a->source_visit || style_get==base.source_visit || style_get==getter.source_visit) return false;
    /* Original IL evaluates the static style operand even if the
     * ButtonDisplay instance is null. It faults at the instance call,
     * not earlier. Preserve the actual source getter order. */
    if (!display_ref || !style_ref || display_ref==a->object || style_ref==a->object || display_ref==style_ref ||
        !CALL(o,setup_style_visit,a,display_ref,style_ref,style_get,&display,&style) ||
        display.object!=display_ref || style.object!=style_ref ||
        !display.source_visit || !style.source_visit || display.source_visit==style.source_visit ||
        display.source_visit==a->source_visit || display.source_visit==base.source_visit || display.source_visit==getter.source_visit || display.source_visit==style_get ||
        style.source_visit==a->source_visit || style.source_visit==base.source_visit || style.source_visit==getter.source_visit || style.source_visit==style_get) return false;
    return marvel_original_button_display_setup_style_with_font(o->style,&display,&style);
}
#undef CALL
