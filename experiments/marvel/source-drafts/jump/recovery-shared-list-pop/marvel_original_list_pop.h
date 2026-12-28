#ifndef MARVEL_ORIGINAL_LIST_POP_H
#define MARVEL_ORIGINAL_LIST_POP_H
#include "marvel_original_dictionary_value_or_default.h"
typedef struct {uint64_t list,source_visit;uint32_t method_spec;uint64_t element_type;} MOOriginalListPopCall;
typedef struct {
 void*ctx;
 bool (*owns_closed_body)(void*,const MOOriginalListPopCall*,unsigned);
 bool (*get_item)(void*,const MOOriginalListPopCall*,uint32_t,int32_t,MOOriginalGenericValue*);
 bool (*remove_at)(void*,const MOOriginalListPopCall*,uint32_t,int32_t);
 bool (*get_count)(void*,const MOOriginalListPopCall*,uint32_t,int32_t*);
 bool (*claim_pop_at)(void*,const MOOriginalListPopCall*,unsigned,uint32_t,int32_t,MOOriginalListPopCall*);
} MOOriginalListPopOps;
bool mo_original_helpers_pop_at(const MOOriginalListPopOps*,const MOOriginalListPopCall*,int32_t,MOOriginalGenericValue*);
bool mo_original_helpers_pop_front(const MOOriginalListPopOps*,const MOOriginalListPopCall*,MOOriginalGenericValue*);
bool mo_original_helpers_pop_back(const MOOriginalListPopOps*,const MOOriginalListPopCall*,MOOriginalGenericValue*);
#endif
