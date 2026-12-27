#include "marvel_product_boot_overlays.h"
#include "marvel_product_context_state.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static const char*const keys[]={"Menu\\Project\\SavingHUD","Menu\\Project\\Popup","Menu\\Project\\DLC"};
static bool fail(MarvelProductBootOverlays*b){if(b)b->failed=true;return false;}
static bool live(const MarvelProductBootOverlays*b){return b&&b->prepared&&!b->failed&&b->globals&&b->manager&&b->generation&&b->ops&&
 b->globals->generation==b->generation&&b->ops->owns_context_manager(b->ops->ctx,b->manager,b->generation);}
bool marvel_product_boot_overlays_prepare(MarvelProductBootOverlays*b,const MarvelProductBootOverlayOps*o,MarvelProductGlobalServices*g,uint64_t id,uint64_t gen,uint64_t*serial){
 if(!b||b->prepared||b->failed||!o||!g||!id||!gen||!serial||!o->owns_context_manager||!o->owns_render_targets||!o->read_actual_menu||
    !o->owns_actual_menu||!o->alloc_actual_menu_context||!o->owns_actual_menu_context||!o->menu_context_prefix||!o->menu_context_tail||!o->setup_button_display_style||!o->art||
    !o->reset_original_menu||!o->reset_context_prefix||!o->reset_context_tail||!o->setup_popup_dialog_clear||!o->setup_loading_animator_empty||
    !o->owns_loading_animator_empty||!o->read_actual_steam_initialized||!o->owns_original_dlc_empty_app_ids||!o->owns_original_dlc_load_visit)return false;
 if((!!o->construct_actual_menu_context!=!!o->attach_actual_dlc_menu)||
    (!!o->construct_actual_menu_context!=!!o->reset_full_actual_context)||
    (o->construct_actual_menu_context&&(!o->link_actual_saving_hud0||!o->owns_actual_saving_hud0)))return false;
 *b=(MarvelProductBootOverlays){.ops=o,.globals=g,.manager=id,.generation=gen,.serial=serial,.loading_state=5,.source_order=o->construct_actual_menu_context!=NULL,.prepared=true};
 return live(b);
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_product_boot_overlays_bind_ordered_early(MarvelProductBootOverlays*b){
 if(!live(b)||!b->source_order||b->strict_early_game_menu||b->context_initialized||
    b->rows[MARVEL_BOOT_OVERLAY_SAVE].content||b->rows[MARVEL_BOOT_OVERLAY_POPUP].content||
    !b->ops->read_ordered_early_game_menu||!b->ops->owns_ordered_early_game_menu||!b->ops->abort_ordered_early_game_menu)return false;
 b->strict_early_game_menu=true;return true;
}
static bool ordered_early(const MarvelProductBootOverlays*b,MarvelBootOverlayKind k){return b->strict_early_game_menu&&(k==MARVEL_BOOT_OVERLAY_SAVE||k==MARVEL_BOOT_OVERLAY_POPUP);}
#endif
static bool menu_construct(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){
 MarvelBootOverlayTree*r=b->rows+k;MarvelCookedBytes source={0};const char*key=keys[k];
 if(r->initialized||!b->ops->read_actual_menu(b->ops->ctx,k,key,&r->content,&source)||!r->content||!source.data||!source.size)goto failed;
 /* Distinct actual source GameMenu objects; keep typed source and native
  * control storage stable across original global context visits. */
 size_t nc=k==MARVEL_BOOT_OVERLAY_POPUP?32:2,fc=k==MARVEL_BOOT_OVERLAY_POPUP?512:32;
 r->nodes=calloc(nc,sizeof *r->nodes);r->fields=calloc(fc,sizeof *r->fields);if(!r->nodes||!r->fields)goto failed;
 r->typed=(MarvelFrontendMenu){.nodes=r->nodes,.fields=r->fields,.capacity=nc,.field_capacity=fc};
 if(!marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},source,&r->typed)||
    !b->ops->owns_actual_menu(b->ops->ctx,k,r->content,&r->typed))goto failed;
 const MarvelNativeMenuArtOps*a=b->ops->art(b->ops->ctx,k);
 if(!a)goto failed;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ordered_early(b,k)){
  if(!b->ops->read_ordered_early_game_menu(b->ops->ctx,k,r,a)||r->tree.content_owner!=r->content||
     !r->tree.live||r->tree.source_initialized||!b->ops->owns_ordered_early_game_menu(b->ops->ctx,k,r))goto failed;
  r->source_game_menu=true;return true;
 }
#endif
 if(!marvel_native_menu_tree_construct(&r->tree,&r->typed,r->content,b->serial,a))goto failed;
 return true;
