#include "marvel_product_postboot_root_binding.h"
#include <math.h>
static bool root(const MarvelProductPostbootRootBinding*b){
 return b&&b->prepared&&!b->failed&&b->source&&b->app&&b->app->boot_prepared&&!b->app->failed&&
  b->main&&b->source->owns_actual_application(b->source->ctx,b->app);
}
static bool fail(MarvelProductPostbootRootBinding*b){if(b)b->failed=true;return false;}
#define B MarvelProductPostbootRootBinding*b=u
#define L b->source->loader
static bool owner(void*u,const MarvelStage01ProductApplicationOwner*a){B;return root(b)&&b->app==a&&L.owns_actual_root(L.ctx,a);}
static bool fixed(void*u,uint64_t v,float dt){B;return root(b)&&L.owns_actual_fixed_visit(L.ctx,v,dt);}
static bool before(void*u,const MarvelNYNativeCurrentContext*c,MarvelNYNativeContextKind k,uint64_t t){B;return root(b)&&L.before_actual_load(L.ctx,c,k,t);}
static bool enter(void*u,uint64_t w,SDL_threadID th){B;return root(b)&&L.enter_actual_loader(L.ctx,w,th);}
static bool suspend(void*u,bool v){B;return root(b)&&L.suspend_actual_global_loading(L.ctx,v);}
static bool renderer_begin(void*u){B;return root(b)&&L.begin_actual_renderer_loading(L.ctx);}
static bool renderer_end(void*u){B;return root(b)&&L.end_actual_renderer_loading(L.ctx);}
static bool kill_current(void*u,const MarvelNYNativeCurrentContext*c){B;return root(b)&&marvel_product_postboot_registry_kill(&b->registry,c);}
static bool reload(void*u){B;return root(b)&&L.reload_actual_asset_packs_if_needed(L.ctx);}
static bool clear_sync(void*u){B;return root(b)&&L.clear_actual_received_sync(L.ctx);}
static bool create(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelProductPostbootCreated*out){B;return root(b)&&marvel_product_postboot_registry_create(&b->registry,k,t,w,out);}
static bool finish(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t c){B;return root(b)&&marvel_product_postboot_registry_finish_load(&b->registry,k,t,c);}
static bool finish_tail(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t c){B;return root(b)&&marvel_product_postboot_registry_finish_load_tail(&b->registry,k,t,c);}
static bool load_finished(void*u,uint64_t c,bool*out){B;return root(b)&&L.read_actual_loading_finished(L.ctx,c,out);}
static bool done(void*u,uint64_t w,uint64_t t,const MarvelNYNativeCurrentContext*c){B;return root(b)&&L.finish_actual_done_loading(L.ctx,w,t,c);}
static bool debug(void*u,float dt){B;return root(b)&&L.tick_actual_debug_prefix(L.ctx,dt);}
static bool overlays(void*u,float dt){B;return root(b)&&L.tick_actual_loading_overlays(L.ctx,dt);}
static bool popup(void*u,float dt,MarvelBootContextTickGates*g){B;return root(b)&&L.tick_actual_popup_and_read_gates(L.ctx,dt,g);}
static bool pause_current(void*u){B;return root(b)&&L.pause_actual_current(L.ctx);}
static bool dlc(void*u,float dt){B;return root(b)&&L.tick_actual_dlc_tail(L.ctx,dt);}
#undef L
static bool read(void*u,MarvelNYNativeCurrentContext*c){B;return root(b)&&marvel_product_postboot_registry_read_active(&b->registry,c);}
static bool fade(void*u,float dt){B;return root(b)&&b->source->fade_original_music(b->source->ctx,dt);}
/* Threaded actual source context owner must never invoke legacy sync
 * switch_active. The true shared queue/worker/registry routes own it. */
