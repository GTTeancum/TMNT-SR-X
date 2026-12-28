#ifndef MARVEL_ORIGINAL_LIST_RESIZE_H
#define MARVEL_ORIGINAL_LIST_RESIZE_H
#include "marvel_original_dictionary_value_or_default.h"
typedef struct {
 uint64_t list,source_visit;
 uint32_t method_spec;
 uint64_t element_type;
 int32_t requested_count;
 MOOriginalGenericValue fill;
} MOOriginalListResizeCall;
typedef struct {
 void*ctx;
 bool (*owns_closed_body)(void*,const MOOriginalListResizeCall*,unsigned);
 bool (*get_count)(void*,const MOOriginalListResizeCall*,uint32_t,int32_t*);
 bool (*remove_at)(void*,const MOOriginalListResizeCall*,uint32_t,int32_t);
 bool (*add)(void*,const MOOriginalListResizeCall*,uint32_t,MOOriginalGenericValue);
} MOOriginalListResizeOps;
bool mo_original_helpers_resize(const MOOriginalListResizeOps*,const MOOriginalListResizeCall*);
#endif
