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
typedef enum MarvelOriginalCollectionStringSetTarget {
    MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE,
    MARVEL_ORIGINAL_COLLECTION_STRING_SET_GROUP_ID
} MarvelOriginalCollectionStringSetTarget;
typedef struct MarvelOriginalCollectionStringOps {
    MarvelOriginalGroupIdSetOps setter;
    bool (*owns_string_raise)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_property_literal)(void *,MarvelOriginalCollectionProperty,MarvelOriginalRepresentativeRef *);
    bool (*source_string_equal)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*virtual_get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_empty_string_literal)(void *,MarvelOriginalCollectionValue *);
    bool (*resolve_virtual_set_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionStringSetTarget *);
} MarvelOriginalCollectionStringOps;
static inline bool marvel_original_collection_string_owned(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionStringOps *o)
{
    return o&&o->owns_string_raise&&marvel_original_collection_id_set_owned(id,&o->setter.collection)&&o->owns_string_raise(o->setter.collection.ctx,id);
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_on_property_changed(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdSetOps *o,MarvelOriginalRepresentativeRef property)
{
    return marvel_original_collection_id_set_owned(id,o)&&marvel_original_representative_nullable(property)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_raise_property_changed_base(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdSetOps *o,MarvelOriginalRepresentativeRef property)
{
    return marvel_original_collection_id_on_property_changed(id,o,property);
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_string_set_id_virtual(MarvelOriginalRepresentativeRef,const MarvelOriginalCollectionStringOps *,MarvelOriginalCollectionValue);
static inline MarvelOriginalRepresentativeResult marvel_original_collection_string_raise_property_changed(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionStringOps *o,MarvelOriginalRepresentativeRef property)
{
    if(!marvel_original_collection_string_owned(id,o)||!marvel_original_representative_nullable(property))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    void *ctx=o->setter.collection.ctx;MarvelOriginalRepresentativeRef id_literal={0};bool equal;
    if(!o->get_property_literal||!o->get_property_literal(ctx,MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID,&id_literal)||!marvel_original_collection_string_owned(id,o)||!marvel_original_representative_valid(id_literal)||!o->source_string_equal||!o->source_string_equal(ctx,property,id_literal,&equal)||!marvel_original_collection_string_owned(id,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(equal){
        MarvelOriginalRepresentativeRef value={0};
        if(!o->virtual_get_id||!o->virtual_get_id(ctx,id,&value)||!marvel_original_collection_string_owned(id,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!value.object){
            MarvelOriginalCollectionValue literal={0};
            if(!o->get_empty_string_literal||!o->get_empty_string_literal(ctx,&literal)||!marvel_original_collection_string_owned(id,o)||!marvel_original_representative_valid(literal.token)||marvel_original_collection_string_set_id_virtual(id,o,literal)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_collection_string_owned(id,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    return marvel_original_collection_id_raise_property_changed_base(id,&o->setter.collection,property)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalCollectionStringDispatch {const MarvelOriginalCollectionStringOps *ops;MarvelOriginalRepresentativeRef id;} MarvelOriginalCollectionStringDispatch;
static inline bool marvel_original_collection_string_dispatch_owns(void *v,MarvelOriginalRepresentativeRef id)
{
    const MarvelOriginalCollectionStringDispatch *d=v;
    return id.object==d->id.object&&id.lifetime==d->id.lifetime&&marvel_original_collection_string_owned(id,d->ops);
}
static inline bool marvel_original_collection_string_dispatch_owns_group(void *v,MarvelOriginalRepresentativeRef id)
{
    const MarvelOriginalCollectionStringDispatch *d=v;
    return marvel_original_collection_string_dispatch_owns(v,id)&&d->ops->setter.owns_group_id&&d->ops->setter.owns_group_id(d->ops->setter.collection.ctx,id);
}
static inline bool marvel_original_collection_string_dispatch_write(void *v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue value)
{
    const MarvelOriginalCollectionStringDispatch *d=v;const MarvelOriginalCollectionIdSetOps *o=&d->ops->setter.collection;
    return marvel_original_collection_string_dispatch_owns(v,id)&&o->write_id_value&&o->write_id_value(o->ctx,id,value)&&marvel_original_collection_string_dispatch_owns(v,id);
}
static inline bool marvel_original_collection_string_dispatch_cache(void *v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef group)
{
    const MarvelOriginalCollectionStringDispatch *d=v;const MarvelOriginalGroupIdSetOps *o=&d->ops->setter;
    return marvel_original_collection_string_dispatch_owns_group(v,id)&&o->write_cached_group&&o->write_cached_group(o->collection.ctx,id,group)&&marvel_original_collection_string_dispatch_owns_group(v,id);
}
static inline bool marvel_original_collection_string_dispatch_raise(void *v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionProperty property)
{
    const MarvelOriginalCollectionStringDispatch *d=v;const MarvelOriginalCollectionStringOps *o=d->ops;MarvelOriginalRepresentativeRef literal={0};
    return marvel_original_collection_string_dispatch_owns(v,id)&&o->get_property_literal&&o->get_property_literal(o->setter.collection.ctx,property,&literal)&&marvel_original_collection_string_dispatch_owns(v,id)&&marvel_original_representative_valid(literal)&&marvel_original_collection_string_raise_property_changed(id,o,literal)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_collection_string_dispatch_owns(v,id);
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_string_set_id_virtual(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionStringOps *o,MarvelOriginalCollectionValue value)
{
    if(!marvel_original_collection_string_owned(id,o)||!marvel_original_representative_valid(value.token))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCollectionStringSetTarget target;
    if(!o->resolve_virtual_set_target||!o->resolve_virtual_set_target(o->setter.collection.ctx,id,&target)||!marvel_original_collection_string_owned(id,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalCollectionStringDispatch d={o,id};
    MarvelOriginalGroupIdSetOps s={.collection={.ctx=&d,.owns_collection_id=marvel_original_collection_string_dispatch_owns,.write_id_value=marvel_original_collection_string_dispatch_write,.virtual_raise_property_changed=marvel_original_collection_string_dispatch_raise},.owns_group_id=marvel_original_collection_string_dispatch_owns_group,.write_cached_group=marvel_original_collection_string_dispatch_cache};
    if(target==MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE)return marvel_original_collection_id_set_id(id,&s.collection,value);
    if(target==MARVEL_ORIGINAL_COLLECTION_STRING_SET_GROUP_ID)return marvel_original_group_id_set_id(id,&s,value);
    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_get_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdEmptyOps *o,MarvelOriginalCollectionValue *out)
{
    if(!o||!out||!o->owns_collection_id||!marvel_original_representative_valid(id)||!o->owns_collection_id(o->ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCollectionValue value={0};
    if(!o->read_id_value||!o->read_id_value(o->ctx,id,&value)||!o->owns_collection_id(o->ctx,id)||!marvel_original_representative_valid(value.token))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=value;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_guid_indexed_get_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdEmptyOps *o,MarvelOriginalCollectionValue *out)
{return marvel_original_collection_id_get_id(id,o,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_string_indexed_get_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdEmptyOps *o,MarvelOriginalCollectionValue *out)
{return marvel_original_collection_id_get_id(id,o,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_group_id_get_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdEmptyOps *o,MarvelOriginalCollectionValue *out)
{return marvel_original_collection_id_get_id(id,o,out);}
typedef struct MarvelOriginalCollectionIdStringifyOps {
    void *ctx;
    bool (*owns_collection_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*virtual_get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue *);
    bool (*store_typed_local)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,MarvelOriginalCollectionAddress *);
    bool (*source_constrained_to_string)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionAddress,MarvelOriginalRepresentativeRef *);
} MarvelOriginalCollectionIdStringifyOps;
static inline MarvelOriginalRepresentativeResult marvel_original_collection_id_to_string(MarvelOriginalRepresentativeRef id,const MarvelOriginalCollectionIdStringifyOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!o||!out||!o->owns_collection_id||!marvel_original_representative_valid(id)||!o->owns_collection_id(o->ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCollectionValue value={0};MarvelOriginalCollectionAddress local={0};MarvelOriginalRepresentativeRef result={0};
    if(!o->virtual_get_id||!o->virtual_get_id(o->ctx,id,&value)||!o->owns_collection_id(o->ctx,id)||!marvel_original_representative_valid(value.token)||!o->store_typed_local||!o->store_typed_local(o->ctx,id,value,&local)||!o->owns_collection_id(o->ctx,id)||!marvel_original_representative_valid(local.token)||!o->source_constrained_to_string||!o->source_constrained_to_string(o->ctx,id,local,&result)||!o->owns_collection_id(o->ctx,id)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif
