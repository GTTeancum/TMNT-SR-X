#ifndef MARVEL_ORIGINAL_PLAYER_INFO_LIFECYCLE_H
#define MARVEL_ORIGINAL_PLAYER_INFO_LIFECYCLE_H
#include <stdbool.h>
#include <stdint.h>
typedef uint64_t MOOriginalPlayerInfoRef;
typedef uint64_t MOOriginalPlayerInfoStringRef;
typedef struct {MOOriginalPlayerInfoRef info;uint64_t source_visit;} MOOriginalPlayerInfoLifecycleCall;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOOriginalPlayerInfoLifecycleCall*,unsigned);
 bool (*claim_child)(void*,const MOOriginalPlayerInfoLifecycleCall*,unsigned,unsigned,MOOriginalPlayerInfoLifecycleCall*);
 bool (*read_ready_context_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef*);
 bool (*write_ready_context_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef);
 bool (*string_length)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef,int32_t*);
 bool (*interned_empty_string)(void*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef*);
 bool (*read_started_game_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
 bool (*write_started_game_field)(void*,const MOOriginalPlayerInfoLifecycleCall*,bool);
} MOOriginalPlayerInfoLifecycleOps;
bool mo_original_player_info_get_ready_context(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef*);
bool mo_original_player_info_set_ready_context(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*,MOOriginalPlayerInfoStringRef);
bool mo_original_player_info_get_ready(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
bool mo_original_player_info_reset_ready(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*);
bool mo_original_player_info_get_started_game(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*,bool*);
bool mo_original_player_info_set_started_game(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*,bool);
bool mo_original_player_info_base_reset(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*);
bool mo_original_player_info_base_start_game(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*);
bool mo_original_player_info_base_reset_in_between_levels(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*);
bool mo_original_player_info_base_start_level(const MOOriginalPlayerInfoLifecycleOps*,const MOOriginalPlayerInfoLifecycleCall*);
#endif
