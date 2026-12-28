#ifndef MARVEL_ORIGINAL_PLAYER_MOVEMENT_REVERSAL_H
#define MARVEL_ORIGINAL_PLAYER_MOVEMENT_REVERSAL_H
#include "marvel_original_player_state_fall.h"
typedef struct MOReversalOccurrence MOReversalOccurrence;
typedef struct {
 const MOOriginalJumpOps*shared;
 const MOOriginalFallOps*fall;
 bool (*owns_reversal)(void*,MOJumpActor*,const MOReversalOccurrence*);
 /* Actual System.Math.Sign(Single): false callback availability on source NaN exception. */
 bool (*math_sign_single)(void*,float,int32_t*);
 bool (*speed_factor_when_reversing)(void*,MOJumpSettings*,float*);
} MOOriginalMovementReversalOps;
bool marvel_original_player_handle_movement_reversal(const MOOriginalMovementReversalOps*,MOJumpActor*,const MOReversalOccurrence*);
#endif
