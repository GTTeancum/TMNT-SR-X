#ifndef MARVEL_ORIGINAL_NUMBER_FORMAT_H
#define MARVEL_ORIGINAL_NUMBER_FORMAT_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalNumberFormatRef;
typedef struct {uint64_t source_visit;} MOOriginalNumberFormatCall;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOOriginalNumberFormatCall*,unsigned);
 bool (*read_number_format_cache)(void*,const MOOriginalNumberFormatCall*,uint32_t,MOOriginalNumberFormatRef*);
 bool (*get_installed_ui_culture)(void*,const MOOriginalNumberFormatCall*,MOOriginalNumberFormatRef*);
 bool (*culture_get_number_format)(void*,MOOriginalNumberFormatRef,MOOriginalNumberFormatRef*);
 bool (*number_format_clone)(void*,MOOriginalNumberFormatRef,MOOriginalNumberFormatRef*);
 bool (*cast_number_format_info)(void*,MOOriginalNumberFormatRef,MOOriginalNumberFormatRef*);
 bool (*write_number_format_cache)(void*,const MOOriginalNumberFormatCall*,uint32_t,MOOriginalNumberFormatRef);
 bool (*interned_source_literal)(void*,const MOOriginalNumberFormatCall*,uint32_t,MOOriginalNumberFormatRef*);
 bool (*set_number_decimal_separator)(void*,MOOriginalNumberFormatRef,MOOriginalNumberFormatRef);
} MOOriginalNumberFormatOps;
bool mo_original_helpers_get_number_format(const MOOriginalNumberFormatOps*,const MOOriginalNumberFormatCall*,MOOriginalNumberFormatRef*);
#endif
