#ifndef MARVEL_ORIGINAL_GAME_PLAYER_INFO_METADATA_H
#define MARVEL_ORIGINAL_GAME_PLAYER_INFO_METADATA_H
#include "marvel_original_player_lifecycle_properties.h"
typedef struct {MOJumpPlayerInfo*info;uint64_t source_visit;} MOGamePlayerInfoMetadataCall;
typedef enum {MO_GAME_PLAYER_CURRENT_HERO_INDEX=0x019d,MO_GAME_PLAYER_HERO_LIMIT=0x019f} MOGamePlayerInfoIntField;
typedef struct {
 void*ctx;
 bool (*owns_body)(void*,const MOGamePlayerInfoMetadataCall*,unsigned);
 bool (*read_int_field)(void*,const MOGamePlayerInfoMetadataCall*,MOGamePlayerInfoIntField,int32_t*);
 bool (*read_just_swapped_field)(void*,const MOGamePlayerInfoMetadataCall*,bool*);
} MOOriginalGamePlayerInfoMetadataOps;
bool mo_original_game_player_info_get_current_hero_index(const MOOriginalGamePlayerInfoMetadataOps*,const MOGamePlayerInfoMetadataCall*,int32_t*);
bool mo_original_game_player_info_get_hero_limit(const MOOriginalGamePlayerInfoMetadataOps*,const MOGamePlayerInfoMetadataCall*,int32_t*);
bool mo_original_game_player_info_get_just_swapped(const MOOriginalGamePlayerInfoMetadataOps*,const MOGamePlayerInfoMetadataCall*,bool*);
typedef struct {
 const MOOriginalPlayerLifecyclePropertyOps*player;
 const MOOriginalGamePlayerInfoMetadataOps*game;
 bool (*claim_player_child)(void*,const MOPlayerLifecyclePropertyCall*,unsigned,unsigned,MOPlayerLifecyclePropertyCall*);
 bool (*claim_game_info_child)(void*,const MOPlayerLifecyclePropertyCall*,MOJumpPlayerInfo*,unsigned,unsigned,MOGamePlayerInfoMetadataCall*);
} MOOriginalPlayerCurrentHeroReadOps;
bool mo_original_player_get_is_current_hero(const MOOriginalPlayerCurrentHeroReadOps*,const MOPlayerLifecyclePropertyCall*,bool*);
#endif
