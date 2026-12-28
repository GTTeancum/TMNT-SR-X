#include "marvel_original_button_display_id_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
bool marvel_original_button_display_find_most_significant_bit(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,int32_t*out)
{
    if(!out || !own(o,a,14624))return false;
    /* Actual IL shr.un on 32-bit Int32, not arithmetic signed shift,
     * not lowest bit or a one-hot requirement. Zero returns -1. */
    uint32_t bits=(uint32_t)flags;
    int32_t n=0;
    while(bits){++n;bits>>=1;}
    *out=n-1;return true;
}
static bool get_index(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,int32_t*out,uint64_t *visit)
{
    MarvelOriginalAnimatedObjectCall c={0};
    if(!CALL(o,most_significant_bit_visit,a,&c) || c.object!=a->object || !c.source_visit ||
       c.source_visit==a->source_visit || !marvel_original_button_display_find_most_significant_bit(o,&c,flags,out))return false;
    *visit=c.source_visit;return true;
}
static bool set_ref(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned method,MarvelOriginalButtonDisplayArrayField f,int32_t flags,MarvelOriginalAnimatorRef value)
{
    MarvelOriginalAnimatorRef arr=0;int32_t i=0;uint64_t v=0;
    return own(o,a,method) && CALL(o,array_field,a,f,&arr) &&
        get_index(o,a,flags,&i,&v) && arr &&
        CALL(o,store_ref_cell,a,f,arr,i,value) &&
        CALL(o,store_layout_dirty,a,true);
}
bool marvel_original_button_display_set_loc_id(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,MarvelOriginalAnimatorRef value)
{return set_ref(o,a,14625,MARVEL_BUTTON_DISPLAY_BUTTON_LOC_ID,flags,value);}
bool marvel_original_button_display_set_override_text(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,MarvelOriginalAnimatorRef value)
{return set_ref(o,a,14626,MARVEL_BUTTON_DISPLAY_OVERRIDE_TEXT,flags,value);}
bool marvel_original_button_display_set_icon(const MarvelOriginalButtonDisplayIdMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,MarvelOriginalAnimationIDRef name)
{
    MarvelOriginalAnimatorRef arr=0;MarvelOriginalAnimationIDRef id=0;
    int32_t i=0;uint64_t bit_visit=0;MarvelOriginalAnimationIDCall q={0};
    return own(o,a,14627) && CALL(o,array_field,a,MARVEL_BUTTON_DISPLAY_ICON_ID,&arr) &&
        get_index(o,a,flags,&i,&bit_visit) && arr &&
        CALL(o,read_icon_cell,a,arr,i,&id) && id && id!=a->object && id!=arr &&
        CALL(o,icon_id_setter_visit,a,id,&q) && q.id==id && q.source_visit &&
        q.source_visit!=a->source_visit && q.source_visit!=bit_visit &&
        marvel_original_animation_id_set_id(o->animation,&q,name) &&
        CALL(o,store_layout_dirty,a,true);
}
#undef CALL
