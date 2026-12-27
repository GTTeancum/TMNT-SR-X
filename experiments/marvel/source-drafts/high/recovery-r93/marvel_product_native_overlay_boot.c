#include "marvel_product_native_overlay_boot.h"
#include "marvel_product_native_title_input.h"
#include "marvel_product_eula_popup_owner.h"
#include "marvel_product_postboot_loader.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <SDL_atomic.h>
SDL_atomic_t marvel_main_control_diagnostic,marvel_main_overlay_diagnostic;
#define DASH 3
#define MAIN 4
#define T(x) "ParisSerializer." #x "ReadWriter"
enum {NONE,READ,CONSTRUCT,CTX_CTOR,PREFIX,TAIL,DERIVED,RESET,LANGUAGE,TICK};
static const char*const keys[4]={"Menu\\Project\\SavingHUD","Menu\\Project\\Popup","Menu\\Project\\DLC","Menu\\Project\\MultiplayerDash"};
static bool live(const MarvelProductNativeOverlayBoot*b){return b&&b->prepared&&!b->failed&&b->source&&b->globals&&b->globals->constructed&&!b->globals->failed&&b->source->owns_actual_application(b->source->ctx,b->globals->generation);}
static bool fail(MarvelProductNativeOverlayBoot*b){if(b)b->failed=true;return false;}
static bool step(const MarvelProductNativeOverlayBoot*b,unsigned k){return live(b)&&marvel_product_global_services_step_current(b->globals,k==MARVEL_BOOT_OVERLAY_DLC?MARVEL_GLOBAL_DLC_INIT:MARVEL_GLOBAL_CONTEXT_MANAGER_INIT);}
static bool type(const MarvelNativeMenuControl*n,const char*t){return n&&n->source&&marvel_cooked_string_equals(n->source->base.reader_name,t);}
static const MarvelFrontendField *field(const MarvelNativeMenuControl*n,const char*k){return n?marvel_cooked_frontend_field(n->typed,n->ordinal,k):NULL;}
static MarvelCookedBytes bytes(const char*k){return (MarvelCookedBytes){(const uint8_t*)k,strlen(k)};}
static bool canonical(MarvelCookedBytes a,MarvelCookedBytes b){
 if(a.size!=b.size||!a.data||!b.data)return false;for(size_t i=0;i<a.size;i++){unsigned x=a.data[i],y=b.data[i];if(x=='/')x='\\';if(y=='/')y='\\';if(x>='A'&&x<='Z')x+=32;if(y>='A'&&y<='Z')y+=32;if(x!=y)return false;}return true;
}
static bool context_same(const MarvelProductContentContext*a,const MarvelProductContentContext*b){return a&&b&&a->manager==b->manager&&a->context==b->context&&a->global==b->global;}
static bool owns_context(void*u,uint64_t id,uint64_t gen){MarvelProductNativeOverlayBoot*b=u;return live(b)&&id==b->process->context&&gen==b->globals->generation&&id!=0;}
static bool owns_targets(void*u,uint64_t id,float w,float h){MarvelProductNativeOverlayBoot*b=u;return owns_context(b,id,b->globals->generation)&&w==b->globals->data->engine.logical_resolution[0]&&h==b->globals->data->engine.logical_resolution[1]&&marvel_product_boot_render_registration_owns_targets(b->render,b->render->targets);}
static bool main_registered(const MarvelProductNativeOverlayMenu*r){
 const MarvelProductMainBootOwner*m=r?r->main_owner:NULL;
 return r&&live(r->root)&&r->kind==MAIN&&m&&m->allocated&&m->registry&&m->registry->current&&m->context&&m->context==r->context&&m->registry->current->actual_source_object==m&&marvel_stage01_native_boot_registry_owns_registered(m->registry,MARVEL_BOOT_MAIN,m->context,m->ticket);
}
static bool menu_reached(MarvelProductNativeOverlayMenu*r){return r->kind==MAIN?main_registered(r)&&!r->main_owner->entered:step(r->root,r->kind);}
static bool ctx_current(MarvelProductNativeOverlayMenu*r,const MarvelProductMenuContext*m){return r&&live(r->root)&&m&&(r->kind==MAIN?m==&r->main_owner->menu&&main_registered(r):m==&r->menu)&&m->context&&m->context==r->context;}
static bool alloc_context(MarvelProductNativeOverlayBoot*b,unsigned k,uint64_t*out){
 if(!step(b,k)||!out||*out||b->row[k].context||!marvel_product_global_services_identity_begin(b->globals))return false;
 bool ok=*b->globals->serial<UINT64_MAX;if(ok)*out=b->row[k].context=++*b->globals->serial;
 return marvel_product_global_services_identity_end(b->globals)&&ok;
}
static bool alloc_overlay(void*u,MarvelBootOverlayKind k,uint64_t*out){return k!=MARVEL_BOOT_OVERLAY_SAVE&&k<MARVEL_BOOT_OVERLAY_COUNT&&alloc_context(u,k,out);}
static bool owns_overlay(void*u,MarvelBootOverlayKind k,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return live(b)&&k!=MARVEL_BOOT_OVERLAY_SAVE&&k<MARVEL_BOOT_OVERLAY_COUNT&&id&&b->row[k].context==id;}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
static bool early_kind(unsigned k){return k==MARVEL_EARLY_MENU_SAVING||k==MARVEL_EARLY_MENU_POPUP;}
static bool early_id(MarvelProductNativeOverlayBoot*b,uint64_t*out){
 if(!step(b,MARVEL_EARLY_MENU_POPUP)||!out||*out||!marvel_product_global_services_identity_begin(b->globals))return false;
 bool ok=*b->globals->serial<UINT64_MAX;if(ok)*out=++*b->globals->serial;
 return marvel_product_global_services_identity_end(b->globals)&&ok;
}
static bool popup_before_load(MarvelNativeEarlyMenuSource*s){
 MarvelProductNativeOverlayBoot*b=s->boot;MarvelProductNativeOverlayMenu*r=b->row+MARVEL_EARLY_MENU_POPUP;
 MarvelOriginalEarlyPopupCtor*q=&s->popup;
 const MarvelBootOverlayTree*save=b->overlays->rows+MARVEL_BOOT_OVERLAY_SAVE;
 /* Actual #20061 after Saving GameMenu.Init/Reset and loading Animator
    SetPosition/Visible/flags, before explicit new Popup #9808. */
 if(!s->completed[MARVEL_EARLY_MENU_SAVING]||!save->source_game_menu||!save->initialized||save->reset_visits!=1||
    !b->empty_loading_created||b->empty_loading_visible||b->overlays->loading_state!=0||b->overlays->loading_type||b->overlays->should_render_loading||
    !r->context||r->menu.prepared||q->prefix||q->context||b->popup_queue_count)return false;
 q->context=r->context;q->queue_count=&b->popup_queue_count;q->states=r->menu.states;
 /* Original #9808 Popup queue, FontID; #13895 MenuContext FSM #9747
    (255/255/255 and distinct dictionary), sounds; #19955 Context
    ctor ChannelID then actual runtime type Name Popup. Same path
    uses actual native row/context identity allocated by source caller. */
 if(!early_id(b,&q->queue))return false;
 /* #9808 four Vector2.Zero stores after the queue, before FontID. */
 memset(b->overlays->selection_bottom_offset,0,sizeof b->overlays->selection_bottom_offset);
 memset(b->overlays->dialog_offset,0,sizeof b->overlays->dialog_offset);
 memset(b->overlays->title_offset,0,sizeof b->overlays->title_offset);
 memset(b->overlays->dialog_box,0,sizeof b->overlays->dialog_box);
 if(!early_id(b,&q->font))return false;q->font_index=-1;
 if(!early_id(b,&q->fsm))return false;q->current_state=q->next_state=q->previous_state=255;
 if(!early_id(b,&q->fsm_states)||!early_id(b,&q->confirm)||!early_id(b,&q->cancel)||!early_id(b,&q->channel))return false;
 q->channel_name="Popup";q->prefix=true;
 /* At #13895 0x33 actual ContextManager.Singleton, immediately after
    base Context ctor and BEFORE LoadContent<GameMenu>. Getter result
    is the same retained process singleton, not Popup's own identity. */
 q->getter_live=true;
 if(!marvel_product_native_overlay_boot_owns_popup_getter(b,q,b->process->context)){
  q->getter_live=false;return false;
 }
 q->manager_identity=b->process->context;
 bool ok=s->ops->owns_popup_prefix(s->ops->ctx,b,q);
 q->getter_live=false;q->getter_complete=ok;return ok;
}
bool marvel_product_native_overlay_boot_owns_popup_getter(const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*q,uint64_t manager){
 const MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!s||q!=&s->popup||!q->prefix||!q->getter_live||q->getter_complete||!manager||
 manager!=b->process->context||manager!=b->overlays->manager||manager!=b->globals->ctor[MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT]||
 (q->manager_identity&&q->manager_identity!=manager)||q->context==manager||!step(b,MARVEL_EARLY_MENU_POPUP)||
 !s->completed[0]||!s->saving_anim_inited||!s->saving_anim_reset||s->active[1]||s->items[1]||
 !b->empty_loading_created||b->empty_loading_visible||!b->overlays->source_context_state||
 b->overlays->source_context_state!=&b->process->source_context_state||
 !marvel_product_process_ctor_owns(b->process,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,manager))return false;
 MarvelProductContextSnapshot state={0};
 return marvel_product_context_state_owns_boot(&b->process->source_context_state,b->process->boot,b->globals)&&
 marvel_product_context_state_read(&b->process->source_context_state,&state)&&state.loading_state==0&&
 !state.context&&!state.worker&&!state.worker_alive&&!state.handed_off&&!state.editor;
}
static void abort_early(void*u,MarvelBootOverlayKind k){
 MarvelProductNativeOverlayBoot*b=u;MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!s||!early_kind(k))return;
 if(!s->active[k]||s->ended[k]){s->failed=true;return;}
 if(s->read[k]&&s->read[k]->phase!=MMG_RETURN)marvel_original_main_gamemenu_abort(s->read[k]);
 s->ops->end(s->ops->ctx,(MarvelProductEarlyMenuKind)k,false);
 s->active[k]=false;s->ended[k]=true;s->failed=true;
}
static bool early_begin(MarvelNativeEarlyMenuSource*s,unsigned k){
 if(!s||!s->prepared||s->failed||!early_kind(k)||s->items[k]||s->active[k]||s->ended[k]||!step(s->boot,k))return false;
 if(k==MARVEL_EARLY_MENU_POPUP&&(!popup_before_load(s)||!s->popup.getter_complete||s->popup.manager_identity!=s->boot->process->context))return false;
 if(!s->ops->begin(s->ops->ctx,(MarvelProductEarlyMenuKind)k,s->items+k)||!s->items[k])return false;
 s->active[k]=true;return true;
}
static bool scope_read(void*u,const MarvelOriginalMainGameMenu*r,MarvelProductEarlyMenuKind k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes raw,uint64_t content){
 MarvelNativeEarlyMenuSource*s=u;
 if(!s||!s->prepared||s->failed||!early_kind(k)||!s->active[k]||!s->binary_live[k]||s->ended[k]||s->read[k]!=r||s->items[k]!=item)return false;
 const MarvelProductNativeOverlayMenu*m=s->boot->row+k;
 return live(s->boot)&&step(s->boot,k)&&m->source.data==raw.data&&m->source.size==raw.size&&m->content==content&&
  s->ops->owns_read(s->ops->ctx,k,item,raw,content);
}
static unsigned source_index(const MarvelNativeEarlyMenuSource*s,const MarvelOriginalMainGameMenu*r){
 for(unsigned k=0;k<2;k++)if(s->read[k]==r)return k;return 2;
}
static bool early_event(void*u,const MarvelOriginalMainGameMenu*r,const MarvelMainMenuReadEvent*e,const void*x,const MarvelOriginalBinaryReader*b){
 MarvelNativeEarlyMenuSource*s=u;unsigned k=source_index(s,r);
 return early_kind(k)&&s->recursive[k]&&marvel_recursive_menu_owns_event(s->recursive[k],r,e,x,b);
}
static bool early_menu_complete(void*u,const MarvelOriginalMainGameMenu*r,const MarvelNativeMenuTree*t){
 MarvelNativeEarlyMenuSource*s=u;unsigned k=source_index(s,r);
 return early_kind(k)&&s->recursive[k]&&marvel_recursive_menu_owns_completed(s->recursive[k],r,t);
}
static bool early_physical(void*u,MarvelOriginalMainGameMenu*r,const MarvelNativeMenuArtOps*a){
 MarvelNativeEarlyMenuSource*s=u;unsigned k=source_index(s,r);
 return early_kind(k)&&s->recursive[k]&&marvel_recursive_menu_run(s->recursive[k],r,a);
}
bool marvel_product_native_overlay_boot_owns_early_source_visit(const MarvelProductNativeOverlayBoot*b,MarvelProductEarlyMenuKind k){
 const MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!live(b)||!s||!s->prepared||s->failed||!early_kind(k)||s->ended[k]||s->completed[k]||
    !b->overlays->strict_early_game_menu||!step(b,k)||b->process->thread!=SDL_ThreadID()||s->active[1u-k])return false;
 const MarvelProductNativeOverlayMenu*m=b->row+k;
 /* Before the process #9777 item, the actual native source caller is
    at its precise READ visit. During raw/binary/recursive/end only
    the retained actual source item keeps that occurrence live. */
 return m->root==b&&(s->active[k]?s->items[k]!=NULL:(m->phase==READ&&!m->source.data));
}
bool marvel_product_native_overlay_boot_early_source_return(const MarvelProductNativeOverlayBoot*b,MarvelProductEarlyMenuKind k,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes raw,uint64_t id){
 const MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 return s&&early_kind(k)&&s->read[k]&&s->active[k]&&s->items[k]==item&&
  marvel_original_early_gamemenu_owns_return(s->read[k],k,item,raw,id);
}
static bool early_ordered(void*u,MarvelBootOverlayKind k,MarvelBootOverlayTree*t,const MarvelNativeMenuArtOps*a){
 MarvelProductNativeOverlayBoot*b=u;MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!s||!early_kind(k)||!s->active[k]||!s->binary_live[k]||s->ended[k]||s->read[k]||s->recursive[k]||t!=b->overlays->rows+k)return false;
 MarvelProductNativeOverlayMenu*m=b->row+k;
 if(!m->prepared||m->tree!=&t->tree||m->typed!=&t->typed||m->content!=t->content||a!=&m->presenter.art)return false;
 s->read[k]=calloc(1,sizeof *s->read[k]);s->recursive[k]=calloc(1,sizeof *s->recursive[k]);
 if(!s->read[k]||!s->recursive[k]||
    !marvel_original_early_gamemenu_prepare(s->read[k],b->disc,s->binary,&s->common,&s->scope,(MarvelProductEarlyMenuKind)k,&t->tree,&t->typed)||
    !marvel_original_early_gamemenu_enter(s->read[k],s->items[k],m->source,t->content)||
    !marvel_original_main_gamemenu_bind_typed(s->read[k],&t->typed)||
    !marvel_recursive_menu_prepare(s->recursive[k],s->recursive_ops,s->read[k],&m->controls,&m->presenter)||
    !marvel_original_main_gamemenu_run_ordered(s->read[k],a))return false;
 if(!marvel_product_native_overlay_boot_early_source_return(b,(MarvelProductEarlyMenuKind)k,s->items[k],m->source,t->content))return false;
 bool ok=s->ops->end(s->ops->ctx,(MarvelProductEarlyMenuKind)k,true);s->ended[k]=true;s->active[k]=false;
 if(!ok||!s->ops->owns_completed(s->ops->ctx,(MarvelProductEarlyMenuKind)k,s->items[k],m->source,t->content))return false;
 s->completed[k]=true;
 if(k==MARVEL_BOOT_OVERLAY_POPUP){ /* #13895 0x4e exact _menu store after LoadContent returns */
  if(!s->popup.prefix||s->popup.menu)return false;s->popup.menu=&t->tree;s->popup.menu_identity=t->tree.id;
 }
 return true;
}
static bool owns_early_ordered(void*u,MarvelBootOverlayKind k,const MarvelBootOverlayTree*t){
 MarvelProductNativeOverlayBoot*b=u;MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!live(b)||!s||s->failed||!early_kind(k)||t!=b->overlays->rows+k||!s->completed[k]||!s->ended[k]||s->active[k]||!s->read[k])return false;
 const MarvelOriginalMainGameMenu*r=s->read[k];const MarvelProductNativeOverlayMenu*m=b->row+k;
 return r->phase==MMG_RETURN&&!r->failed&&r->menu_object==&t->tree&&r->menu_identity==t->tree.id&&r->early_content==t->content&&
  (!t->tree.source_initialized||s->init_tail[k])&&(!t->reset_visits||k!=MARVEL_BOOT_OVERLAY_SAVE||s->saving_anim_reset)&&
  r->completed==r->plan.count&&r->root_count==r->root_capacity&&t->tree.live&&!t->tree.failed&&t->tree.source_constructed==t->tree.count&&
  marvel_original_main_gamemenu_owns_unpublished(r)&&s->ops->owns_completed(s->ops->ctx,(MarvelProductEarlyMenuKind)k,s->items[k],m->source,t->content);
}
bool marvel_product_native_overlay_boot_owns_early_recursive(const MarvelProductNativeOverlayBoot*b,const MarvelRecursiveMenuReader*r){
 const MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;
 if(!live(b)||!s||s->failed||!r)return false;unsigned k=source_index(s,r->root);
 return early_kind(k)&&s->recursive[k]==r&&r->tree==&b->overlays->rows[k].tree&&r->controls==&b->row[k].controls&&r->presenter==&b->row[k].presenter&&
  scope_read((void*)s,s->read[k],(MarvelProductEarlyMenuKind)k,s->items[k],b->row[k].source,b->row[k].content);
}
/* The concrete typed resource owner explicitly brackets each actual
   source setter, not entire parent construction or a recursive child. */
