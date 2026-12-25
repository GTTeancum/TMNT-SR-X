#include "marvel_product_boot_overlay_runtime.h"
#include <math.h>
static bool fail(MarvelProductBootOverlayRuntime*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductBootOverlayRuntime*r){
 return r&&r->prepared&&!r->failed&&r->overlays&&r->globals&&r->overlays==r->globals->overlays&&r->globals->globals==r->overlays->globals&&
 r->ops&&r->manager&&r->manager->prepared&&!r->manager->failed&&
 marvel_product_boot_overlays_context_owns(r->overlays,r->overlays->manager)&&
 marvel_product_boot_overlays_dlc_owns(r->overlays,r->overlays->rows[MARVEL_BOOT_OVERLAY_DLC].context)&&
 r->popup->context==r->overlays->rows[MARVEL_BOOT_OVERLAY_POPUP].context&&r->dlc->context==r->overlays->rows[MARVEL_BOOT_OVERLAY_DLC].context&&
 marvel_product_menu_context_owns(r->popup,true)&&marvel_product_menu_context_owns(r->dlc,true)&&
 r->save->tree==&r->overlays->rows[MARVEL_BOOT_OVERLAY_SAVE].tree&&r->save->ready;
}
bool marvel_product_boot_overlay_runtime_prepare(MarvelProductBootOverlayRuntime*r,const MarvelProductBootOverlayRuntimeOps*o,MarvelProductBootOverlays*b,MarvelBootContextManager*m,MarvelProductMenuContext*p,MarvelProductMenuContext*d,MarvelProductMenuPresenterOwner*s,MarvelProductGlobalProvider*g,MarvelProductInitialSaveOwner*sv,MarvelProductLocalNetwork*n){
 if(!r||r->prepared||!o||!b||!m||!p||!d||!s||!g||g->overlays!=b||!sv||sv->globals!=g->globals||!n||!o->owns_actual_context_tick||!o->owns_actual_ui_render||!o->read_actual_game_active||!o->read_actual_freeze||!o->read_actual_local_host||!o->read_actual_save_saving||!o->tick_idle_dlc_menu||!o->owns_empty_popup_queue||!o->owns_empty_loading_animator||!o->reset_actual_ping_slow_count)return false;
 *r=(MarvelProductBootOverlayRuntime){.ops=o,.overlays=b,.manager=m,.popup=p,.dlc=d,.save=s,.globals=g,.saves=sv,.network=n,.prepared=true};return true;
}
static bool tick(MarvelProductBootOverlayRuntime*r,float dt){return live(r)&&r->manager->ticking&&isfinite(dt)&&dt>=0&&r->ops->owns_actual_context_tick(r->ops->ctx,r->manager);}
bool marvel_product_boot_overlay_tick_loading(void*u,float dt){
 MarvelProductBootOverlayRuntime*r=u;
 if(!tick(r,dt)||!marvel_product_menu_presenter_tick(r->save,dt))return fail(r);
 /* Original ContextManager.Tick always visits SavingHUD GameMenu.Tick;
  * display timer decays even when icon is not rendered. Read original
  * SaveSystem.Saving from actual native save thread state. */
 if(r->save_timer>0)r->save_timer-=dt;
 bool saving=false;if(!r->ops->read_actual_save_saving(r->ops->ctx,r->saves,&saving))return fail(r);
 if(saving)r->save_timer=3.f;
 /* Source loading animator is initially empty and only ticked if visible.
  * Actual source no-data animator has no frame work, not fabricated EOF. */
 if(r->overlays->loading_visible&&!r->ops->owns_empty_loading_animator(r->ops->ctx,r->overlays))return fail(r);
 ++r->ticks;return true;
}
bool marvel_product_boot_overlay_tick_popup_gates(void*u,float dt,MarvelBootContextTickGates*out){
 MarvelProductBootOverlayRuntime*r=u;bool connected=false,active=false,freeze=false,host=false;
 if(!out||!tick(r,dt)||!r->ops->owns_empty_popup_queue(r->ops->ctx,r->overlays)||
 !marvel_product_debug_closed(r->globals->debug,0)||!marvel_product_debug_closed(r->globals->debug,1)||!marvel_product_debug_closed(r->globals->debug,2)||!marvel_product_debug_closed(r->globals->debug,3)||
 !marvel_product_local_network_connected(r->network,&connected)||!r->ops->read_actual_game_active(r->ops->ctx,&active)||!r->ops->read_actual_freeze(r->ops->ctx,&freeze)||!r->ops->read_actual_local_host(r->ops->ctx,&host))return fail(r);
 /* Original Popup.Visible is actual queue.Count>0. Empty means source
  * Popup.Tick and Render return without touching any candidate choice. */
 *out=(MarvelBootContextTickGates){.network_connected=connected,.game_active=active,.freeze_context=freeze,.have_local_host=host};return true;
}
bool marvel_product_boot_overlay_tick_dlc(void*u,float dt){
 MarvelProductBootOverlayRuntime*r=u;if(!tick(r,dt)||r->overlays->dlc_state!=0||!r->ops->tick_idle_dlc_menu(r->ops->ctx,r->dlc,dt))return fail(r);
 /* Original DLCManager.Tick runs MenuContext.Tick, then FSM.Tick in
  * StateIdle; actual StateIdle dispatch phase Tick is literal no-op.
  * Source finally clears JustShowedMissingPopup. */
 r->just_showed_missing_popup=false;++r->dlc_ticks;return true;
}
bool marvel_product_boot_overlay_loading_visible(void*u,bool visible){
 MarvelProductBootOverlayRuntime*r=u;
 if(!live(r)||!r->ops->owns_actual_context_tick(r->ops->ctx,r->manager)||!r->ops->owns_empty_loading_animator(r->ops->ctx,r->overlays))return fail(r);
 r->overlays->loading_visible=visible;return true;
}
bool marvel_product_boot_overlay_render_ui(void*u,uint64_t context){
 MarvelProductBootOverlayRuntime*r=u;bool connected=false;
 if(!live(r)||!r->ops->owns_actual_ui_render(r->ops->ctx,context)||!r->ops->owns_empty_popup_queue(r->ops->ctx,r->overlays)||
 !marvel_product_global_provider_cursor_hidden(r->globals))return fail(r);
 /* Source RenderUI: Popup.Render, renderer cursor, optional loading,
  * optional saving icon, finally Network lag status. */
 if(r->manager->should_render_loading&&r->overlays->loading_type==0&&r->overlays->loading_visible&&
 !r->ops->owns_empty_loading_animator(r->ops->ctx,r->overlays))return fail(r);
 if(r->save_timer>0&&!marvel_product_menu_presenter_draw(r->save,0,0))return fail(r);
 if(!marvel_product_local_network_connected(r->network,&connected)||connected||!r->ops->reset_actual_ping_slow_count(r->ops->ctx,r->network))return fail(r);
 ++r->render_visits;return true;
}
bool marvel_product_boot_overlay_render_dlc(const MarvelProductBootOverlayRuntime*r){
 /* Original DLCManager.Render returns immediately if FSM IsInState(0). */
 return live(r)&&r->overlays->dlc_state==0;
}
