#include "marvel_original_button_display_constructor_icons.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_button_display_set_origin(const MarvelOriginalButtonDisplayOriginOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 origin)
{
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,14574) &&
        CALL(o,store_origin,a,origin);
}
bool marvel_original_button_display_constructor_icons(const MarvelOriginalButtonDisplayCtorIconsOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 origin)
{
    MarvelOriginalAnimatorCall icons={0};MarvelOriginalAnimatedObjectCall setter={0};
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,14581) &&
        CALL(o,completed_constructor_defaults,a) && o->animator &&
        CALL(o,reserve_icons_animator,a,&icons) && icons.animator && icons.animator!=a->object &&
        icons.source_visit && icons.source_visit!=a->source_visit &&
        CALL(o,owns_icons_ctor_occurrence,a,&icons,o->animator) &&
        marvel_original_animator_ctor(o->animator,&icons) &&
        CALL(o,store_icons_field,a,icons.animator) &&
        CALL(o,system_object_ctor,a) &&
        CALL(o,origin_setter_visit,a,&setter) && setter.object==a->object &&
        setter.source_visit && setter.source_visit!=a->source_visit && setter.source_visit!=icons.source_visit &&
        marvel_original_button_display_set_origin(o->origin,&setter,origin);
}
#undef CALL
