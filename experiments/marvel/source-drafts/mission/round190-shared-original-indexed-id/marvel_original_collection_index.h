#ifndef MARVEL_ORIGINAL_COLLECTION_INDEX_H
#define MARVEL_ORIGINAL_COLLECTION_INDEX_H
#include "marvel_original_collection_id.h"
#include "marvel_original_stage_list_lookup.h"
#include "marvel_original_loc_manager_lookup.h"
typedef bool (*MarvelOriginalIndexedManagerGetter)(void *,MarvelOriginalRepresentativeRef *);
typedef bool (*MarvelOriginalIndexedNameLookup)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,int32_t *);
typedef bool (*MarvelOriginalIndexedDataByIndex)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
typedef bool (*MarvelOriginalIndexedDataByName)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,MarvelOriginalRepresentativeRef *);
typedef struct MarvelOriginalIndexedLookupCalls {
    void *ctx;
    MarvelOriginalIndexedNameLookup by_name_index;
    MarvelOriginalIndexedDataByIndex by_index;
    MarvelOriginalIndexedDataByName by_name;
} MarvelOriginalIndexedLookupCalls;
typedef struct MarvelOriginalIndexedIdOps {
    MarvelOriginalCollectionIdEmptyOps collection;
    bool (*owns_indexed_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_inherited_get_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_index)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*write_index)(void *,MarvelOriginalRepresentativeRef,int32_t);
} MarvelOriginalIndexedIdOps;
static inline bool marvel_original_indexed_id_owned(MarvelOriginalRepresentativeRef id,const MarvelOriginalIndexedIdOps *o)
{
    return o&&o->owns_indexed_id&&o->collection.owns_collection_id&&marvel_original_representative_valid(id)&&o->owns_indexed_id(o->collection.ctx,id)&&o->collection.owns_collection_id(o->collection.ctx,id);
}
#define MIDX_CALL(op,...) (o->op&&o->op(o->collection.ctx,id,__VA_ARGS__)&&marvel_original_indexed_id_owned(id,o))
static inline bool marvel_original_indexed_empty(MarvelOriginalRepresentativeRef id,const MarvelOriginalIndexedIdOps *o,bool *out)
{
    return marvel_original_collection_id_is_empty(id,&o->collection,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(id,o);
}
static inline bool marvel_original_indexed_virtual_id(MarvelOriginalRepresentativeRef id,const MarvelOriginalIndexedIdOps *o,MarvelOriginalCollectionValue *out)
{
    return o->owns_inherited_get_id&&o->owns_inherited_get_id(o->collection.ctx,id)&&marvel_original_collection_id_string_indexed_get_id(id,&o->collection,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(id,o)&&o->owns_inherited_get_id(o->collection.ctx,id);
}
static inline bool marvel_original_indexed_resolve(MarvelOriginalRepresentativeRef id,const MarvelOriginalIndexedIdOps *o,MarvelOriginalIndexedManagerGetter manager_get,MarvelOriginalIndexedNameLookup lookup,void *lookup_ctx)
{
    void *ctx=o->collection.ctx;MarvelOriginalRepresentativeRef manager={0};MarvelOriginalCollectionValue name={0};int32_t index;
    return manager_get&&manager_get(ctx,&manager)&&marvel_original_indexed_id_owned(id,o)&&marvel_original_representative_nullable(manager)&&marvel_original_indexed_virtual_id(id,o,&name)&&marvel_original_representative_valid(manager)&&lookup&&lookup(lookup_ctx,manager,name,&index)&&marvel_original_indexed_id_owned(id,o)&&MIDX_CALL(write_index,index);
}
static inline MarvelOriginalRepresentativeResult marvel_original_indexed_get_index(MarvelOriginalRepresentativeRef id,const MarvelOriginalIndexedIdOps *o,int32_t *out)
{
    if(!out||!marvel_original_indexed_id_owned(id,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t index;if(!MIDX_CALL(read_index,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=index;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef struct MarvelOriginalStageIdOps {
    MarvelOriginalIndexedIdOps indexed;
    MarvelOriginalIndexedManagerGetter get_stage_list;
    MarvelOriginalIndexedNameLookup get_stage_index_by_name;
    bool (*get_stage_data_by_index)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
} MarvelOriginalStageIdOps;
static inline MarvelOriginalRepresentativeResult marvel_original_stage_id_get_stage_source(MarvelOriginalRepresentativeRef id,const MarvelOriginalStageIdOps *p,const MarvelOriginalIndexedLookupCalls *calls,MarvelOriginalRepresentativeRef *out)
{
    if(!p||!calls||!out||!marvel_original_indexed_id_owned(id,&p->indexed))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedIdOps *o=&p->indexed;void *ctx=o->collection.ctx;bool empty;int32_t index;MarvelOriginalRepresentativeRef manager={0},result={0};
    if(!marvel_original_indexed_empty(id,o,&empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(empty){*out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MIDX_CALL(read_index,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index==-1&&!marvel_original_indexed_resolve(id,o,p->get_stage_list,calls->by_name_index,calls->ctx))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!p->get_stage_list||!p->get_stage_list(ctx,&manager)||!marvel_original_indexed_id_owned(id,o)||!marvel_original_representative_nullable(manager)||!MIDX_CALL(read_index,&index)||!marvel_original_representative_valid(manager)||!calls->by_index||!calls->by_index(calls->ctx,manager,index,&result)||!marvel_original_indexed_id_owned(id,o)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef struct MarvelOriginalLocIdOps {
    MarvelOriginalIndexedIdOps indexed;
    MarvelOriginalIndexedManagerGetter get_loc_manager;
    MarvelOriginalIndexedNameLookup get_string_index;
    bool (*get_string_by_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,MarvelOriginalRepresentativeRef *);
    bool (*get_string_by_index)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_empty_string_literal)(void *,MarvelOriginalRepresentativeRef *);
} MarvelOriginalLocIdOps;
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_is_valid_source(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,const MarvelOriginalIndexedLookupCalls *calls,bool *out)
{
    if(!p||!calls||!out||!marvel_original_indexed_id_owned(id,&p->indexed))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedIdOps *o=&p->indexed;int32_t index;bool empty;
    if(!MIDX_CALL(read_index,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index==-1){if(!marvel_original_indexed_empty(id,o,&empty)||(!empty&&!marvel_original_indexed_resolve(id,o,p->get_loc_manager,calls->by_name_index,calls->ctx)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
    if(!MIDX_CALL(read_index,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=index!=-1;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_get_string_source(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,const MarvelOriginalIndexedLookupCalls *calls,MarvelOriginalRepresentativeRef *out)
{
    if(!p||!calls||!out||!marvel_original_indexed_id_owned(id,&p->indexed))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedIdOps *o=&p->indexed;void *ctx=o->collection.ctx;int32_t index;bool empty;MarvelOriginalRepresentativeRef manager={0},result={0};
    if(!marvel_original_indexed_empty(id,o,&empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(empty){if(!p->get_empty_string_literal||!p->get_empty_string_literal(ctx,&result)||!marvel_original_indexed_id_owned(id,o)||!marvel_original_representative_valid(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;*out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MIDX_CALL(read_index,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index==-1&&!marvel_original_indexed_resolve(id,o,p->get_loc_manager,calls->by_name_index,calls->ctx))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MIDX_CALL(read_index,&index)||!p->get_loc_manager||!p->get_loc_manager(ctx,&manager)||!marvel_original_indexed_id_owned(id,o)||!marvel_original_representative_nullable(manager))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index==-1){MarvelOriginalCollectionValue name={0};if(!marvel_original_indexed_virtual_id(id,o,&name)||!marvel_original_representative_valid(manager)||!calls->by_name||!calls->by_name(calls->ctx,manager,name,&result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
    else if(!MIDX_CALL(read_index,&index)||!marvel_original_representative_valid(manager)||!calls->by_index||!calls->by_index(calls->ctx,manager,index,&result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!marvel_original_indexed_id_owned(id,o)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MIDX_CALL

static inline MarvelOriginalRepresentativeResult marvel_original_stage_id_get_stage(MarvelOriginalRepresentativeRef id,const MarvelOriginalStageIdOps *p,MarvelOriginalRepresentativeRef *out)
{
    if(!p)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedLookupCalls c={p->indexed.collection.ctx,p->get_stage_index_by_name,p->get_stage_data_by_index,NULL};
    return marvel_original_stage_id_get_stage_source(id,p,&c,out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_is_valid(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,bool *out)
{
    if(!p)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedLookupCalls c={p->indexed.collection.ctx,p->get_string_index,p->get_string_by_index,p->get_string_by_name};
    return marvel_original_loc_id_is_valid_source(id,p,&c,out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_get_string(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,MarvelOriginalRepresentativeRef *out)
{
    if(!p)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalIndexedLookupCalls c={p->indexed.collection.ctx,p->get_string_index,p->get_string_by_index,p->get_string_by_name};
    return marvel_original_loc_id_get_string_source(id,p,&c,out);
}
typedef bool (*MarvelOriginalIndexedStringRef)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollectionValue,MarvelOriginalRepresentativeRef *);
typedef struct MarvelOriginalIndexedLookupBinding {
    MarvelOriginalRepresentativeRef id;
    const MarvelOriginalIndexedIdOps *indexed;
    MarvelOriginalIndexedStringRef string_ref;
    const MarvelOriginalStageListLookupOps *stages;
    const MarvelOriginalLocManagerLookupOps *loc;
} MarvelOriginalIndexedLookupBinding;
static inline bool marvel_original_indexed_binding_name(const MarvelOriginalIndexedLookupBinding *b,MarvelOriginalCollectionValue value,MarvelOriginalRepresentativeRef *out)
{
    return marvel_original_indexed_id_owned(b->id,b->indexed)&&b->string_ref&&marvel_original_representative_valid(value.token)&&b->string_ref(b->indexed->collection.ctx,b->id,value,out)&&marvel_original_representative_nullable(*out)&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline bool marvel_original_indexed_stage_name(void *v,MarvelOriginalRepresentativeRef manager,MarvelOriginalCollectionValue value,int32_t *out)
{
    const MarvelOriginalIndexedLookupBinding *b=v;MarvelOriginalRepresentativeRef name={0};
    return marvel_original_indexed_binding_name(b,value,&name)&&marvel_original_stage_list_get_index_by_name(manager,b->stages,name,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline bool marvel_original_indexed_stage_data(void *v,MarvelOriginalRepresentativeRef manager,int32_t index,MarvelOriginalRepresentativeRef *out)
{
    const MarvelOriginalIndexedLookupBinding *b=v;
    return marvel_original_indexed_id_owned(b->id,b->indexed)&&marvel_original_stage_list_get_data_by_index(manager,b->stages,index,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline bool marvel_original_indexed_loc_name(void *v,MarvelOriginalRepresentativeRef manager,MarvelOriginalCollectionValue value,int32_t *out)
{
    const MarvelOriginalIndexedLookupBinding *b=v;MarvelOriginalRepresentativeRef name={0};
    return marvel_original_indexed_binding_name(b,value,&name)&&marvel_original_loc_manager_get_string_index(manager,b->loc,name,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline bool marvel_original_indexed_loc_text_name(void *v,MarvelOriginalRepresentativeRef manager,MarvelOriginalCollectionValue value,MarvelOriginalRepresentativeRef *out)
{
    const MarvelOriginalIndexedLookupBinding *b=v;MarvelOriginalRepresentativeRef name={0};
    return marvel_original_indexed_binding_name(b,value,&name)&&marvel_original_loc_manager_get_string_by_name(manager,b->loc,name,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline bool marvel_original_indexed_loc_text_index(void *v,MarvelOriginalRepresentativeRef manager,int32_t index,MarvelOriginalRepresentativeRef *out)
{
    const MarvelOriginalIndexedLookupBinding *b=v;
    return marvel_original_indexed_id_owned(b->id,b->indexed)&&marvel_original_loc_manager_get_string_by_index(manager,b->loc,index,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&marvel_original_indexed_id_owned(b->id,b->indexed);
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_id_get_stage_composed(MarvelOriginalRepresentativeRef id,const MarvelOriginalStageIdOps *p,const MarvelOriginalStageListLookupOps *stages,MarvelOriginalIndexedStringRef string_ref,MarvelOriginalRepresentativeRef *out)
{
    if(!p||!stages||stages->ctx!=p->indexed.collection.ctx||!stages->owns_stage_list)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalIndexedLookupBinding b={id,&p->indexed,string_ref,stages,NULL};const MarvelOriginalIndexedLookupCalls c={&b,marvel_original_indexed_stage_name,marvel_original_indexed_stage_data,NULL};
    return marvel_original_stage_id_get_stage_source(id,p,&c,out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_is_valid_composed(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,const MarvelOriginalLocManagerLookupOps *loc,MarvelOriginalIndexedStringRef string_ref,bool *out)
{
    if(!p||!loc||loc->ctx!=p->indexed.collection.ctx||!loc->owns_loc_manager)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalIndexedLookupBinding b={id,&p->indexed,string_ref,NULL,loc};const MarvelOriginalIndexedLookupCalls c={&b,marvel_original_indexed_loc_name,marvel_original_indexed_loc_text_index,marvel_original_indexed_loc_text_name};
    return marvel_original_loc_id_is_valid_source(id,p,&c,out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_id_get_string_composed(MarvelOriginalRepresentativeRef id,const MarvelOriginalLocIdOps *p,const MarvelOriginalLocManagerLookupOps *loc,MarvelOriginalIndexedStringRef string_ref,MarvelOriginalRepresentativeRef *out)
{
    if(!p||!loc||loc->ctx!=p->indexed.collection.ctx||!loc->owns_loc_manager)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalIndexedLookupBinding b={id,&p->indexed,string_ref,NULL,loc};const MarvelOriginalIndexedLookupCalls c={&b,marvel_original_indexed_loc_name,marvel_original_indexed_loc_text_index,marvel_original_indexed_loc_text_name};
    return marvel_original_loc_id_get_string_source(id,p,&c,out);
}
#endif
