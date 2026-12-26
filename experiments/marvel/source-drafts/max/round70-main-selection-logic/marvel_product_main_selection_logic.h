#ifndef MARVEL_PRODUCT_MAIN_SELECTION_LOGIC_H
#define MARVEL_PRODUCT_MAIN_SELECTION_LOGIC_H
#include "marvel_product_main_story_source.h"
typedef enum MarvelMainSelectionLogicVisit {
 MARVEL_MAIN_SELECTION_RESET_MAIN,MARVEL_MAIN_SELECTION_RESET_STORY,MARVEL_MAIN_SELECTION_TICK_TAIL
} MarvelMainSelectionLogicVisit;
typedef struct MarvelProductMainSelectionLogic MarvelProductMainSelectionLogic;
typedef struct MarvelProductMainSelectionLogicOps {
 void *ctx;
 /* Exact actual original full Main source FSM Enter ResetSelection or
  * actual SelectionMenuControl.Tick after real base children+Cursor ticks.
  * A caller value/selected index cannot authorize this occurrence. */
 bool (*owns_occurrence)(void*,const MarvelProductMainSelectionLogic*,const MarvelNativeMenuControl*,MarvelMainSelectionLogicVisit,uint64_t,float,unsigned previous);
} MarvelProductMainSelectionLogicOps;
struct MarvelProductMainSelectionLogic {
 const MarvelProductMainSelectionLogicOps *ops;
 MarvelProductMainStorySource *story;
 uint64_t reset_visit[2],tick_visit[2];
 bool prepared;
};
bool marvel_product_main_selection_logic_prepare(MarvelProductMainSelectionLogic*,const MarvelProductMainSelectionLogicOps*,MarvelProductMainStorySource*);
bool marvel_product_main_selection_logic_reset(MarvelProductMainSelectionLogic*,MarvelNativeMenuControl*,uint64_t,float,unsigned previous);
bool marvel_product_main_selection_logic_tick_tail(MarvelProductMainSelectionLogic*,MarvelNativeMenuControl*,uint64_t,float);
#endif
