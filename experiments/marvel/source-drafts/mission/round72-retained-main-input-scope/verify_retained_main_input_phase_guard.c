#include "marvel_retained_main_input_phase_guard.h"
#include <assert.h>
int main(void){
 /* Original current Main, Popup-before-Main, PlayerManager-after-Context.
  * Source may suppress Main Tick on a blocking actual Popup. */
 assert(marvel_retained_main_input_phase_guard(1,5,5,5,5,1,1,1,0,1));
 assert(marvel_retained_main_input_phase_guard(2,5,5,5,4,1,1,1,1,0));
 assert(marvel_retained_main_input_phase_guard(3,5,5,5,5,0,0,0,0,0));
 assert(marvel_retained_main_input_phase_guard(3,5,5,5,4,0,0,0,0,0));
 for(unsigned p=1;p<=3;p++){
   assert(!marvel_retained_main_input_phase_guard(p,0,0,0,0,0,0,0,0,0));
   assert(!marvel_retained_main_input_phase_guard(p,5,4,5,4,0,0,0,0,0));
   assert(!marvel_retained_main_input_phase_guard(p,5,5,4,4,0,0,0,0,0));
   assert(!marvel_retained_main_input_phase_guard(p,5,5,5,6,0,0,0,0,0));
 }
 assert(!marvel_retained_main_input_phase_guard(1,5,5,5,5,1,1,1,1,1));
 assert(!marvel_retained_main_input_phase_guard(1,5,5,5,5,1,1,1,0,0));
 assert(!marvel_retained_main_input_phase_guard(2,5,5,5,5,1,1,1,1,0));
 assert(!marvel_retained_main_input_phase_guard(2,5,5,5,4,1,1,1,1,1));
 assert(!marvel_retained_main_input_phase_guard(3,5,5,5,5,1,0,0,0,0));
 assert(!marvel_retained_main_input_phase_guard(3,5,5,5,5,0,0,1,0,0));
 assert(!marvel_retained_main_input_phase_guard(3,5,5,5,5,0,0,0,0,1));
 return 0;
}
