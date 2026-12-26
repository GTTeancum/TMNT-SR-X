#ifndef MARVEL_RETAINED_MAIN_CLEAR_GUARD_H
#define MARVEL_RETAINED_MAIN_CLEAR_GUARD_H
#include <stdbool.h>
#include <stdint.h>
/* Exact retained Main source Context.Render black clear, not a generic
 * posthandoff router or permission to clear an arbitrary native target. */
static inline bool marvel_retained_main_clear_guard(uint64_t requested,uint64_t context,uint64_t ticket,
 bool handed_off,bool postboot_bound,bool loaded,bool worker,bool worker_alive,bool just_done,
 unsigned loading_state,bool loading,bool exiting,const uint8_t rgba[4]){
 return requested&&requested==context&&ticket&&handed_off&&postboot_bound&&loaded&&
   !worker&&!worker_alive&&!just_done&&loading_state==5&&!loading&&!exiting&&
   rgba&&!rgba[0]&&!rgba[1]&&!rgba[2]&&rgba[3]==255;
}
#endif
