#ifndef MARVEL_ORIGINAL_PLAYER_TEAM_SWAP_TARGET_SET_H
#define MARVEL_ORIGINAL_PLAYER_TEAM_SWAP_TARGET_SET_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOTeamSwapTargetOccurrence MOTeamSwapTargetOccurrence;
typedef struct MOTeamSwapEnemy MOTeamSwapEnemy;
typedef struct {
 const MOOriginalJumpOps*shared;
 bool (*owns_set_target)(void*,MOJumpActor*,const MOTeamSwapTargetOccurrence*,MOTeamSwapEnemy*);
 bool (*write_target_field)(void*,MOJumpActor*,MOTeamSwapEnemy*);
 bool (*read_target_field)(void*,MOJumpActor*,MOTeamSwapEnemy**);
 bool (*team_swap_target_timer)(void*,MOJumpSettings*,float*);
 bool (*write_target_timer_field)(void*,MOJumpActor*,float);
} MOOriginalTeamSwapTargetSetOps;
bool marvel_original_player_set_team_swap_target(const MOOriginalTeamSwapTargetSetOps*,MOJumpActor*,const MOTeamSwapTargetOccurrence*,MOTeamSwapEnemy*);
#endif
