#ifndef MARVEL_ORIGINAL_STAGE_DATA_LIFECYCLE_H
#define MARVEL_ORIGINAL_STAGE_DATA_LIFECYCLE_H
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalStageLiteral {MARVEL_ORIGINAL_STAGE_LITERAL_STAGE,MARVEL_ORIGINAL_STAGE_LITERAL_PROLOGUE,MARVEL_ORIGINAL_STAGE_LITERAL_LOC_PREFIX} MarvelOriginalStageLiteral;
typedef enum MarvelOriginalStageCallResult {MARVEL_ORIGINAL_STAGE_CALL_INCOMPLETE,MARVEL_ORIGINAL_STAGE_CALL_RETURNED,MARVEL_ORIGINAL_STAGE_CALL_THREW} MarvelOriginalStageCallResult;
typedef struct MarvelOriginalStageDataLifecycleOps {
    void *ctx;
    bool (*owns_stage)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_literal)(void *,MarvelOriginalStageLiteral,MarvelOriginalRepresentativeRef *);
    MarvelOriginalStageCallResult (*get_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*source_string_equal)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_is_prologue)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*source_string_index_of)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,int32_t *);
    MarvelOriginalStageCallResult (*source_string_length)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    MarvelOriginalStageCallResult (*source_string_substring)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    MarvelOriginalStageCallResult (*source_convert_to_int32)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    MarvelOriginalStageCallResult (*set_episode_number)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_stage_loc_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*source_string_concat)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*virtual_set_loc_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_next_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_pre_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_stage_ids)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_next_stages)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_prerequisites)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_next_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_pre_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_stage_id_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*source_is_null_or_empty)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*new_char_array)(void *,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*set_char)(void *,MarvelOriginalRepresentativeRef,int32_t,uint16_t);
    bool (*source_split)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_array_length)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_array_string)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*new_stage_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*add_stage_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageDataLifecycleOps;
