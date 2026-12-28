#ifndef MARVEL_ORIGINAL_STAGE_METADATA_H
#define MARVEL_ORIGINAL_STAGE_METADATA_H
#include "marvel_original_stage_data_lifecycle.h"
#include "marvel_original_stage_list_lookup.h"
typedef enum MarvelOriginalStageMetadataLiteral {MARVEL_ORIGINAL_STAGE_METADATA_TEST_PREFIX,MARVEL_ORIGINAL_STAGE_METADATA_TOSTRING_FORMAT} MarvelOriginalStageMetadataLiteral;
typedef struct MarvelOriginalStageMetadataOps {
    MarvelOriginalStageDataLifecycleOps lifecycle;
    bool (*read_name_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*read_index_field)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_metadata_literal)(void *,MarvelOriginalStageMetadataLiteral,MarvelOriginalRepresentativeRef *);
    bool (*source_starts_with)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*source_object_get_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*source_box_int32)(void *,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*source_format)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
} MarvelOriginalStageMetadataOps;
static inline bool marvel_original_stage_metadata_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o)
{return o&&marvel_original_stage_data_owned(owner,&o->lifecycle);}
#define MSMD_CALL(op,...) (o->op&&o->op(o->lifecycle.ctx,__VA_ARGS__)&&marvel_original_stage_metadata_owned(owner,o))
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef name={0};if(!MSMD_CALL(read_name_field,owner,&name)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=name;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_id(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_data_get_name(owner,o,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_item_label(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_data_get_name(owner,o,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_index(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,int32_t *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t index;if(!MSMD_CALL(read_index_field,owner,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=index;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_is_debug_only(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,bool *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef name={0},prefix={0};bool result;
    if(!MSMD_CALL(read_name_field,owner,&name)||!marvel_original_representative_nullable(name)||!MSMD_CALL(get_metadata_literal,MARVEL_ORIGINAL_STAGE_METADATA_TEST_PREFIX,&prefix)||!marvel_original_representative_valid(prefix)||!marvel_original_representative_valid(name)||!MSMD_CALL(source_starts_with,name,prefix,&result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_class(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef type={0};if(!MSMD_CALL(source_object_get_type,owner,&type)||!marvel_original_representative_valid(type))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=type;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef bool (*MarvelOriginalStageFieldRead)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_read_ref(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalStageFieldRead read,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef value={0};if(!read||!read(o->lifecycle.ctx,owner,&value)||!marvel_original_stage_metadata_owned(owner,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=value;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_next_stage_ids(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_data_read_ref(owner,o,o?o->lifecycle.get_next_list:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_prerequisite_stage_ids(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_data_read_ref(owner,o,o?o->lifecycle.get_pre_list:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_stage_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_data_read_ref(owner,o,o?o->lifecycle.get_stage_loc_id:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_to_string(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageMetadataOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_metadata_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef literal={0},box={0},name={0},text={0};int32_t index;
    if(!MSMD_CALL(get_metadata_literal,MARVEL_ORIGINAL_STAGE_METADATA_TOSTRING_FORMAT,&literal)||!marvel_original_representative_valid(literal)||marvel_original_stage_data_get_index(owner,o,&index)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!MSMD_CALL(source_box_int32,index,&box)||!marvel_original_representative_valid(box)||marvel_original_stage_data_get_name(owner,o,&name)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!MSMD_CALL(source_format,literal,box,name,&text)||!marvel_original_representative_valid(text))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=text;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSMD_CALL
typedef struct MarvelOriginalStageIdProviderValuesOps {
    MarvelOriginalStageListLookupOps stages;
    bool (*owns_id_provider)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_string_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_stage_list_singleton)(void *,MarvelOriginalRepresentativeRef *);
    bool (*add_string)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageIdProviderValuesOps;
static inline MarvelOriginalRepresentativeResult marvel_original_stage_id_provider_get_values(MarvelOriginalRepresentativeRef provider,const MarvelOriginalStageIdProviderValuesOps *o,MarvelOriginalRepresentativeRef *out)
{
    if(!o||!out||!o->owns_id_provider||!marvel_original_representative_valid(provider)||!o->owns_id_provider(o->stages.ctx,provider))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    void *ctx=o->stages.ctx;const MarvelOriginalStageListLookupOps *s=&o->stages;
    MarvelOriginalRepresentativeRef result={0},owner={0},list={0},e={0};bool complete=false;
    if(!o->new_string_list||!o->new_string_list(ctx,&result)||!o->owns_id_provider(ctx,provider)||!marvel_original_representative_valid(result)||!o->get_stage_list_singleton||!o->get_stage_list_singleton(ctx,&owner)||!o->owns_id_provider(ctx,provider)||!marvel_original_stage_list_owned(owner,s))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
#define MSP_OWNED (o->owns_id_provider(ctx,provider)&&marvel_original_stage_list_owned(owner,s))
    if(!s->get_items||!s->get_items(ctx,owner,&list)||!MSP_OWNED||!marvel_original_representative_valid(list)||!s->get_enumerator||!s->dispose||!s->get_enumerator(ctx,list,&e)||!MSP_OWNED||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more;MarvelOriginalRepresentativeRef stage={0},name={0};
        if(!s->move_next||!s->move_next(ctx,e,&more)||!MSP_OWNED)break;
        if(!more){complete=true;break;}
        if(!s->get_current||!s->get_current(ctx,e,&stage)||!MSP_OWNED||!marvel_original_representative_valid(stage)||!s->get_stage_name||!s->get_stage_name(ctx,stage,&name)||!MSP_OWNED||!marvel_original_representative_nullable(name)||!o->add_string||!o->add_string(ctx,result,name)||!MSP_OWNED)break;
    }
    if(!MSP_OWNED||!s->dispose(ctx,e)||!MSP_OWNED||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
#undef MSP_OWNED
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif
