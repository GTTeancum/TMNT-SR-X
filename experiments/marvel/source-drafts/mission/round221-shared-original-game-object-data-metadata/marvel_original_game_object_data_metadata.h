#ifndef MARVEL_ORIGINAL_GAME_OBJECT_DATA_METADATA_H
#define MARVEL_ORIGINAL_GAME_OBJECT_DATA_METADATA_H
#include "marvel_original_layer_object_insertion.h"
typedef struct MarvelOriginalGameObjectDataMetadataOps {
    void *ctx;
    bool (*owns_data)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*mark_for_remove)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*pool_object)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*active)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*keep_from_pool_removal)(void *,MarvelOriginalRepresentativeRef,bool*);
} MarvelOriginalGameObjectDataMetadataOps;
static inline bool mgodm_owned(MarvelOriginalRepresentativeRef data,const MarvelOriginalGameObjectDataMetadataOps*o)
{return o&&o->owns_data&&marvel_original_representative_valid(data)&&o->owns_data(o->ctx,data);}
#define MGODM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mgodm_owned(data,o))
/* #16389 ShouldBeRemoved logical predicate only. Actual fresh actor
 * getter before each distinct virtual property. No removal, Unspawn,
 * mutation or fabricated pooled actor. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_data_should_remove(MarvelOriginalRepresentativeRef data,const MarvelOriginalGameObjectDataMetadataOps*o,bool*out)
{
    if(!out||!mgodm_owned(data,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef actor={0};bool b;
    if(!MGODM(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||!MGODM(mark_for_remove,actor,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(b){*out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MGODM(pool_object,data,&b))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!b){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MGODM(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||!MGODM(active,actor,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(b){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MGODM(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||!MGODM(keep_from_pool_removal,actor,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=!b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGODM
typedef struct MarvelOriginalGameObjectLayerMembershipOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*object_names_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*names_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
    bool (*objects_to_tick_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*objects_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
} MarvelOriginalGameObjectLayerMembershipOps;
static inline bool mgolm_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerMembershipOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(layer)&&o->owns_layer(o->ctx,layer);}
#define MGOLM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mgolm_owned(layer,o))
/* #16440 actual retained HashSet<String>.Contains(name). The original
 * other input parameter is unused, not a source-list scan. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_is_name_in_use(MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerMembershipOps*o,MarvelOriginalRepresentativeRef name,bool*out)
{
    if(!out||!mgolm_owned(layer,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef names={0};bool b;
    if(!MGOLM(object_names_field,layer,&names)||!marvel_original_representative_valid(names)||!MGOLM(names_contains,names,name,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #16444 actual retained List<GameObject2d>.Contains(actor). No tick or
 * source identity comparison substituted for actual collection semantics. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_is_in_objects_to_tick(MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerMembershipOps*o,MarvelOriginalRepresentativeRef actor,bool*out)
{
    if(!out||!mgolm_owned(layer,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef objects={0};bool b;
    if(!MGOLM(objects_to_tick_field,layer,&objects)||!marvel_original_representative_valid(objects)||!MGOLM(objects_contains,objects,actor,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGOLM
#endif
