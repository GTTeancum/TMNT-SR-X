#include "marvel_original_button_display_retained_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool owns(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned method)
{return o && a && a->object && a->source_visit && method && CALL(o,owns_method,a,method);}
static unsigned refmethod(MarvelOriginalButtonDisplayRefField f,bool set){
    switch(f){case MARVEL_BUTTON_DISPLAY_BACKGROUND_CONTROL:return set?14601:14600;
    case MARVEL_BUTTON_DISPLAY_ICONS_ANIMATOR:return set?14609:14608;
    case MARVEL_BUTTON_DISPLAY_FONT_ID:return set?14615:14614;}
    return 0;
}
static unsigned vecmethod(MarvelOriginalButtonDisplayVecField f){
    switch(f){case MARVEL_BUTTON_DISPLAY_START_POS_READ:return 14569;case MARVEL_BUTTON_DISPLAY_SIZE_READ:return 14570;
    case MARVEL_BUTTON_DISPLAY_ORIGIN_READ:return 14573;case MARVEL_BUTTON_DISPLAY_SHADOW_OFFSET:return 14590;}
    return 0;
}
static unsigned pointmethod(MarvelOriginalButtonDisplayPointField f,bool set){
    switch(f){case MARVEL_BUTTON_DISPLAY_BACKGROUND_POSITION_OFFSET:return set?14603:14602;
    case MARVEL_BUTTON_DISPLAY_BACKGROUND_SIZE_OFFSET:return set?14605:14604;}
    return 0;
}
static unsigned boolmethod(MarvelOriginalButtonDisplayBoolField f,bool set){
    switch(f){case MARVEL_BUTTON_DISPLAY_CENTERED:return set?14576:14575;case MARVEL_BUTTON_DISPLAY_HIDE_ACCEPT:return set?14578:14577;
    case MARVEL_BUTTON_DISPLAY_HIDE_CANCEL:return set?14580:14579;}
    return 0;
}
static unsigned colormethod(MarvelOriginalButtonDisplayDirectColorField f,bool set){
    switch(f){case MARVEL_BUTTON_DISPLAY_BUTTON_COLOR:return set?14583:14582;case MARVEL_BUTTON_DISPLAY_HOVER_COLOR:return set?14593:14592;
    case MARVEL_BUTTON_DISPLAY_FLASH_COLOR:return set?14595:14594;}
    return 0;
}
bool marvel_original_button_display_get_retained_ref(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayRefField f,MarvelOriginalAnimatorRef*out)
{return out && owns(o,a,refmethod(f,false)) && CALL(o,read_ref,a,f,out);}
bool marvel_original_button_display_set_retained_ref(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayRefField f,MarvelOriginalAnimatorRef value)
{
    return owns(o,a,refmethod(f,true)) && CALL(o,store_ref,a,f,value) &&
        (f!=MARVEL_BUTTON_DISPLAY_FONT_ID || CALL(o,store_layout_dirty,a,true));
}
bool marvel_original_button_display_get_retained_vec(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayVecField f,MarvelOriginalButtonStyleVec2*out)
{return out && owns(o,a,vecmethod(f)) && CALL(o,read_vec,a,f,out);}
bool marvel_original_button_display_set_shadow_offset(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 value)
{return owns(o,a,14591) && CALL(o,store_shadow_offset,a,value);}
bool marvel_original_button_display_get_retained_point(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayPointField f,MarvelOriginalButtonDisplayPoint*out)
{return out && owns(o,a,pointmethod(f,false)) && CALL(o,read_point,a,f,out);}
bool marvel_original_button_display_set_retained_point(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayPointField f,MarvelOriginalButtonDisplayPoint value)
{return owns(o,a,pointmethod(f,true)) && CALL(o,store_point,a,f,value);}
bool marvel_original_button_display_get_retained_bool(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayBoolField f,bool*out)
{return out && owns(o,a,boolmethod(f,false)) && CALL(o,read_bool,a,f,out);}
bool marvel_original_button_display_set_retained_bool(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayBoolField f,bool value)
{return owns(o,a,boolmethod(f,true)) && CALL(o,store_bool,a,f,value);}
bool marvel_original_button_display_get_direct_color(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayDirectColorField f,MarvelOriginalButtonStyleColor*out)
{return out && owns(o,a,colormethod(f,false)) && CALL(o,read_color,a,f,out);}
bool marvel_original_button_display_set_direct_color(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonDisplayDirectColorField f,MarvelOriginalButtonStyleColor value)
{return owns(o,a,colormethod(f,true)) && CALL(o,store_color,a,f,value);}
bool marvel_original_button_display_get_render_priority(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,float*out)
{return out && owns(o,a,14606) && CALL(o,read_render_priority,a,out);}
bool marvel_original_button_display_set_render_priority(const MarvelOriginalButtonDisplayRetainedOps *o,const MarvelOriginalAnimatedObjectCall *a,float value)
{return owns(o,a,14607) && CALL(o,store_render_priority,a,value);}
#undef CALL
