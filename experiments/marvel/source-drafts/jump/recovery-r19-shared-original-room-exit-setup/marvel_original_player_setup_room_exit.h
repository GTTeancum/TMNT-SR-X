#ifndef MARVEL_ORIGINAL_PLAYER_SETUP_ROOM_EXIT_H
#define MARVEL_ORIGINAL_PLAYER_SETUP_ROOM_EXIT_H
#include "marvel_original_player_jump_ctor.h"
#include "marvel_original_player_should_jump.h"
typedef struct MORoomExitOccurrence MORoomExitOccurrence;
typedef struct MORoomExitActiveScene MORoomExitActiveScene;
typedef struct {int32_t x,y,width,height;} MORoomExitRect;
typedef struct {
 const MOOriginalJumpOps*shared;
 const MOSJOps*room_exit;
 bool (*owns_setup_room_exit)(void*,MOJumpActor*,const MORoomExitOccurrence*);
 bool (*position2d)(void*,MOJumpActor*,MOJumpVec2*);
 bool (*active_scene)(void*,MORoomExitActiveScene**);
 bool (*playfield_size)(void*,MORoomExitActiveScene*,MOJumpVec2*);
 bool (*room_exit_step_zone)(void*,const void*,MORoomExitRect*);
 bool (*random_in_zone)(void*,MORoomExitRect,MOJumpVec2*);
 bool (*write_room_exit_step)(void*,MOJumpActor*,int32_t);
 bool (*write_room_exit_target)(void*,MOJumpActor*,MOJumpVec2);
 bool (*room_exit_keep_previous_y)(void*,const void*,bool*);
 bool (*read_room_exit_target)(void*,MOJumpActor*,MOJumpVec2*);
} MOOriginalRoomExitSetupOps;
bool marvel_original_player_setup_room_exit_step(const MOOriginalRoomExitSetupOps*,MOJumpActor*,const MORoomExitOccurrence*);
#endif
