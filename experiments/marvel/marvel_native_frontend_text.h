#ifndef MARVEL_NATIVE_FRONTEND_TEXT_H
#define MARVEL_NATIVE_FRONTEND_TEXT_H
#include "marvel_stage01_native_menu_owner.h"
#include "marvel_native_dialog_ordinary.h"
#include "marvel_native_action_markup.h"
/* Actual original runtime text state supplied by retained source menu owner.
 * Scoped visual-only owner may prove fully-disclosed source Dialog state;
 * never assume source typewriter/scroll state or fake controller. */
typedef struct MarvelNativeFrontendTextState {
 MarvelCookedBytes raw_text,loc_id;
 uint32_t color,outline,forced_color;
 float box_width,box_height;
 bool has_text,has_loc,has_color,has_outline,has_box,has_forced,dialog_fully_disclosed;
} MarvelNativeFrontendTextState;
typedef struct MarvelNativeFrontendTextOps {
 void *ctx;
 bool (*owns_control)(void*,const MarvelNativeMenuControl*);
 MarvelNativePagedFont *(*read_font)(void*,MarvelCookedBytes original_font);
 bool (*read_localized)(void*,MarvelCookedBytes original_loc_id,MarvelCookedBytes*);
 bool (*read_state)(void*,const MarvelNativeMenuControl*,MarvelNativeFrontendTextState*);
 bool (*resolve_color)(void*,MarvelCookedBytes actual_global_color_id,uint32_t*);
 /* Actual source MenuController.GetActionIDFromMenuAction and actual
  * controller/default controller lease, no fabricated device. */
 bool (*read_menu_action)(void*,const MarvelNativeMenuControl*,int32_t source_action,MarvelCookedBytes*,uint64_t*);
 const MarvelOriginalActionMarkupOps *action;
 const MarvelNativeControllerOwner *controller;
 const MarvelControllerOriginalContent *controller_source;
 float game_width;
 float button_text_offset[2],button_offset_y;
 bool button_vertical_center,source_original_alpha_blend,source_button_settings_ready;
} MarvelNativeFrontendTextOps;
/* Actual source MenuTextControl / FloatTextControl / DialogControl /
 * ButtonControl source-typed renderer. First scope plain UTF8 Case0 or
 * ASCII lower/uppercase, complete ordinary Dialog block, and exact source
 * [action=...] normal controller tokens at native scale1. Other markup,
 * runtime typewriter/scroll and unavailable real source owners fail closed. */
bool marvel_native_frontend_text_draw(void*,const MarvelNativeMenuControl*,float x,float y,float depth);
#endif
