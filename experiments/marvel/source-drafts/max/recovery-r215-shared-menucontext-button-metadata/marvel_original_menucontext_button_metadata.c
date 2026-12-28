#include "marvel_original_menucontext_button_metadata.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool display_own(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
bool marvel_original_button_display_get_active_buttons(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t *out)
{return out && display_own(o,a,14610) && CALL(o,active_buttons_field,a,out);}
bool marvel_original_button_display_set_active_buttons(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t value)
{return display_own(o,a,14611) && CALL(o,store_active_buttons,a,value) && CALL(o,store_layout_dirty,a,true);}
bool marvel_original_button_display_get_is_vertical(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool *out)
{return out && display_own(o,a,14616) && CALL(o,is_vertical_field,a,out);}
bool marvel_original_button_display_set_is_vertical(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool value)
{return display_own(o,a,14617) && CALL(o,store_is_vertical,a,value) && CALL(o,store_layout_dirty,a,true);}
bool marvel_original_button_display_get_override_order(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *out)
{return out && display_own(o,a,14618) && CALL(o,override_order_field,a,out);}
bool marvel_original_button_display_set_override_order(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef value)
{return display_own(o,a,14619) && CALL(o,store_override_order,a,value) && CALL(o,store_layout_dirty,a,true);}
bool marvel_original_button_display_get_menu_buttons_order(const MarvelOriginalButtonDisplayMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef r=0;
    if (!out || !display_own(o,a,14568) || !CALL(o,override_order_field,a,&r)) return false;
    /* Original branches on first field read; nonnull independently
     * rereads the retained field. No static fallback on later null. */
    return r?CALL(o,override_order_field,a,out):CALL(o,default_order_static_field,a,out);
}
static bool context_own(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
static bool display_call(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned method,MarvelOriginalAnimatedObjectCall *q)
{
    MarvelOriginalAnimatorRef r=0;*q=(MarvelOriginalAnimatedObjectCall){0};
    return CALL(o,button_display_field,a,&r) && r && CALL(o,display_visit,a,r,method,q) &&
        q->object==r && q->source_visit && q->source_visit!=a->source_visit;
}
bool marvel_original_menu_context_get_active_buttons(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t *out)
{
    MarvelOriginalAnimatedObjectCall q;
    return out && context_own(o,a,13909) && display_call(o,a,14610,&q) &&
        marvel_original_button_display_get_active_buttons(o->display,&q,out);
}
bool marvel_original_menu_context_set_active_buttons(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t value)
{
    MarvelOriginalAnimatedObjectCall q;
    return context_own(o,a,13910) && display_call(o,a,14611,&q) &&
        marvel_original_button_display_set_active_buttons(o->display,&q,value);
}
bool marvel_original_menu_context_get_button_display(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *out)
{return out && context_own(o,a,13913) && CALL(o,button_display_field,a,out);}
bool marvel_original_menu_context_get_disable_input(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool *out)
{return out && context_own(o,a,13914) && CALL(o,disable_input_field,a,out);}
bool marvel_original_menu_context_set_disable_input(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool value)
{return context_own(o,a,13915) && CALL(o,store_disable_input,a,value);}
bool marvel_original_menu_context_get_disable_button_flashing(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool *out)
{return out && context_own(o,a,13922) && CALL(o,disable_button_flashing_field,a,out);}
bool marvel_original_menu_context_set_disable_button_flashing(const MarvelOriginalMenuContextButtonMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,bool value)
{return context_own(o,a,13923) && CALL(o,store_disable_button_flashing,a,value);}
#undef CALL
