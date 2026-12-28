#ifndef MARVEL_ORIGINAL_TRIBUTE_LOGO_TICK_H
#define MARVEL_ORIGINAL_TRIBUTE_LOGO_TICK_H
#include "marvel_original_logo_animator_state.h"
#include "marvel_stage01_source_boot_frontend.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelOriginalTributeLogoTick MarvelOriginalTributeLogoTick;
typedef enum MarvelOriginalTributeTickPhase { MTL_POSITION=1,MTL_TICK,MTL_FRAME_ACTIVE,MTL_FRAME_EDITOR,MTL_TICK_DONE } MarvelOriginalTributeTickPhase;
typedef struct MarvelOriginalTributeTickOps {
 void*ctx;
 /* Position: exact same first #1834 after R116 actual explicit ID setter
    before source timer/Fader. Tick: exact #1832 after real base Tick,
    actual Fadestate0 and PlaySound if first; current fixed occurrence.
    Pure independent root authority, not duplicate source calls. */
 bool(*owns_actual_visit)(void*,const MarvelOriginalTributeLogoTick*,MarvelOriginalTributeTickPhase,uint64_t,float);
 bool(*read_actual_scene_active)(void*,const MarvelOriginalTributeLogoTick*,const void**);
 bool(*read_actual_editor)(void*,const MarvelOriginalTributeLogoTick*,bool*);
} MarvelOriginalTributeTickOps;
struct MarvelOriginalTributeLogoTick {
 const MarvelOriginalTributeTickOps*ops;
 MarvelSourceLogoOwner*logo;
 MarvelOriginalLogoAnimatorState*animator;
 const MarvelTributeSourceAnimator*data;
 uint64_t last_fixed,current_fixed,frame_gates;
 unsigned phase;
 bool positioned,failed,inflight;
};
bool marvel_original_tribute_logo_position(MarvelOriginalTributeLogoTick*,const MarvelOriginalTributeTickOps*,MarvelSourceLogoOwner*,MarvelOriginalLogoAnimatorState*);
/* No elapsed-time catchup loop: #16914 advances at most one frame per actual Tick.
   Source Logo timer/Fader/Audio remain existing real #1832 caller. */
bool marvel_original_tribute_logo_tick(MarvelOriginalTributeLogoTick*,uint64_t actual_fixed,float actual_dt);
#endif
#endif
