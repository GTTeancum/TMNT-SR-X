#include "marvel_original_button_display_style.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
static bool color_field(MarvelOriginalButtonStyleColorField f)
{return f==MARVEL_BUTTON_STYLE_TEXT||f==MARVEL_BUTTON_STYLE_OUTLINE||f==MARVEL_BUTTON_STYLE_GRADIENT||f==MARVEL_BUTTON_STYLE_DROP_SHADOW;}
bool marvel_original_button_display_style_get_font(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef *out)
{return out && own(o,a,14634) && CALL(o,style_font,a,out);}
bool marvel_original_button_display_style_set_font(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef r)
{return own(o,a,14635) && CALL(o,store_style_font,a,r);}
bool marvel_original_button_display_style_get_color(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor *out)
{return out && color_field(f) && own(o,a,14636+2*(unsigned)f) && CALL(o,style_color,a,f,out);}
bool marvel_original_button_display_style_set_color(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor c)
{return color_field(f) && own(o,a,14637+2*(unsigned)f) && CALL(o,store_style_color,a,f,c);}
bool marvel_original_button_display_style_get_drop_shadow_offset(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 *out)
{return out && own(o,a,14644) && CALL(o,style_drop_shadow_offset,a,out);}
bool marvel_original_button_display_style_set_drop_shadow_offset(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 v)
{return own(o,a,14645) && CALL(o,store_style_drop_shadow_offset,a,v);}
bool marvel_original_button_display_style_get_text_case(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t *out)
{return out && own(o,a,14646) && CALL(o,style_text_case,a,out);}
bool marvel_original_button_display_style_set_text_case(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t n)
{return own(o,a,14647) && CALL(o,store_style_text_case,a,n);}
static bool literal(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColorField f)
{
    MarvelOriginalButtonStyleColor c;
    /* Ctor writes actual backing field directly, not setter call. */
    return CALL(o,color_literal,a,l,&c) && CALL(o,store_style_color,a,f,c);
}
bool marvel_original_button_display_style_ctor(const MarvelOriginalButtonDisplayStyleOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef font=0;MarvelOriginalButtonStyleVec2 v;
    return own(o,a,14648) && CALL(o,new_font_id,a,&font) && font && font!=a->object &&
        CALL(o,store_style_font,a,font) &&
        literal(o,a,MARVEL_BUTTON_STYLE_WHITE,MARVEL_BUTTON_STYLE_TEXT) &&
        literal(o,a,MARVEL_BUTTON_STYLE_BLACK,MARVEL_BUTTON_STYLE_OUTLINE) &&
        literal(o,a,MARVEL_BUTTON_STYLE_TRANSPARENT,MARVEL_BUTTON_STYLE_GRADIENT) &&
        literal(o,a,MARVEL_BUTTON_STYLE_BLACK,MARVEL_BUTTON_STYLE_DROP_SHADOW) &&
        CALL(o,vector2_zero,a,&v) && CALL(o,store_style_drop_shadow_offset,a,v) &&
        CALL(o,object_ctor,a);
}
static bool color(const MarvelOriginalButtonDisplaySetupStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *style,MarvelOriginalButtonStyleColorField f,unsigned setter)
{
    MarvelOriginalButtonStyleColor c;
    return marvel_original_button_display_style_get_color(o->style,style,f,&c) &&
        CALL(o,owns_method,a,setter) && CALL(o,store_display_color,a,f,c);
}
bool marvel_original_button_display_setup_style(const MarvelOriginalButtonDisplaySetupStyleOps *o,const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *style)
{
    MarvelOriginalAnimatorRef dst=0,src=0,id=0;MarvelOriginalButtonStyleVec2 v;int32_t casing;
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,14622) &&
        CALL(o,owns_style_argument,a,style) && CALL(o,owns_method,a,14614) && CALL(o,display_font,a,&dst) &&
        marvel_original_button_display_style_get_font(o->style,style,&src) && src &&
        CALL(o,font_id_get_virtual,style,src,&id) && dst &&
        CALL(o,font_id_set_virtual,a,dst,id) &&
        color(o,a,style,MARVEL_BUTTON_STYLE_TEXT,14585) &&
        color(o,a,style,MARVEL_BUTTON_STYLE_OUTLINE,14589) &&
        color(o,a,style,MARVEL_BUTTON_STYLE_GRADIENT,14587) &&
        color(o,a,style,MARVEL_BUTTON_STYLE_DROP_SHADOW,14597) &&
        marvel_original_button_display_style_get_drop_shadow_offset(o->style,style,&v) &&
        CALL(o,owns_method,a,14591) && CALL(o,store_display_drop_shadow_offset,a,v) &&
        marvel_original_button_display_style_get_text_case(o->style,style,&casing) &&
        CALL(o,owns_method,a,14572) && CALL(o,store_display_text_case,a,casing);
}
#undef CALL
