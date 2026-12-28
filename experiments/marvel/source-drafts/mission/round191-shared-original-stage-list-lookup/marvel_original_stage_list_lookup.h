#ifndef MARVEL_ORIGINAL_STAGE_LIST_LOOKUP_H
#define MARVEL_ORIGINAL_STAGE_LIST_LOOKUP_H
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalStageFindKind {MARVEL_ORIGINAL_STAGE_FIND_INDEX=10782,MARVEL_ORIGINAL_STAGE_FIND_NAME=10784} MarvelOriginalStageFindKind;
typedef struct MarvelOriginalStageListLookupOps MarvelOriginalStageListLookupOps;
typedef bool (*MarvelOriginalStagePredicateFn)(MarvelOriginalRepresentativeRef,const MarvelOriginalStageListLookupOps *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
struct MarvelOriginalStageListLookupOps {
    void *ctx;
    bool (*owns_stage_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_items)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_stage_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_stage_index)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*source_string_equal)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_closure)(void *,MarvelOriginalStageFindKind,MarvelOriginalRepresentativeRef *);
    bool (*write_captured_index)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*write_captured_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*read_captured_index)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*read_captured_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*new_predicate)(void *,MarvelOriginalStageFindKind,MarvelOriginalRepresentativeRef,const MarvelOriginalStageListLookupOps *,MarvelOriginalRepresentativeRef,MarvelOriginalStagePredicateFn,MarvelOriginalRepresentativeRef *);
    bool (*list_find)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
};
static inline bool marvel_original_stage_list_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o)
{return o&&o->owns_stage_list&&marvel_original_representative_valid(owner)&&o->owns_stage_list(o->ctx,owner);}
#define MSTL_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_stage_list_owned(owner,o))
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_get_index_by_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,MarvelOriginalRepresentativeRef name,int32_t *out)
{
    if(!out||!marvel_original_stage_list_owned(owner,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},e={0};int32_t index=-1;bool complete=false;
    if(!MSTL_CALL(get_items,owner,&list)||!marvel_original_representative_valid(list)||!o->dispose||!MSTL_CALL(get_enumerator,list,&e)||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more,equal;MarvelOriginalRepresentativeRef stage={0},actual={0};
        if(!MSTL_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MSTL_CALL(get_current,e,&stage)||!marvel_original_representative_valid(stage)||!MSTL_CALL(get_stage_name,stage,&actual)||!marvel_original_representative_nullable(actual)||!MSTL_CALL(source_string_equal,actual,name,&equal))break;
        if(equal){if(!MSTL_CALL(get_stage_index,stage,&index))break;complete=true;break;}
    }
    if(!marvel_original_stage_list_owned(owner,o)||!MSTL_CALL(dispose,e)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=index;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool marvel_original_stage_find_index_predicate(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,MarvelOriginalRepresentativeRef closure,MarvelOriginalRepresentativeRef stage,bool *out)
{
    int32_t index,captured;
    if(!out||!marvel_original_stage_list_owned(owner,o)||!marvel_original_representative_valid(closure)||!marvel_original_representative_valid(stage)||!MSTL_CALL(get_stage_index,stage,&index)||!MSTL_CALL(read_captured_index,closure,&captured))return false;
    *out=index==captured;return true;
}
static inline bool marvel_original_stage_find_name_predicate(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,MarvelOriginalRepresentativeRef closure,MarvelOriginalRepresentativeRef stage,bool *out)
{
    MarvelOriginalRepresentativeRef actual={0},captured={0};bool equal;
    if(!out||!marvel_original_stage_list_owned(owner,o)||!marvel_original_representative_valid(closure)||!marvel_original_representative_valid(stage)||!MSTL_CALL(get_stage_name,stage,&actual)||!marvel_original_representative_nullable(actual)||!MSTL_CALL(read_captured_name,closure,&captured)||!marvel_original_representative_nullable(captured)||!MSTL_CALL(source_string_equal,actual,captured,&equal))return false;
    *out=equal;return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_find(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,MarvelOriginalStageFindKind kind,int32_t index,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_stage_list_owned(owner,o)||(kind!=MARVEL_ORIGINAL_STAGE_FIND_INDEX&&kind!=MARVEL_ORIGINAL_STAGE_FIND_NAME)||(kind==MARVEL_ORIGINAL_STAGE_FIND_NAME&&!marvel_original_representative_nullable(name)))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef closure={0},list={0},pred={0},result={0};
    if(!MSTL_CALL(new_closure,kind,&closure)||!marvel_original_representative_valid(closure))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(kind==MARVEL_ORIGINAL_STAGE_FIND_INDEX){if(!MSTL_CALL(write_captured_index,closure,index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
    else if(!MSTL_CALL(write_captured_name,closure,name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MSTL_CALL(get_items,owner,&list)||!marvel_original_representative_nullable(list))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalStagePredicateFn fn=kind==MARVEL_ORIGINAL_STAGE_FIND_INDEX?marvel_original_stage_find_index_predicate:marvel_original_stage_find_name_predicate;
    if(!MSTL_CALL(new_predicate,kind,closure,o,owner,fn,&pred)||!marvel_original_representative_valid(pred)||!marvel_original_representative_valid(list)||!MSTL_CALL(list_find,list,pred,&result)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_get_data_by_index(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,int32_t index,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_list_find(owner,o,MARVEL_ORIGINAL_STAGE_FIND_INDEX,index,(MarvelOriginalRepresentativeRef){0},out);}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_get_data_by_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListLookupOps *o,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{return marvel_original_stage_list_find(owner,o,MARVEL_ORIGINAL_STAGE_FIND_NAME,0,name,out);}
#undef MSTL_CALL
#endif
