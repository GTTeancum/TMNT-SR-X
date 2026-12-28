#ifndef MARVEL_ORIGINAL_PLAYER_INFO_USER_VERSION_H
#define MARVEL_ORIGINAL_PLAYER_INFO_USER_VERSION_H
#include "marvel_original_player_info_ctor_prefix.h"
#include "marvel_original_assembly_version.h"
typedef struct {
 const MOOriginalPlayerInfoCtorPrefixOps*local;
 const MOOriginalAssemblyVersionOps*assembly;
 bool (*claim_local_getter)(void*,const MOOriginalPlayerInfoLifecycleCall*,unsigned,unsigned,MOOriginalPlayerInfoLifecycleCall*);
 bool (*read_version_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,int32_t*);
 bool (*get_entry_assembly)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalAssemblyMetadataRef*);
 bool (*claim_version_revision)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalAssemblyMetadataRef,unsigned,unsigned,MOOriginalAssemblyMetadataCall*);
 bool (*convert_string_to_int32)(void*,MOOriginalAssemblyMetadataRef,int32_t*);
} MOOriginalPlayerInfoUserVersionOps;
bool mo_original_player_info_get_user_version(const MOOriginalPlayerInfoUserVersionOps*,const MOOriginalPlayerInfoLifecycleCall*,int32_t*);
#endif
