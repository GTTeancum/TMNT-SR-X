#ifndef MARVEL_ORIGINAL_COLLECTION_ID_H
#define MARVEL_ORIGINAL_COLLECTION_ID_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalCollectionValue {MarvelOriginalRepresentativeRef token;} MarvelOriginalCollectionValue;
typedef struct MarvelOriginalCollectionAddress {MarvelOriginalRepresentativeRef token;} MarvelOriginalCollectionAddress;
typedef struct MarvelOriginalCollectionIdEmptyOps {
    void *ctx;
    bool (*owns_collection_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_id_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue *);
    bool (*source_box)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,MarvelOriginalRepresentativeRef *);
    bool (*get_id_address)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress *);
    bool (*init_default_local)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress *);
    bool (*read_address_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress,MarvelOriginalCollectionValue *);
    bool (*copy_value_to_local)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress,MarvelOriginalCollectionAddress);
    bool (*get_default_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue *);
    bool (*source_compare_to)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress,MarvelOriginalRepresentativeRef,int32_t *);
} MarvelOriginalCollectionIdEmptyOps;
#define MCID_CALL(op,...) (o->op&&o->op(o->ctx,id,__VA_ARGS__)&&o->owns_collection_id(o->ctx,id))
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_is_empty(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdEmptyOps *o,bool *out)
{
    if(!o||!out||!o->owns_collection_id||!marvel_original_representative_valid(id)||!o->owns_collection_id(o->ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCollectionValue value={0};MarvelOriginalRepresentativeRef boxed={0};
    if(!MCID_CALL(read_id_value,&value)||!marvel_original_representative_valid(value.token)||!MCID_CALL(source_box,value,&boxed)||!marvel_original_representative_nullable(boxed))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!boxed.object){*out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    MarvelOriginalCollectionAddress receiver={0},local={0};
    if(!MCID_CALL(get_id_address,&receiver)||!marvel_original_representative_valid(receiver.token)||!MCID_CALL(init_default_local,&local)||!marvel_original_representative_valid(local.token)||!MCID_CALL(read_address_value,local,&value)||!marvel_original_representative_valid(value.token)||!MCID_CALL(source_box,value,&boxed)||!marvel_original_representative_nullable(boxed))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!boxed.object){
        if(!MCID_CALL(copy_value_to_local,receiver,local))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        receiver=local;
    }
    int32_t compare;
    if(!MCID_CALL(get_default_value,&value)||!marvel_original_representative_valid(value.token)||!MCID_CALL(source_box,value,&boxed)||!marvel_original_representative_nullable(boxed)||!MCID_CALL(source_compare_to,receiver,boxed,&compare))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=compare==0;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCID_CALL
typedef enum MarvelOriginalCollectionProperty {
    MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID,
    MARVEL_ORIGINAL_COLLECTION_PROPERTY_IS_EMPTY
} MarvelOriginalCollectionProperty;
typedef struct MarvelOriginalCollectionIdSetOps {
    void *ctx;
    bool (*owns_collection_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_id_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
    bool (*virtual_raise_property_changed)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionProperty);
    bool (*get_default_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue *);
    bool (*virtual_set_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
} MarvelOriginalCollectionIdSetOps;
static inline bool marvel_original_collection_id_set_owned(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdSetOps *o)
{
    return o&&o->owns_collection_id&&marvel_original_representative_valid(id)&&o->owns_collection_id(o->ctx,id);
}
#define MCIS_CALL(op,...) (o->op&&o->op(o->ctx,id,__VA_ARGS__)&&o->owns_collection_id(o->ctx,id))
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_set_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdSetOps *o,MarvelOriginalCollectionValue value)
{
    if(!marvel_original_collection_id_set_owned(id,o)||!marvel_original_representative_valid(value.token))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!MCIS_CALL(write_id_value,value)||!MCIS_CALL(virtual_raise_property_changed,MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID)||!MCIS_CALL(virtual_raise_property_changed,MARVEL_ORIGINAL_COLLECTION_PROPERTY_IS_EMPTY))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_clear(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdSetOps *o)
{
    if(!marvel_original_collection_id_set_owned(id,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCollectionValue value={0};
    if(!MCIS_CALL(get_default_value,&value)||!marvel_original_representative_valid(value.token)||!MCIS_CALL(virtual_set_id,value))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCIS_CALL
typedef struct MarvelOriginalGroupIdSetOps {
    MarvelOriginalCollectionIdSetOps collection;
    bool (*owns_group_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_cached_group)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGroupIdSetOps;
static inline MarvelOriginalRepresentativeResult marvel_original_group_id_set_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalGroupIdSetOps *o,MarvelOriginalCollectionValue value)
{
    if(!o||!o->owns_group_id||!marvel_original_collection_id_set_owned(id,&o->collection)||!marvel_original_representative_valid(value.token)||!o->owns_group_id(o->collection.ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    void *ctx=o->collection.ctx;
    if(!o->write_cached_group||!o->write_cached_group(ctx,id,(MarvelOriginalRepresentativeRef){0})||!o->owns_group_id(ctx,id)||!marvel_original_collection_id_set_owned(id,&o->collection))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(marvel_original_collection_id_set_id(id,&o->collection,value)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns_group_id(ctx,id)||!o->collection.virtual_raise_property_changed||!o->collection.virtual_raise_property_changed(ctx,id,MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID)||!o->owns_group_id(ctx,id)||!marvel_original_collection_id_set_owned(id,&o->collection))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif
