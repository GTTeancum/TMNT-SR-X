#include "marvel_original_button_display_constructor_prefix.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool distinct(const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *c,const MarvelOriginalStyleFontChild *f)
{
    return c->object && c->source_visit && c->object!=a->object && c->source_visit!=a->source_visit &&
        c->object!=f->ref && c->source_visit!=f->source_visit;
}
bool marvel_original_button_display_constructor_prefix(const MarvelOriginalButtonDisplayCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalButtonStyleVec2 v={0};
    MarvelOriginalStyleFontChild f={0};
    MarvelOriginalAnimatedObjectCall b={0},l={0};
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,14581) ||
        !CALL(o,vector2_zero,a,&v) || !CALL(o,store_vector,a,MARVEL_BUTTON_DISPLAY_START_POS,v) ||
        !CALL(o,vector2_zero,a,&v) || !CALL(o,store_vector,a,MARVEL_BUTTON_DISPLAY_SIZE,v) ||
        !o->font || !CALL(o,reserve_font_id,a,&f) || !f.ref || f.ref==a->object || !f.source_visit ||
        f.source_visit==a->source_visit || !marvel_original_representative_valid(f.id) ||
        !CALL(o,owns_font_occurrence,a,&f,o->font,16192) ||
        marvel_original_font_id_ctor(o->font,f.id)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED ||
        !CALL(o,store_font,a,f.ref) ||
        !CALL(o,store_index,a,MARVEL_BUTTON_DISPLAY_HOVER_INDEX,-1) ||
        !CALL(o,store_index,a,MARVEL_BUTTON_DISPLAY_FLASH_INDEX,-1) ||
        !CALL(o,new_string_builder,a,&b) || !distinct(a,&b,&f) ||
        !CALL(o,store_string_builder,a,b.object) ||
        !CALL(o,new_temp_int32_list,a,&l) || !distinct(a,&l,&f) ||
        l.object==b.object || l.source_visit==b.source_visit) return false;
    return CALL(o,store_temp_list,a,l.object);
}
#undef CALL
