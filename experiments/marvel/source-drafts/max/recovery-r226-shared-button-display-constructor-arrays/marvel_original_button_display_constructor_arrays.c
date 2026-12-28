#include "marvel_original_button_display_constructor_arrays.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_button_display_constructor_arrays(const MarvelOriginalButtonDisplayCtorArrayOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef order=0;
    MarvelOriginalAnimatedObjectCall children[MARVEL_BUTTON_DISPLAY_ARRAY_FIELD_COUNT]={{0}};
    int32_t timer_count=0;
    if (!o || !a || !a->object || !a->source_visit ||
        !CALL(o,owns_method,a,14581) || !CALL(o,completed_constructor_style_settings,a) ||
        !CALL(o,default_order_static_field,a,&order) || !order ||
        !CALL(o,array_length_conv_i4,a,order,&timer_count) || timer_count<0) return false;
    for (unsigned i=0;i<MARVEL_BUTTON_DISPLAY_ARRAY_FIELD_COUNT;++i) {
        const MarvelOriginalButtonDisplayArrayField f=(MarvelOriginalButtonDisplayArrayField)i;
        const int32_t count=(i==0?timer_count:28);
        MarvelOriginalAnimatedObjectCall *c=&children[i];
        if (!CALL(o,new_array,a,f,count,c) || !c->object || !c->source_visit ||
            c->object==a->object || c->object==order || c->source_visit==a->source_visit) return false;
        for (unsigned j=0;j<i;++j) if (c->object==children[j].object || c->source_visit==children[j].source_visit) return false;
        if (!CALL(o,owns_array_allocation,a,f,count,c) || !CALL(o,store_array_field,a,f,c->object)) return false;
    }
    /* No child LocID/AnimationID/List object is constructed by newarr.
     * Original subsequent loop starts at 01ca, separate source owner. */
    return true;
}
#undef CALL
