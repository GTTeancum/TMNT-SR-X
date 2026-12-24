#ifndef MARVEL_PRODUCT_BOOT_OVERLAYS_H
#define MARVEL_PRODUCT_BOOT_OVERLAYS_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_native_menu_owner.h"
typedef enum MarvelBootOverlayKind {MARVEL_BOOT_OVERLAY_SAVE,MARVEL_BOOT_OVERLAY_POPUP,MARVEL_BOOT_OVERLAY_DLC,MARVEL_BOOT_OVERLAY_COUNT} MarvelBootOverlayKind;
typedef struct MarvelBootOverlayTree {
 MarvelFrontendMenu typed;
 MarvelFrontendNode *nodes;
 MarvelFrontendField *fields;
 MarvelNativeMenuTree tree;
 uint64_t content,context;
 unsigned reset_visits;
 bool initialized;
} MarvelBootOverlayTree;
typedef struct MarvelProductBootOverlayOps {
 void *ctx;
 bool (*owns_context_manager)(void*,uint64_t,uint64_t);
 bool (*owns_render_targets)(void*,uint64_t,float,float); /* two actual source logical targets, native viewport */
 bool (*read_actual_menu)(void*,MarvelBootOverlayKind,const char*,uint64_t*,MarvelCookedBytes*);
 bool (*owns_actual_menu)(void*,MarvelBootOverlayKind,uint64_t,const MarvelFrontendMenu*);
 bool (*alloc_actual_menu_context)(void*,MarvelBootOverlayKind,uint64_t*);
 bool (*owns_actual_menu_context)(void*,MarvelBootOverlayKind,uint64_t);
 /* Actual MenuContext.Init prefix (button/controller/FSM) and tail
  * (layout/active shader/AddStates), GameMenu.Init occurs in between. */
 bool (*menu_context_prefix)(void*,MarvelBootOverlayKind,uint64_t);
 bool (*menu_context_tail)(void*,MarvelBootOverlayKind,uint64_t);
 /* Actual derived Popup/DLC repeat ButtonDisplay.SetupStyle at source. */
 bool (*setup_button_display_style)(void*,MarvelBootOverlayKind,uint64_t);
 const MarvelNativeMenuArtOps *(*art)(void*,MarvelBootOverlayKind);
 bool (*reset_original_menu)(void*,MarvelBootOverlayKind,MarvelNativeMenuTree*);
 bool (*reset_context_prefix)(void*,MarvelBootOverlayKind,uint64_t);
 bool (*reset_context_tail)(void*,MarvelBootOverlayKind,uint64_t);
 bool (*setup_popup_dialog_clear)(void*,uint64_t,bool);
 bool (*setup_loading_animator_empty)(void*,float,float,bool);
 bool (*owns_loading_animator_empty)(void*,float,float,bool);
 bool (*read_actual_steam_initialized)(void*,bool*);
 bool (*owns_original_dlc_empty_app_ids)(void*);
 bool (*owns_original_dlc_load_visit)(void*,uint64_t); /* Context.Load literal ret */
} MarvelProductBootOverlayOps;
typedef struct MarvelProductBootOverlays {
 const MarvelProductBootOverlayOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelBootOverlayTree rows[MARVEL_BOOT_OVERLAY_COUNT];
 uint64_t manager,generation,*serial;
 uint64_t warning,info,dialog,title,selection;
 float dialog_box[2],dialog_offset[2],title_offset[2],selection_bottom_offset[2];
 float loading_x,loading_y,dlc_fade_timer;
 unsigned loading_state,loading_type,dlc_state;
 bool prepared,failed,context_initialized,dlc_initialized,dlc_loaded,should_render_loading,loading_visible;
} MarvelProductBootOverlays;
bool marvel_product_boot_overlays_prepare(MarvelProductBootOverlays*,const MarvelProductBootOverlayOps*,MarvelProductGlobalServices*,uint64_t,uint64_t,uint64_t*);
bool marvel_product_boot_overlays_context_init(MarvelProductBootOverlays*,uint64_t*);
bool marvel_product_boot_overlays_dlc_init(MarvelProductBootOverlays*,uint64_t*);
bool marvel_product_boot_overlays_context_owns(const MarvelProductBootOverlays*,uint64_t);
bool marvel_product_boot_overlays_dlc_owns(const MarvelProductBootOverlays*,uint64_t);
bool marvel_product_boot_overlays_dlc_load(void*,uint64_t*);
bool marvel_product_boot_overlays_dlc_load_owns(void*,uint64_t);
#endif
