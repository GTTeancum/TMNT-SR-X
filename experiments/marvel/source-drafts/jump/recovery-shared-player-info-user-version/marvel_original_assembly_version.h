#ifndef MARVEL_ORIGINAL_ASSEMBLY_VERSION_H
#define MARVEL_ORIGINAL_ASSEMBLY_VERSION_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalAssemblyMetadataRef;
typedef struct {MOOriginalAssemblyMetadataRef assembly;uint64_t source_visit;} MOOriginalAssemblyMetadataCall;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOOriginalAssemblyMetadataCall*,unsigned);
 bool (*claim_version_child)(void*,const MOOriginalAssemblyMetadataCall*,unsigned,unsigned,MOOriginalAssemblyMetadataCall*);
 bool (*get_assembly_name)(void*,const MOOriginalAssemblyMetadataCall*,MOOriginalAssemblyMetadataRef*);
 bool (*assembly_name_version)(void*,MOOriginalAssemblyMetadataRef,MOOriginalAssemblyMetadataRef*);
 bool (*get_version_revision)(void*,MOOriginalAssemblyMetadataRef,int32_t*);
 bool (*int32_to_string)(void*,int32_t,MOOriginalAssemblyMetadataRef*);
} MOOriginalAssemblyVersionOps;
bool mo_original_assembly_info_version(const MOOriginalAssemblyVersionOps*,const MOOriginalAssemblyMetadataCall*,MOOriginalAssemblyMetadataRef*);
bool mo_original_assembly_info_version_revision(const MOOriginalAssemblyVersionOps*,const MOOriginalAssemblyMetadataCall*,MOOriginalAssemblyMetadataRef*);
#endif