bool marvel_product_native_overlay_boot_begin_early_resource(MarvelProductNativeOverlayBoot*b,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveMenuVisit v,MarvelCookedBytes key){
 if(!marvel_product_native_overlay_boot_owns_early_recursive(b,r)||!marvel_recursive_menu_owns_asset_visit(r,q,v,key))return false;
 unsigned k=source_index(b->early_source,r->root);MarvelProductNativeOverlayMenu*m=b->row+k;
 if(m->active_control||!marvel_product_frontend_disc_begin_early_control(b->disc,(MarvelProductEarlyMenuKind)k,q->control))return false;
 m->previous_phase=m->phase;m->phase=CONSTRUCT;m->active_control=q->control;return true;
}
bool marvel_product_native_overlay_boot_end_early_resource(MarvelProductNativeOverlayBoot*b,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){
 if(!b||!b->early_source||!r||!q||r->current!=q)return false;
 unsigned k=source_index(b->early_source,r->root);if(!early_kind(k))return false;MarvelProductNativeOverlayMenu*m=b->row+k;
 if(m->active_control!=q->control||m->phase!=CONSTRUCT||!marvel_product_frontend_disc_end_early_control(b->disc,q->control))return false;
 m->phase=m->previous_phase;m->active_control=NULL;return true;
}
bool marvel_product_native_overlay_boot_bind_early_game_menus(MarvelProductNativeOverlayBoot*b,MarvelNativeEarlyMenuSource*s,MarvelOriginalBinaryReaders*binary,const MarvelNativeEarlyMenuSourceOps*o,const MarvelRecursiveMenuOps*r){
 if(!live(b)||b->early_source||!s||s->prepared||!binary||binary->process!=b->process||!o||!r||
    !o->begin||!o->binary||!o->owns_read||!o->end||!o->owns_completed||!o->owns_popup_prefix||!o->owns_popup_tail||!o->owns_saving_anim_init||!o->owns_saving_anim_reset||!o->owns_game_menu_init_tail||
    b->overlays->context_initialized||b->row[0].prepared||b->row[1].prepared||b->row[0].source.data||b->row[1].source.data)return false;
 memset(s,0,sizeof *s);s->boot=b;s->binary=binary;s->ops=o;s->recursive_ops=r;s->prepared=true;
 s->scope=(MarvelOriginalEarlyGameMenuScope){s,scope_read};
 s->common=(MarvelOriginalMainGameMenuOps){.ctx=s,.owns_reached_event=early_event,.owns_completed_menu=early_menu_complete,.read_ordered_physical=early_physical};
 b->early_source=s;b->ops.read_ordered_early_game_menu=early_ordered;b->ops.owns_ordered_early_game_menu=owns_early_ordered;b->ops.abort_ordered_early_game_menu=abort_early;
 if(!marvel_product_boot_overlays_bind_ordered_early(b->overlays)){s->failed=b->failed=true;return false;}
 return true;
}
#endif
static bool read_menu(MarvelProductNativeOverlayBoot*b,unsigned k,const char*key,uint64_t*out,MarvelCookedBytes*source){
 if(!step(b,k)||k>3||!key||strcmp(keys[k],key)||!out||!source||b->row[k].source.data)return false;
 MarvelProductNativeOverlayMenu*r=b->row+k;r->phase=READ;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(b->early_source&&early_kind(k)&&!early_begin(b->early_source,k)){r->phase=NONE;return false;}
#endif
 bool ok=marvel_product_frontend_disc_read_early_menu(b->disc,(MarvelProductEarlyMenuKind)k,key,&r->content,&r->source);
 r->phase=NONE;if(!ok)return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(b->early_source&&early_kind(k)){
  MarvelNativeEarlyMenuSource*s=b->early_source;
  if(!s->ops->binary(s->ops->ctx,(MarvelProductEarlyMenuKind)k,s->items[k],r->source,r->content))return false;
  s->binary_live[k]=true;
 }
#endif
 r->source_key=keys[k];*out=r->content;*source=r->source;return true;
}
static bool read_overlay(void*u,MarvelBootOverlayKind k,const char*key,uint64_t*out,MarvelCookedBytes*source){return read_menu(u,k,key,out,source);}
static bool owns_menu(MarvelProductNativeOverlayMenu*r,uint64_t id,const MarvelFrontendMenu*m){
 MarvelProductNativeOverlayBoot*b=r?r->root:NULL;
 if(r&&r->kind==MAIN)return main_registered(r)&&marvel_product_frontend_disc_owns_registered_main_menu(b->disc,r->context,r->main_owner->ticket,id,m);
 return live(b)&&id&&id==r->content&&m&&m->source.data==r->source.data&&m->source.size==r->source.size&&canonical(m->key,bytes(r->source_key))&&
 marvel_stage01_product_global_content_owns(b->globals->content,bytes(r->source_key),r->source,b->globals->generation);
}
static bool owns_overlay_menu(void*u,MarvelBootOverlayKind k,uint64_t id,const MarvelFrontendMenu*m){MarvelProductNativeOverlayBoot*b=u;return k<MARVEL_BOOT_OVERLAY_COUNT&&owns_menu(b->row+k,id,m);}
static bool owns_loaded(void*u,uint64_t id,const MarvelFrontendMenu*m){return owns_menu(u,id,m);}
static bool node(MarvelProductNativeOverlayMenu*r,const MarvelNativeMenuControl*n){return r&&live(r->root)&&r->tree&&n&&n->live&&n->ordinal<r->tree->count&&n==r->tree->node+n->ordinal&&owns_menu(r,n->typed==r->typed?r->content:0,n->typed);}
static bool node_owns(void*u,const MarvelNativeMenuControl*n){return node(u,n);}
static bool construct_visit(void*u,const MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){
 MarvelProductNativeOverlayMenu*r=u;return node(r,n)&&t==r->tree&&t->constructing_source&&!t->live&&n->ordinal==t->source_constructed&&r->active_control==n&&r->phase==CONSTRUCT&&menu_reached(r);
}
static bool init_visit(void*u,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;return node(r,n)&&r->active_control==n&&r->phase==DERIVED&&r->tree->live&&!r->tree->source_initialized;}
static bool reset_visit(void*u,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;return node(r,n)&&r->active_control==n&&r->tree->source_initialized&&
 (r->phase==RESET||r->phase==LANGUAGE||(r->phase==TICK&&type(n,T(DialogControl))&&r->controls.row[n->ordinal].dialog&&r->controls.row[n->ordinal].dialog->tick_reset_live));}
