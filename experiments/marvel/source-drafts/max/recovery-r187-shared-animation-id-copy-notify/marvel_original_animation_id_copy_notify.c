#include "marvel_original_animation_id_copy_notify.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c,unsigned m)
{return o && c && c->id && c->source_visit && CALL(o,owns_body,c,m);}
bool marvel_original_collection_id_string_trigger_update_list_event(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c)
{
    MarvelOriginalAnimationIDRef delegate=0;
    return own(o,c,9159) && CALL(o,updated_list,c,&delegate) &&
        (!delegate || CALL(o,invoke_updated_list,c,delegate,c->id,0));
}
bool marvel_original_animation_collection_id_copy_sources(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef source,MarvelOriginalAnimationIDRef data)
{
    if (!own(o,c,16787) || !o->id) return false;
    const MarvelOriginalAnimationIDOps *id=o->id;
    MarvelOriginalAnimationIDRef old=0,cur=0;
    if (!CALL(id,source,c,&old) ||
        (old && (!CALL(id,source,c,&old) || !old || !CALL(id,remove_data_changed,c,old))) ||
        !CALL(id,store_source,c,source) || !CALL(id,source,c,&cur)) return false;
    if (cur && (!CALL(id,source,c,&cur) || !cur || !CALL(id,add_data_changed,c,cur))) return false;
    /* Unlike #16780 SetSource: no property notification and no deriving
     * data from Animator. Store supplied actual data then virtual cache. */
    return CALL(id,store_source_data,c,data) && marvel_original_animation_id_invalidate_cache(id,c);
}
bool marvel_original_animation_collection_id_clone(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef *out)
{
    if (!out) return false;
    *out=0;
    if (!own(o,c,16792) || !o->id) return false;
    MarvelOriginalAnimationIDCall clone={0};
    MarvelOriginalAnimationIDRef source=0,data=0;
    /* Actual original MemberwiseClone and typed cast delegated; only
     * after actual clone CopySources completes return source clone ref. */
    return CALL(o,memberwise_clone,c,&clone) && clone.id && clone.id!=c->id && clone.source_visit &&
        CALL(o->id,source,c,&source) && CALL(o->id,source_data,c,&data) &&
        marvel_original_animation_collection_id_copy_sources(o,&clone,source,data) &&
        ((*out=clone.id),true);
}
bool marvel_original_animation_collection_id_equals(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c,MarvelOriginalAnimationIDRef other,bool *out)
{
    if (!out) return false;
    *out=false;
    if (!own(o,c,16790) || !o->id) return false;
    MarvelOriginalAnimationIDCall typed={0};
    if (!CALL(o,as_base_animation_id,c,other,&typed)) return false;
    if (!typed.id) return true;
    if (typed.id!=other || !typed.source_visit) return false;
    MarvelOriginalAnimationIDRef left=0,right=0;
    return CALL(o->id,get_id,c,&left) && CALL(o->id,get_id,&typed,&right) &&
        CALL(o,string_equals_comparison,c,left,right,3,out);
}
bool marvel_original_animation_collection_id_hash_code(const MarvelOriginalAnimationIDCopyNotifyOps *o,const MarvelOriginalAnimationIDCall *c,int32_t *out)
{
    if (!out) return false;
    *out=0;
    if (!own(o,c,16791) || !o->id) return false;
    MarvelOriginalAnimationIDRef value=0,cmp=0;
    if (!CALL(o->id,get_id,c,&value)) return false;
    if (!value) return true;
    return CALL(o,ordinal_ignore_case_comparer,c,&cmp) && cmp && CALL(o->id,get_id,c,&value) &&
        CALL(o,comparer_hash_code,c,cmp,value,out);
}
#undef CALL
