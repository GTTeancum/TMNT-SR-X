#ifndef MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_TAIL_H
#include "marvel_original_player_handle_movement.h"
#include "marvel_original_player_state_fall.h"
typedef struct {
 const MOOriginalHandleMovementOps*prefix;
 const MOOriginalJumpTickBodyOps*body;
 const MOOriginalJumpTickSprintOps*sprint;
 const MOOriginalFallOps*fall;
 bool (*owns_tail_boundary)(void*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool,MOJumpVec2);
 bool (*vector2_inequality)(void*,MOJumpVec2,MOJumpVec2,bool*);
 bool (*write_last_movement_flip)(void*,MOJumpActor*,bool);
 bool (*horizontal_flipped_virtual)(void*,MOJumpActor*,bool*);
 bool (*idle_anim_name_virtual)(void*,MOJumpActor*,const char**);
 bool (*vector3_unit_x)(void*,MOJumpVec3*);
 bool (*vector3_multiply_scalar)(void*,MOJumpVec3,float,MOJumpVec3*);
 bool (*vector3_add)(void*,MOJumpVec3,MOJumpVec3,MOJumpVec3*);
 bool (*turn_to_face_position_virtual)(void*,MOJumpActor*,MOJumpVec3);
 bool (*is_turning_around)(void*,MOJumpActor*,bool*);
 bool (*set_horizontal_flipped_virtual)(void*,MOJumpActor*,bool);
 bool (*handle_movement_reversal)(void*,MOJumpActor*);
} MOOriginalHandleMovementTailOps;
bool marvel_original_player_handle_movement_tail(const MOOriginalHandleMovementTailOps*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool,MOJumpVec2,bool*);
#endif
