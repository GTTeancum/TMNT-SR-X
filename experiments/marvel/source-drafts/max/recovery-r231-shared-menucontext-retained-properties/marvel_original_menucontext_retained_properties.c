#include "marvel_original_menucontext_retained_properties.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool owns(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && m && CALL(o,owns_method,a,m);}
static unsigned ref_method(MarvelOriginalMenuContextRefField f,bool set)
{
    switch(f){
    case MARVEL_MENU_CONTEXT_CONFIRM_SOUND_ID:return set?13906:13905;
    case MARVEL_MENU_CONTEXT_CANCEL_SOUND_ID:return set?13908:13907;
    case MARVEL_MENU_CONTEXT_CONTROLLER:return set?13912:13911;
    case MARVEL_MENU_CONTEXT_ALPHA_MASK_TEXTURE:return set?13917:13916;
    }
    return 0;
}
static unsigned value_method(MarvelOriginalMenuContextValueField f,bool set)
{
    switch(f){
    case MARVEL_MENU_CONTEXT_RENDER_VIEWPORT:return set?13900:13899;
    case MARVEL_MENU_CONTEXT_ALPHA_MASK_REGION:return set?13919:13918;
    }
    return 0;
}
bool marvel_original_menu_context_get_base_is_popup(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,bool*out)
{if (!out || !owns(o,a,13896)) return false;*out=false;return true;}
bool marvel_original_popup_get_is_popup(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,bool*out)
{if (!out || !owns(o,a,9810)) return false;*out=true;return true;}
bool marvel_original_menu_context_get_retained_ref(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuContextRefField f,MarvelOriginalAnimatorRef*out)
{return out && owns(o,a,ref_method(f,false)) && CALL(o,read_ref,a,f,out);}
bool marvel_original_menu_context_set_retained_ref(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuContextRefField f,MarvelOriginalAnimatorRef value)
{return owns(o,a,ref_method(f,true)) && CALL(o,store_ref,a,f,value);}
bool marvel_original_menu_context_get_retained_value(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuContextValueField f,MarvelOriginalRepresentativeRef*out)
{return out && owns(o,a,value_method(f,false)) && CALL(o,read_value,a,f,out) && marvel_original_representative_valid(*out);}
bool marvel_original_menu_context_set_retained_value(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalMenuContextValueField f,MarvelOriginalRepresentativeRef value)
{return marvel_original_representative_valid(value) && owns(o,a,value_method(f,true)) && CALL(o,store_value,a,f,value);}
bool marvel_original_menu_context_get_alpha_mask_invert(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,bool*out)
{return out && owns(o,a,13920) && CALL(o,read_invert,a,out);}
bool marvel_original_menu_context_set_alpha_mask_invert(const MarvelOriginalMenuContextRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,bool value)
{return owns(o,a,13921) && CALL(o,store_invert,a,value);}
bool marvel_original_menu_context_get_render_target(const MarvelOriginalMenuContextRenderTargetOps *o,uint64_t v,MarvelOriginalAnimatorRef*out)
{return o && v && out && CALL(o,owns_static_method,v,13897) && CALL(o,render_target_static_field,v,out);}
bool marvel_original_menu_context_set_render_target(const MarvelOriginalMenuContextRenderTargetOps *o,uint64_t v,MarvelOriginalAnimatorRef value)
{return o && v && CALL(o,owns_static_method,v,13898) && CALL(o,store_render_target_static_field,v,value);}
#undef CALL