static bool selection_visit(void*u,const MarvelNativeMenuControl*n,bool reset){return reset?reset_visit(u,n):init_visit(u,n);}
static const AnimMarvelMessageOps *msg(void*u,const MarvelNativeMenuControl*n,const MarvelFrontendAnimLease*l,const Animator*a){MarvelProductNativeOverlayMenu*r=u;return node(r,n)&&l&&a&&a->set==l->view?(r->root->source->actual_animator_messages?r->root->source->actual_animator_messages(r->root->source->ctx,n,l,a):marvel_product_native_overlay_boot_empty_messages(r->root,n,l,a)):NULL;}
static const AnimMarvelMessageOps *presenter_msg(void*u,const MarvelFrontendAnimLease*l,const Animator*a){
 MarvelProductNativeOverlayMenu*r=u;const MarvelNativeMenuControl*n=NULL;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(r->root->early_source&&early_kind(r->kind)&&r->root->early_source->recursive[r->kind]&&r->root->early_source->recursive[r->kind]->running){
  const MarvelRecursiveMenuReader*q=r->root->early_source->recursive[r->kind];n=q->current?q->current->control:NULL;
 }else
#endif
 if(r->tree&&r->tree->constructing_source&&r->tree->source_constructed<r->tree->count)n=r->tree->node+r->tree->source_constructed;
 else n=r->active_control;return msg(r,n,l,a);
}
static bool construct_control(void*u,MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;if(r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+1));bool ok=r->phase==CONSTRUCT&&r->active_control==n&&marvel_product_menu_controls_construct(&r->controls,t,n);if(ok&&r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+2));return ok;}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* The same actual recursive Read row has Disposed=true from ctor #9330.
 * #9448 first calls ParisObject.Init #9699 (focus/Initialized), then
 * #9727 literal ret, then virtual Disposed(false) #9358. This false
 * setter only stores the field: no Unlink/Scene/Creator/time operation. */
static MarvelRecursiveMenuRow* strict_early_base_row(MarvelProductNativeOverlayMenu*m,const MarvelNativeMenuControl*n){
 MarvelNativeEarlyMenuSource*s=m&&m->root?m->root->early_source:NULL;
 if(!s||!early_kind(m->kind)||!s->completed[m->kind]||!s->ended[m->kind]||s->active[m->kind]||!n||!node(m,n))return NULL;
 MarvelRecursiveMenuReader*r=s->recursive[m->kind];
 if(!r||r->running||r->failed||r->root!=s->read[m->kind]||r->root->phase!=MMG_RETURN||
 r->tree!=m->tree||r->controls!=&m->controls||r->presenter!=&m->presenter||
 !r->tree->live||r->completed!=r->tree->count||n->ordinal>=r->tree->count)return NULL;
 MarvelRecursiveMenuRow*q=r->rows+n->ordinal;
 return q->control==n&&q->constructed&&q->base_read&&q->read_complete&&q->end_read?q:NULL;
}
#endif
static bool init_base(void*u,const MarvelNativeMenuControl*n){
 MarvelProductNativeOverlayMenu*r=u;
 if(r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+3));
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 MarvelRecursiveMenuRow*q=NULL;
 if(r->root->early_source&&early_kind(r->kind)){
  q=strict_early_base_row(r,n);
  if(!q||r->tree->source_initialized||!q->disposed||q->scene||q->creator)return false;
 }
#endif
 bool ok=marvel_product_menu_controls_init_base(&r->controls,n);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ok&&q){q->focus=true;q->disposed=false;}
#endif
 if(ok&&r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+4));
 return ok;
}
static bool owns_base(void*u,const MarvelNativeMenuControl*n){
 MarvelProductNativeOverlayMenu*r=u;
 if(!marvel_product_menu_controls_owns_base(&r->controls,n))return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(r->root->early_source&&early_kind(r->kind)){
  MarvelRecursiveMenuRow*q=strict_early_base_row(r,n);return q&&!q->disposed&&q->focus&&!q->scene&&!q->creator;
 }
#endif
 return true;
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
static bool saving_anim(MarvelProductNativeOverlayMenu*m,const MarvelNativeMenuControl*n,bool reset){
 MarvelProductNativeOverlayBoot*b=m->root;MarvelNativeEarlyMenuSource*s=b->early_source;
 if(!s||m->kind!=MARVEL_EARLY_MENU_SAVING)return true; /* actual other class/legacy */
 if(b->overlays->context_initialized)return reset&&s->saving_anim_inited&&s->saving_anim_reset; /* later existing runtime path */
 if(!s->completed[0]||!s->recursive[0]||!n||n->ordinal||!n->live||!type(n,T(AnimatedObjectControl))||!marvel_cooked_string_equals(n->source->base.name,"SaveIcon"))return false;
 MarvelRecursiveMenuRow*q=s->recursive[0]->rows;MarvelFrontendPresentedControl*p=m->presenter.presenter.nodes;
 if(q->control!=n||!q->end_read||q->type!=MRM_ANIM||!q->anim_data_initialized||!q->source_animation||!q->animation_identity||
    !p->ready||p->node!=n||!p->animated||!p->animation.view||p->animator.set!=p->animation.view||
    !m->presenter.presenter_ops.owns_animation(m->presenter.presenter_ops.ctx,q->animation_path,&p->animation)||
    q->values[1].id.size||q->values[5].id.size||!q->values[1].identity||!q->values[5].identity)return false;
 if(!reset){
  if(s->saving_anim_inited||m->active_control!=n||m->phase!=DERIVED||!s->ops->owns_saving_anim_init(s->ops->ctx,b,q,p))return false;
  /* #15145 after actual MenuObject.Init and second Animator.Init,
     binds the two exact serialized value objects to same Animator,
     including the genuinely empty StartAnim/AnimationTexture. */
  q->values[1].source=q->values[5].source=&p->animator;s->saving_anim_inited=true;return true;
 }
 if(!s->saving_anim_inited||!s->init_tail[0]||s->saving_anim_reset||m->active_control!=n||m->phase!=RESET||
    q->values[1].source!=&p->animator||q->values[5].source!=&p->animator||
    p->animator.anim!=0||p->animation.texture_variant||p->animation.palette||p->flip||p->color!=0xffffffffu||animatorMarvelMessageFault(&p->animator))return false;
 /* #15146 final actual FlashTimer setter after exact blank StartAnim
    skips authored clip-switch and texture/palette0 source setters. */
 s->saving_flash_timer=0.f;
 if(!s->ops->owns_saving_anim_reset(s->ops->ctx,b,q,p))return false;
 s->saving_anim_reset=true;return true;
}
static bool early_init_tail(void*u,const MarvelNativeMenuTree*t){
 MarvelProductMenuPresenterOwner*p=u;
 MarvelProductNativeOverlayMenu*m=p?p->ops->ctx:NULL;MarvelProductNativeOverlayBoot*b=m?m->root:NULL;
 MarvelNativeEarlyMenuSource*s=b?b->early_source:NULL;unsigned k=m?m->kind:UINT32_MAX;
 if(!s||!early_kind(k)||!s->completed[k]||s->init_tail[k]||t!=m->tree||p!=&m->presenter||
    !t->live||t->source_initialized||p->presenter.source_controls_initialized!=t->count||
    (k==MARVEL_EARLY_MENU_SAVING&&!s->saving_anim_inited))return false;
 if(!s->ops->owns_game_menu_init_tail(s->ops->ctx,b,(MarvelProductEarlyMenuKind)k,t))return false;
 s->init_tail[k]=true;return true;
}
#endif
static bool init_derived(void*u,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;if(r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+5));bool ok=r->phase==DERIVED&&r->active_control==n&&marvel_product_menu_controls_init_subtype(&r->controls,n);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ok)ok=saving_anim(r,n,false);
#endif
 if(ok&&r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+6));return ok;}
static bool owns_derived(void*u,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;return marvel_product_menu_controls_owns_subtype(&r->controls,n);}
static bool reset_sub(void*u,const MarvelNativeMenuControl*n){MarvelProductNativeOverlayMenu*r=u;unsigned old=r->phase;r->phase=RESET;r->active_control=n;if(r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+7));bool ok=marvel_product_menu_controls_reset(&r->controls,n);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(ok)ok=saving_anim(r,n,true);
#endif
 r->active_control=NULL;r->phase=old;if(ok&&r->kind==MAIN&&n)SDL_AtomicSet(&marvel_main_control_diagnostic,(int)(10*(n->ordinal+1)+8));return ok;}
static bool tick_sub(void*u,const MarvelNativeMenuControl*n,float dt){MarvelProductNativeOverlayMenu*r=u;unsigned old=r->phase;r->phase=TICK;r->active_control=n;bool ok=marvel_product_menu_controls_tick(&r->controls,n,dt);r->active_control=NULL;r->phase=old;return ok;}
static bool position(void*u,const MarvelNativeMenuControl*n,float x,float y){MarvelProductNativeOverlayMenu*r=u;if(!node(r,n)||!isfinite(x)||!isfinite(y))return false;MarvelNativeMenuControl*q=r->tree->node+n->ordinal;q->x=x;q->y=y;return true;}
static bool no_selection(void*u,const MarvelNativeMenuControl*n,int32_t*selected,int32_t*base){
 MarvelProductNativeOverlayMenu*r=u;if(!reset_visit(r,n)||!selected||!base)return false;
 MarvelProductMenuSelectionOwner*owner=r->controls.row[n->ordinal].selection;
 const MarvelFrontendField*offset=field(n,"Offset"),*arrow=field(n,"ArrowOffset"),*max=field(n,"MaxShownItems"),*cursor=field(n,"CursorOffset");
 if(!owner||!offset||offset->count!=2||!arrow||arrow->count!=2||!max||!cursor||cursor->count!=2)return false;
 /* Actual source Reset begins BasePosition0/Selection0. Popup owns an
  * empty source list; MultiDash original initial dynamic items all enabled
  * and nonhidden before source status/entry. Actual RefreshPositioning
  * computes each local SelectionItem.Position2D in source insertion order. */
 *selected=*base=0;
 size_t count=0;MarvelProductDashItem*first=NULL;MarvelProductMainMenuItem*first_main=NULL;
 if(r->kind==MAIN&&r->main_owner->main.initialized){for(size_t i=0;i<r->main_owner->main.count;i++){MarvelProductMainMenuItem*q=r->main_owner->main.items+i;if(q->control!=n->id||q->hidden)continue;if(!first_main)first_main=q;q->position[0]=(float)count*offset->value.f[0];q->position[1]=(float)count*offset->value.f[1];++count;}}
 if(r->kind==DASH&&r->root->dash->initialized){
  for(size_t i=0;i<r->root->dash->count;i++){MarvelProductDashItem*q=r->root->dash->items+i;
   if(q->control!=n->id)continue;if(!first)first=q;
   q->position[0]=(float)count*offset->value.f[0];q->position[1]=(float)count*offset->value.f[1];++count;
  }
 }
 int32_t shown=max->value.i[0]>0?max->value.i[0]:(int32_t)count;float h=0;
 /* Original RefreshPositioning uses actual scroll-arrow texture height
  * or the current UP Animator frame rectangle. These original source
  * control roots never supply ScrollArrowPath raw textures. */
 const MarvelProductSelectionAnimator*up=owner->anim+2;
 if(up->lease.view){uint32_t frame=animatorFrame(&up->animator);if(frame>=up->lease.view->hdr->frameCount)return false;h=up->lease.view->frames[frame].rectH;}
 owner->arrow_down[0]=shown*offset->value.f[0]+arrow->value.f[0];
 owner->arrow_down[1]=shown*offset->value.f[1]-arrow->value.f[1]-h;
 owner->arrow_up[0]=arrow->value.f[0];owner->arrow_up[1]=arrow->value.f[1]-h;
 if(first){owner->cursor_position[0]=cursor->value.f[0]+n->x+first->position[0];owner->cursor_position[1]=cursor->value.f[1]+n->y+first->position[1];owner->cursor_position_set=true;}
 else if(first_main){owner->cursor_position[0]=cursor->value.f[0]+n->x+first_main->position[0];owner->cursor_position[1]=cursor->value.f[1]+n->y+first_main->position[1];owner->cursor_position_set=true;}
 else owner->cursor_position_set=false;
 return true;
}
static bool read_family(void*u,uint64_t id,int32_t*type,int32_t*family,bool*dual){
 MarvelProductNativeOverlayMenu*r=u;MarvelProductNativeOverlayBoot*b=r->root;
 if(!live(b)||!type||!family||!dual)return false;
 if(b->globals->data->players.count){
  if(b->title_input&&b->title_input->joined&&id==b->title_input->controller.id)
   return marvel_product_native_title_input_button_family(b->title_input,id,type,family,dual);
  return b->initial_player&&marvel_native_initial_player_button_family(b->initial_player,id,type,family,dual);
 }
 if(id!=b->default_controller.identity)return false;
 /* Source DefaultController display only, no attached device. */
 (void)type;(void)family;(void)dual;return false;/* original first real Player controller absent; this read is not reached */
}
/* Source ButtonRender.CurrentController and ButtonDisplay.RefreshLayout
 * qualify the immutable retained logical controller identity/family only.
 * Native raw XID samples belong to actual input visits, not loader UI decoration. */
