#include "marvel_original_button_display_secondary_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalButtonDisplaySecondaryMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned method)
{return o && o->common && a && a->object && a->source_visit && CALL(o->common,owns_method,a,method);}
static bool get_index(const MarvelOriginalButtonDisplaySecondaryMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,uint64_t previous,int32_t*out,uint64_t*visit)
{
    MarvelOriginalAnimatedObjectCall q={0};
    if (!CALL(o->common,most_significant_bit_visit,a,&q) || q.object!=a->object || !q.source_visit ||
        q.source_visit==a->source_visit || q.source_visit==previous ||
        !marvel_original_button_display_find_most_significant_bit(o->common,&q,flags,out))return false;
    *visit=q.source_visit;return true;
}
bool marvel_original_button_display_set_secondary_loc_ids(const MarvelOriginalButtonDisplaySecondaryMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,MarvelOriginalAnimatorRef enumerable)
{
    MarvelOriginalAnimatorRef array=0;MarvelOriginalAnimatedObjectCall list={0};int32_t i=0;uint64_t visit=0;
    return own(o,a,14628) &&
        CALL(o->common,array_field,a,MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_IDS,&array) &&
        get_index(o,a,flags,0,&i,&visit) &&
        /* Original evaluates the new List<T> constructor before stelem
         * even if array is null or index invalid. Genuine ctor only. */
        CALL(o,new_secondary_loc_list,a,enumerable,&list) && list.object && list.source_visit &&
        list.object!=a->object && list.object!=array && list.object!=enumerable &&
        list.source_visit!=a->source_visit && list.source_visit!=visit &&
        CALL(o,owns_completed_list_ctor,a,enumerable,&list) && array &&
        CALL(o,store_list_cell,a,array,i,list.object) &&
        CALL(o->common,store_layout_dirty,a,true);
}
bool marvel_original_button_display_set_secondary_loc_id_index(const MarvelOriginalButtonDisplaySecondaryMetadataOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t flags,int32_t index,MarvelOriginalRepresentativeRef color)
{
    MarvelOriginalAnimatorRef array=0;int32_t i=0;uint64_t one=0,two=0;
    if (!own(o,a,14629) ||
        !CALL(o->common,array_field,a,MARVEL_BUTTON_DISPLAY_SECONDARY_LOC_INDICES,&array) ||
        !get_index(o,a,flags,0,&i,&one) || !array ||
        !CALL(o,store_index_cell,a,array,i,index))return false;
    /* Original independent second array read and fresh same original
     * bit method. Do not cache first index or write dirty before color. */
    array=0;
    return CALL(o->common,array_field,a,MARVEL_BUTTON_DISPLAY_SECONDARY_COLOR,&array) &&
        get_index(o,a,flags,one,&i,&two) && array &&
        marvel_original_representative_valid(color) &&
        CALL(o,store_nullable_color_cell,a,array,i,color) &&
        CALL(o->common,store_layout_dirty,a,true);
}
#undef CALL
