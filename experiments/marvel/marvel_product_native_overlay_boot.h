#ifndef MARVEL_PRODUCT_NATIVE_OVERLAY_BOOT_H
#define MARVEL_PRODUCT_NATIVE_OVERLAY_BOOT_H
#include "marvel_product_menu_context_binding.h"
#include "marvel_product_boot_overlay_runtime.h"
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_native_core_services.h"
#include "marvel_original_product_message_system.h"
typedef struct MarvelProductNativeOverlayBoot MarvelProductNativeOverlayBoot;
typedef struct MarvelProductNativeOverlayMenu {
 MarvelProductNativeOverlayBoot *root;
 MarvelNativeMenuTree *tree;
 MarvelFrontendMenu *typed;
 MarvelProductMenuContext menu;
 MarvelProductMenuContextBinding binding;
 MarvelProductMenuPresenterOwner presenter;
 MarvelProductMenuControlRuntime controls;
 MarvelProductMenuPresenterOps presenter_ops;
 MarvelFrontendPresenterOps draw_ops;
 MarvelNativeFrontendTextOps text_ops;
 MarvelProductMenuDialogOps dialog_ops;
 MarvelProductMenuSelectionOps selection_ops;
 MarvelProductMenuContextBindingOps binding_ops;
 const MarvelNativeMenuControl *active_control;
 MarvelCookedBytes source;
 uint64_t content,context;
 const char *source_key;
 unsigned kind,phase,previous_phase;
 bool prepared,style_repeated,base_initialized,base_reset,language_live;
} MarvelProductNativeOverlayMenu;
typedef struct MarvelProductNativeOverlayBootOps {
 void *ctx;
 bool (*owns_actual_application)(void*,uint64_t);
 bool (*read_actual_network_menu_settings)(void*,bool*,bool*,bool*,bool*,char*);
 bool (*owns_actual_derived_tick)(void*,uint64_t,float);
 bool (*read_actual_freeze)(void*,bool*);
 bool (*owns_original_language_notice)(void*);
 /* Real original media/animation messages; empty clips must still have
  * actual retained source animator owner. */
 const AnimMarvelMessageOps *(*actual_animator_messages)(void*,const MarvelNativeMenuControl*,const MarvelFrontendAnimLease*,const Animator*);
 bool (*read_actual_menu_sound_looped)(void*,MarvelCookedBytes,bool*);
} MarvelProductNativeOverlayBootOps;
struct MarvelProductNativeOverlayBoot {
 const MarvelProductNativeOverlayBootOps *source;
 MarvelProductGlobalServices *globals;
 MarvelProductProcessCtor *process;
 MarvelProductNativeCoreServices *core;
 MarvelProductFrontendDiscProvider *disc;
 MarvelProductBootRenderRegistration *render;
 MarvelProductBootOverlays *overlays;
 MarvelOriginalProductMessageSystem *messages;
 MarvelProductMultiDashOwner *dash;
 MarvelProductMenuTextureContent global_textures;
 MarvelProductMenuDefaultController default_controller;
 MarvelProductNativeOverlayMenu row[4];
 MarvelBootOverlayTree dash_tree;
 MarvelProductBootOverlayOps ops;
 MarvelProductMultiDashOwnerOps dash_ops;
 AnimMarvelMessageOps empty_message_ops;
 MarvelProductContentContext global_content;
 MarvelCookedBytes menu_texture_manifest;
 uint8_t texture_sha[32];
 MarvelCookedEngineUISettings ui;MarvelCookedEngineUIColor colors[16];
 uint64_t button_controller;
 const char *dash_online_loc;
 unsigned dash_online_case;
 size_t popup_queue_count;
 float empty_loading_position[2];
 bool empty_loading_created,empty_loading_visible,prepared,failed;
};
bool marvel_product_native_overlay_boot_prepare(MarvelProductNativeOverlayBoot*,const MarvelProductNativeOverlayBootOps*,MarvelProductGlobalServices*,MarvelProductProcessCtor*,MarvelProductNativeCoreServices*,MarvelProductFrontendDiscProvider*,MarvelProductBootRenderRegistration*,MarvelProductBootOverlays*,MarvelOriginalProductMessageSystem*,MarvelProductMultiDashOwner*,MarvelCookedBytes,const uint8_t sha[32]);
bool marvel_product_native_overlay_boot_owns_player_getter(const MarvelProductNativeOverlayBoot*);
bool marvel_product_native_overlay_boot_owns_menu_ctor(void*,uint64_t);
bool marvel_product_native_overlay_boot_global_load(const MarvelProductNativeOverlayBoot*,MarvelCookedBytes);
bool marvel_product_native_overlay_boot_load_route(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductFrontendLoadRoute*);
bool marvel_product_native_overlay_boot_native_load(void*,const MarvelProductAnimatorSource*,bool);
bool marvel_product_native_overlay_boot_view_release(void*,const MarvelProductContentContext*,const MarvelFrontendAnimLease*);
const AnimMarvelMessageOps *marvel_product_native_overlay_boot_empty_messages(void*,const MarvelNativeMenuControl*,const MarvelFrontendAnimLease*,const Animator*);
bool marvel_product_native_overlay_boot_network_settings(void*,bool*,bool*,bool*,bool*,char*);
bool marvel_product_native_overlay_boot_multidash(void*,MarvelProductMultiDashOwner*);
bool marvel_product_native_overlay_boot_owns_empty_popup(void*,const MarvelProductBootOverlays*);
bool marvel_product_native_overlay_boot_owns_empty_loading(void*,const MarvelProductBootOverlays*);
bool marvel_product_native_overlay_boot_write_loading_visible(void*,MarvelProductBootOverlays*,bool);
bool marvel_product_native_overlay_boot_tick_idle_dlc(void*,MarvelProductMenuContext*,float);
bool marvel_product_native_overlay_boot_multidash_language(void*,MarvelProductMultiDashOwner*);
#endif
