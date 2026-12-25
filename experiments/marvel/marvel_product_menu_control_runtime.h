#ifndef MARVEL_PRODUCT_MENU_CONTROL_RUNTIME_H
#define MARVEL_PRODUCT_MENU_CONTROL_RUNTIME_H
#include "marvel_product_menu_dialog_owner.h"
#include "marvel_product_menu_selection_owner.h"
#include "marvel_product_menu_presenter_owner.h"
#include "marvel_native_ninepatch.h"
typedef struct MarvelProductMenuControlRuntimeRow{
 const MarvelNativeMenuControl *node;
 const MarvelNativeControllerTexture *nine;
 MarvelNinePatchSource nine_source;
 MarvelProductMenuDialogOwner *dialog;
 MarvelProductMenuSelectionOwner *selection;
 char text[192];
 uint32_t box_override,text_color,text_outline,tint;
 unsigned max_lines,resets;
 bool constructed,initialized,derived,has_focus,active,box_overridden,raw_text,color_override,outline_override,button_cache_empty;
} MarvelProductMenuControlRuntimeRow;
typedef struct MarvelProductMenuControlRuntime{
 MarvelProductGlobalServices *globals;
 MarvelProductMenuPresenterOwner *presenter;
 MarvelProductMenuTextureContent *textures;
 MarvelProductMenuDefaultController *default_controller;
 const MarvelProductMenuDialogOps *dialog_ops;
 const MarvelProductMenuSelectionOps *selection_ops;
 MarvelNativeMenuTree *tree;
 MarvelProductMenuControlRuntimeRow *row;
 size_t capacity;
 bool prepared,failed;
} MarvelProductMenuControlRuntime;
bool marvel_product_menu_controls_prepare(MarvelProductMenuControlRuntime*,MarvelProductGlobalServices*,MarvelProductMenuPresenterOwner*,MarvelProductMenuTextureContent*,MarvelProductMenuDefaultController*,const MarvelProductMenuDialogOps*,const MarvelProductMenuSelectionOps*,MarvelNativeMenuTree*,size_t);
bool marvel_product_menu_controls_construct(void*,MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_init_base(void*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_owns_base(void*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_init_subtype(void*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_owns_subtype(void*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_reset(void*,const MarvelNativeMenuControl*);
bool marvel_product_menu_controls_tick(void*,const MarvelNativeMenuControl*,float);
bool marvel_product_menu_controls_ninepatch(void*,const MarvelNativeMenuControl*,float,float,float);
bool marvel_product_menu_controls_box(void*,const MarvelNativeMenuControl*,uint32_t*,uint32_t*);
bool marvel_product_menu_controls_text_state(void*,const MarvelNativeMenuControl*,MarvelNativeFrontendTextState*);
bool marvel_product_menu_controls_language(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,bool dialog);
bool marvel_product_menu_controls_set_text(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,const char*);
bool marvel_product_menu_controls_set_box(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,uint32_t);
bool marvel_product_menu_controls_set_colors(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,uint32_t,uint32_t);
#endif
