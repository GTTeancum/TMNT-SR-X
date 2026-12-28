#ifndef MARVEL_ORIGINAL_PLAYER_SPAWN_IN_H
#define MARVEL_ORIGINAL_PLAYER_SPAWN_IN_H
#include "marvel_original_player_start_state.h"
#include "marvel_original_player_movement_getters.h"
typedef struct MOSpawnInOccurrence MOSpawnInOccurrence;
typedef struct MOEnginePlayerInfo MOEnginePlayerInfo;
typedef struct MOSpawnPlayfield MOSpawnPlayfield;
typedef struct MOSpawnHeightmapInfo MOSpawnHeightmapInfo;
typedef struct MOSpawnAudioManager MOSpawnAudioManager;
typedef struct MOSpawnSoundID MOSpawnSoundID;
typedef struct {
 const MOOriginalPlayerWaitForLoadOps*wait;
 bool (*owns_spawn_in)(void*,MOJumpActor*,const MOSpawnInOccurrence*,MOEnginePlayerInfo*,bool,bool);
 bool (*playfield)(void*,MOStartScene*,MOSpawnPlayfield**);
 bool (*position2d)(void*,MOJumpActor*,MOJumpVec2*);
 bool (*height_at_pos)(void*,MOSpawnPlayfield*,MOJumpVec2,MOSpawnHeightmapInfo**);
 bool (*height)(void*,MOSpawnHeightmapInfo*,int16_t*);
 bool (*write_spawn_dropping_in)(void*,MOJumpActor*,bool);
 bool (*read_spawn_dropping_in)(void*,MOJumpActor*,bool*);
 bool (*cast_game_player_info)(void*,MOEnginePlayerInfo*,MOJumpPlayerInfo**);
 bool (*set_player_info_virtual)(void*,MOJumpActor*,MOJumpPlayerInfo*);
 bool (*player_info_current_hero)(void*,MOJumpPlayerInfo*,MOJumpHeroInfo**);
 bool (*hero_info_field)(void*,MOJumpActor*,MOJumpHeroInfo**);
 bool (*audio_manager_singleton)(void*,MOSpawnAudioManager**);
 bool (*spawn_sound)(void*,MOJumpCharacterInfo*,MOSpawnSoundID**);
 bool (*play_sound_virtual)(void*,MOSpawnAudioManager*,MOSpawnSoundID*,int32_t);
 bool (*claim_select_start_state)(void*,MOJumpActor*,const MOSpawnInOccurrence*,const MOStartStateOccurrence**);
} MOOriginalPlayerSpawnInOps;
bool marvel_original_player_spawn_in(const MOOriginalPlayerSpawnInOps*,MOJumpActor*,const MOSpawnInOccurrence*,MOEnginePlayerInfo*,bool,bool);
#endif
