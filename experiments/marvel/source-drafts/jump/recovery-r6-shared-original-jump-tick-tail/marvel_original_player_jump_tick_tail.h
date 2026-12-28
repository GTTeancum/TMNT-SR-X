#ifndef MARVEL_ORIGINAL_PLAYER_JUMP_TICK_TAIL_H
#define MARVEL_ORIGINAL_PLAYER_JUMP_TICK_TAIL_H
#include "marvel_original_player_jump_tick_sprint.h"
typedef struct MOJumpFSM MOJumpFSM;
typedef struct {
 const MOOriginalJumpOps *shared;
 bool (*owns_tail_boundary)(void*,MOJumpActor*,const MOJumpTickOccurrence*);
 bool (*flying)(void*,MOJumpCharacterInfo*,bool*);
 bool (*is_flying)(void*,MOJumpActor*,bool*);
 bool (*toggle_flying)(void*,MOJumpActor*);
 bool (*fsm_field)(void*,MOJumpActor*,MOJumpFSM**);
 bool (*change_state)(void*,MOJumpFSM*,uint8_t);
 bool (*is_on_ground_virtual)(void*,MOJumpActor*,bool*);
 bool (*should_jump)(void*,MOJumpActor*,bool*);
 bool (*can_quick_toggle_to_flight_hero_virtual)(void*,MOJumpActor*,bool*);
 bool (*handle_jump_attack_virtual)(void*,MOJumpActor*,bool*);
 bool (*check_power_attack_virtual)(void*,MOJumpActor*,bool,bool*);
 bool (*check_special_attack_virtual)(void*,MOJumpActor*,bool,bool*);
} MOOriginalJumpTickTailOps;
/* True = the qualified tail reached actual source return; no joined Tick claim. */
bool marvel_original_player_state_jump_tick_tail(const MOOriginalJumpTickTailOps*,MOJumpActor*,const MOJumpTickOccurrence*);
#endif
