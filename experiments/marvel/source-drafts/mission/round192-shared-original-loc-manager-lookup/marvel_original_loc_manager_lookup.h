#ifndef MARVEL_ORIGINAL_LOC_MANAGER_LOOKUP_H
#define MARVEL_ORIGINAL_LOC_MANAGER_LOOKUP_H
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalLocInvalidLiteral {MARVEL_ORIGINAL_LOC_INVALID_STRING,MARVEL_ORIGINAL_LOC_INVALID_PREFIX} MarvelOriginalLocInvalidLiteral;
typedef struct MarvelOriginalLocManagerLookupOps {
    void *ctx;
    bool (*owns_loc_manager)(void *,MarvelOriginalRepresentativeRef);
    bool (*source_string_is_null_or_empty)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*read_loc_ids)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*index_of)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*read_strings)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*read_current_language)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_language_strings)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_string_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_invalid_literal)(void *,MarvelOriginalLocInvalidLiteral,MarvelOriginalRepresentativeRef *);
    bool (*source_string_concat)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
} MarvelOriginalLocManagerLookupOps;
static inline bool marvel_original_loc_manager_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o)
{return o&&o->owns_loc_manager&&marvel_original_representative_valid(owner)&&o->owns_loc_manager(o->ctx,owner);}
#define MLOC_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_loc_manager_owned(owner,o))
static inline MarvelOriginalRepresentativeResult marvel_original_loc_manager_get_current_language(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,int32_t *out)
{
    if(!out||!marvel_original_loc_manager_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t language;if(!MLOC_CALL(read_current_language,owner,&language))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=language;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_manager_get_string_index(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,MarvelOriginalRepresentativeRef name,int32_t *out)
{
    if(!out||!marvel_original_loc_manager_owned(owner,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool empty;int32_t index;MarvelOriginalRepresentativeRef ids={0};
    if(!MLOC_CALL(source_string_is_null_or_empty,name,&empty))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(empty){*out=-1;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MLOC_CALL(read_loc_ids,owner,&ids)||!marvel_original_representative_valid(ids)||!MLOC_CALL(index_of,ids,name,&index))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=index;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool marvel_original_loc_language_list(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef all={0},list={0};int32_t language;
    if(!MLOC_CALL(read_strings,owner,&all)||!marvel_original_representative_nullable(all)||marvel_original_loc_manager_get_current_language(owner,o,&language)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_representative_valid(all)||!MLOC_CALL(get_language_strings,all,language,&list)||!marvel_original_representative_valid(list))return false;
    *out=list;return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_manager_get_at(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,int32_t index,bool by_name,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef list={0},result={0};int32_t count;
    bool valid=index>=0;
    if(valid){if(!marvel_original_loc_language_list(owner,o,&list)||!MLOC_CALL(get_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;valid=index<count;}
    if(valid){
        if(!marvel_original_loc_language_list(owner,o,&list)||!MLOC_CALL(get_string_item,list,index,&result)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else{
        MarvelOriginalRepresentativeRef literal={0};
        if(!MLOC_CALL(get_invalid_literal,by_name?MARVEL_ORIGINAL_LOC_INVALID_PREFIX:MARVEL_ORIGINAL_LOC_INVALID_STRING,&literal)||!marvel_original_representative_valid(literal))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(by_name){if(!MLOC_CALL(source_string_concat,literal,name,&result)||!marvel_original_representative_valid(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
        else result=literal;
    }
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_manager_get_string_by_index(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,int32_t index,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_loc_manager_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return marvel_original_loc_manager_get_at(owner,o,index,false,(MarvelOriginalRepresentativeRef){0},out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_loc_manager_get_string_by_name(MarvelOriginalRepresentativeRef owner,const MarvelOriginalLocManagerLookupOps *o,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_loc_manager_owned(owner,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t index;MarvelOriginalRepresentativeResult status=marvel_original_loc_manager_get_string_index(owner,o,name,&index);
    if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return status;
    return marvel_original_loc_manager_get_at(owner,o,index,true,name,out);
}
#undef MLOC_CALL
#endif
