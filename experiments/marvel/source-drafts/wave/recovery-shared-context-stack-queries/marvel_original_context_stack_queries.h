#ifndef MARVEL_ORIGINAL_CONTEXT_STACK_QUERIES_H
#define MARVEL_ORIGINAL_CONTEXT_STACK_QUERIES_H
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalContextInfoField{MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT=0x2b36,MARVEL_ORIGINAL_CONTEXT_INFO_CONTEXT=0x2b37,MARVEL_ORIGINAL_CONTEXT_INFO_PATH=0x2b38} MarvelOriginalContextInfoField;
typedef struct MarvelOriginalContextStackOps{
 void *ctx;bool (*owns_manager)(void*,MarvelOriginalRepresentativeRef);
 bool (*read_context_info_list)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*list_count)(void*,MarvelOriginalRepresentativeRef,int32_t*);
 bool (*list_item)(void*,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef*);
 bool (*read_context_info_field)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalContextInfoField,MarvelOriginalRepresentativeRef*);
 bool (*read_global_content)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*get_empty_string_literal)(void*,MarvelOriginalRepresentativeRef*);
 bool (*read_next_context)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*read_services)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*source_string_equal)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
} MarvelOriginalContextStackOps;
static inline bool marvel_original_context_stack_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps *o){return o&&o->owns_manager&&marvel_original_representative_valid(owner)&&o->owns_manager(o->ctx,owner);}
#define MCSQ_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_context_stack_owned(owner,o))
static inline bool marvel_original_context_stack_count(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps *o,int32_t*out){MarvelOriginalRepresentativeRef list={0};int32_t n;if(!MCSQ_CALL(read_context_info_list,owner,&list)||!marvel_original_representative_valid(list)||!MCSQ_CALL(list_count,list,&n)||n<0)return false;*out=n;return true;}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_count(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,int32_t*out){if(!out||!marvel_original_context_stack_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;return marvel_original_context_stack_count(owner,o,out)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_current_info(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){
 if(!out||!marvel_original_context_stack_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 int32_t n;MarvelOriginalRepresentativeRef receiver={0},result={0};
 if(!marvel_original_context_stack_count(owner,o,&n))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 if(n>0){if(!MCSQ_CALL(read_context_info_list,owner,&receiver)||!marvel_original_representative_nullable(receiver)||!marvel_original_context_stack_count(owner,o,&n)||!marvel_original_representative_valid(receiver)||!MCSQ_CALL(list_item,receiver,n-1,&result)||!marvel_original_representative_nullable(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
 *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef bool (*MarvelOriginalContextManagerRefRead)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_read_ref(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalContextManagerRefRead read,MarvelOriginalRepresentativeRef*out){
 if(!out||!marvel_original_context_stack_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 MarvelOriginalRepresentativeRef x={0};if(!read||!read(o->ctx,owner,&x)||!marvel_original_context_stack_owned(owner,o)||!marvel_original_representative_nullable(x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 *out=x;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_global_content(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_read_ref(owner,o,o?o->read_global_content:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_next_context(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_read_ref(owner,o,o?o->read_next_context:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_services(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_read_ref(owner,o,o?o->read_services:NULL,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_loaded(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,bool*out){
 if(!out||!marvel_original_context_stack_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 MarvelOriginalRepresentativeRef next={0},empty={0};bool equal;
 if(marvel_original_context_manager_get_next_context(owner,o,&next)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!MCSQ_CALL(get_empty_string_literal,&empty)||!marvel_original_representative_valid(empty)||!MCSQ_CALL(source_string_equal,next,empty,&equal))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 *out=equal;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_field(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalContextInfoField field,MarvelOriginalRepresentativeRef*out){
 if(!out||!marvel_original_context_stack_owned(owner,o)||(field!=MARVEL_ORIGINAL_CONTEXT_INFO_CONTEXT&&field!=MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT&&field!=MARVEL_ORIGINAL_CONTEXT_INFO_PATH))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 MarvelOriginalRepresentativeRef info={0},result={0};
 if(marvel_original_context_manager_get_current_info(owner,o,&info)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 if(info.object&&(!MCSQ_CALL(read_context_info_field,info,field,&result)||!marvel_original_representative_nullable(result)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 if(!result.object&&field==MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT){if(marvel_original_context_manager_get_global_content(owner,o,&result)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
 if(!result.object&&field==MARVEL_ORIGINAL_CONTEXT_INFO_PATH){if(!MCSQ_CALL(get_empty_string_literal,&result)||!marvel_original_representative_valid(result))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
 *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_current_context(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_get_field(owner,o,MARVEL_ORIGINAL_CONTEXT_INFO_CONTEXT,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_content(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_get_field(owner,o,MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT,out);}
static inline MarvelOriginalRepresentativeResult marvel_original_context_manager_get_current_path(MarvelOriginalRepresentativeRef owner,const MarvelOriginalContextStackOps*o,MarvelOriginalRepresentativeRef*out){return marvel_original_context_manager_get_field(owner,o,MARVEL_ORIGINAL_CONTEXT_INFO_PATH,out);}
#undef MCSQ_CALL
#endif
