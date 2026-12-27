#ifndef MARVEL_PRODUCT_BOOT_OVERLAYS_H
#define MARVEL_PRODUCT_BOOT_OVERLAYS_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_native_menu_owner.h"
typedef enum MarvelBootOverlayKind {MARVEL_BOOT_OVERLAY_SAVE,MARVEL_BOOT_OVERLAY_POPUP,MARVEL_BOOT_OVERLAY_DLC,MARVEL_BOOT_OVERLAY_COUNT} MarvelBootOverlayKind;
struct MarvelProductBootOverlays;
typedef struct MarvelBootOverlayTree {
 MarvelFrontendMenu typed;
 MarvelFrontendNode *nodes;
 MarvelFrontendField *fields;
 MarvelNativeMenuTree tree;
 uint64_t content,context;
 unsigned reset_visits;
 bool initialized;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 bool source_game_menu; /* actual original #20061 GameMenu, not GameHUD */
#endif
 /* Legacy diagnostic Saving GameHUD ParisObject base and source Message0
  * link, distinct from its native menu/content identity. */
 uint64_t source_hud_identity;
 bool source_hud_initialized,source_hud_has_focus,source_hud_message0,source_hud_paused,source_hud_menu_reset;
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
 /* True product ctor/load order. Popup has actual constructed tree
  * before base Init; DLC begins with null menu and loads after base Init.
  * These adapters use actual ProductMenuContext source owner. */
 bool (*construct_actual_menu_context)(void*,MarvelBootOverlayKind,uint64_t,MarvelNativeMenuTree*,const MarvelNativeMenuArtOps*);
 bool (*attach_actual_dlc_menu)(void*,uint64_t,MarvelNativeMenuTree*,const MarvelNativeMenuArtOps*);
 bool (*reset_full_actual_context)(void*,MarvelBootOverlayKind,uint64_t);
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
 bool (*link_actual_saving_hud0)(void*,const struct MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
 bool (*owns_actual_saving_hud0)(void*,const struct MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* Exact original GameMenu loader already entered actual process
    global #9777 scope before the existing raw read. Finish original
    recursive source Read on the actual same tree, no flat fallback. */
 bool (*read_ordered_early_game_menu)(void*,MarvelBootOverlayKind,MarvelBootOverlayTree*,const MarvelNativeMenuArtOps*);
 bool (*owns_ordered_early_game_menu)(void*,MarvelBootOverlayKind,const MarvelBootOverlayTree*);
 void (*abort_ordered_early_game_menu)(void*,MarvelBootOverlayKind);
#endif
} MarvelProductBootOverlayOps;
typedef struct MarvelProductBootOverlays {
 const MarvelProductBootOverlayOps *ops;
 struct MarvelProductContextState *source_context_state;
 MarvelProductGlobalServices *globals;
 MarvelBootOverlayTree rows[MARVEL_BOOT_OVERLAY_COUNT];
 uint64_t manager,generation,*serial;
 uint64_t warning,info,dialog,title,selection;
 float dialog_box[2],dialog_offset[2],title_offset[2],selection_bottom_offset[2];
 float loading_x,loading_y,dlc_fade_timer;
 unsigned loading_state,loading_type,dlc_state;
 bool source_order,prepared,failed,context_initialized,dlc_initialized,dlc_loaded,should_render_loading,loading_visible;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 bool strict_early_game_menu;
#endif
} MarvelProductBootOverlays;
bool marvel_product_boot_overlays_prepare(MarvelProductBootOverlays*,const MarvelProductBootOverlayOps*,MarvelProductGlobalServices*,uint64_t,uint64_t,uint64_t*);
bool marvel_product_boot_overlays_bind_context_state(MarvelProductBootOverlays*,struct MarvelProductContextState*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_boot_overlays_bind_ordered_early(MarvelProductBootOverlays*);
#endif
bool marvel_product_boot_overlays_context_init(MarvelProductBootOverlays*,uint64_t*);
bool marvel_product_boot_overlays_dlc_init(MarvelProductBootOverlays*,uint64_t*);
bool marvel_product_boot_overlays_context_owns(const MarvelProductBootOverlays*,uint64_t);
bool marvel_product_boot_overlays_dlc_owns(const MarvelProductBootOverlays*,uint64_t);
bool marvel_product_boot_overlays_dlc_load(void*,uint64_t*);
bool marvel_product_boot_overlays_dlc_load_owns(void*,uint64_t);
#endif
