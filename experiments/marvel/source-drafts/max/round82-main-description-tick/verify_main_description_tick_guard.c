#include "marvel_main_description_tick_guard.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 unsigned pass=0,reject=0;
 for(unsigned x=0;x<16;x++)for(unsigned max=0;max<2;max++){
 bool done=x&1,init=x&2,waiting=x&4,last=x&8;
 MarvelMainDescriptionTickStep expected=done||init?MARVEL_DESC_TICK_EARLY:!waiting||!last||max?MARVEL_DESC_TICK_INVALID:MARVEL_DESC_TICK_FINAL_WAIT;
 assert(marvel_main_description_tick_step(done,init,waiting,last,max?UINT64_MAX:0)==expected);
 if(expected==MARVEL_DESC_TICK_INVALID)reject++;else pass++;
 }
 printf("MainDescription original phase truth table %u admitted source phases, %u rejected unsupported phases; no controller or acceptance invoked\n",pass,reject);
}