static bool retained_logical_button(MarvelProductNativeOverlayBoot*b,uint64_t id){
 int32_t type=-1,family=-1;bool dual=true;
 return b&&b->initial_player&&marvel_native_initial_player_button_family(b->initial_player,id,&type,&family,&dual)&&type==6&&family==9&&!dual;
}
bool marvel_product_native_overlay_boot_retained_button_family(MarvelProductNativeOverlayBoot*b,uint64_t id,unsigned*out){
 if(!live(b)||!id||!out)return false;
 if(id==b->default_controller.identity&&b->default_controller.created){*out=0;return true;}
 if(retained_logical_button(b,id)){*out=9;return true;}
 if(b->title_input&&marvel_product_native_title_input_retained_family(b->title_input,id,out))return true;
 return false;
}
static bool set_button(void*u,uint64_t id){MarvelProductNativeOverlayMenu*r=u;MarvelProductNativeOverlayBoot*b=r->root;unsigned family;
 if(!live(b)||!marvel_product_native_overlay_boot_retained_button_family(b,id,&family))return false;
 if(!b->globals->data->players.count&&id!=b->default_controller.identity)return false;
 b->button_controller=id;return true;}
static bool font_count(void*u,size_t*out){MarvelProductNativeOverlayMenu*r=u;MarvelProductFrontendContentOwner*f=r->root->globals->frontend;if(!live(r->root)||!out)return false;*out=f->fonts.manager.prepared_count;return !*out||f->fonts_ready;}
static bool loc(void*u,MarvelCookedBytes id,MarvelCookedBytes*out){MarvelProductNativeOverlayMenu*r=u;return live(r->root)&&marvel_product_frontend_read_loc(r->root->globals->frontend,id,out);}
static MarvelNativePagedFont*font(void*u,MarvelCookedBytes id){MarvelProductNativeOverlayMenu*r=u;return live(r->root)?marvel_product_frontend_read_font(r->root->globals->frontend,id):NULL;}
static bool sound(void*u,MarvelCookedBytes id,bool*out){MarvelProductNativeOverlayMenu*r=u;if(!live(r->root)||!out)return false;if(!id.size){*out=false;return true;}return r->root->source->read_actual_menu_sound_looped(r->root->source->ctx,id,out);}
static bool parent_size(void*u,const MarvelNativeMenuControl*n,const MarvelNativeDialogOrdinary*p,bool early){
 MarvelProductNativeOverlayMenu*r=u;if(!node(r,n))return false;
 /* Source resize only when actual parent is NinePatch; no fabricated
  * selection geometry for an empty/unavailable original text plan. */
 if(!n->parent)return true;MarvelNativeMenuControl*parent=marvel_native_menu_control(r->tree,n->parent);
 if(!parent||!type(parent,T(NinePatchControl)))return parent!=NULL;
 MarvelProductMenuControlRuntimeRow*q=r->controls.row+parent->ordinal;
 if(!early&&!p->ready&&!p->count){
  /* Original Dialog constructor render start/end vectors CLR zero.
   * Empty actual source Stop never updates positions, so initial empty
   * dialog's GetSelectionZone is (0,0,0,0), not authored parent size. */
  MarvelProductMenuDialogOwner*d=r->controls.row[n->ordinal].dialog;
  if(!d||d->text_size||d->played)return false;
  q->nine_source.size[3]=(int32_t)(q->nine_source.top+q->nine_source.bottom);parent->y=-(float)q->nine_source.top;return true;
 }
 if(early||!p->ready||!p->count)return false;
 const MarvelFrontendField*line=field(n,"LineOffset"),*pad=field(n,"AutoPadButtonLinesEnable");
 float height;
 if(!line||!pad||!marvel_native_dialog_ordinary_selection_height(p,line->value.f[1],pad->value.flag,&height))return false;
 q->nine_source.size[3]=(int32_t)height+(int32_t)q->nine_source.top+(int32_t)q->nine_source.bottom;
 parent->y=n->y-(float)q->nine_source.top;return true;
}
static bool depth(void*u,MarvelCookedBytes k,float*out){MarvelProductNativeOverlayMenu*r=u;if(!r||r->kind!=MAIN||!main_registered(r)||!out)return false;MarvelProductBootRenderer*v=&r->root->render->renderer;for(size_t j=0;j<v->priority_count;j++)if(canonical(k.size?k:bytes("Default"),v->priorities[j].name)){*out=1.f-(float)j/(float)v->priority_count;return true;}return false;}
static bool nine(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){MarvelProductNativeOverlayMenu*r=u;return marvel_product_menu_controls_ninepatch(&r->controls,n,x,y,z);}
static bool box(void*u,const MarvelNativeMenuControl*n,uint32_t*a,uint32_t*b){MarvelProductNativeOverlayMenu*r=u;return marvel_product_menu_controls_box(&r->controls,n,a,b);}
static bool draw_unsupported(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){(void)u;(void)n;(void)x;(void)y;(void)z;return false;}
static bool tick_unsupported(void*u,const MarvelNativeMenuControl*n,float dt){(void)u;(void)n;(void)dt;return false;}
static bool children(void*u,const MarvelNativeMenuControl*n,bool enter){MarvelProductNativeOverlayMenu*r=u;(void)enter;return node(r,n);/* source no forced color in this initial boot route */}
static bool text_state(void*u,const MarvelNativeMenuControl*n,MarvelNativeFrontendTextState*out){MarvelProductNativeOverlayMenu*r=u;return marvel_product_menu_controls_text_state(&r->controls,n,out);}
static bool color(void*u,MarvelCookedBytes id,uint32_t*out){MarvelProductNativeOverlayMenu*r=u;return live(r->root)&&marvel_cooked_boot_engine_ui_color(&r->root->ui,id,out);}
static bool unsupported_action(void*u,const MarvelNativeMenuControl*n,int32_t action,MarvelCookedBytes*out,uint64_t*id){(void)u;(void)n;(void)action;(void)out;(void)id;return false;}
static bool owns_ctx(void*u,const MarvelProductMenuContext*m){return ctx_current(u,m);}
static bool owns_ctor(void*u,const MarvelProductMenuContext*m){MarvelProductNativeOverlayMenu*r=u;return ctx_current(r,m)&&(r->kind==MAIN?m->constructor_live:r->phase==CTX_CTOR)&&menu_reached(r);}
static bool owns_init(void*u,const MarvelProductMenuContext*m){MarvelProductNativeOverlayMenu*r=u;return ctx_current(r,m)&&(r->kind==MAIN?!m->initialized:(r->phase==PREFIX||r->phase==TAIL))&&menu_reached(r);}
static bool no_scene(void*u,bool*out){MarvelProductNativeOverlayMenu*r=u;MarvelProductContextSnapshot s={0};if(!out||!live(r->root)||!marvel_product_context_state_read(&r->root->process->source_context_state,&s))return false;*out=!s.editor&&!s.handed_off&&(r->kind==MAIN?main_registered(r)&&s.context==r->context:!s.context);return true;}
static bool base_init(void*u,const MarvelProductMenuContext*m){MarvelProductNativeOverlayMenu*r=u;if(!owns_init(r,m)||r->base_initialized)return false;if(r->kind==MAIN&&!marvel_stage01_native_boot_registry_base_init(r->main_owner->registry,r->context))return false;r->base_initialized=true;return true;/* source Context.Init literal ret */}
static bool base_reset(void*u,const MarvelProductMenuContext*m){MarvelProductNativeOverlayMenu*r=u;if(!ctx_current(r,m)||!r->base_initialized||r->phase!=RESET)return false;if(r->kind==MAIN&&!marvel_stage01_native_boot_registry_base_reset(r->main_owner->registry,r->context))return false;r->base_reset=true;return true;/* source Context.Reset literal ret */}
static bool button_read(void*u,uint64_t*out){MarvelProductNativeOverlayMenu*r=u;if(!live(r->root)||!out)return false;*out=r->root->button_controller;return true;}
static bool button_layout(void*u,MarvelProductMenuContext*m){
 MarvelProductNativeOverlayMenu*r=u;MarvelProductNativeOverlayBoot*b=r?r->root:NULL;
 if(!ctx_current(r,m)||!b->button_controller||m->button.active)return false;
 /* Actual ButtonDisplay.RefreshLayout #14630 nonnull CurrentController,
  * zero active mask: reset Size, visit all actual menu button flags (none
  * active), apply typed EngineSettings ButtonOffset.X+TextOffset.X and
  * horizontal width = Origin.X-Start.X. The source ctor's IsVertical,
  * Centered, Background are CLR defaults; these early Popup/DLC/hidden Dash/Main
  * states do not change them. No font or key lookup is reached. */
 unsigned family=0;if(!marvel_product_native_overlay_boot_retained_button_family(b,b->button_controller,&family))return false;
 float offset=b->ui.button_offset[0]+b->ui.button_text_offset[0];if(!isfinite(offset))return false;
 m->button.size[0]=m->button.size[1]=0.f;
 m->button.start[0]=m->button.origin[0]+offset;
 m->button.start[1]=m->button.origin[1];
 m->button.size[0]=m->button.origin[0]-m->button.start[0];
 m->button.layout_dirty=false;return true;
}
static bool delegate(void*u,const MarvelProductMenuContext*m,unsigned index,const char*name){MarvelProductNativeOverlayMenu*r=u;return ctx_current(r,m)&&name&&((r->kind==DASH&&index<13)||(r->kind==MARVEL_BOOT_OVERLAY_DLC&&index<3)||(r->kind==MAIN&&index<10));}
static bool state_tick(void*u,MarvelProductMenuContext*m,float dt){MarvelProductNativeOverlayMenu*r=u;return ctx_current(r,m)&&isfinite(dt)&&dt>=0&&m->state==0&&(r->kind==DASH||r->kind==MARVEL_BOOT_OVERLAY_DLC);/* source idle state Tick literal ret */}
static bool language_visit(void*u,const MarvelProductMenuContext*m){MarvelProductNativeOverlayMenu*r=u;return ctx_current(r,m)&&r->language_live&&r->root->source->owns_original_language_notice(r->root->source->ctx);}
static bool begin_control(void*u,const MarvelNativeMenuControl*n,bool constructor){
 MarvelProductNativeOverlayMenu*r=u;if(!node(r,n)||r->active_control||!menu_reached(r)||
 !(r->kind==MAIN?marvel_product_frontend_disc_begin_registered_main_control(r->root->disc,r->context,r->main_owner->ticket,n):marvel_product_frontend_disc_begin_early_control(r->root->disc,(MarvelProductEarlyMenuKind)r->kind,n)))return false;
 r->previous_phase=r->phase;r->phase=constructor?CONSTRUCT:DERIVED;r->active_control=n;return true;
}
static bool end_control(void*u,const MarvelNativeMenuControl*n,bool constructor){
 MarvelProductNativeOverlayMenu*r=u;if(r->active_control!=n||r->phase!=(constructor?CONSTRUCT:DERIVED))return false;
 bool ok=r->kind==MAIN?marvel_product_frontend_disc_end_registered_main_control(r->root->disc,n):marvel_product_frontend_disc_end_early_control(r->root->disc,n);r->active_control=NULL;r->phase=r->previous_phase;return ok;
}
static bool main_texture(void*u,MarvelCookedBytes k,const MarvelNativeControllerTexture**out,MarvelProductMenuTextureContent**owner){
 MarvelProductNativeOverlayMenu*r=u;if(!main_registered(r)||!owner||!marvel_product_frontend_disc_load_registered_main_texture(r->root->disc,&r->local_textures,&r->root->global_textures,k,out))return false;
 const MarvelNativeControllerTexture*g=marvel_native_menu_texture_find(&r->root->global_textures.textures,k);
 *owner=(*out==g)?&r->root->global_textures:&r->local_textures;return true;
}
static bool keyboard_idle(void*,uint64_t);
static bool source_identity(void*u,uint64_t*out){MarvelProductNativeOverlayMenu*r=u;MarvelProductGlobalServices*g=r->root->globals;
 if(!out||*out||!menu_reached(r)||!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;}
static bool prepare_menu(MarvelProductNativeOverlayMenu*r,MarvelNativeMenuTree*t,MarvelFrontendMenu*m){
 MarvelProductNativeOverlayBoot*b=r->root;if(r->prepared||!owns_menu(r,r->content,m)||!b->global_textures.prepared)return false;r->tree=t;r->typed=m;
 if(r->kind!=MAIN&&!marvel_product_frontend_disc_bind_early_typed(b->disc,(MarvelProductEarlyMenuKind)r->kind,r->content,m))return false;
 r->dialog_ops=(MarvelProductMenuDialogOps){.ctx=r,.owns_actual_control=node_owns,.owns_actual_constructor=construct_visit,.owns_actual_init=init_visit,.owns_actual_reset_text=reset_visit,.read_actual_button_family=read_family,.set_actual_button_render_controller=set_button,.read_actual_font_count=font_count,.read_actual_localized=loc,.read_actual_font=font,.read_actual_text_sound_looped=sound,.update_actual_parent_size=parent_size,.owns_logical_keyboard_no_input=keyboard_idle};
 r->selection_ops=(MarvelProductMenuSelectionOps){r,construct_visit,selection_visit,msg,no_selection};
 r->draw_ops=(MarvelFrontendPresenterOps){.ctx=r,.resolve_depth=depth,.draw_ninepatch=nine,.draw_selection=draw_unsupported,.draw_submenu=draw_unsupported,.tick_submenu=tick_unsupported,.read_box_rgba=box,.draw_render_step=draw_unsupported,.render_children_scope=children};
 r->text_ops=(MarvelNativeFrontendTextOps){.ctx=r,.owns_control=node_owns,.read_font=font,.read_localized=loc,.read_state=text_state,.resolve_color=color,.read_menu_action=unsupported_action,.game_width=b->globals->data->engine.logical_resolution[0],.source_original_alpha_blend=true};
 r->presenter_ops=(MarvelProductMenuPresenterOps){.ctx=r,.owns_actual_loaded_menu=owns_loaded,.begin_actual_source_control=begin_control,.end_actual_source_control=end_control,.construct_actual_control=construct_control,.init_actual_base=init_base,.owns_actual_base=owns_base,.init_actual_subtype=init_derived,.owns_actual_subtype=owns_derived,.tick_actual_subtype=tick_sub,.reset_actual_subtype=reset_sub,.set_actual_position=position,.actual_animator_messages=presenter_msg,.draw=&r->draw_ops,.text=&r->text_ops,.allocate_source_identity=source_identity};
 r->prepared=marvel_product_menu_controls_prepare(&r->controls,b->globals,&r->presenter,&b->global_textures,&b->default_controller,&r->dialog_ops,&r->selection_ops,t,m->count)&&marvel_product_menu_presenter_prepare(&r->presenter,&r->presenter_ops,b->globals->frontend,t);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(r->prepared&&r->root->early_source&&early_kind(r->kind))r->presenter.art.finish_game_menu_init=early_init_tail;
#endif
 if(r->prepared&&r->kind==MAIN){r->controls.texture_route=main_texture;r->controls.texture_route_ctx=r;}
 return r->prepared;
}
static const MarvelNativeMenuArtOps *art(void*u,MarvelBootOverlayKind k){MarvelProductNativeOverlayBoot*b=u;if(k>=MARVEL_BOOT_OVERLAY_COUNT)return NULL;MarvelProductNativeOverlayMenu*r=b->row+k;MarvelBootOverlayTree*q=b->overlays->rows+k;
 if(!r->prepared&&!prepare_menu(r,&q->tree,&q->typed))return NULL;return &r->presenter.art;}
static bool binding_language(void*u,MarvelProductMenuContext*m,MarvelNativeMenuControl*n,bool dialog){
 MarvelProductMenuContextBinding*binding=u;MarvelProductNativeOverlayMenu*r=binding->source->ctx;
 if(!ctx_current(r,m)||!r->language_live)return false;unsigned old=r->phase;r->phase=LANGUAGE;r->active_control=n;
 bool ok=marvel_product_menu_controls_language(&r->controls,n,dialog);r->active_control=NULL;r->phase=old;return ok;
}
static bool activate_player(void*u,const MarvelSourcePlayer*p){MarvelProductNativeOverlayMenu*r=u;if(!r||!p)return false;
 if(r->root->title_input&&r->root->title_input->joined&&p==r->root->title_input->player)
   return marvel_product_native_title_input_set_menu(r->root->title_input,p);
 return r->root->initial_player&&marvel_native_initial_player_set_menu(r->root->initial_player,p);}
static bool keyboard_idle(void*u,uint64_t id){MarvelProductNativeOverlayMenu*r=u;return r&&r->root->initial_player&&marvel_native_initial_player_no_menu_input(r->root->initial_player,id);}
static bool menu_ctor(MarvelProductNativeOverlayMenu*r,uint64_t id,MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*a){
 MarvelProductNativeOverlayBoot*b=r->root;r->binding_ops=(MarvelProductMenuContextBindingOps){r,owns_ctx,owns_ctor,owns_init,no_scene,base_init,base_reset,button_read,button_layout,delegate,state_tick,language_visit,activate_player,keyboard_idle};
 if(!marvel_product_menu_context_binding_prepare(&r->binding,&r->binding_ops,&r->menu,b->globals,b->render,&r->presenter,&r->controls))return false;
 r->binding.ops.source_language_control=binding_language;r->phase=CTX_CTOR;bool ok=marvel_product_menu_context_construct(&r->menu,&r->binding.ops,b->globals,r->kind==DASH?MARVEL_PRODUCT_MENU_MULTIDASH:r->kind==MARVEL_BOOT_OVERLAY_POPUP?MARVEL_PRODUCT_MENU_POPUP:MARVEL_PRODUCT_MENU_DLC,id,t,a);r->phase=NONE;return ok;
}
static bool construct_ctx(void*u,MarvelBootOverlayKind k,uint64_t id,MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*a){
 MarvelProductNativeOverlayBoot*b=u;
 if(!owns_overlay(b,k,id)||!menu_ctor(b->row+k,id,t,a))return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(b->early_source&&k==MARVEL_BOOT_OVERLAY_POPUP){
  MarvelNativeEarlyMenuSource*s=b->early_source;MarvelOriginalEarlyPopupCtor*q=&s->popup;
  if(!q->prefix||q->tail||q->context!=id||q->menu!=t||q->menu_identity!=t->id||
     b->row[k].menu.tree!=t||!b->row[k].menu.shared_receipt||!s->ops->owns_popup_tail(s->ops->ctx,b,q))return false;
  q->tail=true;
 }
#endif
 return true;
}
static bool prefix(MarvelProductNativeOverlayMenu*r){r->phase=PREFIX;bool ok=marvel_product_menu_context_init_prefix(&r->menu);r->phase=NONE;return ok;}
static bool prefix_overlay(void*u,MarvelBootOverlayKind k,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return owns_overlay(b,k,id)&&prefix(b->row+k);}
static bool tail(MarvelProductNativeOverlayMenu*r){r->phase=TAIL;bool ok=marvel_product_menu_context_init_finish(&r->menu);r->phase=NONE;return ok&&(!r->menu.tree||marvel_product_menu_context_binding_finish(&r->binding));}
static bool tail_overlay(void*u,MarvelBootOverlayKind k,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return owns_overlay(b,k,id)&&tail(b->row+k);}
static bool attach_dlc(void*u,uint64_t id,MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*a){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+MARVEL_BOOT_OVERLAY_DLC;return owns_overlay(b,MARVEL_BOOT_OVERLAY_DLC,id)&&marvel_product_menu_context_attach_dlc_menu(&r->menu,t,a)&&marvel_product_menu_context_binding_finish(&r->binding);}
static bool reset_ctx(MarvelProductNativeOverlayMenu*r){r->phase=RESET;bool ok=marvel_product_menu_context_reset(&r->menu);r->phase=NONE;return ok;}
static bool reset_full(void*u,MarvelBootOverlayKind k,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return owns_overlay(b,k,id)&&reset_ctx(b->row+k);}
static bool reset_node(MarvelProductNativeOverlayMenu*r,size_t i){MarvelNativeMenuControl*n=r->tree->node+i;n->x=n->source->base.x;n->y=n->source->base.y;n->z=n->source->base.z;
 for(size_t j=i+1;j<r->tree->count;j++)if(r->tree->node[j].parent==n->id&&!reset_node(r,j))return false;return marvel_product_menu_presenter_reset_control(&r->presenter,n);}
static bool reset_menu(void*u,MarvelBootOverlayKind k,MarvelNativeMenuTree*t){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+k;if(t!=r->tree||!t->source_initialized)return false;
 if(!r->presenter.ready&&!marvel_product_menu_presenter_finish(&r->presenter))return false;
 for(size_t i=0;i<t->count;i++)if(!t->node[i].parent&&!reset_node(r,i))return false;
 if(k==MARVEL_BOOT_OVERLAY_DLC){r->menu.state=0;r->menu.button.active=0;}return true;}
static bool style_repeat(MarvelProductNativeOverlayMenu*r){if(!r->menu.initialized||r->style_repeated)return false;/* Original second ButtonDisplay.SetupStyle writes all seven fields
  * regardless of equality; source does not call RefreshLayout here. */
 r->menu.button.font="PommeTilt";r->menu.button.text=0xffffffffU;r->menu.button.outline=0xff000000U;r->menu.button.gradient=0;
 r->menu.button.shadow=0xff000000U;r->menu.button.shadow_offset[0]=0;r->menu.button.shadow_offset[1]=1;r->menu.button.text_case=2;r->style_repeated=true;return true;}
static bool style_overlay(void*u,MarvelBootOverlayKind k,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return owns_overlay(b,k,id)&&style_repeat(b->row+k);}
static bool obsolete_reset(void*u,MarvelBootOverlayKind k,uint64_t id){(void)u;(void)k;(void)id;return false;/* source_order true uses reset_full */}
static bool popup_clear(void*u,uint64_t id,bool value){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+MARVEL_BOOT_OVERLAY_POPUP;MarvelNativeMenuControl*n=marvel_native_menu_control(r->tree,id);return n&&r->controls.row[n->ordinal].dialog&&marvel_product_menu_dialog_set_clear_on_done(r->controls.row[n->ordinal].dialog,value);}
static bool empty_loading(void*u,float x,float y,bool visible){MarvelProductNativeOverlayBoot*b=u;if(!step(b,MARVEL_BOOT_OVERLAY_SAVE)||b->empty_loading_created||visible)return false;if(b->process->loading_animation.set)return false;
 b->process->loading_animation.visible=visible;b->empty_loading_created=true;b->empty_loading_visible=visible;b->empty_loading_position[0]=x;b->empty_loading_position[1]=y;return true;}
static bool owns_loading(void*u,float x,float y,bool visible){MarvelProductNativeOverlayBoot*b=u;return live(b)&&b->empty_loading_created&&!b->process->loading_animation.set&&b->process->loading_animation.visible==visible&&b->empty_loading_visible==visible&&b->empty_loading_position[0]==x&&b->empty_loading_position[1]==y;}
static bool steam(void*u,bool*out){MarvelProductNativeOverlayBoot*b=u;return marvel_product_native_core_read_steam(b->core,out);}
static bool dlc_empty(void*u){MarvelProductNativeOverlayBoot*b=u;return live(b)&&step(b,MARVEL_BOOT_OVERLAY_DLC)&&!b->overlays->dlc_initialized;/* original source authored app ID list empty */}
static bool dlc_load(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return owns_overlay(b,MARVEL_BOOT_OVERLAY_DLC,id)&&b->overlays->dlc_initialized&&!b->overlays->dlc_loaded;}
static bool link0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*t){MarvelProductNativeOverlayBoot*r=u;return r->overlays==b&&marvel_original_product_messages_saving_hud0(r->messages,b,t);}
static bool owns_link0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*t){MarvelProductNativeOverlayBoot*r=u;return r->overlays==b&&marvel_original_product_messages_owns_saving_hud0(r->messages,b,t);}
bool marvel_product_native_overlay_boot_owns_player_getter(const MarvelProductNativeOverlayBoot*b){
 if(!live(b))return false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(b->early_source)for(unsigned k=0;k<2;k++){
  const MarvelRecursiveMenuReader*r=b->early_source->recursive[k];
  if(r&&r->current&&marvel_product_native_overlay_boot_owns_early_recursive(b,r)&&marvel_recursive_menu_owns_dialog_visit(r,r->current,2))return true;
 }
#endif
 for(unsigned k=0;k<4;k++){const MarvelProductNativeOverlayMenu*r=b->row+k;
 if((r->phase==CONSTRUCT||r->phase==RESET||r->phase==LANGUAGE||r->phase==TICK)&&type(r->active_control,T(DialogControl)))return true;
 if(r->menu.reset_controller_live&&((r->phase==PREFIX&&step(b,k))||(r->phase==TICK&&r->menu.initialized)))return true;
 }const MarvelProductNativeOverlayMenu*r=&b->registered_main;return main_registered(r)&&((!r->main_owner->entered&&((r->active_control&&type(r->active_control,T(DialogControl)))||(r->base_initialized&&!r->main_owner->menu.prefix&&r->main_owner->menu.reset_controller_live)))||(r->phase==RESET&&type(r->active_control,T(DialogControl)))||(r->phase==TICK&&(r->main_owner->menu.reset_controller_live||type(r->active_control,T(DialogControl)))));
}
bool marvel_product_native_overlay_boot_owns_menu_ctor(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;if(!live(b)||!id)return false;for(unsigned k=1;k<4;k++)if(b->row[k].context==id&&b->row[k].phase==CTX_CTOR&&step(b,k))return true;return marvel_product_native_overlay_boot_main_menu_ctor(b,id);}
static bool anim_key(const MarvelProductNativeOverlayBoot*b,const MarvelNativeMenuControl*n,MarvelCookedBytes key){
 if(!n)return false;const char*fields[]={"AnimationPath","CursorAnim","OffCursorAnim","ScrollArrowAnimationPath"};
 for(unsigned i=0;i<4;i++){const MarvelFrontendField*f=field(n,fields[i]);if(f&&f->kind==MARVEL_FRONTEND_STRING&&canonical(f->value.text,key))return true;}
 if(type(n,T(GameSelectionMenuControl))){MarvelCookedBytes k={0},raw={0};return marvel_cooked_boot_engine_cursor(b->globals->engine,&k,&raw)&&canonical(k,key);}return false;
}
bool marvel_product_native_overlay_boot_global_load(const MarvelProductNativeOverlayBoot*b,MarvelCookedBytes key){
 /* Exact Asset provider opened one pending source key, including actual
  * source menu + control animation properties. No broader typed-key
  * permission outside the actual file read. */
 return live(b)&&(marvel_product_frontend_disc_owns_early_global_load(b->disc,b->globals->generation,key)||marvel_product_frontend_disc_owns_registered_global_load(b->disc,b->globals->generation,key));
}
bool marvel_product_native_overlay_boot_load_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes key,MarvelProductFrontendLoadRoute*out){
 (void)u;(void)c;(void)key;(void)out;return false; /* early source routing is owned by concrete Asset provider, other routes not this owner */
}
bool marvel_product_native_overlay_boot_native_load(void*u,const MarvelProductAnimatorSource*s,bool paged){
 MarvelProductNativeOverlayBoot*b=u;
 if(!paged||!live(b)||!s||!context_same(&s->owner,&b->global_content))return false;
 for(unsigned i=0;i<4;i++){const MarvelProductNativeOverlayMenu*r=b->row+i;if(step(b,i)&&r->active_control&&anim_key(b,r->active_control,s->key))return true;}return false;
}
bool marvel_product_native_overlay_boot_view_release(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){
 MarvelProductNativeOverlayBoot*b=u;if(!live(b)||!context_same(c,&b->global_content)||!l||!l->lease)return false;
 for(unsigned k=0;k<4;k++){MarvelProductNativeOverlayMenu*r=b->row+k;if(r->phase!=CONSTRUCT||!type(r->active_control,T(GameSelectionMenuControl)))continue;
  MarvelProductMenuSelectionOwner*selection=r->controls.row[r->active_control->ordinal].selection;
  if(!selection)return false;const MarvelProductSelectionAnimator*a=selection->anim;const MarvelFrontendAnimLease*q=&a->lease;
  MarvelCookedBytes source={0},raw={0};return marvel_cooked_boot_engine_cursor(b->globals->engine,&source,&raw)&&canonical(source,a->path)&&
   q->resource==l->resource&&q->lease==l->lease&&q->source_generation==l->source_generation&&q->view==l->view&&q->texture_variant==l->texture_variant&&q->palette==l->palette;
 }return false;
}
static bool unexpected_gate(void*u,const Animator*a,bool*out){(void)u;(void)a;(void)out;return false;}
static bool unexpected_message(void*u,const Animator*a,const AnimSet*s,uint32_t kind,int32_t type,const char*text){(void)u;(void)a;(void)s;(void)kind;(void)type;(void)text;return false;}
const AnimMarvelMessageOps *marvel_product_native_overlay_boot_empty_messages(void*u,const MarvelNativeMenuControl*n,const MarvelFrontendAnimLease*l,const Animator*a){
 MarvelProductNativeOverlayBoot*b=u;if(!live(b)||!n||!l||!l->view||!a||a->set!=l->view||!a->set->hdr||a->set->hdr->version!=4||a->set->hdr->msgCount)return NULL;
 /* Original exact retained source metadata: every actual source frame
  * has zero authored messages. This owner never accepts a manufactured
  * no-op: if any message path is unexpectedly reached, fail closed. */
 for(size_t i=0;i<a->set->hdr->frameCount;i++)if(a->set->frames[i].msgCount)return NULL;
 const char*const fields[]={"AnimationPath","CursorAnim","OffCursorAnim","ScrollArrowAnimationPath"};
 bool owned=false;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 /* Only actual SaveIcon source presenter owns this distinct scoped view. */
 if(b->early_source&&b->early_source->recursive[0]&&n==b->early_source->recursive[0]->rows[0].control&&
    b->row[0].presenter.saving_route&&type(n,T(AnimatedObjectControl))){
  const MarvelFrontendField*f=field(n,"AnimationPath");
  owned=f&&f->kind==MARVEL_FRONTEND_STRING&&b->row[0].presenter.presenter_ops.owns_animation(
   b->row[0].presenter.presenter_ops.ctx,f->value.text,l);
 }else
#endif
 for(unsigned i=0;i<4;i++){const MarvelFrontendField*f=field(n,fields[i]);if(f&&f->kind==MARVEL_FRONTEND_STRING&&f->value.text.size&&marvel_product_frontend_anim_owns(b->globals->frontend,f->value.text,l)){owned=true;break;}}
 if(!owned&&type(n,T(GameSelectionMenuControl))){MarvelCookedBytes k={0},raw={0};owned=marvel_cooked_boot_engine_cursor(b->globals->engine,&k,&raw)&&marvel_product_frontend_anim_owns(b->globals->frontend,k,l);}
 if(!owned)return NULL;
 b->empty_message_ops=(AnimMarvelMessageOps){.ctx=b,.gate=unexpected_gate,.canDeliver=unexpected_message,.deliver=unexpected_message};
 return &b->empty_message_ops;
}
bool marvel_product_native_overlay_boot_network_settings(void*u,bool*s,bool*c,bool*l,bool*p,char*start){
 MarvelProductNativeOverlayBoot*b=u;return live(b)&&b->core->saves->joined&&b->core->saves->settings_tail&&!b->core->saves->rows[MARVEL_INITIAL_SAVE_SETTINGS].loaded&&marvel_product_local_network_read_menu_settings(b->core->network,s,c,l,p,start);
}
bool marvel_product_native_overlay_boot_prepare(MarvelProductNativeOverlayBoot*b,const MarvelProductNativeOverlayBootOps*o,MarvelProductGlobalServices*g,MarvelProductProcessCtor*p,MarvelProductNativeCoreServices*core,MarvelProductFrontendDiscProvider*disc,MarvelProductBootRenderRegistration*r,MarvelProductBootOverlays*overlay,MarvelOriginalProductMessageSystem*message,MarvelProductMultiDashOwner*dash,MarvelCookedBytes manifest,const uint8_t sha[32]){
 if(!b||b->prepared||!o||!g||!p||!core||!disc||!r||!overlay||!message||!dash||!manifest.data||!sha||!o->owns_actual_application||!o->owns_actual_derived_tick||!o->read_actual_freeze||!o->owns_original_language_notice||!o->read_actual_menu_sound_looped)return false;
 *b=(MarvelProductNativeOverlayBoot){.source=o,.globals=g,.process=p,.core=core,.disc=disc,.render=r,.overlays=overlay,.messages=message,.dash=dash,.menu_texture_manifest=manifest,.prepared=true};memcpy(b->texture_sha,sha,32);
 if(!live(b)||!marvel_product_frontend_disc_read_context(disc,&b->global_content)||!b->global_content.global||
 !marvel_cooked_boot_engine_ui_settings(g->engine,b->colors,16,&b->ui)||
 !marvel_product_menu_texture_prepare_global(&b->global_textures,g->frontend,&b->global_content,manifest,sha,disc,marvel_product_frontend_disc_owns_early_raw))return fail(b);
 for(unsigned i=0;i<4;i++){b->row[i].root=b;b->row[i].kind=i;}
 b->ops=(MarvelProductBootOverlayOps){.ctx=b,.owns_context_manager=owns_context,.owns_render_targets=owns_targets,.read_actual_menu=read_overlay,.owns_actual_menu=owns_overlay_menu,.alloc_actual_menu_context=alloc_overlay,.owns_actual_menu_context=owns_overlay,.construct_actual_menu_context=construct_ctx,.attach_actual_dlc_menu=attach_dlc,.reset_full_actual_context=reset_full,.menu_context_prefix=prefix_overlay,.menu_context_tail=tail_overlay,.setup_button_display_style=style_overlay,.art=art,.reset_original_menu=reset_menu,.reset_context_prefix=obsolete_reset,.reset_context_tail=obsolete_reset,.setup_popup_dialog_clear=popup_clear,.setup_loading_animator_empty=empty_loading,.owns_loading_animator_empty=owns_loading,.read_actual_steam_initialized=steam,.owns_original_dlc_empty_app_ids=dlc_empty,.owns_original_dlc_load_visit=dlc_load,.link_actual_saving_hud0=link0,.owns_actual_saving_hud0=owns_link0};
 return marvel_product_boot_overlays_prepare(overlay,&b->ops,g,p->context,g->generation,g->serial);
}
static MarvelNativeMenuControl*dash_node(MarvelProductNativeOverlayBoot*b,uint64_t id){return b&&b->row[DASH].tree?marvel_native_menu_control(b->row[DASH].tree,id):NULL;}
static bool dash_owns(void*u,uint64_t id,const MarvelNativeMenuTree*t){MarvelProductNativeOverlayBoot*b=u;return live(b)&&id&&b->row[DASH].context==id&&t==b->row[DASH].tree&&t->live&&!t->failed;}
static bool dash_base(void*u,uint64_t id,const MarvelNativeMenuTree*t){MarvelProductNativeOverlayBoot*b=u;return dash_owns(b,id,t)&&marvel_product_menu_context_owns(&b->row[DASH].menu,false)&&b->row[DASH].presenter.ready;}
static MarvelCookedBytes dash_notification_key(void){return bytes("Animations\\Menu\\Common\\Notification\\Notification");}
static bool dash_notification_owns(void*u,const MarvelProductMultiDashOwner*d,const MarvelProductDashItem*i,uint64_t receipt){
 MarvelProductNativeOverlayBoot*b=u;
 if(!live(b)||d!=b->dash||!i||!receipt||i->notification_receipt!=receipt||!d->main||
    !dash_owns(b,d->context,d->tree)||!i->notification||i->control!=d->main->id||i->source_index!=1||!i->loc||strcmp(i->loc,"mnuInvites"))return false;
 bool member=d->notification_ctor_live==i&&d->count==3&&i==d->items+d->count;
 for(size_t j=0;j<d->count;j++)if(i==d->items+j)member=true;
 MarvelNativeDashNotification*r=&b->dash_notification;MarvelProductFrontendContentOwner*f=b->globals->frontend;
 return member&&r->initialized&&r->item==i&&r->lease.lease==receipt&&r->metadata&&r->lease.view&&
   r->animator.set==r->lease.view&&r->animator.marvelMessages==&r->messages&&!animatorMarvelMessageFault(&r->animator)&&
   marvel_product_frontend_anim_owns(f,dash_notification_key(),&r->lease)&&
   marvel_product_frontend_anim_owns_metadata_identity(f,dash_notification_key(),r->metadata);
}
static bool dash_notification_construct(void*u,MarvelProductMultiDashOwner*d,MarvelProductDashItem*i,uint64_t*out){
 MarvelProductNativeOverlayBoot*b=u;
 if(!step(b,DASH)||d!=b->dash||!i||!out||out!=&i->notification_receipt||*out||!i->has_notification||
    d->notification_ctor_live!=i||d->count!=3||i!=d->items+d->count||b->dash_notification.item||
    !dash_base(b,d->context,d->tree))return false;
 MarvelNativeDashNotification*r=&b->dash_notification;MarvelProductFrontendContentOwner*f=b->globals->frontend;
 if(!marvel_product_frontend_disc_begin_early_dash_notification(b->disc,b,d,i))return false;
 r->item=i;bool ok=marvel_product_frontend_anim_acquire(f,dash_notification_key(),(MarvelCookedBytes){0},0,&r->lease);
 const AnimSet*a=r->lease.view;
 if(ok)ok=a&&a->hdr&&a->hdr->version==4&&a->hdr->animCount==1&&a->hdr->frameCount==1&&a->hdr->msgCount==0&&a->frames&&a->frames[0].msgCount==0&&animFind(a,"Notification")==0;
 if(ok){
  animatorInit(&r->animator,a);
  r->messages=(AnimMarvelMessageOps){.ctx=r,.gate=unexpected_gate,.canDeliver=unexpected_message,.deliver=unexpected_message};
  ok=animatorBindMarvelMessages(&r->animator,&r->messages)&&animatorRequireMarvelClip(&r->animator,0);
  if(ok){r->animator.audioOff=true;animatorSetData(&r->animator,a);r->animator.audioOff=false;
   r->animator.visible=true;r->animator.reversed=false;
   r->metadata=marvel_product_frontend_anim_require_paged_metadata(f,dash_notification_key());
   ok=r->metadata&&!animatorMarvelMessageFault(&r->animator)&&r->animator.anim==0&&r->animator.frame==0;
  }
 }
 bool ended=marvel_product_frontend_disc_end_early_dash_notification(b->disc,i);
 if(!ok||!ended||!r->lease.lease)return false;
 r->initialized=true;*out=r->lease.lease;
 return dash_notification_owns(u,d,i,*out);
}
static bool dash_style(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;return id==b->row[DASH].context&&style_repeat(b->row+DASH);}
static bool dash_settings(void*u,bool*s,bool*c,bool*l,bool*p,char*start){MarvelProductNativeOverlayBoot*b=u;return live(b)&&(b->source->read_actual_network_menu_settings?b->source->read_actual_network_menu_settings(b->source->ctx,s,c,l,p,start):marvel_product_native_overlay_boot_network_settings(b,s,c,l,p,start));}
static bool dash_text(void*u,uint64_t id,const char*s){MarvelProductNativeOverlayBoot*b=u;MarvelNativeMenuControl*n=dash_node(b,id);return n&&marvel_product_menu_controls_set_text(&b->row[DASH].controls,n,s);}
static bool dash_status(void*u,uint64_t id,unsigned source_case,const char*loc_id,const char*override){
 MarvelProductNativeOverlayBoot*b=u;MarvelNativeMenuControl*n=dash_node(b,id);
 if(!n||!type(n,T(ButtonControl))||!loc_id||!override||*override||source_case!=2||strcmp(loc_id,"mnuNetStateOffline"))return false;
 /* Native closed source status property writes retained actual LocID/Case.
  * No online status or remote session: exact disconnected source branch. */
 b->dash_online_loc=loc_id;b->dash_online_case=source_case;
 b->row[DASH].controls.row[n->ordinal].button_cache_empty=true;return true;
}
static bool dash_reset(void*u,uint64_t id,MarvelNativeMenuTree*t){MarvelProductNativeOverlayBoot*b=u;return dash_owns(b,id,t)&&reset_ctx(b->row+DASH);}
static bool dash_edit(void*u,uint64_t id,const char**out){MarvelProductNativeOverlayBoot*b=u;MarvelNativeMenuControl*n=dash_node(b,id);if(!out||!n||!type(n,T(TextEditControl)))return false;MarvelProductMenuControlRuntimeRow*q=b->row[DASH].controls.row+n->ordinal;if(!q->raw_text||!q->resets)return false;*out=q->text;return true;}
static bool dash_frame(void*u,uint64_t id,int32_t*width){MarvelProductNativeOverlayBoot*b=u;MarvelNativeMenuControl*n=dash_node(b,id);if(!width||!n)return false;MarvelFrontendPresentedControl*q=b->row[DASH].presenter.presenter.nodes+n->ordinal;
 if(!q->animated||!q->animation.view||!q->animator.set||q->animator.anim<0||animatorMarvelMessageFault(&q->animator))return false;
 uint32_t f=animatorFrame(&q->animator);if(f>=q->animator.set->hdr->frameCount)return false;*width=q->animator.set->frames[f].rectW;return *width>0;
}
static bool dash_pos(void*u,uint64_t id,float x,float y,float z){MarvelProductNativeOverlayBoot*b=u;MarvelNativeMenuControl*n=dash_node(b,id);if(!n||!isfinite(x)||!isfinite(y)||!isfinite(z))return false;n->x=x;n->y=y;n->z=z;return true;}
static bool dash_buttons(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+DASH;if(id!=r->context||!r->menu.initialized||b->dash->state!=0)return false;r->menu.button.active=0;r->menu.state=0;return true;}
static bool dash_focus(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+DASH;return id==r->context&&marvel_product_menu_context_set_focus(&r->menu,0);}
static bool dash_freeze(void*u,bool*out){MarvelProductNativeOverlayBoot*b=u;return live(b)&&b->source->read_actual_freeze(b->source->ctx,out);}
static bool dash_tick(void*u,uint64_t id,float dt,bool*out){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+DASH;if(!out||id!=r->context||b->dash->visible||b->dash->state!=0)return false;r->phase=TICK;bool ok=marvel_product_menu_context_tick_no_controller(&r->menu,dt);r->phase=NONE;*out=ok;return ok;}
static bool dash_popup(void*u,bool*out){MarvelProductNativeOverlayBoot*b=u;if(!live(b)||!out)return false;*out=b->popup_queue_count!=0;return true;}
static bool dash_dlc_focus(void*u,bool*out){MarvelProductNativeOverlayBoot*b=u;if(!live(b)||!out||!b->overlays->dlc_initialized)return false;*out=b->overlays->dlc_state!=0;return true;}
static bool dash_derived(void*u,uint64_t visit,float dt){MarvelProductNativeOverlayBoot*b=u;return live(b)&&b->source->owns_actual_derived_tick(b->source->ctx,visit,dt);}
bool marvel_product_native_overlay_boot_multidash(void*u,MarvelProductMultiDashOwner*d){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+DASH;MarvelBootOverlayTree*q=&b->dash_tree;
 if(!step(b,DASH)||d!=b->dash||d->prepared||q->context||!b->overlays->context_initialized)return fail(b);
 if(!alloc_context(b,DASH,&q->context)||!read_menu(b,DASH,keys[DASH],&q->content,&q->typed.source))return fail(b);
 MarvelCookedBytes source=q->typed.source;q->nodes=calloc(48,sizeof*q->nodes);q->fields=calloc(768,sizeof*q->fields);if(!q->nodes||!q->fields)return fail(b);
 q->typed=(MarvelFrontendMenu){.nodes=q->nodes,.fields=q->fields,.capacity=48,.field_capacity=768};
 if(!marvel_cooked_frontend_menu_read(bytes(keys[DASH]),source,&q->typed)||q->typed.count!=41||q->typed.field_count!=652||
 !prepare_menu(r,&q->tree,&q->typed)||!marvel_native_menu_tree_construct(&q->tree,&q->typed,q->content,b->globals->serial,&r->presenter.art)||
 !menu_ctor(r,q->context,&q->tree,&r->presenter.art)||!prefix(r)||!tail(r))return fail(b);
 q->initialized=true;
 b->dash_ops=(MarvelProductMultiDashOwnerOps){.ctx=b,.owns_actual_context=dash_owns,.owns_base_menu_init=dash_base,.setup_button_style=dash_style,.read_actual_network_settings=dash_settings,.set_override=dash_text,.set_button_status=dash_status,.menu_context_reset=dash_reset,.read_actual_edit_value=dash_edit,.set_actual_edit_value=dash_text,.read_actual_frame_rect=dash_frame,.set_actual_position=dash_pos,.set_active_buttons_none=dash_buttons,.clear_menu_focus=dash_focus,.read_freeze_context=dash_freeze,.menu_context_tick_closed=dash_tick,.read_actual_popup_visible=dash_popup,.owns_original_dlc_focus=dash_dlc_focus,.owns_actual_derived_visit=dash_derived,.construct_notification=dash_notification_construct,.owns_notification=dash_notification_owns};
 return (marvel_product_multidash_init(d,&b->dash_ops,b->core->network,q->context,&q->tree,b->globals->serial)&&marvel_product_multidash_reset(d,b->globals->data->engine.logical_resolution[1])&&marvel_product_multidash_owns(d))||fail(b);
}
bool marvel_product_native_overlay_boot_multidash_language(void*u,MarvelProductMultiDashOwner*d){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+DASH;if(!live(b)||d!=b->dash||!marvel_product_multidash_owns(d)||!b->source->owns_original_language_notice(b->source->ctx))return false;
 r->language_live=true;bool ok=marvel_product_menu_context_language_changed(&r->menu);
 /* Actual derived MultiplayerDash.ProcessMessage(0): after base,
  * explicitly invoke OnlineState.OnLanguageChanged a SECOND time,
  * then clear source _onlineString and _lastLobbyCode. */
 if(ok)ok=d->online&&type(d->online,T(ButtonControl))&&marvel_product_menu_controls_language(&r->controls,d->online,false);
 if(ok){d->source_online_cache="";d->source_last_lobby_code="";++d->source_language_tail_visits;}
 r->language_live=false;return ok;
}
bool marvel_product_native_overlay_boot_owns_empty_popup(void*u,const MarvelProductBootOverlays*o){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+MARVEL_BOOT_OVERLAY_POPUP;
 return live(b)&&o==b->overlays&&o->context_initialized&&r->menu.context==o->rows[MARVEL_BOOT_OVERLAY_POPUP].context&&
 marvel_product_menu_context_owns(&r->menu,true)&&b->popup_queue_count==0;
}
bool marvel_product_native_overlay_boot_owns_empty_loading(void*u,const MarvelProductBootOverlays*o){
 MarvelProductNativeOverlayBoot*b=u;return live(b)&&o==b->overlays&&b->empty_loading_created&&!b->process->loading_animation.set&&
 b->empty_loading_visible==o->loading_visible&&b->process->loading_animation.visible==o->loading_visible&&
 b->empty_loading_position[0]==o->loading_x&&b->empty_loading_position[1]==o->loading_y;
}
bool marvel_product_native_overlay_boot_write_loading_visible(void*u,MarvelProductBootOverlays*o,bool visible){
 MarvelProductNativeOverlayBoot*b=u;
 if(!marvel_product_native_overlay_boot_owns_empty_loading(b,o)||!b->process->boot->manager.ticking)return false;
 b->process->loading_animation.visible=b->empty_loading_visible=visible;o->loading_visible=visible;return true;
}
bool marvel_product_native_overlay_boot_tick_idle_dlc(void*u,MarvelProductMenuContext*m,float dt){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=b->row+MARVEL_BOOT_OVERLAY_DLC;
 if(!live(b)||m!=&r->menu||b->overlays->dlc_state!=0||!b->process->boot->manager.ticking)return false;
 r->phase=TICK;bool ok=marvel_product_menu_context_tick_no_controller(m,dt);r->phase=NONE;return ok;
}

