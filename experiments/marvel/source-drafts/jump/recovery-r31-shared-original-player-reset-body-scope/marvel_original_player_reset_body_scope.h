#ifndef MARVEL_ORIGINAL_PLAYER_RESET_BODY_SCOPE_H
#define MARVEL_ORIGINAL_PLAYER_RESET_BODY_SCOPE_H
#include "marvel_original_player_reset_prefix.h"
#include "marvel_original_rigid_body_collision_properties.h"
typedef struct {
 const MOOriginalJumpOps *shared;
 const MOOriginalRigidBodyCollisionOps *rigid;
 bool (*owns_reset_phase)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,unsigned);
 bool (*claim_body_ref)(void*,MOJumpActor*,const MOPlayerResetOccurrence*,MOJumpBody*,unsigned,unsigned,MOOriginalRigidBodyRef*);
} MOOriginalPlayerResetBodyScopeOps;
bool mo_original_player_reset_collision_fields(const MOOriginalPlayerResetBodyScopeOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
bool mo_original_player_reset_boundary_x(const MOOriginalPlayerResetBodyScopeOps*,MOJumpActor*,const MOPlayerResetOccurrence*);
#endif
