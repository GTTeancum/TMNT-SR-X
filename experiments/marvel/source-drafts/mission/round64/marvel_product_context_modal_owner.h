#ifndef MARVEL_PRODUCT_CONTEXT_MODAL_OWNER_H
#define MARVEL_PRODUCT_CONTEXT_MODAL_OWNER_H
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_eula_popup_runtime.h"
#include "marvel_product_native_outer_frame.h"
#include "marvel_product_boot_overlay_runtime.h"
#include "marvel_product_boot_context_tail_owner.h"
/* Same original source ContextManager state and same native FadeFX.
 * Original Refuse source callback only, never user acceptance. */
typedef struct MarvelProductContextModalOwner {
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductNativeOuterFrame *outer;
 MarvelProductPostbootRootBinding *postboot; /* optional until actual handoff */
 MarvelProductBootOverlayRuntime *overlay;
 MarvelProductEulaPopupRuntime *popup;
 uint64_t popup_visit,last_popup_visit,exit_context,exit_ticket,exit_visit,exit_popup;
 bool prepared,popup_tick_live,exit_written,failed;
} MarvelProductContextModalOwner;
bool marvel_product_context_modal_prepare(MarvelProductContextModalOwner*,MarvelStage01ProductApplicationOwner*,MarvelProductNativeOuterFrame*,MarvelProductBootOverlayRuntime*,MarvelProductEulaPopupRuntime*);
/* Optional actual R60 postboot binding, never a source context switch. */
bool marvel_product_context_modal_bind_postboot(MarvelProductContextModalOwner*,MarvelProductPostbootRootBinding*);
/* Actual boot Popup gate callback and postboot replacement, same runtime. */
bool marvel_product_context_modal_tick_popup(void*,float,bool*,bool*);
bool marvel_product_context_modal_tick_postboot_gates(void*,float,MarvelBootContextTickGates*);
/* Actual Main-only manager root callbacks retain original fixed/global
 * services and execute identical original leaf methods, no old worker. */
bool marvel_product_context_modal_owns_postboot_fixed(void*,uint64_t,float);
bool marvel_product_context_modal_owns_main_current_fixed(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
bool marvel_product_context_modal_tick_postboot_debug(MarvelProductContextModalOwner*,MarvelProductBootContextTailOwner*,float);
bool marvel_product_context_modal_tick_postboot_loading(void*,float);
bool marvel_product_context_modal_tick_postboot_dlc(void*,float);
bool marvel_product_context_modal_pause_postboot_main(MarvelProductContextModalOwner*,MarvelProductBootContextTailOwner*);
bool marvel_product_context_modal_owns_popup_tick(void*,const MarvelProductEulaPopupNative*,uint64_t,float);
/* Direct Max R57 Refuse source callbacks, no fake opaque or immediate Exit. */
bool marvel_product_context_modal_request_exit(void*,uint64_t,uint64_t,float,const uint8_t[4],bool);
bool marvel_product_context_modal_owns_exit(void*,uint64_t,uint64_t,float,const uint8_t[4],bool);
/* Original #1875 second Ready getter is ContextManager.Ready (Fadestate0). */
bool marvel_product_context_modal_read_context_ready(void*,uint64_t,bool*);
/* Original Paris.Tick #52 after actual GameInfo.Tick, before Uninit/Exit.
 * Actual source ContextManager.ShouldExit, not Game.IsActive. */
bool marvel_product_context_modal_read_should_exit(void*,bool*);
#endif
