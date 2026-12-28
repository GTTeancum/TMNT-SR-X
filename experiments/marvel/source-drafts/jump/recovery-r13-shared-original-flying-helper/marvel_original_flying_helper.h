#ifndef MARVEL_ORIGINAL_FLYING_HELPER_H
#define MARVEL_ORIGINAL_FLYING_HELPER_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOFlyingCharacter MOFlyingCharacter;
typedef struct MOFlyingInterface MOFlyingInterface;
typedef struct MOFlyingOccurrence MOFlyingOccurrence;
typedef struct {
 void*ctx;
 bool (*owns_setup)(void*,MOFlyingCharacter*,const MOFlyingOccurrence*);
 bool (*try_as_iflying)(void*,MOFlyingCharacter*,MOFlyingInterface**);
 bool (*iflying_is_flying_virtual)(void*,MOFlyingInterface*,bool*);
 bool (*body_component_virtual)(void*,MOFlyingCharacter*,MOJumpBody**);
 bool (*displacement)(void*,MOJumpBody*,MOJumpDisplacement**);
 bool (*read_acceleration)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*write_acceleration)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*read_speed)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*write_speed)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*read_max_speed)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*write_max_speed)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*gravity_acceleration_virtual)(void*,MOFlyingCharacter*,float*);
 bool (*gravity_max_speed_virtual)(void*,MOFlyingCharacter*,float*);
 bool (*game_settings)(void*,MOJumpSettings**);
 bool (*jump_impulse)(void*,MOJumpSettings*,float*);
 bool (*owns_stop_horizontal)(void*,MOFlyingCharacter*,const MOFlyingOccurrence*,float);
 bool (*owns_update_flying)(void*,MOFlyingCharacter*,const MOFlyingOccurrence*,float,bool,float);
 bool (*flying_drag_acceleration)(void*,MOJumpSettings*,float*);
 bool (*flying_drag_deceleration)(void*,MOJumpSettings*,float*);
 bool (*iflying_flight_floor_offset_virtual)(void*,MOFlyingInterface*,float*);
 bool (*floor_height_ignoring_pits)(void*,MOJumpBody*,float*);
 bool (*position_virtual)(void*,MOFlyingCharacter*,MOJumpVec3*);
 bool (*flying_z_max_speed)(void*,MOJumpSettings*,float*);
 bool (*flying_z_acceleration)(void*,MOJumpSettings*,float*);
} MOOriginalFlyingHelperOps;
bool marvel_original_flying_helper_setup_speeds(const MOOriginalFlyingHelperOps*,MOFlyingCharacter*,const MOFlyingOccurrence*);
bool marvel_original_flying_helper_stop_horizontal(const MOOriginalFlyingHelperOps*,MOFlyingCharacter*,const MOFlyingOccurrence*,float);
bool marvel_original_flying_helper_update_movement_speeds(const MOOriginalFlyingHelperOps*,MOFlyingCharacter*,const MOFlyingOccurrence*,float,bool,float);
#endif
