#include "marvel_original_button_style_font_composition.h"

typedef struct Bridge {
    const MarvelOriginalButtonStyleFontCompositionOps *o;
    MarvelOriginalStyleFontChild source;
    MarvelOriginalCollectionValue value;
    MarvelOriginalAnimatorRef string_ref;
    bool value_captured;
} Bridge;
#define S(o,n,...) ((o)->style->n && (o)->style->n((o)->style->ctx,__VA_ARGS__))
#define D(o,n,...) ((o)->display->n && (o)->display->n((o)->display->ctx,__VA_ARGS__))
#define C(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
#define WRAP_STYLE0(n) static bool s_##n(void*v,const MarvelOriginalAnimatedObjectCall*a){const Bridge*b=v;return S(b->o,n,a);}
#define WRAP_DISPLAY0(n) static bool d_##n(void*v,const MarvelOriginalAnimatedObjectCall*a){const Bridge*b=v;return D(b->o,n,a);}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static bool valid_child(const MarvelOriginalButtonStyleFontCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalStyleFontChild *c,unsigned method)
{
    return c->ref && c->ref!=a->object && marvel_original_representative_valid(c->id) && c->source_visit &&
        c->source_visit!=a->source_visit && o->font && C(o,owns_font_occurrence,a,c,o->font,method);
}
static bool s_owns(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){const Bridge*b=v;return S(b->o,owns_method,a,m);}
static bool s_new_font(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out)
{
    const Bridge*b=v;MarvelOriginalStyleFontChild c={0};
    if (!C(b->o,reserve_font_id,a,&c) || !valid_child(b->o,a,&c,16192) ||
        marvel_original_font_id_ctor(b->o->font,c.id)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED) return false;
    *out=c.ref;return true;
}
static bool s_font(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out){const Bridge*b=v;return S(b->o,style_font,a,out);}
static bool s_store_font(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){const Bridge*b=v;return S(b->o,store_style_font,a,r);}
static bool s_literal(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColor*out){const Bridge*b=v;return S(b->o,color_literal,a,l,out);}
static bool s_color(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor*out){const Bridge*b=v;return S(b->o,style_color,a,f,out);}
static bool s_store_color(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor c){const Bridge*b=v;return S(b->o,store_style_color,a,f,c);}
static bool s_zero(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2*out){const Bridge*b=v;return S(b->o,vector2_zero,a,out);}
static bool s_offset(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2*out){const Bridge*b=v;return S(b->o,style_drop_shadow_offset,a,out);}
static bool s_store_offset(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 x){const Bridge*b=v;return S(b->o,store_style_drop_shadow_offset,a,x);}
static bool s_case(void*v,const MarvelOriginalAnimatedObjectCall*a,int32_t*out){const Bridge*b=v;return S(b->o,style_text_case,a,out);}
static bool s_store_case(void*v,const MarvelOriginalAnimatedObjectCall*a,int32_t n){const Bridge*b=v;return S(b->o,store_style_text_case,a,n);}
WRAP_STYLE0(object_ctor)
static MarvelOriginalButtonDisplayStyleOps style(Bridge*b)
{
    return (MarvelOriginalButtonDisplayStyleOps){b,s_owns,s_new_font,s_font,s_store_font,s_literal,s_color,s_store_color,
        s_zero,s_offset,s_store_offset,s_case,s_store_case,s_object_ctor};
}
static bool d_owns(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){const Bridge*b=v;return D(b->o,owns_method,a,m);}
static bool d_arg(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalAnimatedObjectCall*s){const Bridge*b=v;return D(b->o,owns_style_argument,a,s);}
static bool d_font(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*out){const Bridge*b=v;return D(b->o,display_font,a,out);}
static bool d_font_get(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{
    Bridge*b=v;
    MarvelOriginalStyleFontChild c={0};MarvelOriginalCollectionValue value={0};MarvelOriginalAnimatorRef ref=0;
    if (b->value_captured || !C(b->o,map_font_id,a,r,9168,&c) || c.ref!=r || !valid_child(b->o,a,&c,9168) ||
        marvel_original_font_id_get_id(b->o->font,c.id,&value)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED ||
        !C(b->o,string_ref_from_value,a,value,&ref)) return false;
    b->source=c;b->value=value;b->string_ref=ref;b->value_captured=true;*out=ref;return true;
}
static bool d_font_set(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef name)
{
    Bridge*b=v;MarvelOriginalStyleFontChild c={0};
    if (!b->value_captured || name!=b->string_ref || !C(b->o,map_font_id,a,r,9169,&c) || c.ref!=r ||
        !valid_child(b->o,a,&c,9169) || c.source_visit==b->source.source_visit ||
        ((c.ref==b->source.ref)!=same(c.id,b->source.id))) return false;
    /* Same original typed String result from actual getter, not rebuilt
     * from its transport ref. The source may legitimately be null. */
    return marvel_original_font_id_set_id(b->o->font,c.id,b->value)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static bool d_color(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor c){const Bridge*b=v;return D(b->o,store_display_color,a,f,c);}
static bool d_offset(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 x){const Bridge*b=v;return D(b->o,store_display_drop_shadow_offset,a,x);}
static bool d_case(void*v,const MarvelOriginalAnimatedObjectCall*a,int32_t n){const Bridge*b=v;return D(b->o,store_display_text_case,a,n);}
bool marvel_original_button_display_style_ctor_with_font(const MarvelOriginalButtonStyleFontCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !o->style || !o->font) return false;
    Bridge b={.o=o};MarvelOriginalButtonDisplayStyleOps s=style(&b);
    /* Direct unchanged original #14648; only FontID child provider adapted. */
    return marvel_original_button_display_style_ctor(&s,a);
}
bool marvel_original_button_display_setup_style_with_font(const MarvelOriginalButtonStyleFontCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *argument)
{
    if (!o || !o->style || !o->display || !o->font || o->display->style!=o->style) return false;
    Bridge b={.o=o};MarvelOriginalButtonDisplayStyleOps s=style(&b);
    MarvelOriginalButtonDisplaySetupStyleOps d={&b,&s,d_owns,d_arg,d_font,d_font_get,d_font_set,d_color,d_offset,d_case};
    /* Direct unchanged original #14622; all non-FontID source operations
     * forwarded verbatim to existing owners and original contexts. */
    return marvel_original_button_display_setup_style(&d,a,argument);
}
#undef WRAP_STYLE0
#undef WRAP_DISPLAY0
#undef S
#undef D
#undef C
