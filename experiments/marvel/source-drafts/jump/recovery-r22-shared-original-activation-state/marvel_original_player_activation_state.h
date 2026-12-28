#ifndef MARVEL_ORIGINAL_PLAYER_ACTIVATION_STATE_H
#define MARVEL_ORIGINAL_PLAYER_ACTIVATION_STATE_H
#include "marvel_original_player_start_state.h"
typedef struct MOInactiveOccurrence MOInactiveOccurrence;
typedef struct MODelayActivationOccurrence MODelayActivationOccurrence;
typedef enum {MO_DELAY_ENTER=0,MO_DELAY_TICK=1,MO_DELAY_EXIT=4} MODelayActivationPhase;
typedef struct {
 const MOOriginalPlayerWaitForLoadOps*wait;
 bool (*owns_inactive_enter)(void*,MOJumpActor*,const MOInactiveOccurrence*);
 bool (*current_hero_index)(void*,MOJumpPlayerInfo*,int32_t*);
 bool (*player_index)(void*,MOJumpActor*,uint8_t*);
 bool (*set_active_virtual)(void*,MOJumpActor*,bool);
 bool (*owns_delay_phase)(void*,MOJumpActor*,const MODelayActivationOccurrence*,MODelayActivationPhase,float);
 bool (*idle_anim_name_virtual)(void*,MOJumpActor*,const char**);
 bool (*read_delay_timer)(void*,MOJumpActor*,float*);
 bool (*write_delay_timer)(void*,MOJumpActor*,float);
 bool (*next_state_field)(void*,MOJumpActor*,int32_t*);
} MOOriginalPlayerActivationOps;
bool marvel_original_player_state_inactive_enter(const MOOriginalPlayerActivationOps*,MOJumpActor*,const MOInactiveOccurrence*);
bool marvel_original_player_state_delay_activation(const MOOriginalPlayerActivationOps*,MOJumpActor*,const MODelayActivationOccurrence*,MODelayActivationPhase,float);
#endif