failed:
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ordered_early(b,k))b->ops->abort_ordered_early_game_menu(b->ops->ctx,k);
#endif
 return false;
}
static bool menu_init(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){
 MarvelBootOverlayTree*r=b->rows+k;const MarvelNativeMenuArtOps*a=b->ops->art(b->ops->ctx,k);
 if(r->initialized||!a)return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ordered_early(b,k)){
  /* Exact #20061 MethodSpec GameMenu. #14013 visits root MenuObject
     Init only, never GameHUD.Init/Message0 or Menu action-set Reset. */
  if(!r->source_game_menu||!b->ops->owns_ordered_early_game_menu(b->ops->ctx,k,r)||r->source_hud_identity||
     r->source_hud_initialized||r->source_hud_message0||r->source_hud_menu_reset)return false;
 }else
#endif
 if(k==MARVEL_BOOT_OVERLAY_SAVE&&b->source_order){
    /* Original GameHUD.Init #13279 calls ParisObject.Init first;
     * HasFocus, Initialized and actual AddMessageLinks #13282 (0).
     * SavingHUD has distinct native logical source object identity. */
    if(r->source_hud_identity||r->source_hud_initialized||r->source_hud_message0||!r->tree.live||r->tree.source_initialized||
       !marvel_product_global_services_step_current(b->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
       !marvel_product_global_services_identity_begin(b->globals))return false;
    bool ok=*b->serial!=UINT64_MAX;if(ok)r->source_hud_identity=++*b->serial;
    if(!marvel_product_global_services_identity_end(b->globals)||!ok)return false;
    r->source_hud_initialized=r->source_hud_has_focus=true;
    if(!b->ops->link_actual_saving_hud0(b->ops->ctx,b,r))return false;
    r->source_hud_message0=true;r->source_hud_paused=false;
    /* GameHUD.set_Paused(false) #13270 performs original InputActionSet
     * Reset("Menu") regardless of Pause value. Same actual source registry. */
    if(!marvel_source_input_registry_menu_set_reset(&b->globals->data->input))return false;
    r->source_hud_menu_reset=true;
 }
 if(!marvel_native_menu_tree_source_init(&r->tree,a))return false;
 r->initialized=true;return true;
}
static bool menu(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){
 return menu_construct(b,k)&&menu_init(b,k);
}
static bool context_allocate(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){
 MarvelBootOverlayTree*r=b->rows+k;return !r->context&&b->ops->alloc_actual_menu_context(b->ops->ctx,k,&r->context)&&r->context&&
 b->ops->owns_actual_menu_context(b->ops->ctx,k,r->context);
}
static bool context_prefix(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){
 return context_allocate(b,k)&&b->ops->menu_context_prefix(b->ops->ctx,k,b->rows[k].context);
}
static bool reset_menu(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){MarvelBootOverlayTree*r=b->rows+k;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ordered_early(b,k)&&(!r->source_game_menu||!b->ops->owns_ordered_early_game_menu(b->ops->ctx,k,r)))return false;
#endif
 if(!r->initialized||!b->ops->reset_original_menu(b->ops->ctx,k,&r->tree))return false;++r->reset_visits;return true;}
static bool reset_context(MarvelProductBootOverlays*b,MarvelBootOverlayKind k){MarvelBootOverlayTree*r=b->rows+k;
 if(b->source_order){if(!r->context||!r->initialized||!b->ops->reset_full_actual_context(b->ops->ctx,k,r->context))return false;++r->reset_visits;return true;}
 return r->context&&b->ops->reset_context_prefix(b->ops->ctx,k,r->context)&&reset_menu(b,k)&&b->ops->reset_context_tail(b->ops->ctx,k,r->context);}
