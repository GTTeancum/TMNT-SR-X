#ifndef MARVEL_ORIGINAL_REGISTRY_RETAINED_LOOKUP_H
#define MARVEL_ORIGINAL_REGISTRY_RETAINED_LOOKUP_H
#include "marvel_original_scene_repopulate_groups.h"
typedef struct MarvelOriginalRegistryMetadataOps {
    void *ctx;
    bool (*owns_registry)(void *,MarvelOriginalRepresentativeRef);
    bool (*objects_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*objects_count)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    bool (*try_get_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid,bool*,MarvelOriginalRepresentativeRef*);
    bool (*actual_actor_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid*);
    bool (*try_remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid,bool*,MarvelOriginalRepresentativeRef*);
    /* Actual original generic isinst/unbox.any for the supplied
     * runtime Type parameter (not synthetic cast or fallback). */
    bool (*actual_resolve_as_cast)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
} MarvelOriginalRegistryMetadataOps;
static inline bool morm_owned(MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryMetadataOps*o)
{return o&&o->owns_registry&&marvel_original_representative_valid(registry)&&o->owns_registry(o->ctx,registry);}
#define MORM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&morm_owned(registry,o))
/* #17877 source Count on actual retained ConcurrentDictionary. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_object_count(MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryMetadataOps*o,int32_t*out)
{
    if(!out||!morm_owned(registry,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0};int32_t n;
    if(!MORM(objects_field,registry,&map)||!marvel_original_representative_valid(map)||!MORM(objects_count,map,&n)||n<0)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=n;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #17884 actual TryGetValue, miss returns null, hit exact result.
 * No scan, generated key or name/GUID substitution. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_resolve(MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryMetadataOps*o,MarvelOriginalGroupGuid id,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!morm_owned(registry,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0},actor={0};bool found;
    if(!MORM(objects_field,registry,&map)||!marvel_original_representative_valid(map)||!MORM(try_get_value,map,id,&found,&actor)||
       (found&&!marvel_original_representative_nullable(actor)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=found?actor:(MarvelOriginalRepresentativeRef){0};return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #17885 direct #17884 then original generic cast/unbox semantics.
 * Ref representation requires actual provider's nullable result. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_resolve_as(MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryMetadataOps*o,MarvelOriginalGroupGuid id,MarvelOriginalRepresentativeRef runtime_type,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!morm_owned(registry,o)||!marvel_original_representative_valid(runtime_type))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef actor={0},cast={0};
    if(marvel_original_registry_resolve(registry,o,id,&actor)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !MORM(actual_resolve_as_cast,actor,runtime_type,&cast)||!marvel_original_representative_nullable(cast)||
       (cast.object&&(cast.object!=actor.object||cast.lifetime!=actor.lifetime)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=cast;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #17883 original registry Unregister: capture objects before actor
 * Id evaluation, TryRemove by actual Guid, ignore bool/outcome. No
 * actual removal in source-only fixture. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_unregister(MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryMetadataOps*o,MarvelOriginalRepresentativeRef actor)
{
    if(!morm_owned(registry,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0},removed={0};MarvelOriginalGroupGuid id;bool result;
    return MORM(objects_field,registry,&map)&&marvel_original_representative_nullable(map)&&actor.object&&
       MORM(actual_actor_id,actor,&id)&&map.object&&MORM(try_remove,map,id,&result,&removed)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MORM
typedef struct MarvelOriginalGameObjectRegistryOps {
    void *ctx;
    bool (*owns_actor)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid);
    bool (*actual_scene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*actual_registry)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    /* Actual original #17882 source Register behavior and actual byref
     * argument; no generated key, logging or collision fallback here. */
    bool (*actual_registry_register)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid*);
    bool (*bind_registry_metadata)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalRegistryMetadataOps**);
    bool (*actual_guid_empty)(void *,MarvelOriginalGroupGuid*);
} MarvelOriginalGameObjectRegistryOps;
static inline bool mogor_owned(MarvelOriginalRepresentativeRef actor,const MarvelOriginalGameObjectRegistryOps*o)
{return o&&o->owns_actor&&marvel_original_representative_valid(actor)&&o->owns_actor(o->ctx,actor);}
#define MOGOR(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mogor_owned(actor,o))
/* #9556 GameObject2d.Register writes original argument then actual Scene
 * nullable. Genuine registry may update the source byref argument;
 * write exact resulting argument, not original/stale ID. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_register(MarvelOriginalRepresentativeRef actor,const MarvelOriginalGameObjectRegistryOps*o,MarvelOriginalGroupGuid id)
{
    if(!mogor_owned(actor,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef scene={0},registry={0};
    if(!MOGOR(write_id_field,actor,id)||!MOGOR(actual_scene,actor,&scene)||!marvel_original_representative_nullable(scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(scene.object&&(!MOGOR(actual_registry,scene,&registry)||!marvel_original_representative_valid(registry)||
       !MOGOR(actual_registry_register,registry,actor,&id)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MOGOR(write_id_field,actor,id)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #9557 optional actual Scene registry unregister, then optional
 * exact Guid.Empty raw field. No source identity generated or mutation
 * performed without actual qualified providers. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_unregister(MarvelOriginalRepresentativeRef actor,const MarvelOriginalGameObjectRegistryOps*o,bool clear_id)
{
    if(!mogor_owned(actor,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef scene={0},registry={0};const MarvelOriginalRegistryMetadataOps*p=NULL;
    if(!MOGOR(actual_scene,actor,&scene)||!marvel_original_representative_nullable(scene))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(scene.object&&(!MOGOR(actual_registry,scene,&registry)||!marvel_original_representative_valid(registry)||
       !MOGOR(bind_registry_metadata,registry,&p)||!p||p->ctx!=o->ctx||
       marvel_original_registry_unregister(registry,p,actor)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mogor_owned(actor,o)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(clear_id){
        MarvelOriginalGroupGuid empty;
        if(!MOGOR(actual_guid_empty,&empty)||!MOGOR(write_id_field,actor,empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOGOR
#endif
