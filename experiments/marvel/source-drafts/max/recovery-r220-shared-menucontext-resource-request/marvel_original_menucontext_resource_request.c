#include "marvel_original_menucontext_resource_request.h"

#define GET(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_menu_context_resource_request(const MarvelOriginalMenuContextResourceRequestOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef path)
{
    MarvelOriginalAnimatorRef manager=0,literal=0,value=0;
    bool unequal=false;
    if (!o || !a || !a->object || !a->source_visit ||
        !GET(o,owns_method,a,13895) || !GET(o,completed_constructor_prefix,a) ||
        !GET(o,context_manager,a,&manager) ||
        !GET(o,source_literal,a,MARVEL_MENU_CONTEXT_EMPTY_STRING,&literal) || !literal ||
        !GET(o,source_string_inequality,a,path,literal,&unequal)) return false;
    /* At this point a genuine null path has the original unequal-to-empty
     * result. Do not coerce it to empty or skip the original load call.
     * A null manager is only a failure on a reached instance call. */
    if (unequal) {
        if (!manager || !GET(o,load_menu_result,a,manager,path,&value) ||
            !GET(o,store_menu_field,a,value)) return false;
    }
    value=0;
    if (!GET(o,empty_pixel_static_field,a,&value)) return false;
    if (!value) {
        literal=0;
        if (!GET(o,source_literal,a,MARVEL_MENU_CONTEXT_TRANSPARENT_PIXEL,&literal) || !literal ||
            !manager || !GET(o,load_texture_result,a,manager,literal,true,false,&value) ||
            !GET(o,store_empty_pixel_static_field,a,value)) return false;
    }
    return true;
}
#undef GET
