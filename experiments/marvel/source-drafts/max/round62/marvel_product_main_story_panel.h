#ifndef MARVEL_PRODUCT_MAIN_STORY_PANEL_H
#define MARVEL_PRODUCT_MAIN_STORY_PANEL_H
#include "marvel_product_main_story_source.h"
#include "marvel_original_main_panel_slide.h"
typedef struct MarvelProductMainStoryPanel MarvelProductMainStoryPanel;
typedef enum MarvelMainPanelOccurrence {
 MARVEL_MAIN_PANEL_SHOW=1,MARVEL_MAIN_PANEL_HIDE,MARVEL_MAIN_PANEL_ENTER,MARVEL_MAIN_PANEL_TICK,MARVEL_MAIN_PANEL_EXIT
} MarvelMainPanelOccurrence;
typedef struct MarvelProductMainStoryPanelOps {
 void *ctx;
 /* Real original #1849 Main state3/Story selected item Accept, or #1850
  * Story state4 Cancel action; only real current physical source visit. */
 bool (*owns_actual_virtual_action)(void*,const MarvelProductMainStoryPanel*,MarvelMainPanelOccurrence,const MarvelSourceMenuButtonSample*);
 /* Same exact full source Main FSM event. Enter/Exit synchronous inside
  * original ChangeState; Tick at real StateSlideRightPanel delegate. */
 bool (*owns_actual_fsm_event)(void*,const MarvelProductMainStoryPanel*,MarvelMainPanelOccurrence,uint64_t,float);
 bool (*change_actual_state)(void*,const MarvelProductMainStoryPanel*,unsigned);
 bool (*read_actual_previous_state)(void*,const MarvelProductMainStoryPanel*,unsigned*);
 /* Exact #1842 original mandatory notification flags only, no expansion
  * of achievement/vault/challenge earning or progress. */
 bool (*update_actual_notifications)(void*,const MarvelProductMainStoryPanel*);
 bool (*clear_actual_focus)(void*,const MarvelProductMainStoryPanel*);
 bool (*set_actual_active_buttons)(void*,const MarvelProductMainStoryPanel*,unsigned);
 /* Actual source Animator2d.GetCurrentFrameRect(true) transform width:
  * must independently prove original source transformation, not stock
  * padded native dimensions or invented default rectangle. */
 bool (*read_actual_right_panel_width)(void*,const MarvelProductMainStoryPanel*,const MarvelFrontendPresentedControl*,float*);
} MarvelProductMainStoryPanelOps;
struct MarvelProductMainStoryPanel {
 const MarvelProductMainStoryPanelOps *ops;
 MarvelProductMainStorySource *story;
 MarvelNativeMenuControl *right,*fade,*extras,*options,*story_group;
 unsigned previous,next;
 float timer,start_x;
 uint64_t change_visit,last_tick;
 bool prepared,active,changing,entered,exited,failed;
};
bool marvel_product_main_story_panel_prepare(MarvelProductMainStoryPanel*,const MarvelProductMainStoryPanelOps*,MarvelProductMainStorySource*);
bool marvel_product_main_story_panel_show(MarvelProductMainStoryPanel*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_story_panel_hide(MarvelProductMainStoryPanel*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_story_panel_enter(MarvelProductMainStoryPanel*,uint64_t,float);
bool marvel_product_main_story_panel_tick(MarvelProductMainStoryPanel*,uint64_t,float);
bool marvel_product_main_story_panel_exit(MarvelProductMainStoryPanel*,uint64_t,float);
#endif