static inline bool marvel_original_stage_data_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataLifecycleOps *o)
{return o&&o->owns_stage&&marvel_original_representative_valid(owner)&&o->owns_stage(o->ctx,owner);}
#define MSDA_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_stage_data_owned(owner,o))
static inline bool marvel_original_stage_data_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataLifecycleOps *o,MarvelOriginalRepresentativeRef *out)
{return o->get_name&&o->get_name(o->ctx,owner,out)==MARVEL_ORIGINAL_STAGE_CALL_RETURNED&&marvel_original_stage_data_owned(owner,o)&&marvel_original_representative_nullable(*out);}
/* #10739 fresh source List<StageID>, source split occurrences unchanged, no stage resolution. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_get_list_stages(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataLifecycleOps *o,MarvelOriginalRepresentativeRef value,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_data_owned(owner,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0};bool empty;
    if(!MSDA_CALL(new_stage_id_list,&list)||!marvel_original_representative_valid(list)||!MSDA_CALL(source_is_null_or_empty,value,&empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!empty){
        MarvelOriginalRepresentativeRef delim={0},arr={0};
        if(!MSDA_CALL(new_char_array,1,&delim)||!marvel_original_representative_valid(delim)||!MSDA_CALL(set_char,delim,0,44)||!marvel_original_representative_valid(value)||!MSDA_CALL(source_split,value,delim,&arr)||!marvel_original_representative_valid(arr))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        for(int32_t i=0;;++i){
            int32_t count;MarvelOriginalRepresentativeRef token={0},stage_id={0};
            if(!MSDA_CALL(get_array_length,arr,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
            if(i>=count)break;
            if(!MSDA_CALL(get_array_string,arr,i,&token)||!marvel_original_representative_nullable(token)||!MSDA_CALL(new_stage_id,token,&stage_id)||!marvel_original_representative_valid(stage_id)||!MSDA_CALL(add_stage_id,list,stage_id))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
    }
    *out=list;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #10738 localization ID then two separate old-list clears and new-list writes. */
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_init(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataLifecycleOps *o)
{
    if(!marvel_original_stage_data_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef loc={0},prefix={0},name={0},text={0},list={0},value={0};
    if(!MSDA_CALL(get_stage_loc_id,owner,&loc)||!marvel_original_representative_nullable(loc)||!MSDA_CALL(get_literal,MARVEL_ORIGINAL_STAGE_LITERAL_LOC_PREFIX,&prefix)||!marvel_original_representative_valid(prefix)||!marvel_original_stage_data_name(owner,o,&name)||!MSDA_CALL(source_string_concat,prefix,name,&text)||!marvel_original_representative_valid(text)||!marvel_original_representative_valid(loc)||!MSDA_CALL(virtual_set_loc_id,loc,text))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MSDA_CALL(get_next_list,owner,&list)||!marvel_original_representative_valid(list)||!MSDA_CALL(clear_stage_ids,list)||!MSDA_CALL(get_next_stages,owner,&value)||!marvel_original_representative_nullable(value)||marvel_original_stage_data_get_list_stages(owner,o,value,&list)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!MSDA_CALL(write_next_list,owner,list))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MSDA_CALL(get_pre_list,owner,&list)||!marvel_original_representative_valid(list)||!MSDA_CALL(clear_stage_ids,list)||!MSDA_CALL(get_prerequisites,owner,&value)||!marvel_original_representative_nullable(value)||marvel_original_stage_data_get_list_stages(owner,o,value,&list)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!MSDA_CALL(write_pre_list,owner,list))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline int32_t marvel_original_stage_add_i4(int32_t a,int32_t b)
{
    uint32_t n=(uint32_t)a+(uint32_t)b;return n<=INT32_MAX?(int32_t)n:-(int32_t)(UINT32_MAX-n)-1;
}
/* #10737 only IL002d–004e catches actual source exceptions. */
#define MSDA_TRY(op,...) do{if(!o->op)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;MarvelOriginalStageCallResult s=o->op(o->ctx,__VA_ARGS__);if(!marvel_original_stage_data_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;if(s==MARVEL_ORIGINAL_STAGE_CALL_THREW)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;if(s!=MARVEL_ORIGINAL_STAGE_CALL_RETURNED)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}while(0)
static inline MarvelOriginalRepresentativeResult marvel_original_stage_data_setup(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageDataLifecycleOps *o)
{
    if(!marvel_original_stage_data_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef stage_literal={0},prologue={0},name={0},suffix={0};bool equal;int32_t index,length,episode;
    if(!MSDA_CALL(get_literal,MARVEL_ORIGINAL_STAGE_LITERAL_STAGE,&stage_literal)||!marvel_original_representative_valid(stage_literal)||!marvel_original_stage_data_name(owner,o,&name)||!MSDA_CALL(get_literal,MARVEL_ORIGINAL_STAGE_LITERAL_PROLOGUE,&prologue)||!marvel_original_representative_valid(prologue)||!MSDA_CALL(source_string_equal,name,prologue,&equal)||!MSDA_CALL(set_is_prologue,owner,equal)||!marvel_original_stage_data_name(owner,o,&name)||!marvel_original_representative_valid(name)||!MSDA_CALL(source_string_index_of,name,stage_literal,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(index<0)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MSDA_TRY(get_name,owner,&name);
    if(!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MSDA_TRY(source_string_length,stage_literal,&length);
    if(length<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    /* Genuine null receiver for Substring after actual length read throws inside this exact catch. */
    if(!name.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MSDA_TRY(source_string_substring,name,marvel_original_stage_add_i4(index,length),&suffix);
    if(!marvel_original_representative_nullable(suffix))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MSDA_TRY(source_convert_to_int32,suffix,&episode);
    MSDA_TRY(set_episode_number,owner,episode);
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSDA_TRY
#undef MSDA_CALL
#endif
