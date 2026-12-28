#ifndef MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_H
#define MARVEL_ORIGINAL_PLAYER_UPDATE_FALL_H
#include "marvel_original_player_state_fall.h"
#include "marvel_original_player_jump_tick_tail.h"
typedef enum {MO_UPDATE_FALL_UNAVAILABLE=-1,MO_UPDATE_FALL_SOURCE_RETURN=0,MO_UPDATE_FALL_REACHED_SPRINT_UPDATE=1} MOUpdateFallResult;
typedef struct {
 const MOOriginalJumpTickPrefixOps *prefix;
 const MOOriginalJumpTickBodyOps *body;
 const MOOriginalJumpTickSprintOps *sprint;
 const MOOriginalJumpTickTailOps *tail;
 const MOOriginalFallOps *fall;
 bool (*owns_update_fall)(void*,MOJumpActor*,const MOUpdateFallOccurrence*,const char*,const char*,float);
 bool (*owns_air_movement)(void*,MOJumpActor*,const MOUpdateFallOccurrence*);
 bool (*local_timer)(void*,MOJumpActor*,float*);
 bool (*animator_finished)(void*,MOJumpAnimator*,bool*);
} MOOriginalUpdateFallOps;
/* #9783 IL0000–0122; moved valid only at IL0123. Actual source phase required. */
MOUpdateFallResult marvel_original_player_update_fall_prefix(const MOOriginalUpdateFallOps*,MOJumpActor*,const MOUpdateFallOccurrence*,const char*down,const char*apex,float delta,bool*moved);
#endif