bool marvel_product_native_overlay_boot_tick_idle_dlc_retained_main(void*u,MarvelProductMenuContext*m,float dt,const MarvelProductPostbootLoader*l){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductContextSnapshot s={0};
 if(!live(b)||!l||!l->prepared||!l->main_only||!l->source_inflight||!l->dlc_gate_live||
    l->main_thread!=SDL_ThreadID()||!l->app||!l->app->main_only||!l->app->handed_off||!l->app->in_context_visit||
    l->app->boot!=b->process->boot||l->app->globals!=b->globals||l->state!=&b->process->source_context_state||
    !l->last_visit||l->last_visit!=l->app->last_context||!isfinite(dt)||dt<0||l->worker||
    !l->source->owns_actual_fixed_visit(l->source->ctx,l->last_visit,dt)||
    !marvel_product_context_state_read(l->state,&s)||!s.handed_off||!s.postboot_bound||
    s.postboot_kind!=MARVEL_NY_NATIVE_MAIN_MENU||!s.context||s.worker||s.worker_alive||s.loading_state!=5||
    !b->registered_main.main_owner||s.actual_source_object!=b->registered_main.main_owner||
    s.context!=b->registered_main.context||b->overlays->dlc_state!=0)return false;
 MarvelProductNativeOverlayMenu*r=b->row+MARVEL_BOOT_OVERLAY_DLC;
 if(m!=&r->menu||r->phase!=NONE)return false;
 /* Actual original closed DLC MenuContext.Tick + idle FSM branch. Same
    source global overlay; old BootManager.ticking is never spoofed. */
 r->phase=TICK;bool ok=marvel_product_menu_context_tick_no_controller(m,dt);r->phase=NONE;return ok;
}

