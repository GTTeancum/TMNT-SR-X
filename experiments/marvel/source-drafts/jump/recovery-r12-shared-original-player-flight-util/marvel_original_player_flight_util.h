#ifndef MARVEL_ORIGINAL_PLAYER_FLIGHT_UTIL_H
#define MARVEL_ORIGINAL_PLAYER_FLIGHT_UTIL_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOFlightOccurrence MOFlightOccurrence;
typedef enum {MO_FLIGHT_IS_ON_GROUND,MO_FLIGHT_CAN_QUICK_TOGGLE_PLAYER,MO_FLIGHT_CAN_QUICK_TOGGLE_WEB,MO_FLIGHT_GROUND_POSITION,MO_FLIGHT_FLOOR_OFFSET,MO_FLIGHT_TOGGLE} MOFlightMethod;
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_method)(void*,MOJumpActor*,const MOFlightOccurrence*,MOFlightMethod);
 bool (*actor2d_is_on_ground_base)(void*,MOJumpActor*,bool*);
 bool (*get_is_flying)(void*,MOJumpActor*,bool*);
 bool (*set_is_flying)(void*,MOJumpActor*,bool);
 bool (*floor_height_ignoring_pits)(void*,MOJumpBody*,float*);
 bool (*flight_floor_offset)(void*,MOJumpSettings*,float*);
 bool (*setup_flying_speeds)(void*,MOJumpActor*);
} MOOriginalPlayerFlightOps;
bool marvel_original_player_is_on_ground(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*,bool*);
bool marvel_original_player_can_quick_toggle_to_flight_hero(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*,bool*);
bool marvel_original_web_can_quick_toggle_to_flight_hero(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*,bool*);
bool marvel_original_player_ground_position(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*,MOJumpVec3*);
bool marvel_original_player_flight_floor_offset(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*,float*);
bool marvel_original_player_toggle_flying(const MOOriginalPlayerFlightOps*,MOJumpActor*,const MOFlightOccurrence*);
#endif
