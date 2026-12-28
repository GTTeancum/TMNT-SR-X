#ifndef MARVEL_ORIGINAL_PLAYER_RESET_MIDDLE_H
#define MARVEL_ORIGINAL_PLAYER_RESET_MIDDLE_H
#include "marvel_original_player_reset_prefix.h"
#include "marvel_original_player_team_swap_target_set.h"
#include "marvel_original_player_reset_util.h"
#include "marvel_original_combat_ring_reset.h"
#include "marvel_original_player_handle_movement_tail.h"
typedef struct {
 const MOOriginalTeamSwapTargetSetOps *team_swap;
 const MOOriginalPlayerClearAllOps *clear_all;
 const MOOriginalCombatRingResetOps *ring_reset;
 const MOOriginalHandleMovementTailOps *movement_fields;
 bool (*owns_reset_middle)(void*,MOJumpActor*,const MOPlayerResetOccurrence*);
 bool (*claim_team_swap_set)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOOriginalTeamSwapTargetSetOps*,const MOTeamSwapTargetOccurrence**);
 bool (*claim_clear_all)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,const MOOriginalPlayerClearAllOps*,const MOClearAllOccurrence**);
 bool (*get_combat_ring)(void*,MOJumpActor*,MOCombatRing**);
 bool (*claim_ring_reset)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,MOCombatRing*,const MOOriginalCombatRingResetOps*,const MORingResetOccurrence**);
} MOOriginalPlayerResetMiddleOps;
bool mo_original_player_reset_middle(const MOOriginalPlayerResetMiddleOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
#endif
