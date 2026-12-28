#ifndef MARVEL_ORIGINAL_PLAYER_SPRINT_START_H
#define MARVEL_ORIGINAL_PLAYER_SPRINT_START_H
#include "marvel_original_player_sprint_reset.h"
#include "marvel_source_input_direction.h"
typedef struct MOSprintStartOccurrence MOSprintStartOccurrence;
typedef struct {
 const MOOriginalSprintResetOps*fields;
 bool (*owns_start)(void*,MOJumpSprint*,const MOSprintStartOccurrence*,MOJumpController*,const MOOriginalSprintResetOps*);
 bool (*movement_analog)(void*,MOJumpController*,const MarvelSourceDirectionId**);
 bool (*movement_digital)(void*,MOJumpController*,const MarvelSourceDirectionId**);
 bool (*get_direction)(void*,MOJumpController*,const MarvelSourceDirectionId*,bool,bool,MOJumpVec2*);
 bool (*static_sprint_on_analog_flick)(void*,bool*);
 bool (*game_settings)(void*,MOJumpSettings**);
 bool (*sprint_analog_flick_time)(void*,MOJumpSettings*,float*);
 bool (*sprint_analog_double_tap_time)(void*,MOJumpSettings*,float*);
 bool (*sprint_digital_double_tap_time)(void*,MOJumpSettings*,float*);
 bool (*math_sign_single)(void*,float,int32_t*);
} MOOriginalSprintStartOps;
bool marvel_original_player_sprint_start(const MOOriginalSprintStartOps*,MOJumpSprint*,const MOSprintStartOccurrence*,MOJumpController*);
#endif
