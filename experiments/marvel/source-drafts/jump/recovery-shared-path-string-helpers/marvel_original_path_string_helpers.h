#ifndef MARVEL_ORIGINAL_PATH_STRING_HELPERS_H
#define MARVEL_ORIGINAL_PATH_STRING_HELPERS_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalPathStringRef;
typedef struct {MOOriginalPathStringRef input;uint64_t source_visit;} MOOriginalPathStringCall;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOOriginalPathStringCall*,unsigned);
 bool (*claim_normalize_child)(void*,const MOOriginalPathStringCall*,unsigned,unsigned,MOOriginalPathStringCall*);
 bool (*get_platform_char)(void*,const MOOriginalPathStringCall*,uint32_t,uint16_t*);
 bool (*replace_char)(void*,const MOOriginalPathStringCall*,MOOriginalPathStringRef,uint16_t,uint16_t,MOOriginalPathStringRef*);
 bool (*last_index_of_char)(void*,const MOOriginalPathStringCall*,MOOriginalPathStringRef,uint16_t,int32_t*);
 bool (*substring)(void*,const MOOriginalPathStringCall*,MOOriginalPathStringRef,int32_t,int32_t,MOOriginalPathStringRef*);
 bool (*get_file_name)(void*,const MOOriginalPathStringCall*,MOOriginalPathStringRef,MOOriginalPathStringRef*);
 bool (*get_file_name_without_extension)(void*,const MOOriginalPathStringCall*,MOOriginalPathStringRef,MOOriginalPathStringRef*);
} MOOriginalPathStringOps;
bool mo_original_path_normalize(const MOOriginalPathStringOps*,const MOOriginalPathStringCall*,MOOriginalPathStringRef*);
bool mo_original_path_get_folder_safe(const MOOriginalPathStringOps*,const MOOriginalPathStringCall*,MOOriginalPathStringRef*);
bool mo_original_path_get_folder(const MOOriginalPathStringOps*,const MOOriginalPathStringCall*,MOOriginalPathStringRef*);
bool mo_original_path_get_filename(const MOOriginalPathStringOps*,const MOOriginalPathStringCall*,bool,MOOriginalPathStringRef*);
#endif
