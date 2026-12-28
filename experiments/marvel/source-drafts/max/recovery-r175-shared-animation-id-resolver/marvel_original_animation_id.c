#include "marvel_original_animation_id.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,unsigned m)
{return o && c && c->id && c->source_visit && CALL(o,owns_body,c,m);}
static bool base_invalidate(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c)
{return own(o,c,16786) && CALL0(o,trigger_update_list_event,c);}
bool marvel_original_animation_id_invalidate_cache(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c)
{
    unsigned method;
    if (!o || !c || !c->id || !c->source_visit || !CALL(o,resolve_invalidate_cache,c,&method)) return false;
    if (method==16786) return base_invalidate(o,c);
    if (method==17052) return own(o,c,method) && base_invalidate(o,c) && CALL(o,store_anim_index,c,-1);
    if (method==16800) return own(o,c,method) && base_invalidate(o,c) && CALL(o,store_texture_id,c,-1);
    return false;
}
bool marvel_original_animation_id_source_data_changed(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c)
{return own(o,c,16781) && marvel_original_animation_id_invalidate_cache(o,c);}
static bool remove_existing(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c)
{
    MarvelOriginalAnimationIDRef old=0;
    return CALL(o,source,c,&old) && (!old ||
        (CALL(o,source,c,&old) && old && CALL(o,remove_data_changed,c,old)));
}
bool marvel_original_animation_id_set_source(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef new_source)
{
    if (!own(o,c,16780) || !remove_existing(o,c) || !CALL(o,store_source,c,new_source) ||
        !CALL(o,raise_property_changed,c,MARVEL_ANIMATION_ID_SOURCE)) return false;
    MarvelOriginalAnimationIDRef current=0,data=0;
    if (!CALL(o,source,c,&current)) return false;
    if (current && (!CALL(o,source,c,&current) || !current || !CALL(o,add_data_changed,c,current))) return false;
    /* Original data getter uses parameter, not subsequent source field. */
    if (new_source && !CALL(o,animation_data,c,new_source,&data)) return false;
    return CALL(o,store_source_data,c,data) && marvel_original_animation_id_invalidate_cache(o,c);
}
bool marvel_original_animation_id_set_source_data(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef data)
{
    return own(o,c,16783) && CALL(o,store_source_data,c,data) &&
        CALL(o,raise_property_changed,c,MARVEL_ANIMATION_ID_SOURCE_DATA) &&
        remove_existing(o,c) && CALL(o,store_source,c,0) &&
        marvel_original_animation_id_invalidate_cache(o,c);
}
bool marvel_original_animation_id_set_id(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef id)
{
    return own(o,c,16785) && marvel_original_animation_id_invalidate_cache(o,c) &&
        CALL(o,base_set_id,c,id) && CALL(o,raise_property_changed,c,MARVEL_ANIMATION_ID_ID);
}
bool marvel_original_animation_id_get_root_animation_data(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalAnimationIDRef source=0;
    if (!own(o,c,16788) || !CALL(o,source,c,&source)) return false;
    if (source) return CALL(o,source,c,&source) && source && CALL(o,animation_data,c,source,out);
    if (!CALL(o,source_data,c,&source)) return false;
    return !source || CALL(o,source_data,c,out);
}
bool marvel_original_animation_id_try_get_anim_id(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,int32_t *out,bool *found)
{
    if (!out || !found) return false;
    *out=-1;*found=false;
    bool yes;
    int32_t index;
    if (!own(o,c,17053) || !CALL(o,is_empty,c,&yes)) return false;
    if (yes) return true;
    if (!CALL(o,anim_index,c,&index)) return false;
    if (index!=-1) {
        if (!CALL(o,anim_index,c,&index)) return false;
        *out=index;*found=true;
        return true;
    }
    MarvelOriginalAnimationIDRef data=0,dict=0,id=0;
    if (!marvel_original_animation_id_get_root_animation_data(o,c,&data)) return false;
    if (data) {
        if (!CALL(o,indexes_by_name,c,data,&dict) || !dict || !CALL(o,get_id,c,&id) ||
            !CALL(o,try_get_index_into_cache,c,dict,id,&yes)) return false;
        if (yes) {
            if (!CALL(o,anim_index,c,&index)) return false;
            *out=index;*found=true;
            return true;
        }
    }
    return CALL(o,store_anim_index,c,-1);
}
bool marvel_original_animation_id_get_anim_id(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,int32_t *out)
{
    if (!out) return false;
    *out=-1;
    bool found;
    return own(o,c,17054) && marvel_original_animation_id_try_get_anim_id(o,c,out,&found);
}
bool marvel_original_animation_id_is_valid(const MarvelOriginalAnimationIDOps *o,const MarvelOriginalAnimationIDCall *c,bool *out)
{
    if (!out) return false;
    *out=false;
    bool empty;
    int32_t index;
    if (!own(o,c,17051) || !CALL(o,is_empty,c,&empty)) return false;
    return empty || marvel_original_animation_id_try_get_anim_id(o,c,&index,out);
}
#undef CALL
#undef CALL0