static bool no_sync_switch(void*u,const MarvelNYNativeCurrentContext*c,MarvelNYNativeContextKind k,MarvelStage01Id t){(void)u;(void)c;(void)k;(void)t;return false;}
static bool switch_owns(void*u,const MarvelNYNativeCurrentContext*c,const MarvelNYNativeFrontendSwitch*s,MarvelStage01Id t){B;return root(b)&&b->source->owns_frontend_switch(b->source->ctx,c,s,t);}
static bool frontend_entry(void*u,MarvelNYNativeContextKind k,MarvelStage01Id t,MarvelStage01Id c){B;return root(b)&&b->source->enter_actual_frontend(b->source->ctx,k,t,c);}
static bool frontend_visit(void*u,const MarvelNYNativeCurrentContext*c,uint64_t v,float dt){B;return root(b)&&b->source->owns_actual_fixed_context_visit(b->source->ctx,c,v,dt);}
static bool main_tick(MarvelProductPostbootRootBinding*b,const MarvelNYNativeCurrentContext*c,uint64_t v,float dt){
 MarvelStage01ProductApplicationOwner*a=b->app;MarvelProductMainBootOwner*m=b->main;
 MarvelProductPostbootRegistrySnapshot s={0};MarvelStage01NativeBootRegistry*r=m->registry;
 /* Post-handoff Main is still exactly the old actual source object,
    ContextInfo and MenuContext. No fabricated old boot-manager Tick flag. */
 if(!a->handed_off||!a->in_context_visit||!a->contexts->async_selected||a->contexts->loader_worker||
    a->last_context!=v||a->last_dispatch!=v||!b->loader.source_inflight||b->loader.last_visit!=v||
    b->loader.main_thread!=SDL_ThreadID()||!fixed(b,v,dt)||!isfinite(dt)||dt<0||
    c->kind!=MARVEL_NY_NATIVE_MAIN_MENU||c->actual_context!=m->context||m->last_visit>=v||
    !marvel_product_postboot_registry_read(&b->registry,&s)||!s.loaded||!s.source.handed_off||s.source.worker_alive||
    s.kind!=MARVEL_NY_NATIVE_MAIN_MENU||s.source.context!=m->context||s.source.ticket!=m->ticket||
    s.source.actual_source_object!=m||s.source.loading_state==0||r!=&a->boot->registry||r->current!=r->records+MARVEL_BOOT_MAIN||r->current->base_tick==UINT32_MAX||
    !marvel_product_main_boot_ready(m,m->context,m))return false;
 /* Same original MainMenu.Tick order as boot: FSM.PreTick, inherited
    Context.Tick literal ret receipt on same row, actual FSM/body/tail. */
 if(!m->ops->actual_fsm_pre_tick(m->ops->ctx,m,dt))return false;
 ++r->current->base_tick;
 if(!(m->flow->main_state<=MARVEL_MAIN_WAIT_SAVE?marvel_frontend_flow_title_tick(m->flow,v,dt):marvel_frontend_flow_main_tick(m->flow,v,dt))||
    !m->ops->actual_menu_tick_tail(m->ops->ctx,m,v,dt)||!m->ops->source_main_tick_tail(m->ops->ctx,m))return false;
 m->last_visit=v;return true;
}
static bool frontend_tick(void*u,const MarvelNYNativeCurrentContext*c,uint64_t v,float dt){
 B;return root(b)&&c&&(c->kind==MARVEL_NY_NATIVE_MAIN_MENU?main_tick(b,c,v,dt):b->source->tick_actual_frontend(b->source->ctx,c,v,dt));
}
static bool illustration(void*u,const MarvelNYNativeCurrentContext*c,uint64_t v,float dt){B;return root(b)&&b->source->tick_actual_illustration_prefix(b->source->ctx,c,v,dt);}
static bool manager_tick(void*u,MarvelNYNativeContextOwner*c,uint64_t v,float dt){B;return root(b)&&b->bound&&marvel_product_postboot_context_tick(&b->loader,c,v,dt);}
#undef B
bool marvel_product_postboot_root_bind(MarvelProductPostbootRootBinding*b,MarvelStage01ProductApplicationOwner*a,
 MarvelStage01ProductApplicationSourceOps*h,MarvelProductMainBootOwner*m,const MarvelProductPostbootRootSource*p,
 MarvelNYStoryStartup*story,MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,
 MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame)
{
 if(!b||b->prepared||b->failed||!a||a->source!=h||!h||h->postboot_ctx||h->context.read_active||
    h->enter_actual_frontend||h->owns_actual_fixed_context_visit||h->tick_actual_frontend||h->tick_actual_illustration_prefix||h->tick_postboot_manager||
    a->postboot_bound||a->handed_off||a->in_context_visit||
    !a->boot_prepared||a->failed||!a->boot||!a->contexts||a->contexts->live||!a->globals||!a->globals->data||
    !m||!m->entered||!m->faded||m->flow!=h->actual_main_flow||!m->flow||m->registry!=&a->boot->registry||m->globals!=a->globals||m->flow->contexts!=a->contexts||
    !m->flow->boot_main_bound||m->flow->boot_main_handed_off||m->flow->boot_main_owner!=m||
    !a->boot->global.initialized||!a->globals->data->save_ready||!marvel_stage01_product_global_ready(a->globals->data)||
    (h->bind_actual_preloaded_players&&!a->preloaded_players_bound)||!p||!p->ctx||!p->owns_actual_application||
    !p->fade_original_music||!p->owns_frontend_switch||!p->enter_actual_frontend||!p->owns_actual_fixed_context_visit||
    !p->tick_actual_frontend||!p->tick_actual_illustration_prefix||!p->owns_actual_application(p->ctx,a)||
    !story||!so||!sb||!f||!stage||!stage->prepared||stage->global!=a->globals->data||stage->story!=story||
    stage->contexts!=a->contexts||!frame||so->room_intro||
    (so->product_stage&&so->product_stage!=&stage->ops)||!a->boot->source_context_state)return false;
 const MarvelProductPostbootSourceOps*l=&p->loader;
 if(!l->ctx||!l->owns_actual_root||!l->owns_actual_fixed_visit||!l->before_actual_load||!l->enter_actual_loader||
    !l->suspend_actual_global_loading||!l->begin_actual_renderer_loading||!l->end_actual_renderer_loading||
    !l->reload_actual_asset_packs_if_needed||!l->clear_actual_received_sync||!l->read_actual_loading_finished||
    !l->finish_actual_done_loading||!l->tick_actual_debug_prefix||!l->tick_actual_loading_overlays||
    !l->tick_actual_popup_and_read_gates||!l->pause_actual_current||!l->tick_actual_dlc_tail||
    l->kill_actual_current||l->create_actual_registered||l->finish_actual_load||l->finish_actual_load_tail)return false;
 MarvelProductContextSnapshot s={0};MarvelStage01NativeBootFadeSnapshot fade_state={0};
 if(!marvel_product_context_state_read(a->boot->source_context_state,&s)||s.handed_off||s.worker_alive||s.loading||
    s.just_done||s.kind!=MARVEL_BOOT_MAIN||s.loading_state!=5||s.context!=m->context||s.ticket!=m->ticket||s.actual_source_object!=m||
    a->boot->manager.current!=s.context||a->boot->manager.current_kind!=MARVEL_BOOT_MAIN||
    a->boot->manager.loading_state!=5||a->boot->manager.worker||a->boot->manager.request_pending||a->boot->manager.ticking||
    !marvel_stage01_native_boot_runtime_read_fade(a->boot,&fade_state)||fade_state.state!=FADER_FADED_IN||
    !marvel_product_main_boot_ready(m,m->context,m))return false;
 *b=(MarvelProductPostbootRootBinding){.source=p,.app=a,.main=m,.prepared=true};
 b->loader_ops=(MarvelProductPostbootSourceOps){.ctx=b,.owns_actual_root=owner,.owns_actual_fixed_visit=fixed,
  .before_actual_load=before,.enter_actual_loader=enter,.suspend_actual_global_loading=suspend,
  .begin_actual_renderer_loading=renderer_begin,.end_actual_renderer_loading=renderer_end,.kill_actual_current=kill_current,
  .reload_actual_asset_packs_if_needed=reload,.clear_actual_received_sync=clear_sync,.create_actual_registered=create,
  .finish_actual_load=finish,.finish_actual_load_tail=finish_tail,.read_actual_loading_finished=load_finished,
  .finish_actual_done_loading=done,.tick_actual_debug_prefix=debug,.tick_actual_loading_overlays=overlays,
  .tick_actual_popup_and_read_gates=popup,.pause_actual_current=pause_current,.tick_actual_dlc_tail=dlc};
 if(!marvel_product_postboot_loader_prepare(&b->loader,a,a->boot->source_context_state,&b->loader_ops)||
    !marvel_product_postboot_registry_prepare(&b->registry,a,&b->loader,&p->registry))return fail(b);
 MarvelNYNativeCurrentContext current={0};
 if(!read(b,&current)||current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||current.actual_context!=m->context)return fail(b);
 /* Root's existing constructor/global/boot callbacks keep original ctx.
    Only actual postboot leaf dispatch routes own this composite. */
 h->context=(MarvelNYNativeContextOps){.ctx=b,.read_active=read,.fade_original_music=fade,.switch_active=no_sync_switch,
  .owns_frontend_switch=switch_owns,.actual_async=&b->loader.ops};
 h->postboot_ctx=b;h->enter_actual_frontend=frontend_entry;h->owns_actual_fixed_context_visit=frontend_visit;
 h->tick_actual_frontend=frontend_tick;h->tick_actual_illustration_prefix=illustration;h->tick_postboot_manager=manager_tick;
 if(!marvel_stage01_product_application_bind_postboot_context(a,a->contexts,story,so,sb,f,stage,frame))return fail(b);
 b->bound=true;return true;
}
