#ifndef MARVEL_ORIGINAL_PLAYER_START_STATE_H
#define MARVEL_ORIGINAL_PLAYER_START_STATE_H
#include "marvel_original_player_jump_tick_tail.h"
typedef struct MOStartStateOccurrence MOStartStateOccurrence;
typedef struct MOWaitForLoadOccurrence MOWaitForLoadOccurrence;
typedef struct MOStartContextManager MOStartContextManager;
typedef struct MOStartScene MOStartScene;
typedef struct MOStartCollisionManager MOStartCollisionManager;
typedef enum {MO_WAIT_ENTER=0,MO_WAIT_TICK=1,MO_WAIT_EXIT=4} MOWaitForLoadPhase;
typedef struct {
 const MOOriginalJumpOps*shared;
 const MOOriginalJumpTickTailOps*fsm;
 bool (*owns_select_start_state)(void*,MOJumpActor*,const MOStartStateOccurrence*,bool);
 bool (*fsm_init)(void*,MOJumpFSM*);
 bool (*context_manager_singleton)(void*,MOStartContextManager**);
 bool (*editor_mode)(void*,MOStartContextManager*,bool*);
 bool (*player_info_field)(void*,MOJumpActor*,MOJumpPlayerInfo**);
 bool (*current_cutscene_field)(void*,MOJumpActor*,MOJumpCutscene**);
} MOOriginalPlayerStartStateOps;
bool marvel_original_player_select_start_state(const MOOriginalPlayerStartStateOps*,MOJumpActor*,const MOStartStateOccurrence*,bool);
typedef struct {
 const MOOriginalPlayerStartStateOps*select;
 bool (*owns_wait_phase)(void*,MOJumpActor*,const MOWaitForLoadOccurrence*,MOWaitForLoadPhase);
 bool (*has_authority)(void*,MOJumpActor*,bool*);
 bool (*claim_select_start_state)(void*,MOJumpActor*,const MOWaitForLoadOccurrence*,const MOStartStateOccurrence**);
 bool (*write_body_enabled)(void*,MOJumpBody*,bool);
 bool (*fsm_next_state)(void*,MOJumpFSM*,uint8_t*);
 bool (*active_scene)(void*,MOStartScene**);
 bool (*collision_manager)(void*,MOStartScene*,MOStartCollisionManager**);
 bool (*invalidate_game_object)(void*,MOStartCollisionManager*,MOJumpActor*);
 bool (*invalidate_rigid_body)(void*,MOStartCollisionManager*,MOJumpBody*);
} MOOriginalPlayerWaitForLoadOps;
bool marvel_original_player_wait_for_game_to_load(const MOOriginalPlayerWaitForLoadOps*,MOJumpActor*,const MOWaitForLoadOccurrence*,MOWaitForLoadPhase);
#endif
