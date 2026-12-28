#ifndef MARVEL_ORIGINAL_PLAYER_RESET_UTIL_H
#define MARVEL_ORIGINAL_PLAYER_RESET_UTIL_H
#include "marvel_original_player_start_state.h"
#include "marvel_original_camera_target_lifecycle.h"
typedef struct MOClearAllOccurrence MOClearAllOccurrence;
typedef struct MOCameraTargetOccurrence MOCameraTargetOccurrence;
typedef struct {
 const MOOriginalClearOps*clear;
 bool (*owns_clear_all)(void*,MOJumpActor*,const MOClearAllOccurrence*,const MOOriginalClearOps*);
 bool (*array_length)(void*,MOActionBuffer*,int32_t*);
 bool (*write_attack_hold_timer)(void*,MOJumpActor*,float);
 bool (*write_attack_force_release)(void*,MOJumpActor*,bool);
 bool (*write_power_force_release)(void*,MOJumpActor*,bool);
} MOOriginalPlayerClearAllOps;
bool marvel_original_player_clear_back_buffers(const MOOriginalPlayerClearAllOps*,MOJumpActor*,const MOClearAllOccurrence*);
typedef struct {
 const MOOriginalPlayerWaitForLoadOps*wait;
 const MarvelOriginalCameraTargetOps*camera_target;
 bool (*owns_add_as_camera_target)(void*,MOJumpActor*,const MOCameraTargetOccurrence*);
 bool (*current_camera)(void*,MOStartScene*,MarvelOriginalRepresentativeRef*);
 bool (*claim_add_target)(void*,MOJumpActor*,const MOCameraTargetOccurrence*,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraTargetOps*,MarvelOriginalRepresentativeRef*);
} MOOriginalPlayerCameraTargetOps;
bool marvel_original_player_add_as_camera_target(const MOOriginalPlayerCameraTargetOps*,MOJumpActor*,const MOCameraTargetOccurrence*);
#endif