bool marvel_product_native_overlay_boot_prepare_main(MarvelProductNativeOverlayBoot*b,MarvelProductMainBootOwner*m){
 if(!live(b)||!m||m->allocated||b->registered_main.main_owner)return false;MarvelProductNativeOverlayMenu*r=&b->registered_main;r->root=b;r->kind=MAIN;r->main_owner=m;
 r->binding_ops=(MarvelProductMenuContextBindingOps){r,owns_ctx,owns_ctor,owns_init,no_scene,base_init,base_reset,button_read,button_layout,delegate,state_tick,language_visit,activate_player,keyboard_idle};
 return marvel_product_menu_context_binding_prepare(&r->binding,&r->binding_ops,&m->menu,b->globals,b->render,&r->presenter,&r->controls);
}
bool marvel_product_native_overlay_boot_main_read(void*u,uint64_t id,const char*k,uint64_t*out,MarvelCookedBytes*src){
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,1);
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;if(!live(b)||!r->main_owner||r->context||!id||id!=r->main_owner->context)return false;r->context=id;
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,2);
 if(!main_registered(r)||!marvel_product_frontend_disc_read_registered_main_menu(b->disc,id,r->main_owner->ticket,k,out,src))return false;SDL_AtomicSet(&marvel_main_overlay_diagnostic,3);r->content=*out;r->source=*src;r->source_key="Menu\\Project\\MainMenu";return true;
}
bool marvel_product_native_overlay_boot_main_owns(void*u,uint64_t id,uint64_t content,const MarvelFrontendMenu*m){
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,4);
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;if(!main_registered(r)||id!=r->context||content!=r->content)return false;
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,5);
 if(!r->typed&&!marvel_product_frontend_disc_bind_registered_main_typed(b->disc,id,r->main_owner->ticket,content,m))return false;
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,6);
 return owns_menu(r,content,m);
}
const MarvelNativeMenuArtOps *marvel_product_native_overlay_boot_main_art(void*u,MarvelProductMainBootOwner*m){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,7);
 if(m!=r->main_owner||!main_registered(r)||!marvel_product_menu_texture_prepare(&r->local_textures,b->globals->frontend,&b->disc->main_menu.consumer,b->menu_texture_manifest,b->texture_sha)||!prepare_menu(r,&m->tree,&m->typed))return NULL;
 SDL_AtomicSet(&marvel_main_overlay_diagnostic,8);
 return &r->presenter.art;
}
bool marvel_product_native_overlay_boot_main_bind(void*u,MarvelProductMainBootOwner*m){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;return main_registered(r)&&m==r->main_owner&&marvel_product_menu_context_binding_finish(&r->binding);}
bool marvel_product_native_overlay_boot_main_presenter_owns(void*u,const MarvelProductMainBootOwner*m){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;return main_registered(r)&&m==r->main_owner&&r->presenter.ready&&!r->presenter.failed&&r->presenter.tree==&m->tree;}
bool marvel_product_native_overlay_boot_main_reset(void*u,uint64_t id,MarvelNativeMenuTree*t){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;if(!main_registered(r)||id!=r->context||t!=r->tree)return false;r->phase=RESET;bool ok=marvel_product_menu_context_reset(&r->main_owner->menu);r->phase=NONE;return ok;}
bool marvel_product_native_overlay_boot_main_menu_ctor(void*u,uint64_t id){MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;return main_registered(r)&&id==r->context&&r->main_owner->menu.constructor_live;}
bool marvel_product_native_overlay_boot_main_tick_tail(void*u,MarvelProductMainBootOwner*m,uint64_t visit,float dt){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;
 if(m!=r->main_owner||!main_registered(r)||!m->entered||!marvel_stage01_native_boot_registry_owns_tick(m->registry,m->context,visit,dt)||m->menu.button.active||m->globals->data->engine.menu_allow_mouse)return false;
 bool keyboard=m->menu.controller&&keyboard_idle(r,m->menu.controller);
 bool physical=m->menu.controller&&b->title_input&&marvel_product_native_title_input_owns_display_controller(b->title_input,m->menu.controller);
 if(m->menu.controller&&!keyboard&&!physical)return false;
 if(keyboard||physical)m->menu.game_menu_controller=m->menu.disable_input?0:m->menu.controller;else if(m->menu.game_menu_controller||(m->menu.button.controller&&m->menu.button.controller!=b->default_controller.identity))return false;
 /* State.Tick already reached once in source MainBoot flow; this is the
  * original following ButtonDisplay.Tick + GameMenu.Tick + ResetController. */
 for(unsigned i=0;i<28;i++)m->menu.button.held_button_timer[i]=0.f;
 r->phase=TICK;bool ok=marvel_product_menu_presenter_tick(&r->presenter,dt);
 if(ok&&(!(keyboard||physical)||m->menu.disable_input||m->menu.fsm_has_changed))ok=marvel_product_menu_context_reset_controller_actual(&m->menu);
 else if(ok&&physical)ok=marvel_product_native_title_input_wait_menu_actions(b->title_input,&m->menu,visit,dt);
 r->phase=NONE;return ok;
}
bool marvel_product_native_overlay_boot_main_draw(void*u,const MarvelProductMainBootOwner*m){
 MarvelProductNativeOverlayBoot*b=u;MarvelProductNativeOverlayMenu*r=&b->registered_main;MarvelProductBootRenderer*v=&b->render->renderer;
 return m==r->main_owner&&main_registered(r)&&v->in_frame&&v->frame_context==m->context&&marvel_product_menu_presenter_draw(&r->presenter,0,0);
}

