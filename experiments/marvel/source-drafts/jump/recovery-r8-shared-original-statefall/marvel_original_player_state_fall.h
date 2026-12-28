#ifndef MARVEL_ORIGINAL_PLAYER_STATE_FALL_H
#define MARVEL_ORIGINAL_PLAYER_STATE_FALL_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOFallOccurrence MOFallOccurrence;
typedef enum {MO_FALL_ENTER=0,MO_FALL_TICK=1,MO_FALL_EXIT=4} MOFallPhase;
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_fall_occurrence)(void*,MOJumpActor*,const MOFallOccurrence*,MOFallPhase,float);
 bool (*jump_down_anim)(void*,MOJumpActor*,MOJumpAnimation**);
 bool (*jump_apex_anim)(void*,MOJumpActor*,MOJumpAnimation**);
 bool (*read_max_speed)(void*,MOJumpDisplacement*,MOJumpVec3*);
 bool (*gravity_max_speed_virtual)(void*,MOJumpActor*,float*);
 bool (*write_max_speed)(void*,MOJumpDisplacement*,MOJumpVec3);
 bool (*is_spawn_dropping_in)(void*,MOJumpActor*,bool*);
 bool (*read_collision_mask)(void*,MOJumpBody*,uint32_t*);
 bool (*write_collision_mask)(void*,MOJumpBody*,uint32_t);
 bool (*write_camera_top)(void*,MOJumpBody*,bool);
 bool (*write_local_timer)(void*,MOJumpActor*,float);
 bool (*update_fall)(void*,MOJumpActor*,const char*,const char*,float);
 bool (*clear_override_deceleration_nullable)(void*,MOJumpDisplacement*);
} MOOriginalFallOps;
/* Three nonempty #9782 source phases; actual UpdateFall owner remains external. */
bool marvel_original_player_state_fall(const MOOriginalFallOps*,MOJumpActor*,const MOFallOccurrence*,MOFallPhase,float);
#endif
