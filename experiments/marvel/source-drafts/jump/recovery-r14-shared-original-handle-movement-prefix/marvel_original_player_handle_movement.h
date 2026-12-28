#ifndef MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_H
#define MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_H
#include "marvel_original_player_jump_tick_tail.h"
#include "marvel_original_player_flight_util.h"
typedef struct MOMovementOccurrence MOMovementOccurrence;
typedef struct {
 const MOOriginalJumpOps *shared;
 const MOOriginalJumpTickTailOps *tail;
 const MOOriginalPlayerFlightOps *flight;
 bool (*owns_handle_movement)(void*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool);
 bool (*jump_move_acceleration)(void*,MOJumpSettings*,float*);
 bool (*is_sprinting)(void*,MOJumpActor*,bool*);
 bool (*current_walk_acceleration)(void*,MOJumpActor*,float*);
 bool (*current_run_acceleration)(void*,MOJumpActor*,float*);
 bool (*has_control_virtual)(void*,MOJumpActor*,bool*);
 bool (*vector2_zero)(void*,MOJumpVec2*);
 bool (*update_flying_movement_speeds)(void*,MOJumpActor*,float,bool,float);
} MOOriginalHandleMovementOps;
bool marvel_original_player_handle_movement_prefix(const MOOriginalHandleMovementOps*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool,MOJumpVec2*);
#endif
