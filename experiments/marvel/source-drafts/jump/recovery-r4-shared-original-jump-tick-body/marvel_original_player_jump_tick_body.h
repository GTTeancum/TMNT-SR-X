#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_TICK_BODY_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_TICK_BODY_H
#include "marvel_original_player_jump_tick_prefix.h"
typedef struct MOJumpAnimator MOJumpAnimator;
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_body_boundary)(void*,MOJumpActor*,const MOJumpTickOccurrence*);
 bool (*gravity_acceleration_virtual)(void*,MOJumpActor*,float*);
 bool (*jump_peak_required_speed)(void*,MOJumpSettings*,float*);
 bool (*animator)(void*,MOJumpActor*,MOJumpAnimator**);
 bool (*current_animation_name)(void*,MOJumpAnimator*,const char**);
 bool (*string_equality)(void*,const char*,const char*,bool*);
 bool (*jump_apex_anim)(void*,MOJumpActor*,MOJumpAnimation**);
} MOOriginalJumpTickBodyOps;
/* True means reached IL02d9 only; failed callbacks preserve reached writes. */
bool marvel_original_player_state_jump_tick_body(const MOOriginalJumpTickBodyOps*,MOJumpActor*,const MOJumpTickOccurrence*);
#endif
