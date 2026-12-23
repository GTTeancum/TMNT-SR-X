#ifndef MARVEL_STAGE01_SOURCE_BACKBUFFERS_H
#define MARVEL_STAGE01_SOURCE_BACKBUFFERS_H
#include "marvel_stage01_first_live_settings.h"
#include <stddef.h>
/* Exact original Player.UpdateBackBuffers #9647, not stock TMNT input.
 * The action owner resolves the current actual GamePlayerController and
 * executes source Player.IsTriggered/IsJustTriggered on that action.
 * A genuine null controller is distinct from a missing provider. */
typedef enum MarvelSourceBufferAction {
 MARVEL_SOURCE_BUFFER_ATTACK, MARVEL_SOURCE_BUFFER_POWER, MARVEL_SOURCE_BUFFER_SPECIAL,
 MARVEL_SOURCE_BUFFER_JUMP, MARVEL_SOURCE_BUFFER_DEFENSE, MARVEL_SOURCE_BUFFER_SWAP,
 MARVEL_SOURCE_BUFFER_MENU_PAUSE, MARVEL_SOURCE_BUFFER_SHOW_PLAYER_ID
} MarvelSourceBufferAction;
typedef struct MarvelSourceBackBuffers {
 float *buffers; size_t count;
 float attack_hold,power_hold;
 bool attack_force_release,power_force_release;
 bool special_held,special_was_held,special_released;
} MarvelSourceBackBuffers;
typedef struct MarvelSourceBackBufferOperands {
 bool cutscene_locked,controller_present,authority,in_special,on_ground,jumping,frozen;
 float freeze_frame_duration;
} MarvelSourceBackBufferOperands;
typedef struct MarvelSourceBackBufferOps {
 void *ctx;
 bool (*operands)(void *,MarvelSourceBackBufferOperands *);
 bool (*action)(void *,MarvelSourceBufferAction,bool just_triggered,bool *);
} MarvelSourceBackBufferOps;
bool marvel_source_backbuffers_update(MarvelSourceBackBuffers *,const MarvelStage01FirstLiveSettings *,
    const MarvelSourceBackBufferOps *,float dt);
bool marvel_source_backbuffer_active(MarvelSourceBackBuffers *,size_t,bool clear,bool *);
#endif
