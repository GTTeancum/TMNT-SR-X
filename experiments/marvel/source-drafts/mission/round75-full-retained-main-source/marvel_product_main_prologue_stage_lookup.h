#ifndef MARVEL_PRODUCT_MAIN_PROLOGUE_STAGE_LOOKUP_H
#define MARVEL_PRODUCT_MAIN_PROLOGUE_STAGE_LOOKUP_H
#include "marvel_product_main_story_switch.h"
/* Actual StageList.Singleton/GetStageDataByName("Prologue") at
 * original MainMenu ConfirmPrologueSelection Yes. Read-only native
 * source list access; no StageList.SwitchToStage mutation, created
 * context, user action, Save write or accepted legal decision. */
typedef struct MarvelProductMainPrologueStageLookup {
 const MarvelProductMainStorySwitch *switch_owner;
 const MarvelProductStageDataRuntime *stage_list;
 const MarvelStageDataObject *last;
 uint64_t last_visit,stage_generation;
 size_t getter_visits,find_visits,visited_rows;
 bool prepared;
} MarvelProductMainPrologueStageLookup;
bool marvel_product_main_prologue_stage_lookup_prepare(MarvelProductMainPrologueStageLookup*,
 const MarvelProductMainStorySwitch*,const MarvelProductStageDataRuntime*);
bool marvel_product_main_prologue_stage_lookup_read(void*,const MarvelProductMainStorySwitch*,const MarvelStageDataObject**);
#endif
