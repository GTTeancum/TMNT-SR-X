#ifndef MARVEL_PRODUCT_NATIVE_OVERLAY_BOOT_H
#define MARVEL_PRODUCT_NATIVE_OVERLAY_BOOT_H
#include "marvel_product_menu_context_binding.h"
#include "marvel_product_main_boot_owner.h"
#include "marvel_native_initial_player.h"
#include "marvel_product_boot_overlay_runtime.h"
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_native_core_services.h"
#include "marvel_original_product_message_system.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#include "marvel_recursive_menu_reader.h"
#endif
typedef struct MarvelProductNativeOverlayBoot MarvelProductNativeOverlayBoot;
typedef struct MarvelProductNativeOverlayMenu {
 MarvelProductNativeOverlayBoot *root;
 MarvelNativeMenuTree *tree;
 MarvelFrontendMenu *typed;
 MarvelProductMenuContext menu;
 MarvelProductMainBootOwner *main_owner;
 MarvelProductMenuTextureContent local_textures;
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
typedef struct MarvelNativeDashNotification {
 const MarvelProductDashItem *item;
 const MarvelRetainedAnimAsset *metadata;
 MarvelFrontendAnimLease lease;
 Animator animator;
 AnimMarvelMessageOps messages;
 bool initialized;
} MarvelNativeDashNotification;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelOriginalEarlyPopupCtor {
 uint64_t context,queue,font,fsm,fsm_states,confirm,cancel,channel;
 unsigned current_state,next_state,previous_state;
 int32_t font_index;
 const char*channel_name;
 size_t *queue_count; /* same actual retained Popup backing */
 const uint64_t *states; /* same actual retained MenuContext FSM backing */
 MarvelNativeMenuTree *menu;
 uint64_t menu_identity,manager_identity;
 bool getter_live,getter_complete;
 bool prefix,tail; /* actual before/after nested original GameMenu load */
} MarvelOriginalEarlyPopupCtor;
typedef struct MarvelNativeEarlyMenuSourceOps {
 void *ctx;
 bool (*begin)(void*,MarvelProductEarlyMenuKind,MarvelSourceObjectCacheItem**);
 bool (*binary)(void*,MarvelProductEarlyMenuKind,MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
 bool (*owns_read)(void*,MarvelProductEarlyMenuKind,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
 bool (*end)(void*,MarvelProductEarlyMenuKind,bool);
 bool (*owns_completed)(void*,MarvelProductEarlyMenuKind,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
 /* Actual #9808/#13895 constructor prefix: actual runtime Popup
    derived class and ContextManager getter before nested Load.
    Tail separately requires the real same returned GameMenu store,
    transparentpixel and ButtonDisplay/secondary RenderTarget source. */
 bool (*owns_popup_prefix)(void*,const MarvelProductNativeOverlayBoot*,const MarvelOriginalEarlyPopupCtor*);
 bool (*owns_popup_tail)(void*,const MarvelProductNativeOverlayBoot*,const MarvelOriginalEarlyPopupCtor*);
 /* Real #15145 repeated Animator.Init -> same initialized typed
    Animator2dData.Init early-ret and original source ID.Source binds;
    #15146 blank StartAnim/variant/palette and FlashTimer reset. */
 bool (*owns_saving_anim_init)(void*,const MarvelProductNativeOverlayBoot*,const MarvelRecursiveMenuRow*,const MarvelFrontendPresentedControl*);
 bool (*owns_saving_anim_reset)(void*,const MarvelProductNativeOverlayBoot*,const MarvelRecursiveMenuRow*,const MarvelFrontendPresentedControl*);
 bool (*owns_game_menu_init_tail)(void*,const MarvelProductNativeOverlayBoot*,MarvelProductEarlyMenuKind,const MarvelNativeMenuTree*);
} MarvelNativeEarlyMenuSourceOps;
typedef struct MarvelNativeEarlyMenuSource {
 MarvelProductNativeOverlayBoot*boot;
 MarvelOriginalBinaryReaders*binary;
 const MarvelNativeEarlyMenuSourceOps*ops;
 const MarvelRecursiveMenuOps*recursive_ops;
 MarvelOriginalMainGameMenuOps common;
 MarvelOriginalEarlyGameMenuScope scope;
 MarvelOriginalMainGameMenu *read[2];
 MarvelRecursiveMenuReader *recursive[2];
 MarvelSourceObjectCacheItem *items[2];
 MarvelOriginalEarlyPopupCtor popup;
 float saving_flash_timer;
 bool active[2],binary_live[2],ended[2],completed[2],init_tail[2],saving_anim_inited,saving_anim_reset,prepared,failed;
} MarvelNativeEarlyMenuSource;
#endif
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
 MarvelNativeInitialPlayer *initial_player;
 struct MarvelProductNativeTitleInput *title_input;
 MarvelProductMenuTextureContent global_textures;
 MarvelProductMenuDefaultController default_controller;
 MarvelProductNativeOverlayMenu row[4],registered_main;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelNativeEarlyMenuSource *early_source;
#endif
 MarvelBootOverlayTree dash_tree;
 MarvelProductBootOverlayOps ops;
 MarvelProductMultiDashOwnerOps dash_ops;
 MarvelNativeDashNotification dash_notification;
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
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_native_overlay_boot_bind_early_game_menus(MarvelProductNativeOverlayBoot*,MarvelNativeEarlyMenuSource*,MarvelOriginalBinaryReaders*,const MarvelNativeEarlyMenuSourceOps*,const MarvelRecursiveMenuOps*);
bool marvel_product_native_overlay_boot_owns_popup_getter(const MarvelProductNativeOverlayBoot*,const MarvelOriginalEarlyPopupCtor*,uint64_t);
bool marvel_product_native_overlay_boot_owns_early_source_visit(const MarvelProductNativeOverlayBoot*,MarvelProductEarlyMenuKind);
bool marvel_product_native_overlay_boot_early_source_return(const MarvelProductNativeOverlayBoot*,MarvelProductEarlyMenuKind,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
bool marvel_product_native_overlay_boot_owns_early_recursive(const MarvelProductNativeOverlayBoot*,const MarvelRecursiveMenuReader*);
bool marvel_product_native_overlay_boot_begin_early_resource(MarvelProductNativeOverlayBoot*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveMenuVisit,MarvelCookedBytes);
bool marvel_product_native_overlay_boot_end_early_resource(MarvelProductNativeOverlayBoot*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*);
#endif
struct MarvelProductEulaPopupOwner;
bool marvel_product_native_overlay_boot_popup_dialog(MarvelProductNativeOverlayBoot*,struct MarvelProductEulaPopupOwner*,MarvelNativeMenuControl*,bool,MarvelCookedBytes,float,float,bool);
bool marvel_product_native_overlay_boot_bind_title_input(MarvelProductNativeOverlayBoot*,struct MarvelProductNativeTitleInput*);
bool marvel_product_native_overlay_boot_retained_button_family(MarvelProductNativeOverlayBoot*,uint64_t,unsigned*);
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
struct MarvelProductPostbootLoader;
bool marvel_product_native_overlay_boot_tick_idle_dlc_retained_main(void*,MarvelProductMenuContext*,float,const struct MarvelProductPostbootLoader*);
bool marvel_product_native_overlay_boot_multidash_language(void*,MarvelProductMultiDashOwner*);
/* Direct actual registered MainMenu content/presenter/context path. Root
 * completes source options, actual arrows, flow and drawing adapters. */
bool marvel_product_native_overlay_boot_prepare_main(MarvelProductNativeOverlayBoot*,MarvelProductMainBootOwner*);
bool marvel_product_native_overlay_boot_main_read(void*,uint64_t,const char*,uint64_t*,MarvelCookedBytes*);
bool marvel_product_native_overlay_boot_main_owns(void*,uint64_t,uint64_t,const MarvelFrontendMenu*);
const MarvelNativeMenuArtOps *marvel_product_native_overlay_boot_main_art(void*,MarvelProductMainBootOwner*);
bool marvel_product_native_overlay_boot_main_bind(void*,MarvelProductMainBootOwner*);
bool marvel_product_native_overlay_boot_main_presenter_owns(void*,const MarvelProductMainBootOwner*);
bool marvel_product_native_overlay_boot_main_reset(void*,uint64_t,MarvelNativeMenuTree*);
bool marvel_product_native_overlay_boot_main_menu_ctor(void*,uint64_t);
bool marvel_product_native_overlay_boot_main_tick_tail(void*,MarvelProductMainBootOwner*,uint64_t,float);
bool marvel_product_native_overlay_boot_main_draw(void*,const MarvelProductMainBootOwner*);
bool marvel_product_native_overlay_boot_bind_initial_player(MarvelProductNativeOverlayBoot*,MarvelNativeInitialPlayer*);
#endif
