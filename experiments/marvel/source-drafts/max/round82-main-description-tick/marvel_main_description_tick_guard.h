#ifndef MARVEL_MAIN_DESCRIPTION_TICK_GUARD_H
#define MARVEL_MAIN_DESCRIPTION_TICK_GUARD_H
#include <stdbool.h>
#include <stdint.h>
typedef enum MarvelMainDescriptionTickStep {
 MARVEL_DESC_TICK_INVALID=0,MARVEL_DESC_TICK_EARLY,
 MARVEL_DESC_TICK_FINAL_WAIT
} MarvelMainDescriptionTickStep;
/* Original #18175: !_done then !_initialized, then _waitForNext.
 * This leaf owns only actual ordinary final block with no choices or
 * timed advance; unsupported progressive/paginated branches fail closed. */
static inline MarvelMainDescriptionTickStep marvel_main_description_tick_step(bool done,bool initialized,bool waiting,bool final_block,uint64_t arrow_visits){
 if(done||initialized)return MARVEL_DESC_TICK_EARLY;
 if(!waiting||!final_block||arrow_visits==UINT64_MAX)return MARVEL_DESC_TICK_INVALID;
 return MARVEL_DESC_TICK_FINAL_WAIT;
}
#endif
