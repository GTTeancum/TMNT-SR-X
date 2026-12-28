#ifndef MARVEL_ORIGINAL_SCENE_TYPE_CACHE_H
#define MARVEL_ORIGINAL_SCENE_TYPE_CACHE_H
#include "marvel_original_scene_cache_reset.h"
typedef struct MarvelOriginalSceneTypeCacheOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneCacheRef *);
    /* Actual generic method type token -> original Type identity. */
    bool (*type_from_handle)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*contains_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    /* Original #13258 construction: new actual Objects List, store
     * retained field, base Object ctor. Provider owns that lifecycle. */
    bool (*new_cache)(void *,MarvelOriginalRepresentativeRef *);
    bool (*add_cache)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_cache)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_updated)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_scene_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual isinst T on the original actor, not exact Type equality,
     * a class-name comparison, a role, or an authored tag. */
    bool (*is_instance_of_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_cache_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*add_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*set_updated)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalSceneTypeCacheOps;
static inline bool marvel_original_scene_type_cache_owned(const MarvelOriginalSceneCacheRef *r,const MarvelOriginalSceneTypeCacheOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->dictionary)&&o->owns(o->ctx,r);}
#define MTC_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_scene_type_cache_owned(r,o))
/* #13226 GetGameObjectsOfType<T>, same dictionary as R168 ResetCache.
 * Returns the actual retained Objects list, never a copied result. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_objects_of_type(
    const MarvelOriginalSceneCacheRef *r,const MarvelOriginalSceneTypeCacheOps *o,
    MarvelOriginalRepresentativeRef type_handle,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_scene_type_cache_owned(r,o)||!marvel_original_representative_valid(type_handle))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef type={0},cache={0},list={0};
    bool contains,updated;
    if(!MTC_CALL(type_from_handle,type_handle,&type)||!marvel_original_representative_valid(type)||
       !MTC_CALL(contains_type,r->dictionary,type,&contains))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!contains){
        if(!MTC_CALL(new_cache,&cache)||!marvel_original_representative_valid(cache)||
           !MTC_CALL(add_cache,r->dictionary,type,cache))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    /* Original always reads dictionary Item again, even after Add. */
    cache=(MarvelOriginalRepresentativeRef){0};
    if(!MTC_CALL(get_cache,r->dictionary,type,&cache)||!marvel_original_representative_valid(cache)||
       !MTC_CALL(get_updated,cache,&updated))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!updated){
        for(int32_t index=0;;++index){
            int32_t count;bool matches;
            MarvelOriginalRepresentativeRef objects={0},data={0},actor={0};
            if(!MTC_CALL(get_scene_objects,r->scene,&objects)||!marvel_original_representative_valid(objects)||
               !MTC_CALL(get_count,objects,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(index>=count)break;
            if(!MTC_CALL(get_scene_objects,r->scene,&objects)||!marvel_original_representative_valid(objects)||
               !MTC_CALL(get_item,objects,index,&data)||!marvel_original_representative_valid(data)||
               !MTC_CALL(get_game_object,data,&actor)||!marvel_original_representative_nullable(actor)||
               !MTC_CALL(is_instance_of_type,actor,type,&matches)||(!actor.object&&matches))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(matches){
                /* Original appends the original actor, not cast wrapper.
                 * No Clear here: ResetCache owns explicit clearing. */
                if(!MTC_CALL(get_cache_objects,cache,&list)||!marvel_original_representative_valid(list)||
                   !MTC_CALL(add_object,list,actor))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            }
        }
        if(!MTC_CALL(set_updated,cache,true))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!MTC_CALL(get_cache_objects,cache,&list)||!marvel_original_representative_valid(list))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=list;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MTC_CALL
#endif
