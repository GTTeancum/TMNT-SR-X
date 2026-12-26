#ifndef MARVEL_PRODUCT_MAIN_SELECTION_RENDER_H
#define MARVEL_PRODUCT_MAIN_SELECTION_RENDER_H
#include "marvel_product_main_story_source.h"
typedef struct MarvelProductMainSelectionRender MarvelProductMainSelectionRender;
typedef struct MarvelProductMainSelectionRenderOps {
 void *ctx;
 /* Real reached original SelectionMenuControl.Render source pre/post-child
  * callback, same native current Main object, frame, control and target. */
 bool (*owns_occurrence)(void*,const MarvelProductMainSelectionRender*,const MarvelNativeMenuControl*,bool before_children);
 /* Original retained UpdateMenuNotifications actual source flags must
  * be proven from real Settings/Save owners, never inferred at render. */
 bool (*owns_notification_flags)(void*,const MarvelProductMainMenuInit*);
 /* Exact no-argument Animator2d.Render source occurrence (priority argument
  * zero, not implicitly the selection text depth). Real native renderer
  * owns source conversion and same actual independent view lease. */
 bool (*draw_actual_animator)(void*,const MarvelProductMainSelectionRender*,const Animator*,const MarvelFrontendAnimLease*,float,float,uint32_t,float source_priority);
} MarvelProductMainSelectionRenderOps;
struct MarvelProductMainSelectionRender {
 const MarvelProductMainSelectionRenderOps *ops;
 MarvelProductMainStorySource *story;
 const MarvelNativeMenuControl *pending;
 uint64_t frame;
 bool prepared;
};
bool marvel_product_main_selection_render_prepare(MarvelProductMainSelectionRender*,const MarvelProductMainSelectionRenderOps*,MarvelProductMainStorySource*);
bool marvel_product_main_selection_pre_children(void*,const MarvelNativeMenuControl*,float,float,float);
bool marvel_product_main_selection_post_children(void*,const MarvelNativeMenuControl*,float,float,float);
#endif
