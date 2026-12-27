# Original Main StateStorySelect #1871 source-only proposal (uncompiled)

Fresh original #14036 GameMenu.Tick reaches earlier #14020/#15427 actual selection/cue before later virtual #1849. Actual authored MainMenuSelection4 PlayConfirmSound=true, StoryMenuSelection14 false. No cue skipping: distinct original MenuConfirmSound event/occurrence still requires genuine source physical property execution, not synthetic input or silence. Existing R83 later Accept alone is incomplete.

Original #1871 Enter: #1846 ToggleMenuActions(true) active33; actual source GetStoryProgression #1852 uses real local host persisted LastStoryStagePlayed; item0.Disabled=!progress. If PreviousState !=8 then actual ResetSelection; actual virtual GameMenu.Focus=StorySelection; UpdateRightPanelDescription. R70 actual recursive selection logic syncs Flow, no hardcoded selected row. Tick only actual HasChanged→description; Exit calls ToggleMenuActions(false) active0. #9758 real FSM ChangeState Enter/Exit event dt 0.f, actual outer fixed visit independent; R64 proposed ownership must pass 0.f not fixed_dt at Enter. Original #1877 slide timer advances exact strict <0, not <=0. #1876 StateWaitForPopup Enter clears actual Focus, ActiveButtons=0 and actual ButtonDisplay.RefreshLayout; Exit actual RefreshLayout independently. Root callbacks must own these actual source occurrences, not synthesize readiness.

Standalone proposed C/H are from Max fresh original IL and exact source predecessor inspection; require actual coherent R61→R62/R65→MissionR67→R70→R79/R80/R81/R82/R83, then source-only source adapter. No native syntax/compile of this proposal yet. The helper read-only environment could not apply or test. Source structs/callbacks must be checked against actual coherent source. No activation, accepted Save write, legal consent, user input or native guest.

Exact modal cancellation proposal: R61 add restoring_story bool following prepared/in_accept/in_notice/confirm_emitted/progress/failed; source restore_story already inside actual raw8 R67 in_notice and original active popup. The old notice_live requires FSM8, therefore cannot directly qualify the *new* State4 Enter after actual #9758 state write. Narrow synchronous latch only around actual source ChangeState4; clear on all exits. In R61 C replace existing restore_story body and append exact distinct helper:
```c
bool marvel_product_main_story_source_restore_story(void*u,const struct MarvelProductMainStorySwitch*b){
 MarvelProductMainStorySource*s=u;
 if(!s||b!=s->transition||s->restoring_story||!s->in_notice||s->notice.result!=8||!marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_PROMPT_CANCEL_STATE)||!notice_live(s,&s->notice))return false;
 s->restoring_story=true;
 bool ok=s->ops->change_actual_story_fsm(s->ops->ctx,s,MARVEL_MAIN_STORY)&&main_owner(s)->menu.state==MARVEL_MAIN_STORY&&flow(s)->main_state==MARVEL_MAIN_STORY;
 s->restoring_story=false;return ok;
}
bool marvel_product_main_story_source_owns_cancel_enter(const MarvelProductMainStorySource*s,uint64_t v){
 if(!live(s)||!s->restoring_story||!s->in_notice||s->in_accept||!v||s->notice.visit!=v||s->notice.result!=8||!s->popup||s->notice.popup!=s->popup||!s->receipt||s->notice.prepare_receipt!=s->receipt)return false;
 const MarvelProductMainStorySwitch*b=s->transition;const MarvelStage01ProductApplicationOwner*a=s->postboot->app;
 return b->in_visit&&b->from_popup&&b->prompt_live&&b->occurrence==MARVEL_MAIN_STORY_PROMPT_CANCEL_STATE&&b->raw_result==8&&b->visit==v&&b->popup==s->popup&&!b->requested&&
   current(s,MARVEL_MAIN_STORY,false)&&fixed(s,v,true)&&a->last_dispatch<v&&flow(s)->visit<v&&flow(s)->popup==s->popup&&overlay(s)->popup_queue_count==1&&
   s->ops->owns_actual_prologue_queue(s->ops->ctx,s,s->popup,s->receipt)&&actual_edge(s,&s->notice.source,&s->notice.raw,false)&&s->ops->owns_actual_prologue_notice(s->ops->ctx,s,&s->notice)&&authorized_save(s,NULL);
}
```
Declare bool marvel_product_main_story_source_owns_cancel_enter(const MarvelProductMainStorySource*,uint64_t) in R61 H. True queue/notice adapters must authenticate same active popup callback independently of old FSM8; precheck authentic state8 already. State4 Exit4→8 occurs after actual #1848 Show, before R67 prompt_live set: exact active in_accept/show receipt/PROMPT_SHOW scope before ordinary R77 section guard. No generic fixed/popup gate relaxation or early dequeue.

