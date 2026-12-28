#include "marvel_original_menuhelper_default_style.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
typedef struct FontBridge {
    const MarvelOriginalButtonStyleFontCompositionOps *o;
    MarvelOriginalStyleFontChild first;
    bool reserved;
    uint64_t static_visit;
} FontBridge;
static bool reserve_default(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalStyleFontChild*out)
{
    FontBridge*b=v;
    if (b->reserved || !CALL(b->o,reserve_font_id,a,out) || out->source_visit==b->static_visit) return false;
    b->first=*out;b->reserved=true;return true;
}
static bool owns_default(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalStyleFontChild*c,const MarvelOriginalFontIdOps*o,unsigned m)
{
    FontBridge*b=v;
    return b->reserved && m==16192 && c->ref==b->first.ref && c->source_visit==b->first.source_visit &&
        c->id.object==b->first.id.object && c->id.lifetime==b->first.id.lifetime &&
        CALL(b->o,owns_font_occurrence,a,c,o,m);
}
static bool style_visit(const MarvelOriginalMenuHelperDefaultStyleOps *o,uint64_t v,const MarvelOriginalAnimatedObjectCall *s,const MarvelOriginalStyleFontChild *first,const MarvelOriginalStyleFontChild *named,unsigned method,uint64_t *seen,unsigned n,MarvelOriginalAnimatedObjectCall *out)
{
    *out=(MarvelOriginalAnimatedObjectCall){0};
    if (!CALL(o,style_setter_visit,v,s,method,out) || out->object!=s->object || !out->source_visit ||
        out->source_visit==v || out->source_visit==s->source_visit || out->source_visit==first->source_visit || out->source_visit==named->source_visit) return false;
    for(unsigned i=0;i<n;++i) if(seen[i]==out->source_visit)return false;
    seen[n]=out->source_visit;return true;
}
static bool apply_color(const MarvelOriginalMenuHelperDefaultStyleOps *o,uint64_t v,const MarvelOriginalAnimatedObjectCall *s,const MarvelOriginalStyleFontChild *first,const MarvelOriginalStyleFontChild *named,MarvelOriginalButtonStyleColorField field,MarvelOriginalButtonStyleColorLiteral literal,uint64_t *seen,unsigned n)
{
    MarvelOriginalButtonStyleColor color={0};MarvelOriginalAnimatedObjectCall q={0};
    return CALL(o,color_literal,v,literal,&color) &&
        style_visit(o,v,s,first,named,14637+2*(unsigned)field,seen,n,&q) &&
        marvel_original_button_display_style_set_color(o->style->style,&q,field,color);
}
bool marvel_original_menu_helper_get_button_display_style(const MarvelOriginalMenuHelperDefaultStyleOps *o,uint64_t v,MarvelOriginalAnimatorRef *out)
{
    MarvelOriginalAnimatorRef retained=0;
    if (!o || !v || !out || !CALL(o,owns_static_method,v,13868) ||
        !CALL(o,default_style_static_field,v,&retained))return false;
    if (!retained) {
        MarvelOriginalAnimatedObjectCall s={0},q={0};
        MarvelOriginalStyleFontChild named={0};
        MarvelOriginalCollectionValue name={0};
        MarvelOriginalButtonStyleVec2 offset={0};
        uint64_t seen[7]={0};
        if (!o->style || !o->style->style || !o->style->font ||
            !CALL(o,reserve_style,v,&s) || !s.object || !s.source_visit || s.source_visit==v ||
            !CALL(o,owns_style_constructor,v,&s,o->style)) return false;
        FontBridge b={.o=o->style,.static_visit=v};
        /* Adapt only default child reservation capture; all actual
         * canonical R218/R216/R217 constructor body operations unchanged. */
        MarvelOriginalButtonStyleFontCompositionOps ctor=*o->style;
        ctor.ctx=&b;ctor.reserve_font_id=reserve_default;ctor.owns_font_occurrence=owns_default;
        if (!marvel_original_button_display_style_ctor_with_font(&ctor,&s) || !b.reserved || b.first.source_visit==v ||
            !CALL(o,font_name_literal,v,&name) || !marvel_original_representative_valid(name.token) ||
            !CALL(o,reserve_named_font,v,&s,&named) || !named.ref || named.ref==s.object || named.ref==b.first.ref ||
            !named.source_visit || named.source_visit==v || named.source_visit==s.source_visit || named.source_visit==b.first.source_visit ||
            !marvel_original_representative_valid(named.id) || (named.id.object==b.first.id.object && named.id.lifetime==b.first.id.lifetime) ||
            !CALL(o,owns_named_font_constructor,v,&s,&b.first,&named,o->style->font) ||
            marvel_original_font_id_ctor_string(o->style->font,named.id,name)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED ||
            !style_visit(o,v,&s,&b.first,&named,14635,seen,0,&q) ||
            !marvel_original_button_display_style_set_font(o->style->style,&q,named.ref) ||
            !apply_color(o,v,&s,&b.first,&named,MARVEL_BUTTON_STYLE_TEXT,MARVEL_BUTTON_STYLE_WHITE,seen,1) ||
            !apply_color(o,v,&s,&b.first,&named,MARVEL_BUTTON_STYLE_OUTLINE,MARVEL_BUTTON_STYLE_BLACK,seen,2) ||
            !apply_color(o,v,&s,&b.first,&named,MARVEL_BUTTON_STYLE_GRADIENT,MARVEL_BUTTON_STYLE_TRANSPARENT,seen,3) ||
            !apply_color(o,v,&s,&b.first,&named,MARVEL_BUTTON_STYLE_DROP_SHADOW,MARVEL_BUTTON_STYLE_BLACK,seen,4) ||
            !CALL(o,vector2_ctor,v,0.0f,1.0f,&offset) ||
            !style_visit(o,v,&s,&b.first,&named,14645,seen,5,&q) ||
            !marvel_original_button_display_style_set_drop_shadow_offset(o->style->style,&q,offset) ||
            !style_visit(o,v,&s,&b.first,&named,14647,seen,6,&q) ||
            !marvel_original_button_display_style_set_text_case(o->style->style,&q,2) ||
            !CALL(o,store_default_style_static_field,v,s.object))return false;
    }
    /* Source always rereads the static field, even when initial nonnull
     * and even if new value differs/null. Not returning local surrogate. */
    return CALL(o,default_style_static_field,v,out);
}
#undef CALL