static MarvelNativeMenuControl* named(MarvelBootOverlayTree*r,const char*name){
 MarvelNativeMenuControl*out=0;for(size_t i=0;i<r->tree.count;i++)if(marvel_cooked_string_equals(r->tree.node[i].source->base.name,name)){if(out)return 0;out=r->tree.node+i;}return out;
}
static bool popup_fields(MarvelProductBootOverlays*b){
 MarvelBootOverlayTree*r=b->rows+MARVEL_BOOT_OVERLAY_POPUP;
 MarvelNativeMenuControl*w=named(r,"Warning"),*i=named(r,"Info"),*d=named(r,"DialogControl"),*t=named(r,"TitleText"),*s=named(r,"SelectionMenuControl");
 if(!w||!i||!d||!t||!s||!b->ops->setup_popup_dialog_clear(b->ops->ctx,d->id,false)||!b->ops->setup_popup_dialog_clear(b->ops->ctx,t->id,false))return false;
 const MarvelFrontendField*size=marvel_cooked_frontend_field(&r->typed,w->ordinal,"Size"),*box=marvel_cooked_frontend_field(&r->typed,d->ordinal,"BoxSize");
 if(!size||!box||size->kind!=MARVEL_FRONTEND_I32||size->count!=4||box->kind!=MARVEL_FRONTEND_F32||box->count!=2)return false;
 b->warning=w->id;b->info=i->id;b->dialog=d->id;b->title=t->id;b->selection=s->id;
 b->dialog_box[0]=box->value.f[0];b->dialog_box[1]=box->value.f[1];
 b->dialog_offset[0]=d->x-w->x;b->dialog_offset[1]=d->y-w->y;b->title_offset[0]=t->x-w->x;b->title_offset[1]=t->y-w->y;
 b->selection_bottom_offset[0]=w->x-s->x;b->selection_bottom_offset[1]=w->y+size->value.i[3]-s->y;return true;
}
bool marvel_product_boot_overlays_bind_context_state(MarvelProductBootOverlays*b,MarvelProductContextState*s)
{
 if(!live(b)||b->context_initialized||b->source_context_state||!s||s->globals!=b->globals||s->manager!=b->manager||
    !marvel_product_context_state_owns_boot(s,s->boot,b->globals))return false;
 b->source_context_state=s;return true;
}
bool marvel_product_boot_overlays_context_init(MarvelProductBootOverlays*b,uint64_t*out){
 if(!live(b)||!out||b->context_initialized||!marvel_product_global_services_step_current(b->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT))return fail(b);
 float w=b->globals->data->engine.logical_resolution[0],h=b->globals->data->engine.logical_resolution[1];
 if(!isfinite(w)||!isfinite(h)||w<=0||h<=0||!b->ops->owns_render_targets(b->ops->ctx,b->manager,w,h))return fail(b);
#ifdef TMNX_MARVEL_SOURCE_LOADING_ATOMIC
 if(!b->source_context_state)return fail(b);
#endif
 if(b->source_context_state&&!marvel_product_context_state_initialize_loading(b->source_context_state,b->globals,b->manager))return fail(b);
 b->loading_state=0;
 if(!menu(b,MARVEL_BOOT_OVERLAY_SAVE)||!reset_menu(b,MARVEL_BOOT_OVERLAY_SAVE))return fail(b);
 b->loading_x=w*.5f;b->loading_y=h*.5f;
 if(!b->ops->setup_loading_animator_empty(b->ops->ctx,b->loading_x,b->loading_y,false))return fail(b);
 b->loading_visible=false;b->loading_type=0;b->should_render_loading=false;
 MarvelBootOverlayTree*p=b->rows+MARVEL_BOOT_OVERLAY_POPUP;
 if(b->source_order){
    if(!context_allocate(b,MARVEL_BOOT_OVERLAY_POPUP)||!menu_construct(b,MARVEL_BOOT_OVERLAY_POPUP)||
       !b->ops->construct_actual_menu_context(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p->context,&p->tree,b->ops->art(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP))||
       !b->ops->menu_context_prefix(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p->context)||
       !b->ops->menu_context_tail(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p->context)||!p->tree.source_initialized)return fail(b);
    p->initialized=true;
 }else if(!context_prefix(b,MARVEL_BOOT_OVERLAY_POPUP)||!menu(b,MARVEL_BOOT_OVERLAY_POPUP)||
    !b->ops->menu_context_tail(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p->context))return fail(b);
 if(!b->ops->setup_button_display_style(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,b->rows[MARVEL_BOOT_OVERLAY_POPUP].context)||!popup_fields(b)||!reset_context(b,MARVEL_BOOT_OVERLAY_POPUP))return fail(b);
 b->context_initialized=true;*out=b->manager;return true;
}
bool marvel_product_boot_overlays_dlc_init(MarvelProductBootOverlays*b,uint64_t*out){
 if(!live(b)||!out||b->dlc_initialized||!b->context_initialized||!marvel_product_global_services_step_current(b->globals,MARVEL_GLOBAL_DLC_INIT)||
    !b->ops->owns_original_dlc_empty_app_ids(b->ops->ctx))return fail(b);
 if(b->source_order){
    if(!context_allocate(b,MARVEL_BOOT_OVERLAY_DLC)||
       !b->ops->construct_actual_menu_context(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC,b->rows[MARVEL_BOOT_OVERLAY_DLC].context,NULL,NULL)||
       !b->ops->menu_context_prefix(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC,b->rows[MARVEL_BOOT_OVERLAY_DLC].context))return fail(b);
 }else if(!context_prefix(b,MARVEL_BOOT_OVERLAY_DLC))return fail(b);
 /* DLCManager.MenuContext.Init starts _menu=null; source PlatformInit
  * first checks Steam. Actual native unavailable means no DLCInfo calls. */
 MarvelBootOverlayTree*r=b->rows+MARVEL_BOOT_OVERLAY_DLC;bool steam;
 if(!b->ops->menu_context_tail(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC,r->context)||!b->ops->read_actual_steam_initialized(b->ops->ctx,&steam)||steam||
    !b->ops->setup_button_display_style(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC,r->context))return fail(b);
 if(b->source_order){
    if(!menu_construct(b,MARVEL_BOOT_OVERLAY_DLC)||
       !b->ops->attach_actual_dlc_menu(b->ops->ctx,r->context,&r->tree,b->ops->art(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC))||
       !r->tree.source_initialized)return fail(b);
    r->initialized=true;
 }else if(!menu(b,MARVEL_BOOT_OVERLAY_DLC))return fail(b);
 if(!reset_context(b,MARVEL_BOOT_OVERLAY_DLC)||!reset_menu(b,MARVEL_BOOT_OVERLAY_DLC))return fail(b);
 b->dlc_fade_timer=0;b->dlc_state=0;b->dlc_initialized=true;*out=r->context;return true;
}
bool marvel_product_boot_overlays_context_owns(const MarvelProductBootOverlays*b,uint64_t id){
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(b&&b->strict_early_game_menu){
  const MarvelBootOverlayTree*r=b->rows+MARVEL_BOOT_OVERLAY_SAVE,*p=b->rows+MARVEL_BOOT_OVERLAY_POPUP;
  return live(b)&&id==b->manager&&b->context_initialized&&r->source_game_menu&&p->source_game_menu&&
   r->initialized&&r->reset_visits==1&&!r->source_hud_identity&&!r->source_hud_initialized&&!r->source_hud_message0&&!r->source_hud_menu_reset&&
   p->initialized&&p->reset_visits==1&&b->ops->owns_ordered_early_game_menu(b->ops->ctx,MARVEL_BOOT_OVERLAY_SAVE,r)&&
   b->ops->owns_ordered_early_game_menu(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p)&&
   b->ops->owns_actual_menu_context(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,p->context)&&b->warning&&b->info&&b->dialog&&b->title&&b->selection;
 }
#endif
 return live(b)&&id==b->manager&&b->context_initialized&&b->rows[MARVEL_BOOT_OVERLAY_SAVE].initialized&&
    b->rows[MARVEL_BOOT_OVERLAY_SAVE].reset_visits==1&&
    (!b->source_order||(b->rows[MARVEL_BOOT_OVERLAY_SAVE].source_hud_initialized&&b->rows[MARVEL_BOOT_OVERLAY_SAVE].source_hud_has_focus&&
       b->rows[MARVEL_BOOT_OVERLAY_SAVE].source_hud_message0&&b->rows[MARVEL_BOOT_OVERLAY_SAVE].source_hud_menu_reset&&b->ops->owns_actual_saving_hud0(b->ops->ctx,b,b->rows+MARVEL_BOOT_OVERLAY_SAVE)))&&
    b->rows[MARVEL_BOOT_OVERLAY_POPUP].initialized&&b->rows[MARVEL_BOOT_OVERLAY_POPUP].reset_visits==1&&
    b->ops->owns_actual_menu_context(b->ops->ctx,MARVEL_BOOT_OVERLAY_POPUP,b->rows[MARVEL_BOOT_OVERLAY_POPUP].context)&&b->warning&&b->info&&b->dialog&&b->title&&b->selection;
}
bool marvel_product_boot_overlays_dlc_owns(const MarvelProductBootOverlays*b,uint64_t id){
 return live(b)&&b->dlc_initialized&&id==b->rows[MARVEL_BOOT_OVERLAY_DLC].context&&b->rows[MARVEL_BOOT_OVERLAY_DLC].initialized&&
    b->rows[MARVEL_BOOT_OVERLAY_DLC].reset_visits==2&&b->ops->owns_actual_menu_context(b->ops->ctx,MARVEL_BOOT_OVERLAY_DLC,id);
}
bool marvel_product_boot_overlays_dlc_load(void*u,uint64_t*out){MarvelProductBootOverlays*b=u;
 if(!live(b)||!out||b->dlc_loaded||!marvel_product_boot_overlays_dlc_owns(b,b->rows[MARVEL_BOOT_OVERLAY_DLC].context)||
    !b->ops->owns_original_dlc_load_visit(b->ops->ctx,b->rows[MARVEL_BOOT_OVERLAY_DLC].context))return fail(b);
 b->dlc_loaded=true;*out=b->rows[MARVEL_BOOT_OVERLAY_DLC].context;return true;
}
bool marvel_product_boot_overlays_dlc_load_owns(void*u,uint64_t id){MarvelProductBootOverlays*b=u;return live(b)&&b->dlc_loaded&&marvel_product_boot_overlays_dlc_owns(b,id);}
