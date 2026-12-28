#ifndef MARVEL_ORIGINAL_CONTEXT_NETWORK_ID_COMPOSITION_H
#define MARVEL_ORIGINAL_CONTEXT_NETWORK_ID_COMPOSITION_H
#include "marvel_original_scene_constructor_composition.h"
#include "marvel_original_collection_id.h"
typedef struct MarvelOriginalContextNetworkIdOps {
    void *ctx;
    bool (*owns_context_constructor)(void *,const MarvelOriginalContextConstructorRef*);
    /* Source newobj allocation of the actual still-unconstructed typed
     * receiver for #19955 IL0001, without running #10905 twice. */
    bool (*allocate_network_channel_id)(void *,const MarvelOriginalContextConstructorRef*,MarvelOriginalRepresentativeRef*);
    bool (*write_channel_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_channel_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*get_actual_object_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*get_type_member_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    /* Actual String typed value wrapper corresponding to the already
     * returned MemberInfo.Name reference (including genuine null if any).
     * This is a source value bridge, not another GetType/Name or synthesis. */
    bool (*source_string_value)(void *,const MarvelOriginalContextConstructorRef*,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue*);
    bool (*owns_string_value)(void *,const MarvelOriginalContextConstructorRef*,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue);
    const MarvelOriginalCollectionStringOps *collection;
} MarvelOriginalContextNetworkIdOps;
typedef struct MarvelOriginalContextNetworkIdBridge {
    const MarvelOriginalContextConstructorRef *actual;
    const MarvelOriginalContextNetworkIdOps *ops;
} MarvelOriginalContextNetworkIdBridge;
static inline bool mcnid_current(const MarvelOriginalContextNetworkIdBridge*b)
{
    return b&&b->actual&&b->ops&&b->ops->owns_context_constructor&&
        marvel_original_representative_valid(b->actual->context)&&
        marvel_original_representative_valid(b->actual->actual_constructor_occurrence)&&
        b->ops->owns_context_constructor(b->ops->ctx,b->actual)&&b->ops->collection&&
        b->ops->collection->setter.collection.ctx==b->ops->ctx&&b->ops->collection->indexed_getter&&
        b->ops->collection->indexed_getter->ctx==b->ops->ctx;
}
static inline bool mcnid_owns(void*v,const MarvelOriginalContextConstructorRef*r)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return mcnid_current(b)&&r&&mscc_same(r->context,b->actual->context)&&
        mscc_same(r->actual_constructor_occurrence,b->actual->actual_constructor_occurrence);
}
static inline bool mcnid_new(void*v,MarvelOriginalRepresentativeRef*out)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    if(!out||!mcnid_current(b)||!b->ops->allocate_network_channel_id||
       !b->ops->allocate_network_channel_id(b->ops->ctx,b->actual,out)||!mcnid_current(b)||
       !marvel_original_representative_valid(*out)||!marvel_original_collection_string_network_owned(*out,b->ops->collection))
        return false;
    return marvel_original_network_channel_id_ctor(*out,b->ops->collection,false,(MarvelOriginalCollectionValue){0})==
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mcnid_current(b)&&marvel_original_collection_string_network_owned(*out,b->ops->collection);
}
static inline bool mcnid_write(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef id)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return mcnid_current(b)&&mscc_same(r,b->actual->context)&&
       marvel_original_collection_string_network_owned(id,b->ops->collection)&&b->ops->write_channel_id_field&&
       b->ops->write_channel_id_field(b->ops->ctx,r,id)&&mcnid_current(b);
}
static inline bool mcnid_base(void*v,MarvelOriginalRepresentativeRef r)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return mcnid_current(b)&&mscc_same(r,b->actual->context)&&b->ops->base_object_ctor&&b->ops->base_object_ctor(b->ops->ctx,r)&&mcnid_current(b);
}
static inline bool mcnid_read(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return out&&mcnid_current(b)&&mscc_same(r,b->actual->context)&&b->ops->read_channel_id_field&&
       b->ops->read_channel_id_field(b->ops->ctx,r,out)&&mcnid_current(b)&&marvel_original_representative_valid(*out)&&
       marvel_original_collection_string_network_owned(*out,b->ops->collection);
}
static inline bool mcnid_type(void*v,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return mcnid_current(b)&&mscc_same(r,b->actual->context)&&b->ops->get_actual_object_type&&
       b->ops->get_actual_object_type(b->ops->ctx,r,out)&&mcnid_current(b);
}
static inline bool mcnid_name(void*v,MarvelOriginalRepresentativeRef type,MarvelOriginalRepresentativeRef*out)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;
    return mcnid_current(b)&&b->ops->get_type_member_name&&b->ops->get_type_member_name(b->ops->ctx,type,out)&&mcnid_current(b);
}
static inline bool mcnid_set(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef name)
{
    const MarvelOriginalContextNetworkIdBridge*b=v;MarvelOriginalCollectionValue value={0};
    if(!mcnid_current(b)||!marvel_original_collection_string_network_owned(id,b->ops->collection)||
       !marvel_original_representative_nullable(name)||!b->ops->source_string_value||!b->ops->owns_string_value||
       !b->ops->source_string_value(b->ops->ctx,b->actual,name,&value)||!mcnid_current(b)||
       !marvel_original_representative_valid(value.token)||!b->ops->owns_string_value(b->ops->ctx,b->actual,name,value))
        return false;
    return marvel_original_collection_string_set_id_virtual(id,b->ops->collection,value)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
       mcnid_current(b)&&marvel_original_collection_string_network_owned(id,b->ops->collection);
}
/* Reuse R206 full #19955 source order with direct new common canonical
 * #10905 and #10908 method owners, not a duplicate Context implementation.
 * Fresh field receiver may differ after Object ctor; the common typed
 * provider must qualify that receiver, not silently use initial newobj. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_construct_with_shared_network_id(const MarvelOriginalContextConstructorRef*r,const MarvelOriginalContextNetworkIdOps*o)
{
    MarvelOriginalContextNetworkIdBridge b={r,o};
    if(!mcnid_current(&b))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalContextConstructorOps p={&b,mcnid_owns,mcnid_new,mcnid_write,mcnid_base,mcnid_read,mcnid_type,mcnid_name,mcnid_set};
    return marvel_original_context_construct(r,&p);
}
#endif
