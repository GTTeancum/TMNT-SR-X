#ifndef MARVEL_PRODUCT_MAIN_BUTTON_DISPLAY_H
#define MARVEL_PRODUCT_MAIN_BUTTON_DISPLAY_H
#include "marvel_product_main_story_source.h"
#include "marvel_product_popup_button_display.h"
#include "marvel_product_paris_runtime_owner.h"
typedef enum MarvelMainButtonOccurrence {MARVEL_MAIN_BUTTON_LAYOUT,MARVEL_MAIN_BUTTON_TICK,MARVEL_MAIN_BUTTON_DRAW} MarvelMainButtonOccurrence;
typedef struct MarvelProductMainButtonDisplay MarvelProductMainButtonDisplay;
typedef struct MarvelProductMainButtonDisplayOps {
 void *ctx;
 /* Actual original MenuContext.Render or Tick at same Main owner.
  * The root must authenticate the exact reached leaf, never a free call. */
 bool (*owns_occurrence)(void*,const MarvelProductMainButtonDisplay*,MarvelMainButtonOccurrence);
 /* Original current ButtonRender state (same retained source controller,
  * actual flash/force/KeepInView; no native fresh scan or guessed defaults). */
 bool (*read_actual_flash)(void*,uint64_t,int32_t,float*,bool*,bool*);
 bool (*read_actual_keep_in_view)(void*,bool*,float*,float*);
} MarvelProductMainButtonDisplayOps;
struct MarvelProductMainButtonDisplay {
 const MarvelProductMainButtonDisplayOps *ops;
 MarvelProductMainStorySource *story;
 MarvelProductParisRuntimeOwner *paris;
 MarvelProductPopupButtonPlan plan; /* same source mask33 layout data, no Popup owner */
 MarvelOriginalActionMarkupOps markup;
 MarvelNativePagedFont *font;
 uint64_t controller,last_tick;
 bool prepared,laid_out;
};
bool marvel_product_main_button_prepare(MarvelProductMainButtonDisplay*,const MarvelProductMainButtonDisplayOps*,MarvelProductMainStorySource*,MarvelProductParisRuntimeOwner*);
bool marvel_product_main_button_layout(void*,MarvelProductMenuContext*);
bool marvel_product_main_button_tick(void*,MarvelProductMenuContext*,float);
bool marvel_product_main_button_draw(void*,MarvelProductMenuContext*);
#endif
