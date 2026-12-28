#ifndef MARVEL_ORIGINAL_SCENE_OBJECT_LOOKUP_H
#define MARVEL_ORIGINAL_SCENE_OBJECT_LOOKUP_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalSceneObjectLookupOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual CLR String.op_Equality: ordinal value, genuine nullable
     * refs. Not ASCII, case folding, GUID or string reference equality. */
    bool (*string_equal)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneObjectLookupOps;
#define MOL_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
static inline bool marvel_original_scene_object_lookup_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectLookupOps *o)
{return o&&o->owns_scene&&marvel_original_representative_valid(scene)&&o->owns_scene(o->ctx,scene);}
/* #13222 first actual equal Name in source list order. This method
 * uses indexed Count/Item reads, not #13224 monitored GUID search. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_data_by_name(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectLookupOps *o,
    MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_scene_object_lookup_owned(scene,o)||!marvel_original_representative_nullable(name))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int32_t i=0;;++i){
        int32_t count;bool match;
        MarvelOriginalRepresentativeRef list={0},data={0},actor={0},actual_name={0};
        if(!MOL_CALL(get_objects,scene,&list)||!marvel_original_representative_valid(list)||
           !MOL_CALL(get_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count){*out=(MarvelOriginalRepresentativeRef){0};return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
        if(!MOL_CALL(get_objects,scene,&list)||!marvel_original_representative_valid(list)||
           !MOL_CALL(get_item,list,i,&data)||!marvel_original_representative_valid(data)||
           !MOL_CALL(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
           !MOL_CALL(get_name,actor,&actual_name)||!marvel_original_representative_nullable(actual_name)||
           !MOL_CALL(string_equal,actual_name,name,&match))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(match){*out=data;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    }
}
/* #13223 calls shared original #13222, then a fresh source actor
 * read on the returned Data; no cached actor from Name match. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_object_by_name(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectLookupOps *o,
    MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    if(!out)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef data={0},actor={0};
    MarvelOriginalRepresentativeResult status=marvel_original_scene_get_data_by_name(scene,o,name,&data);
    if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return status;
    if(data.object&&(!MOL_CALL(get_game_object,data,&actor)||!marvel_original_representative_nullable(actor)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=actor;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13225 GetGameObject(actual object): original managed reference
 * identity (object + qualified lifetime), not Equals or Guid.
 * The returned actor is the second actual getter result. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_find_object(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectLookupOps *o,
    MarvelOriginalRepresentativeRef target,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_scene_object_lookup_owned(scene,o)||!marvel_original_representative_nullable(target))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},e={0},match={0};
    if(!MOL_CALL(get_objects,scene,&list)||!marvel_original_representative_valid(list)||
       !MOL_CALL(get_enumerator,list,&e)||!marvel_original_representative_valid(e))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more;MarvelOriginalRepresentativeRef data={0},actor={0};
        if(!MOL_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MOL_CALL(get_current,e,&data)||!marvel_original_representative_valid(data)||
           !MOL_CALL(get_game_object,data,&actor)||!marvel_original_representative_nullable(actor))break;
        if(actor.object==target.object&&actor.lifetime==target.lifetime){
            if(!MOL_CALL(get_game_object,data,&match)||!marvel_original_representative_nullable(match))break;
            complete=true;break;
        }
    }
    if(!o->owns_scene(o->ctx,scene)||!MOL_CALL(dispose,e)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOL_CALL
#endif
