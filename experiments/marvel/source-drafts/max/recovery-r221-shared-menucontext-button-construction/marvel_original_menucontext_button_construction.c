#include "marvel_original_menucontext_button_construction.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_menu_context_button_construction(const MarvelOriginalMenuContextButtonConstructionOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t buttons)
{
    MarvelOriginalAnimatorRef settings=0,retained=0;
    MarvelOriginalButtonStyleVec2 resolution={0},offset={0},origin={0};
    MarvelOriginalAnimatedObjectCall child={0},setter={0};
    if (!o || !a || !a->object || !a->source_visit ||
        !CALL(o,owns_method,a,13895) || !CALL(o,completed_resource_request,a) ||
        !CALL(o,engine_settings,a,&settings) || !settings ||
        !CALL(o,game_resolution,a,settings,&resolution) ||
        !CALL(o,vector2_ctor,a,-9.0f,-9.0f,&offset) ||
        !CALL(o,vector2_add,a,resolution,offset,&origin) ||
        !CALL(o,new_button_display,a,origin,&child) ||
        !child.object || child.object==a->object || !child.source_visit || child.source_visit==a->source_visit ||
        !CALL(o,store_button_display,a,child.object) ||
        !CALL(o,button_display_field,a,&retained) || retained!=child.object ||
        !CALL(o,display_setter_visit,a,&child,retained,&setter) ||
        setter.object!=retained || !setter.source_visit || setter.source_visit==a->source_visit || setter.source_visit==child.source_visit) return false;
    /* Actual original #14611, not a menu action, preserves supplied
     * Int32 flags and unconditionally sets the retained layout dirty. */
    return marvel_original_button_display_set_active_buttons(o->display,&setter,buttons);
}
#undef CALL