bool marvel_product_native_overlay_boot_bind_initial_player(MarvelProductNativeOverlayBoot*b,MarvelNativeInitialPlayer*n){if(!live(b)||!n||!n->prepared||n->core!=b->core||b->initial_player)return false;b->initial_player=n;return true;}

bool marvel_product_native_overlay_boot_bind_title_input(MarvelProductNativeOverlayBoot*b,MarvelProductNativeTitleInput*n){
 if(!live(b)||!n||!n->prepared||!n->main||n->main->overlays!=b||b->title_input||
    n->main->main!=b->registered_main.main_owner||n->main->main->allocated)return false;
 b->title_input=n;return true;
}

bool marvel_product_native_overlay_boot_popup_dialog(MarvelProductNativeOverlayBoot*b,MarvelProductEulaPopupOwner*p,MarvelNativeMenuControl*n,bool play,MarvelCookedBytes text,float w,float h,bool center){
 if(!live(b)||!p||p->title!=b->title_input||!p->queued||p->visible||p->failed||
    p->prepare_receipt||p->popup!=b->row+MARVEL_BOOT_OVERLAY_POPUP||p->menu!=&p->popup->menu||
    b->popup_queue_count!=1||!n||!node(p->popup,n)||!type(n,T(DialogControl))||
    (n->ordinal!=3&&n->ordinal!=4)||p->popup->phase!=NONE||p->popup->active_control||
    !p->title->frame_live||p->title->source_frame!=p->show_visit||p->title->wait_ready_visit!=p->show_visit||
    !p->title->wait_ready||p->title->wait_ready_eula)return false;
 MarvelCookedBytes expected=n->ordinal==3?p->localized_title:p->localized_message;
 if(play&&(!text.data||text.data!=expected.data||text.size!=expected.size||
    (n->ordinal==4&&center!=p->centered_text)))return false;
 MarvelProductNativeOverlayMenu*r=p->popup;MarvelProductMenuDialogOwner*d=r->controls.row[n->ordinal].dialog;
 if(!d||!d->initialized||d->clear_on_done)return false;
 r->phase=RESET;r->active_control=n;
 if(play)b->button_controller=0; /* direct Dlg.Play(text,null), ParseText #18171 */
 bool ok=play?marvel_product_menu_dialog_popup_play(d,text,center):marvel_product_menu_dialog_popup_box(d,w,h);
 r->active_control=NULL;r->phase=NONE;return ok;
}
