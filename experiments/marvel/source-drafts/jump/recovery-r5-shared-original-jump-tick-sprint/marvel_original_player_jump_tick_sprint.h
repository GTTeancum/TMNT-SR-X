#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_TICK_SPRINT_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_TICK_SPRINT_H
#include "marvel_original_player_jump_tick_body.h"
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_movement_boundary)(void*,MOJumpActor*,const MOJumpTickOccurrence*);
 bool (*vector2_unit_x)(void*,MOJumpVec2*);
 bool (*scalar_multiply_vector2)(void*,float,MOJumpVec2,MOJumpVec2*);
 bool (*vector2_multiply_scalar)(void*,MOJumpVec2,float,MOJumpVec2*);
 bool (*gravity_max_speed_virtual)(void*,MOJumpActor*,float*);
 bool (*write_max_speed)(void*,MOJumpDisplacement*,MOJumpVec3);
} MOOriginalJumpTickSprintOps;
/* True only reaches IL037a; not a completed Tick. */
bool marvel_original_player_state_jump_tick_sprint(const MOOriginalJumpTickSprintOps*,MOJumpActor*,const MOJumpTickOccurrence*);
typedef struct MOUpdateFallOccurrence MOUpdateFallOccurrence;
bool marvel_original_player_update_fall_air_sprint(const MOOriginalJumpTickSprintOps*,MOJumpActor*,const MOUpdateFallOccurrence*,bool (*owns_movement)(void*,MOJumpActor*,const MOUpdateFallOccurrence*),bool *moved,bool *initial_sprint);
#endif
