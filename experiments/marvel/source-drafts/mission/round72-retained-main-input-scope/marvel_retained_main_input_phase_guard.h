#ifndef MARVEL_RETAINED_MAIN_INPUT_PHASE_GUARD_H
#define MARVEL_RETAINED_MAIN_INPUT_PHASE_GUARD_H
#include <stdbool.h>
#include <stdint.h>
/* Independent phase proof shared by three original source occurrences.
 * Main fixed and Popup fixed are distinct, same retained original Current.
 * PlayerManager.Tick follows Context.Tick after native fixed_live ended;
 * a blocking genuine Popup can suppress Main subtype Tick that visit. */
typedef enum MarvelRetainedMainInputPhase {
 MARVEL_RETAINED_MAIN_INPUT_CONTEXT=1,
 MARVEL_RETAINED_MAIN_INPUT_POPUP=2,
 MARVEL_RETAINED_MAIN_INPUT_PLAYER=3
} MarvelRetainedMainInputPhase;
static inline bool marvel_retained_main_input_phase_guard(MarvelRetainedMainInputPhase p,
 uint64_t visit,uint64_t loader_visit,uint64_t last_context,uint64_t last_dispatch,
 bool fixed_live,bool app_in_context,bool loader_inflight,bool popup_gate,bool main_tick_live){
 if(!visit||loader_visit!=visit||last_context!=visit)return false;
 switch(p){
 case MARVEL_RETAINED_MAIN_INPUT_CONTEXT:
    return fixed_live&&app_in_context&&loader_inflight&&!popup_gate&&main_tick_live&&last_dispatch==visit;
 case MARVEL_RETAINED_MAIN_INPUT_POPUP:
    return fixed_live&&app_in_context&&loader_inflight&&popup_gate&&!main_tick_live&&last_dispatch<visit;
 case MARVEL_RETAINED_MAIN_INPUT_PLAYER:
    return !fixed_live&&!app_in_context&&!loader_inflight&&!popup_gate&&!main_tick_live&&last_dispatch<=visit;
 default:return false;
 }
}
#endif
