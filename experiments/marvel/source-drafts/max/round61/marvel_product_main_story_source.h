#ifndef MARVEL_PRODUCT_MAIN_STORY_SOURCE_H
#define MARVEL_PRODUCT_MAIN_STORY_SOURCE_H
#include "marvel_product_native_title_input.h"
#include "marvel_product_eula_popup_runtime.h"
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_main_story_switch.h"
typedef struct MarvelProductMainStorySource MarvelProductMainStorySource;
/* Exact original #1848 reached call; distinct actual Popup.Show from
 * EULA. Background is source nullable object identity, not inferred. */
typedef struct MarvelProductPrologueShow {
 uint64_t context,controller,visit,background;
 float origin[2];
 int32_t background_top_left[2],background_bottom_right[2];
 const char *title,*message,*yes,*no;
 unsigned priority,type,input_type;
 bool tick_base,custom_prompt,play_warning_sound,centered_text;
} MarvelProductPrologueShow;
/* Actual distinct global Popup owner must retain genuine source result.
 * Never treat a cursor row, EULA candidate, or caller value as result. */
typedef struct MarvelProductPrologueNotice {
 uint64_t popup,prepare_receipt,context,controller,save,player,join,visit,draw_visit,completed_frame;
 uint64_t selected_item;
 unsigned selected,result;
 MarvelSourceMenuButtonSample source;
 TmnxOriginalPadSample raw;
} MarvelProductPrologueNotice;
typedef struct MarvelProductMainStorySourceOps {
 void *ctx;
 /* Actual MenuContext.Tick -> original virtual MainMenu.Accept #1849
  * at real current source fixed visit; not a generic controller poll. */
 bool (*owns_actual_main_accept)(void*,const MarvelProductMainStorySource*,const MarvelSourceMenuButtonSample*);
 /* Actual accepted, already persisted same SaveGame from genuine legal
  * user path. May not synthesize an accepted value or authorize a write. */
 bool (*owns_actual_persisted_accepted_save)(void*,const MarvelSourceSaveGame*);
 bool (*read_actual_button_background)(void*,const MarvelProductMenuContext*,uint64_t*);
 bool (*show_actual_prologue)(void*,const MarvelProductMainStorySource*,const MarvelProductPrologueShow*,uint64_t*,uint64_t*);
 bool (*owns_actual_prologue_queue)(void*,const MarvelProductMainStorySource*,uint64_t,uint64_t);
 /* Actual Popup.Callback in #9833/34, before Dequeue, real typed item,
  * previous physical modal frame and retained actual button input. */
 bool (*read_actual_prologue_notice)(void*,const MarvelProductMainStorySource*,MarvelProductPrologueNotice*);
 bool (*owns_actual_prologue_notice)(void*,const MarvelProductMainStorySource*,const MarvelProductPrologueNotice*);
 /* Real source Main FSM.ChangeState(8 or 4), not raw UI flag assignment. */
 bool (*change_actual_story_fsm)(void*,const MarvelProductMainStorySource*,unsigned);
 /* Same original StageList owner source getter/switch. Called only
  * genuine Prologue Yes, never redirect to the desired Stage01. */
 bool (*read_actual_prologue_stage)(void*,const MarvelProductMainStorySource*,const MarvelStageDataObject**);
 bool (*visit_actual_prologue)(void*,const MarvelProductMainStorySource*,const MarvelStageDataObject*,bool,bool);
} MarvelProductMainStorySourceOps;
struct MarvelProductMainStorySource {
 const MarvelProductMainStorySourceOps *ops;
 MarvelProductNativeTitleInput *title;
 MarvelProductEulaPopupRuntime *eula;
 MarvelProductPostbootRootBinding *postboot;
 struct MarvelProductMainStorySwitch *transition;
 MarvelProductMainStorySwitchOps switch_ops;
 MarvelSourceMenuButtonSample accept;
 MarvelProductPrologueNotice notice;
 uint64_t popup,receipt,show_visit,last_accept,last_result,progress_visit;
 bool prepared,in_accept,in_notice,confirm_emitted,progress,failed;
};
bool marvel_product_main_story_source_prepare(MarvelProductMainStorySource*,const MarvelProductMainStorySourceOps*,MarvelProductNativeTitleInput*,MarvelProductEulaPopupRuntime*,MarvelProductPostbootRootBinding*,struct MarvelProductMainStorySwitch*,MarvelProductStageSelectionStore*);
bool marvel_product_main_story_source_accept(MarvelProductMainStorySource*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_story_source_popup_callback(MarvelProductMainStorySource*);
/* Direct callback adapters into Mission's original MainStorySwitch. */
bool marvel_product_main_story_source_owns_continue(void*,const struct MarvelProductMainStorySwitch*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_story_source_read_progression(void*,const struct MarvelProductMainStorySwitch*,bool*);
bool marvel_product_main_story_source_read_selection(void*,const struct MarvelProductMainStorySwitch*,unsigned*);
bool marvel_product_main_story_source_show_prologue(void*,const struct MarvelProductMainStorySwitch*);
bool marvel_product_main_story_source_owns_prologue(void*,const struct MarvelProductMainStorySwitch*,uint64_t,uint64_t,unsigned);
bool marvel_product_main_story_source_restore_story(void*,const struct MarvelProductMainStorySwitch*);
bool marvel_product_main_story_source_confirm_sound(void*,const struct MarvelProductMainStorySwitch*);
bool marvel_product_main_story_source_owns_confirm(const MarvelProductMainStorySource*,const MarvelFrontendFlow*);
#ifdef TMNX_MARVEL_PRODUCT_MAIN_STORY_SOURCE
bool marvel_frontend_flow_emit_story_confirm(MarvelFrontendFlow*,const MarvelProductMainStorySource*);
#endif
/* Actual queue Dequeue invoked separately by Popup source owner only
 * AFTER callback succeeded. Retire exact source receipt after real removal. */
bool marvel_product_main_story_source_finish_dequeue(MarvelProductMainStorySource*);
#endif
