#ifndef MARVEL_PRODUCT_MENU_DIALOG_OWNER_H
#define MARVEL_PRODUCT_MENU_DIALOG_OWNER_H
#include "marvel_product_menu_context.h"
#include "marvel_native_dialog_ordinary.h"
#include "marvel_native_frontend_text.h"
/* The normal source DefaultController is lazy and independent of players;
 * real physical controller state is not created by this display object. */
typedef struct MarvelProductMenuDefaultController {
 MarvelProductGlobalServices *globals;
 uint64_t identity,wrappers[15],target[15];
 bool created,test_disconnection;
} MarvelProductMenuDefaultController;
typedef struct MarvelProductMenuDialogOps {
 void *ctx;
 bool (*owns_actual_control)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_constructor)(void*,const MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
 bool (*owns_actual_init)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_reset_text)(void*,const MarvelNativeMenuControl*);
 bool (*read_actual_button_family)(void*,uint64_t,int32_t*,int32_t*,bool*);
 bool (*set_actual_button_render_controller)(void*,uint64_t);
 bool (*read_actual_font_count)(void*,size_t*);
 bool (*read_actual_localized)(void*,MarvelCookedBytes,MarvelCookedBytes*);
 MarvelNativePagedFont *(*read_actual_font)(void*,MarvelCookedBytes);
 bool (*read_actual_text_sound_looped)(void*,MarvelCookedBytes,bool*);
 bool (*update_actual_parent_size)(void*,const MarvelNativeMenuControl*,const MarvelNativeDialogOrdinary*,bool early_empty);
} MarvelProductMenuDialogOps;
typedef struct MarvelProductMenuDialogOwner {
 const MarvelProductMenuDialogOps *ops;
 MarvelProductMenuDefaultController *controller;
 const MarvelNativeMenuControl *node;
 MarvelNativeDialogOrdinary plan;
 char *text;
 size_t text_size;
 uint64_t actual_controller;
 int32_t controller_type,button_family,current_line,current_letter,current_block;
 float text_width,lines_per_box;
 bool dual_stick,looped_sound,initialized,played,done,wait_for_next,early_empty,clear_on_done,failed;
} MarvelProductMenuDialogOwner;
bool marvel_product_menu_default_get(MarvelProductMenuDefaultController*,MarvelProductGlobalServices*,uint64_t*);
bool marvel_product_menu_dialog_ctor_getters(MarvelProductMenuDefaultController*,MarvelProductGlobalServices*,const MarvelProductMenuDialogOps*,const MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
bool marvel_product_menu_dialog_init(MarvelProductMenuDialogOwner*,const MarvelProductMenuDialogOps*,MarvelProductMenuDefaultController*,const MarvelNativeMenuControl*);
bool marvel_product_menu_dialog_set_clear_on_done(MarvelProductMenuDialogOwner*,bool);
bool marvel_product_menu_dialog_reset(MarvelProductMenuDialogOwner*);
bool marvel_product_menu_dialog_read_state(const MarvelProductMenuDialogOwner*,MarvelNativeFrontendTextState*);
#endif
