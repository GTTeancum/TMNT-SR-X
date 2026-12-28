#ifndef MARVEL_ORIGINAL_DICTIONARY_VALUE_OR_DEFAULT_H
#define MARVEL_ORIGINAL_DICTIONARY_VALUE_OR_DEFAULT_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalDictionaryRef;
typedef struct {uint64_t type_identity,carrier;bool null_reference;} MOOriginalGenericValue;
typedef struct {
 MOOriginalDictionaryRef dictionary;
 uint64_t source_visit;
 uint32_t method_spec;
 uint64_t key_type,value_type;
 MOOriginalGenericValue key,default_value;
} MOOriginalDictionaryGetValueCall;
typedef struct {
 void*ctx;
 bool (*owns_closed_body)(void*,const MOOriginalDictionaryGetValueCall*,unsigned);
 bool (*try_get_value)(void*,const MOOriginalDictionaryGetValueCall*,uint32_t,bool*,MOOriginalGenericValue*);
} MOOriginalDictionaryGetValueOps;
bool mo_original_helpers_get_value_or_default(const MOOriginalDictionaryGetValueOps*,const MOOriginalDictionaryGetValueCall*,MOOriginalGenericValue*);
#endif
