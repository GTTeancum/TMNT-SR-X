#ifndef MARVEL_PRODUCT_BOOT_OVERLAY_RUNTIME_H
#define MARVEL_PRODUCT_BOOT_OVERLAY_RUNTIME_H
#include "marvel_product_boot_overlays.h"
#include "marvel_product_menu_context.h"
#include "marvel_product_menu_presenter_owner.h"
#include "marvel_product_debug_owner.h"
#include "marvel_product_local_network.h"
#include "marvel_product_global_provider.h"
#include "marvel_product_initial_save_owner.h"
#include "marvel_stage01_source_boot_context_manager.h"
/* Normal source no-popup, idle DLC boot scope. It stops when a real request
 * changes the original source queue/FSM; never accepts a prompt. */
typedef struct MarvelProductBootOverlayRuntimeOps {
 void *ctx;
 bool (*owns_actual_context_tick)(void*,const MarvelBootContextManager*);
 bool (*owns_actual_ui_render)(void*,uint64_t);
 bool (*read_actual_game_active)(void*,bool*);
 bool (*read_actual_freeze)(void*,bool*);
 bool (*read_actual_local_host)(void*,bool*);
 bool (*read_actual_save_saving)(void*,const MarvelProductInitialSaveOwner*,bool*);
 /* Actual same MenuContext.Tick source, no controller, closed DLC. */
 bool (*tick_idle_dlc_menu)(void*,MarvelProductMenuContext*,float);
 /* Original source Popup queue object and native Loading Animator must
  * have been constructed and remain the exact empty source owners. */
 bool (*owns_empty_popup_queue)(void*,const MarvelProductBootOverlays*);
 bool (*owns_empty_loading_animator)(void*,const MarvelProductBootOverlays*);
 bool (*reset_actual_ping_slow_count)(void*,const MarvelProductLocalNetwork*);
} MarvelProductBootOverlayRuntimeOps;
typedef struct MarvelProductBootOverlayRuntime {
 const MarvelProductBootOverlayRuntimeOps *ops;
 MarvelProductBootOverlays *overlays;
 MarvelBootContextManager *manager;
 MarvelProductMenuContext *popup,*dlc;
 MarvelProductMenuPresenterOwner *save;
 MarvelProductGlobalProvider *globals;
 MarvelProductInitialSaveOwner *saves;
 MarvelProductLocalNetwork *network;
 float save_timer;
 unsigned ticks,dlc_ticks,render_visits;
 bool just_showed_missing_popup,prepared,failed;
} MarvelProductBootOverlayRuntime;
bool marvel_product_boot_overlay_runtime_prepare(MarvelProductBootOverlayRuntime*,const MarvelProductBootOverlayRuntimeOps*,MarvelProductBootOverlays*,MarvelBootContextManager*,MarvelProductMenuContext*,MarvelProductMenuContext*,MarvelProductMenuPresenterOwner*,MarvelProductGlobalProvider*,MarvelProductInitialSaveOwner*,MarvelProductLocalNetwork*);
bool marvel_product_boot_overlay_tick_loading(void*,float);
bool marvel_product_boot_overlay_tick_popup_gates(void*,float,MarvelBootContextTickGates*);
bool marvel_product_boot_overlay_tick_dlc(void*,float);
bool marvel_product_boot_overlay_loading_visible(void*,bool);
bool marvel_product_boot_overlay_render_ui(void*,uint64_t);
bool marvel_product_boot_overlay_render_dlc(const MarvelProductBootOverlayRuntime*);
#endif
