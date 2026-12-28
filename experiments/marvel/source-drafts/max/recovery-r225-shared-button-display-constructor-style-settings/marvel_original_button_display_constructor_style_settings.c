#include "marvel_original_button_display_constructor_style_settings.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static unsigned color_setter(MarvelOriginalButtonStyleColorField f)
{
    switch (f) {
    case MARVEL_BUTTON_STYLE_TEXT:return 14585;
    case MARVEL_BUTTON_STYLE_OUTLINE:return 14589;
    case MARVEL_BUTTON_STYLE_GRADIENT:return 14587;
    case MARVEL_BUTTON_STYLE_DROP_SHADOW:return 14597;
    }
    return 0;
}
static bool setter_own(const MarvelOriginalButtonDisplayStyleSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned method)
{return o && a && a->object && a->source_visit && method && CALL(o,owns_method,a,method);}
bool marvel_original_button_display_set_text_case(const MarvelOriginalButtonDisplayStyleSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t value)
{return setter_own(o,a,14572) && CALL(o,store_text_case,a,value);}
bool marvel_original_button_display_set_style_color(const MarvelOriginalButtonDisplayStyleSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleColorField field,MarvelOriginalButtonStyleColor value)
{return setter_own(o,a,color_setter(field)) && CALL(o,store_color,a,field,value);}
static bool visit(const MarvelOriginalButtonDisplayCtorStyleSettingsOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m,uint64_t *used,unsigned count,MarvelOriginalAnimatedObjectCall *out)
{
    *out=(MarvelOriginalAnimatedObjectCall){0};
    if (!CALL(o,setter_visit,a,m,out) || out->object!=a->object || !out->source_visit || out->source_visit==a->source_visit) return false;
    for (unsigned i=0;i<count;++i) if (out->source_visit==used[i]) return false;
    used[count]=out->source_visit;return true;
}
static bool apply_color(const MarvelOriginalButtonDisplayCtorStyleSettingsOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned getter,MarvelOriginalButtonStyleColorField field,uint64_t *used,unsigned count)
{
    MarvelOriginalAnimatorRef settings=0,id=0;
    MarvelOriginalButtonStyleColor color={0};
    MarvelOriginalAnimatedObjectCall q={0};
    return CALL(o,engine_settings,a,&settings) && settings &&
        CALL(o,button_color_id,a,settings,getter,&id) && id &&
        CALL(o,optional_color_get,a,id,&color) &&
        visit(o,a,color_setter(field),used,count,&q) &&
        marvel_original_button_display_set_style_color(o->setter,&q,field,color);
}
bool marvel_original_button_display_constructor_style_settings(const MarvelOriginalButtonDisplayCtorStyleSettingsOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef settings=0;
    MarvelOriginalAnimatedObjectCall q={0};
    uint64_t used[5]={0};int32_t text_case=0;
    return o && a && a->object && a->source_visit && o->setter && CALL(o,owns_method,a,14581) &&
        CALL(o,completed_constructor_icons,a) &&
        CALL(o,engine_settings,a,&settings) && settings &&
        CALL(o,button_text_case,a,settings,&text_case) &&
        visit(o,a,14572,used,0,&q) &&
        marvel_original_button_display_set_text_case(o->setter,&q,text_case) &&
        apply_color(o,a,18526,MARVEL_BUTTON_STYLE_TEXT,used,1) &&
        apply_color(o,a,18532,MARVEL_BUTTON_STYLE_OUTLINE,used,2) &&
        apply_color(o,a,18528,MARVEL_BUTTON_STYLE_GRADIENT,used,3) &&
        apply_color(o,a,18530,MARVEL_BUTTON_STYLE_DROP_SHADOW,used,4);
}
#undef CALL
