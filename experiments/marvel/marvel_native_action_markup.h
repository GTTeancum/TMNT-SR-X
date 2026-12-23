#ifndef MARVEL_NATIVE_ACTION_MARKUP_H
#define MARVEL_NATIVE_ACTION_MARKUP_H
#include "cooked_player_input_catalog.h"
#include "marvel_native_controller_owner.h"
#include "marvel_native_font_text_line.h"
typedef struct MarvelOriginalEffectiveAction {
 MarvelCookedBytes action_id;
 const MarvelCookedPlayerInputData *inputs;
 size_t input_count;
 uint64_t controller,source_generation;
 int32_t controller_type,button_family,forced_button_family;
 bool actual_is_controller,actual_swap_accept_cancel;
} MarvelOriginalEffectiveAction;
typedef struct MarvelOriginalActionMarkupOps {
 void *ctx;
 /* Actual source InputActionManager.GetInputsForAction, using reached
  * supplied controller else real MenuController.DefaultController. */
 bool (*effective_action)(void*,MarvelCookedBytes,uint64_t supplied_controller,MarvelOriginalEffectiveAction*);
 bool (*owns_effective_action)(void*,const MarvelOriginalEffectiveAction*);
 /* Actual current ButtonRender player-id/button flash timer and real
  * DisableButtonFlashRendering/ForceButtonFlashRendering flags. */
 bool (*button_flash)(void*,uint64_t controller,int32_t button,float *timer,bool *disable,bool *force);
 bool (*keep_in_view)(void*,bool*,float *game_width,float *game_height);
} MarvelOriginalActionMarkupOps;
enum { MARVEL_ACTION_MARKUP_BUTTON_LIMIT=32 };
typedef struct MarvelOriginalActionCombo {
 MarvelOriginalEffectiveAction source;
 int32_t ids[MARVEL_ACTION_MARKUP_BUTTON_LIMIT],family;
 size_t count;
 float width,height;
} MarvelOriginalActionCombo;
/* Exact original normal-controller branch for actual effective source rows.
 * No fabricated keyboard/device/default selection or fixed action glyph. */
bool marvel_native_action_combo_select(const MarvelOriginalEffectiveAction*,MarvelOriginalActionCombo*);
bool marvel_native_action_markup_measure(const MarvelOriginalActionMarkupOps*,const MarvelNativeControllerOwner*,
 const MarvelControllerOriginalContent*,MarvelNativePagedFont*,MarvelCookedBytes action_id,uint64_t supplied_controller,MarvelOriginalActionCombo*);
bool marvel_native_action_markup_draw(const MarvelOriginalActionMarkupOps*,const MarvelNativeControllerOwner*,
 const MarvelControllerOriginalContent*,MarvelNativePagedFont*,const MarvelOriginalActionCombo*,float baseline_x,float baseline_y,float depth,uint32_t actual_text_color);
/* Direct original ButtonControl.Render -> ButtonRender.RenderButtonCombo
 * (not GameFont markup): no additional text alignment offset or opaque
 * black markup suppression. Caller supplies actual source baseline origin. */
bool marvel_native_action_combo_draw_direct(const MarvelOriginalActionMarkupOps*,const MarvelNativeControllerOwner*,
 const MarvelControllerOriginalContent*,MarvelNativePagedFont*,const MarvelOriginalActionCombo*,float x,float y,float depth,uint32_t color);
/* Exact actual [action=...] token boundary; other source markup belongs
 * the original complete text walker and is not silently treated as action. */
bool marvel_native_action_markup_token(MarvelCookedBytes source,size_t offset,MarvelCookedBytes *action_id,size_t *consumed);
#endif
