#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_TICK_PREFIX_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_TICK_PREFIX_H
#include "marvel_original_player_jump_ctor.h"
typedef struct MOJumpTickOccurrence MOJumpTickOccurrence;
typedef struct MOJumpCutscene MOJumpCutscene;
typedef enum {MO_JUMP_TICK_UNAVAILABLE=-1,MO_JUMP_TICK_SOURCE_RETURN=0,MO_JUMP_TICK_REACHED_BODY_BOUNDARY=1} MOJumpTickPrefixResult;
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_base_tick)(void*,MOJumpActor*,const MOJumpTickOccurrence*,float);
 bool (*check_hero_swap)(void*,MOJumpActor*,bool*);
 bool (*check_heavy_attack_virtual)(void*,MOJumpActor*,float,bool,bool,bool*);
 bool (*read_float)(void*,MOJumpActor*,MOJumpFloatField,float*);
 bool (*is_just_triggered)(void*,MOJumpActor*,MOJumpAction*,bool*);
 bool (*current_cutscene)(void*,MOJumpActor*,MOJumpCutscene**);
 bool (*do_double_jump_virtual)(void*,MOJumpActor*);
} MOOriginalJumpTickPrefixOps;
/* Original #9781 Tick IL01b5..023c only; reached body boundary does not mean
 * whole original Tick completed. No retry of reached partial callback effects. */
MOJumpTickPrefixResult marvel_original_player_state_jump_tick_prefix(const MOOriginalJumpTickPrefixOps*,MOJumpActor*,const MOJumpTickOccurrence*,float);
#endif
