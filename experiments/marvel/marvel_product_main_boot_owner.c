#include "marvel_product_main_boot_owner.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool fail(MarvelProductMainBootOwner*b){if(b)b->failed=true;return false;}
static bool live(const MarvelProductMainBootOwner*b){return b&&b->prepared&&!b->failed&&b->ops&&b->globals&&b->globals->constructed&&!b->globals->failed&&b->flow&&!b->flow->failed;}
static bool registered(const MarvelProductMainBootOwner*b,uint64_t id){
 return live(b)&&b->allocated&&b->registry&&b->registry->current&&id==b->context&&
 b->registry->current->actual_source_object==b&&b->registry->current->ticket==b->ticket&&
 marvel_stage01_native_boot_registry_owns_registered(b->registry,MARVEL_BOOT_MAIN,id,b->ticket);
}
bool marvel_product_main_boot_prepare(MarvelProductMainBootOwner*b,const MarvelProductMainBootOps*o,const MarvelProductMenuContextOps*c,const MarvelProductMainMenuInitOps*m,MarvelProductGlobalServices*g,MarvelFrontendFlow*f){
 if(!b||b->prepared||b->failed||!o||!c||!m||!g||!g->constructed||!f||!f->contexts||f->contexts->live||
 !o->owns_actual_allocate||!o->read_actual_menu||!o->owns_actual_menu||!o->art||!o->bind_actual_presenter||!o->owns_actual_presenter||
 !o->actual_fsm_pre_tick||!o->actual_menu_tick_tail||!o->source_main_tick_tail||!o->draw_actual_main||!o->owns_actual_draw)return false;
 *b=(MarvelProductMainBootOwner){.ops=o,.context_ops=c,.main_ops=m,.globals=g,.flow=f,.prepared=true};
 return live(b);
}
bool marvel_product_main_boot_allocate(void*u,const void**out){
 MarvelProductMainBootOwner*b=u;if(!live(b)||!out||*out||b->allocated||!b->ops->owns_actual_allocate(b->ops->ctx,b))return fail(b);
 /* Storage allocation only, original ctor requires actual registered
  * ContextInfo/ContentManager (created before Activator.CreateInstance). */
 b->allocated=true;*out=b;return true;
}
bool marvel_product_main_boot_source_current(void*u,uint64_t id,const MarvelNativeMenuTree*t){
 MarvelProductMainBootOwner*b=u;return registered(b,id)&&t==&b->tree&&b->tree.live&&!b->tree.failed&&b->tree.source_initialized&&
 b->ops->owns_actual_menu(b->ops->ctx,id,b->content,&b->typed);
}
bool marvel_product_main_boot_enter(void*u,uint64_t id,uint64_t ticket,MarvelCookedBytes type,const void*obj,MarvelStage01NativeBootRegistry*r){
 MarvelProductMainBootOwner*b=u;if(!live(b)||!b->allocated||b->entered||b->registry||obj!=b||!r||!id||!ticket||!r->fields||
 type.data!=r->fields->main_menu.data||type.size!=r->fields->main_menu.size)return fail(b);
 b->registry=r;b->context=id;b->ticket=ticket;
 const char*key="Menu\\Project\\MainMenu";MarvelCookedBytes bytes={0};
 if(!registered(b,id)||!b->ops->read_actual_menu(b->ops->ctx,id,key,&b->content,&bytes)||!b->content||!bytes.data||!bytes.size)return fail(b);
 b->nodes=calloc(38,sizeof *b->nodes);b->fields=calloc(512,sizeof *b->fields);if(!b->nodes||!b->fields)return fail(b);
 b->typed=(MarvelFrontendMenu){.nodes=b->nodes,.fields=b->fields,.capacity=38,.field_capacity=512};
 if(!marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},bytes,&b->typed)||b->typed.count!=38||
 !b->ops->owns_actual_menu(b->ops->ctx,id,b->content,&b->typed))return fail(b);
 const MarvelNativeMenuArtOps*a=b->ops->art(b->ops->ctx,b);
 if(!a||!marvel_native_menu_tree_construct(&b->tree,&b->typed,b->content,b->globals->serial,a)||
 !marvel_product_menu_context_construct(&b->menu,b->context_ops,b->globals,MARVEL_PRODUCT_MENU_MAIN,id,&b->tree,a)||
 !marvel_product_menu_context_init_prefix(&b->menu)||!marvel_product_menu_context_init_finish(&b->menu)||
 !b->ops->bind_actual_presenter(b->ops->ctx,b)||!b->ops->owns_actual_presenter(b->ops->ctx,b)||
 !marvel_product_main_menu_init(&b->main,b->main_ops,id,&b->tree,b->globals->serial)||
 !marvel_product_main_menu_reset_title(&b->main)||!marvel_product_menu_context_owns(&b->menu,true)||b->menu.reset_visits!=1||
 r->current->base_init!=1||r->current->base_reset!=1)return fail(b);
 b->flow->players=&b->globals->data->players;
 if(!marvel_frontend_flow_bind_boot_main(b->flow,b,marvel_product_main_boot_source_current)||
 !marvel_frontend_flow_main_bind_initialized(b->flow,&b->main)||
 !marvel_product_menu_context_regain_focus(&b->menu))return fail(b);
 /* Main inherits literal-ret Context.Load; its actual MenuContext
  * RegainFocus resets only the Menu action set, reached above. */
 b->entered=true;return marvel_product_main_boot_ready(b,id,b)||fail(b);
}
bool marvel_product_main_boot_ready(void*u,uint64_t id,const void*obj){
 MarvelProductMainBootOwner*b=u;return obj==b&&registered(b,id)&&b->entered&&b->flow->original_main==&b->main&&
 b->flow->tree==&b->tree&&b->menu.regained_focus&&marvel_product_menu_context_owns(&b->menu,true)&&
 marvel_product_main_menu_init_owns(&b->main)&&b->ops->owns_actual_presenter(b->ops->ctx,b);
}
bool marvel_product_main_boot_fade(void*u,uint64_t id,const void*obj){
 MarvelProductMainBootOwner*b=u;if(!marvel_product_main_boot_ready(b,id,obj)||b->faded)return fail(b);
 /* MainMenu inherits Context.OnFadeIn literal ret. */
 b->faded=true;return true;
}
bool marvel_product_main_boot_tick(void*u,uint64_t id,uint64_t visit,float dt,const void*obj){
 MarvelProductMainBootOwner*b=u;if(!marvel_product_main_boot_ready(b,id,obj)||!visit||visit<=b->last_visit||!isfinite(dt)||dt<0||
 !marvel_stage01_native_boot_registry_owns_tick(b->registry,id,visit,dt)||
 !b->ops->actual_fsm_pre_tick(b->ops->ctx,b,dt)||!marvel_stage01_native_boot_registry_base_tick(b->registry,id,dt)||
  !(b->flow->main_state<=MARVEL_MAIN_WAIT_SAVE?marvel_frontend_flow_title_tick(b->flow,visit,dt):marvel_frontend_flow_main_tick(b->flow,visit,dt))||
 !b->ops->actual_menu_tick_tail(b->ops->ctx,b,visit,dt)||
 !b->ops->source_main_tick_tail(b->ops->ctx,b))return fail(b);
 b->last_visit=visit;return true;
}
bool marvel_product_main_boot_draw(void*u,uint64_t id,const void*obj){
 MarvelProductMainBootOwner*b=u;return marvel_product_main_boot_ready(b,id,obj)&&b->ops->owns_actual_draw(b->ops->ctx,b)&&b->ops->draw_actual_main(b->ops->ctx,b);
}
