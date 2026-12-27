#ifndef MARVEL_PRODUCT_MENU_CONTROL_RUNTIME_H
#define MARVEL_PRODUCT_MENU_CONTROL_RUNTIME_H
#include "marvel_product_menu_dialog_owner.h"
#include "marvel_product_menu_selection_owner.h"
#include "marvel_product_menu_presenter_owner.h"
#include "marvel_native_ninepatch.h"
typedef struct MarvelProductMissionRenderStepOps {
 void*ctx;
 bool(*owns_actual_install)(void*,const MarvelNativeMenuControl*);
 bool(*owns_actual_render)(void*,const MarvelNativeMenuControl*,float x,float y,float depth);
 /* Original delegate #1885 has no position parameter. Actual renderer
    current target/offset and same typed Mission dictionary own this. */
 bool(*render_actual_lines)(void*,const MarvelNativeMenuControl*);
} MarvelProductMissionRenderStepOps;
typedef struct MarvelProductMenuControlRuntimeRow{
 const MarvelNativeMenuControl *node;
 const MarvelNativeControllerTexture *nine;
 MarvelProductMenuTextureContent *nine_owner;
 MarvelNinePatchSource nine_source;
 MarvelProductMenuDialogOwner *dialog;
 MarvelProductMenuSelectionOwner *selection;
 const MarvelProductMissionRenderStepOps *mission_render_step;
 char text[192];
 uint32_t box_override,text_color,text_outline,tint;
 unsigned max_lines,resets;
 bool constructed,initialized,derived,has_focus,active,box_overridden,raw_text,color_override,outline_override,button_cache_empty;
} MarvelProductMenuControlRuntimeRow;
typedef struct MarvelProductMenuControlRuntime{
 MarvelProductGlobalServices *globals;
 MarvelProductMenuPresenterOwner *presenter;
 MarvelProductMenuTextureContent *textures;
 void *texture_route_ctx;
 bool (*texture_route)(void*,MarvelCookedBytes,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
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
/* #1881 installs original RenderLines delegate only after base Init.
 * No constructor-time delegate or synthetic line rendering. */
bool marvel_product_menu_controls_bind_mission_render_step(MarvelProductMenuControlRuntime*,const MarvelNativeMenuControl*,const MarvelProductMissionRenderStepOps*);
bool marvel_product_menu_controls_draw_mission_render_step(void*,const MarvelNativeMenuControl*,float,float,float);

#endif
