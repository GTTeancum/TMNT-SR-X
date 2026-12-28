#ifndef MARVEL_ORIGINAL_PLAYER_INFO_CTOR_PREFIX_H
#define MARVEL_ORIGINAL_PLAYER_INFO_CTOR_PREFIX_H
#include "marvel_original_player_info_lifecycle.h"
typedef struct {
 const MOOriginalPlayerInfoLifecycleOps*life;
 bool (*write_local_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,bool);
 bool (*read_local_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
 bool (*write_player_id_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,uint8_t);
 bool (*read_player_id_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,uint8_t*);
 bool (*base_object_ctor)(void*,const MOOriginalPlayerInfoLifecycleCall*);
} MOOriginalPlayerInfoCtorPrefixOps;
bool mo_original_player_info_ctor_prefix(const MOOriginalPlayerInfoCtorPrefixOps*,const MOOriginalPlayerInfoLifecycleCall*,int32_t,uint8_t);
bool mo_original_player_info_get_is_local(const MOOriginalPlayerInfoCtorPrefixOps*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
bool mo_original_player_info_get_is_network(const MOOriginalPlayerInfoCtorPrefixOps*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
bool mo_original_player_info_get_player_id(const MOOriginalPlayerInfoCtorPrefixOps*,const MOOriginalPlayerInfoLifecycleCall*,uint8_t*);
bool mo_original_player_info_force_player_id(const MOOriginalPlayerInfoCtorPrefixOps*,const MOOriginalPlayerInfoLifecycleCall*,uint8_t);
#endif
