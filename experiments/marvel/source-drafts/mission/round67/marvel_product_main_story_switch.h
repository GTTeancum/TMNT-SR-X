#ifndef MARVEL_PRODUCT_MAIN_STORY_SWITCH_H
#define MARVEL_PRODUCT_MAIN_STORY_SWITCH_H
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_native_title_input.h"
#include "marvel_product_stage_selection_store.h"

/* Exact original MainMenu #1849 Continue and #1856 ConfirmPrologueSelection.
 * This source adapter requires the later full postboot application, actual
 * source Main/Popup callbacks and genuinely accepted input. It is never a
 * Main-only regression capability, a title join or a legal consent owner. */
typedef enum MarvelProductMainStoryOccurrence {
 MARVEL_MAIN_STORY_CONTINUE_PROGRESS=1,
 MARVEL_MAIN_STORY_CONTINUE_SELECTION,
 MARVEL_MAIN_STORY_PROMPT_SHOW,
 MARVEL_MAIN_STORY_CONTINUE_MODE,
 MARVEL_MAIN_STORY_CONTINUE_SWITCH,
 MARVEL_MAIN_STORY_CONTINUE_CONFIRM,
 MARVEL_MAIN_STORY_PROMPT_MODE,
 MARVEL_MAIN_STORY_PROMPT_YES_MODE,
 MARVEL_MAIN_STORY_PROMPT_YES_STAGE,
 MARVEL_MAIN_STORY_PROMPT_YES_SWITCH,
 MARVEL_MAIN_STORY_PROMPT_CANCEL_STATE,
 MARVEL_MAIN_STORY_PROMPT_NO_CLEAR,
 MARVEL_MAIN_STORY_PROMPT_NO_SWITCH
} MarvelProductMainStoryOccurrence;
typedef struct MarvelProductMainStorySwitch MarvelProductMainStorySwitch;
typedef struct MarvelProductMainStorySwitchOps {
 void *ctx;
 /* Actual source virtual Main.Accept/state4, real local controller
    action and host Save. Original HasStoryProgression runs BEFORE
    actual StorySelection getter; a fresh save may select row1. */
 bool (*owns_actual_continue)(void*,const MarvelProductMainStorySwitch*,const MarvelSourceMenuButtonSample*);
 bool (*read_actual_story_progression)(void*,const MarvelProductMainStorySwitch*,bool*);
 bool (*read_actual_story_selection)(void*,const MarvelProductMainStorySwitch*,unsigned*);
 bool (*show_actual_prologue_prompt)(void*,const MarvelProductMainStorySwitch*);
 /* Genuine independent Prologue Popup synchronous result callback after
    original Show/FSM8. Never EULA or cursor-index-as-result. */
 bool (*owns_actual_prologue_result)(void*,const MarvelProductMainStorySwitch*,uint64_t popup,uint64_t visit,unsigned raw_result);
 bool (*restore_actual_story_state)(void*,const MarvelProductMainStorySwitch*);
 bool (*play_actual_confirm)(void*,const MarvelProductMainStorySwitch*);
 /* Original StageList.Singleton/GetStageDataByName("Prologue"), then
    same actual StageList.SwitchToStage(stage,true,false). */
 bool (*read_actual_prologue_stage)(void*,const MarvelProductMainStorySwitch*,const MarvelStageDataObject**);
 bool (*visit_actual_prologue)(void*,const MarvelProductMainStorySwitch*,const MarvelStageDataObject*,bool play_intro,bool reset_arcade);
} MarvelProductMainStorySwitchOps;
struct MarvelProductMainStorySwitch {
 const MarvelProductMainStorySwitchOps *ops;
 MarvelProductPostbootRootBinding *binding;
 MarvelProductNativeTitleInput *title;
 MarvelProductStageSelectionStore *store;
 MarvelProductSourceSingletons *singletons;
 MarvelFrontendFlow *flow;
 MarvelSourceMenuButtonSample sample;
 MarvelCookedBytes path;
 const MarvelStageDataObject *prologue;
 uint64_t context,visit,popup,ticket,last_visit;
 unsigned raw_result;
 MarvelProductMainStoryOccurrence occurrence;
 bool prepared,failed,in_visit,from_popup,prompt_live,getter_live,mutation_live,requested,complete;
};
/* After genuine full R60 root binding, before actual source use. No source
   callbacks or state transitions occur at preparation. */
bool marvel_product_main_story_switch_prepare(MarvelProductMainStorySwitch*,MarvelProductPostbootRootBinding*,MarvelProductNativeTitleInput*,MarvelProductStageSelectionStore*,const MarvelProductMainStorySwitchOps*);
/* Actual original state4 Accept: fresh save opens actual Prologue prompt;
   progressed Continue switches. Progressed NewGame is unsupported and
   refuses at actual selected-item branch before any reset. */
bool marvel_product_main_story_switch_continue(MarvelProductMainStorySwitch*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_story_switch_prologue_result(MarvelProductMainStorySwitch*,uint64_t visit,uint64_t popup,unsigned raw_result);
bool marvel_product_main_story_switch_owns_occurrence(const MarvelProductMainStorySwitch*,MarvelProductMainStoryOccurrence);
bool marvel_product_main_story_switch_owns_gameinfo_getter(const MarvelProductMainStorySwitch*);
bool marvel_product_main_story_switch_owns_mode_mutation(const MarvelProductMainStorySwitch*,unsigned property,unsigned value);
bool marvel_product_main_story_switch_owns_stage_store(const MarvelProductMainStorySwitch*,MarvelProductStageStoreKind,const MarvelStageDataObject*,uint64_t);
bool marvel_product_main_story_switch_owns_switch(void*,const MarvelNYNativeCurrentContext*,const MarvelNYNativeFrontendSwitch*,uint64_t);
bool marvel_product_main_story_switch_read_request_path(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
#endif
