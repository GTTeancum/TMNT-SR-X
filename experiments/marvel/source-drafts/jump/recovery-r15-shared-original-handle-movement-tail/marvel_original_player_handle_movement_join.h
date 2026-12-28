#ifndef MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_JOIN_H
#define MARVEL_ORIGINAL_PLAYER_HANDLE_MOVEMENT_JOIN_H
#include "marvel_original_player_handle_movement_tail.h"
typedef struct {
 const MOOriginalHandleMovementTailOps*tail;
 bool (*claim_handle_movement)(void*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool);
 bool (*advance_tail)(void*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool,MOJumpVec2);
 bool (*finish_return)(void*,MOJumpActor*,const MOMovementOccurrence*,bool);
} MOOriginalHandleMovementJoinOps;
bool marvel_original_player_handle_movement(const MOOriginalHandleMovementJoinOps*,MOJumpActor*,const MOMovementOccurrence*,float,bool,bool,bool*);
#endif
