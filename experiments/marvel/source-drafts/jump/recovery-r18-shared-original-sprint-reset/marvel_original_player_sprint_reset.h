#ifndef MARVEL_ORIGINAL_PLAYER_SPRINT_RESET_H
#define MARVEL_ORIGINAL_PLAYER_SPRINT_RESET_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOSprintResetOccurrence MOSprintResetOccurrence;
typedef enum {MO_SPRINT_ANALOG_FLICK_TIMER=0x12d5,MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER=0x12d6,MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER=0x12d8,MO_SPRINT_DIR=0x12da} MOSprintFloatField;
typedef enum {MO_SPRINT_ANALOG_CHECK_DOUBLE_TAP=0x12d7,MO_SPRINT_DIGITAL_CHECK_DOUBLE_TAP=0x12d9} MOSprintBoolField;
typedef struct {
 void*ctx;
 bool (*owns_reset)(void*,MOJumpSprint*,const MOSprintResetOccurrence*);
 bool (*write_float)(void*,MOJumpSprint*,MOSprintFloatField,float);
 bool (*write_bool)(void*,MOJumpSprint*,MOSprintBoolField,bool);
} MOOriginalSprintResetOps;
bool marvel_original_player_sprint_reset(const MOOriginalSprintResetOps*,MOJumpSprint*,const MOSprintResetOccurrence*);
#endif
