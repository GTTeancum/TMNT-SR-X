#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_TICK_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_TICK_H
#include "marvel_original_player_jump_tick_tail.h"
typedef enum {
 MO_JUMP_TICK_ENTRY=0x01b5, MO_JUMP_TICK_BODY=0x023d,
 MO_JUMP_TICK_SPRINT=0x02d9, MO_JUMP_TICK_TAIL=0x037a
} MOJumpTickBoundary;
typedef enum { MO_JUMP_TICK_PREFIX_RETURN,MO_JUMP_TICK_TAIL_RETURN } MOJumpTickReturn;
typedef struct {
 const MOOriginalJumpTickPrefixOps *prefix;
 const MOOriginalJumpTickBodyOps *body;
 const MOOriginalJumpTickSprintOps *sprint;
 const MOOriginalJumpTickTailOps *tail;
 /* External actual source occurrence owner. No fabricated game/FSM state. */
 bool (*claim_tick)(void*,MOJumpActor*,const MOJumpTickOccurrence*,float);
 bool (*advance_boundary)(void*,MOJumpActor*,const MOJumpTickOccurrence*,MOJumpTickBoundary,MOJumpTickBoundary);
 bool (*finish_return)(void*,MOJumpActor*,const MOJumpTickOccurrence*,MOJumpTickReturn);
} MOOriginalJumpTickOps;
/* True only when all reached source calls complete and actual occurrence owner
 * recorded return. Failure may follow prior writes, never replay. */
bool marvel_original_player_state_jump_tick(const MOOriginalJumpTickOps*,MOJumpActor*,const MOJumpTickOccurrence*,float);
#endif
