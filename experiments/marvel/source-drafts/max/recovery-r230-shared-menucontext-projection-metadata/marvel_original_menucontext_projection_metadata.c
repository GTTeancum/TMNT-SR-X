#include "marvel_original_menucontext_projection_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool owns(const MarvelOriginalMenuProjectionOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
bool marvel_original_menu_context_get_render_projection(const MarvelOriginalMenuProjectionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalRepresentativeRef *out)
{
    return out && owns(o,a,13901) && CALL(o,projection_field,a,out) && marvel_original_representative_valid(*out);
}
bool marvel_original_menu_context_set_render_projection(const MarvelOriginalMenuProjectionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalRepresentativeRef value)
{
    return marvel_original_representative_valid(value) && owns(o,a,13902) && CALL(o,store_projection_field,a,value);
}
bool marvel_original_menu_context_get_secondary_target(const MarvelOriginalMenuSecondaryTargetOps *o,uint64_t v,MarvelOriginalAnimatorRef *out)
{return o && v && out && CALL(o,owns_static_method,v,13903) && CALL(o,secondary_target_static_field,v,out);}
bool marvel_original_menu_context_set_secondary_target(const MarvelOriginalMenuSecondaryTargetOps *o,uint64_t v,MarvelOriginalAnimatorRef value)
{return o && v && CALL(o,owns_static_method,v,13904) && CALL(o,store_secondary_target_static_field,v,value);}
MarvelOriginalMenuContextProjectionBranch marvel_original_menu_context_constructor_projection(const MarvelOriginalMenuContextCtorProjectionOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalRepresentativeRef matrix={0};
    MarvelOriginalAnimatedObjectCall setter={0};
    uint64_t target_visit=0;MarvelOriginalAnimatorRef target=0;
    if (!o || !a || !a->object || !a->source_visit ||
        !CALL(o,owns_method,a,13895) || !CALL(o,completed_button_construction,a) ||
        !CALL(o,matrix_identity,a,&matrix) || !marvel_original_representative_valid(matrix) ||
        !CALL(o,projection_setter_visit,a,&setter) ||
        setter.object!=a->object || !setter.source_visit || setter.source_visit==a->source_visit ||
        !marvel_original_menu_context_set_render_projection(o->projection,&setter,matrix) ||
        !CALL(o,target_getter_visit,a,&target_visit) || !target_visit ||
        target_visit==a->source_visit || target_visit==setter.source_visit ||
        !marvel_original_menu_context_get_secondary_target(o->target,target_visit,&target))
        return MARVEL_MENU_CONTEXT_PROJECTION_UNAVAILABLE;
    return target?MARVEL_MENU_CONTEXT_PROJECTION_EXISTING_TARGET_RET_AT_00DB:MARVEL_MENU_CONTEXT_PROJECTION_NEEDS_RENDERER_AT_00A7;
}
#undef CALL
