#ifndef MARVEL_ORIGINAL_ASSEMBLY_ATTRIBUTE_H
#define MARVEL_ORIGINAL_ASSEMBLY_ATTRIBUTE_H
#include "marvel_original_assembly_version.h"
typedef struct {
 MOOriginalAssemblyMetadataRef assembly;
 uint64_t source_visit;
 MOOriginalAssemblyMetadataRef type_handle,selector;
} MOOriginalAssemblyAttributeCall;
typedef struct {
 void*ctx;
 bool (*owns_closed_generic_body)(void*,const MOOriginalAssemblyAttributeCall*,unsigned);
 bool (*type_from_handle)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*get_custom_attribute)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*unbox_any_t)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*box_t)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*invoke_selector)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*interned_empty_string)(void*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef*);
} MOOriginalAssemblyAttributeOps;
bool mo_original_assembly_info_get_assembly_attribute(const MOOriginalAssemblyAttributeOps*,const MOOriginalAssemblyAttributeCall*,MOOriginalAssemblyMetadataRef*);
#endif