R79 exact source set_focus currently Main/null. Refactor narrow static helper set_focus_target(s,next) accepting only own Main/Story/null, retain full original old/new virtual #14006/#15337, RefreshPositioning, JustSwitchedFocus, ActionSet.Reset; keep existing set_focus(s,bool) wrapper. New exported narrow helper takes actual State4 event owner, same story, exact own story control and owns_event(ENTER), delegates same target. Real #1876 state8 Focus=null separate owner, no pretend same or duplicate ActionSet.Reset.

Original #1854 right description keys mnuContinueDesc/mnuNewGameDesc by actual selection. Both exact English source keys exist length28/56, no markup/non-ASCII/newline, actual control450x28, LineY13, interactive true, empty source arrow/sound, LoopOnLast0 AutoAdvance0. Missing LocID branch clears existing LocID.ID and hides background, no Dlg.Stop/ResetText (distinct #1853 Main). Proposed new leaf in R81/R82 dialog owner:
```c
bool marvel_product_menu_dialog_right_description(MarvelProductMenuDialogOwner*p,MarvelCookedBytes id,bool found){
 const MarvelFrontendField*loc=NULL,*over=NULL;
 if(!live(p)||p->popup_runtime||!p->clear_on_done||!id.data||!id.size||id.size>=sizeof p->source_dynamic_loc||!marvel_cooked_string_equals(p->node->source->base.name,"RightPanelDescription")||!typed(p->node,"Text",MARVEL_FRONTEND_STRING,&loc)||loc->value.text.size||!typed(p->node,"OverrideString",MARVEL_FRONTEND_STRING,&over)||over->value.text.size||!p->ops->owns_actual_reset_text(p->ops->ctx,p->node)||!p->globals->frontend||!p->globals->frontend->loc_ready||found!=(marvel_original_loc_index(&p->globals->frontend->loc,id)>=0))return false;
 p->source_dynamic_loc_set=true;
 if(!found){p->source_dynamic_loc[0]=0;p->source_dynamic_loc_size=0;return true;}
 memcpy(p->source_dynamic_loc,id.data,id.size);p->source_dynamic_loc[id.size]=0;p->source_dynamic_loc_size=id.size;return marvel_product_menu_dialog_reset(p);
}
```
Use same actual registered Main tree, Story selected backing runtime q->selected 0/1 must equal actual Flow.story_index, source DialogControl ordinal19 RightPanelDescription child of NinePatch ordinal18 RightPanelDescriptionBG. NativeOverlay exact RIGHT_DESCRIPTION phase around setter only, followed by actual visibility setter. Modal raw8 scope uses R61 owns_cancel_enter, not ordinary section. Actual GameMenu.Tick visits visible Main/Right description through state3,4,9, only named actual retained nodes and ancestor visibility/source current title fixed proof; no generic state8 active popup or source input gate.

Relevant exact pinned paths: max/round61/marvel_product_main_story_source.[ch], R62 original-main-story-panel-source-authority.opt-in.patch, R65 original-main-button-save-authority.opt-in.patch; Mission R67; max/round70-main-selection-logic C c91ca1854f7e27c4b4aaf0a8abf44ce7b8cf9855, max/round79-main-state3-source C a5b9bccf…, R81 original-main-description-loc-source-setter.opt-in.patch, R82 original-main-description-stop-and-tick.opt-in.patch blob d8bb38412c0b35857f2d9f1cb2195562c9578936. R64 marvel_product_main_focus_native.c event timing correction before integration. No physical root or guest.
