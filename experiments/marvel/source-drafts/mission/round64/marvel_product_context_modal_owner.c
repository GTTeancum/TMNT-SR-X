#include "marvel_product_context_modal_owner.h"
#include "scene.h"
#include "marvel_context_exit_fade_guard.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelProductContextModalOwner*m){if(m)m->failed=true;return false;}
static bool root(const MarvelProductContextModalOwner*m){
 return m&&m->prepared&&!m->failed&&m->app&&m->app->constructor_complete&&m->app->boot_prepared&&!m->app->failed&&
   m->app->boot&&m->app->boot->prepared&&m->app->boot->fade_mutex&&m->app->boot->source_context_state&&
   m->outer&&m->outer->app==m->app&&m->outer->paris&&m->outer->paris->prepared&&
   m->overlay&&m->overlay->prepared&&!m->overlay->failed&&m->overlay->manager==&m->app->boot->manager&&
   m->popup&&m->popup->prepared&&!m->popup->failed&&m->popup->native.prepared&&!m->popup->native.failed&&
   m->popup->native.request==&m->popup->request&&m->popup->native.root&&
   m->popup->native.root->overlays==m->overlay->overlays&&m->popup->native.root->globals==m->app->globals;
}
static bool fixed(const MarvelProductContextModalOwner*m,uint64_t v,float dt){
 if(!root(m)||!marvel_product_native_outer_owns_fixed(m->outer,v,dt)||
    !marvel_product_paris_tick_owns_source_visit(m->outer->paris,MARVEL_PARIS_CONTEXT_TICK,m->outer->outer,v,dt)||
    m->app->last_context!=v)return false;
 if(!m->app->handed_off)return !m->app->in_context_visit&&!m->app->boot->handed_off&&m->app->boot->manager.ticking&&m->app->boot->manager.last_visit==v;
 return m->app->in_context_visit&&m->postboot&&m->postboot->bound&&m->postboot->app==m->app&&m->app->boot->handed_off&&
    m->postboot->loader.main_thread==SDL_ThreadID()&&m->postboot->loader.source_inflight&&m->postboot->loader.last_visit==v;
}
static bool gate(const MarvelProductContextModalOwner*m){
 return root(m)&&(m->app->handed_off?m->postboot&&m->postboot->loader.popup_gate_live:m->app->boot->manager.popup_gate_live);
}
static bool current_main(const MarvelProductContextModalOwner*m,uint64_t id,MarvelProductContextSnapshot*out){
 if(!root(m)||!out||!id||!marvel_product_context_state_read(m->app->boot->source_context_state,out)||
    out->handed_off!=m->app->handed_off||out->context!=id||!out->ticket||out->worker||out->worker_alive||out->just_done||
    out->kind!=MARVEL_BOOT_MAIN||!out->actual_source_object)return false;
 const MarvelProductMainBootOwner*b=m->popup->request.title->main->main;
 if(!b||b->context!=id||out->ticket!=b->ticket||out->actual_source_object!=b||
    !marvel_product_main_boot_ready((void*)b,id,b))return false;
 if(!out->handed_off)return m->app->boot->manager.current==id&&m->app->boot->manager.current_kind==MARVEL_BOOT_MAIN&&
   !m->app->boot->manager.worker&&!m->app->boot->manager.request_pending;
 if(!m->postboot)return false;
 MarvelProductPostbootRegistrySnapshot p={0};return marvel_product_postboot_registry_read(&m->postboot->registry,&p)&&p.loaded&&
    p.kind==MARVEL_NY_NATIVE_MAIN_MENU&&p.source.context==id&&p.source.ticket==out->ticket&&p.source.actual_source_object==b&&
    !m->app->contexts->pending&&!m->app->contexts->loader_worker;
}
bool marvel_product_context_modal_prepare(MarvelProductContextModalOwner*m,MarvelStage01ProductApplicationOwner*a,MarvelProductNativeOuterFrame*f,MarvelProductBootOverlayRuntime*o,MarvelProductEulaPopupRuntime*p){
 if(!m||m->prepared||m->failed||!a||a->handed_off||!f||!o||!p||!p->prepared)return false;
 *m=(MarvelProductContextModalOwner){.app=a,.outer=f,.overlay=o,.popup=p,.prepared=true};
 return root(m)||fail(m);
}
bool marvel_product_context_modal_bind_postboot(MarvelProductContextModalOwner*m,MarvelProductPostbootRootBinding*b){
 if(!root(m)||m->postboot||m->app->handed_off||!b||!b->bound||b->app!=m->app||b->main!=m->popup->request.title->main->main)return false;
 m->postboot=b;return true;
}
bool marvel_product_context_modal_owns_popup_tick(void*u,const MarvelProductEulaPopupNative*p,uint64_t v,float dt){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 return root(m)&&p==&m->popup->native&&m->popup_tick_live&&m->popup_visit==v&&gate(m)&&fixed(m,v,dt)&&
   p->root->popup_queue_count==1&&p->request==&m->popup->request&&p->request->queued&&p->request->visible&&
   current_main(m,p->request->main_context,&s)&&s.loading_state==5;
}
bool marvel_product_context_modal_tick_popup(void*u,float dt,bool*visible,bool*base){
 MarvelProductContextModalOwner*m=u;if(!root(m)||!visible||!base||!isfinite(dt)||dt<0||m->popup_tick_live||
    !gate(m)||!fixed(m,m->outer->fixed,dt)||m->outer->fixed<=m->last_popup_visit)return fail(m);
 const uint64_t v=m->outer->fixed;
 m->popup_tick_live=true;m->popup_visit=v;
 bool ok=marvel_product_eula_popup_runtime_tick(m->popup,v,dt,base);
 m->popup_tick_live=false;m->popup_visit=0;
 if(!ok)return fail(m);
 *visible=m->popup->native.root->popup_queue_count>0;
 if(*visible!=m->popup->request.visible||(!*visible&&!*base))return fail(m);
 m->last_popup_visit=v;return true;
}
bool marvel_product_context_modal_tick_postboot_gates(void*u,float dt,MarvelBootContextTickGates*out){
 MarvelProductContextModalOwner*m=u;bool visible=false,base=false;
 if(!root(m)||!out||!m->app->handed_off||!marvel_product_context_modal_tick_popup(m,dt,&visible,&base))return false;
 /* Original blocking Popup gate bypasses later source reads. */
 if(visible&&!base){*out=(MarvelBootContextTickGates){.popup_visible=true};return true;}
 MarvelProductBootOverlayRuntime*r=m->overlay;bool connected=false,active=false,freeze=false,host=false;
 if(!marvel_product_debug_closed(r->globals->debug,0)||!marvel_product_debug_closed(r->globals->debug,1)||
    !marvel_product_debug_closed(r->globals->debug,2)||!marvel_product_debug_closed(r->globals->debug,3)||
    !marvel_product_local_network_connected(r->network,&connected)||!r->ops->read_actual_game_active(r->ops->ctx,&active)||
    !r->ops->read_actual_freeze(r->ops->ctx,&freeze)||!r->ops->read_actual_local_host(r->ops->ctx,&host))return false;
 *out=(MarvelBootContextTickGates){.popup_visible=visible,.popup_tick_base=base,.network_connected=connected,
    .game_active=active,.freeze_context=freeze,.have_local_host=host};return true;
}
bool marvel_product_context_modal_owns_postboot_fixed(void*u,uint64_t v,float dt){
 MarvelProductContextModalOwner*m=u;
 return root(m)&&m->app->handed_off&&m->postboot&&m->postboot->bound&&m->postboot->app==m->app&&
   m->app->in_context_visit&&m->app->last_context==v&&marvel_product_native_outer_owns_fixed(m->outer,v,dt)&&
   marvel_product_paris_tick_owns_source_visit(m->outer->paris,MARVEL_PARIS_CONTEXT_TICK,m->outer->outer,v,dt);
}
bool marvel_product_context_modal_owns_main_current_fixed(void*u,const MarvelNYNativeCurrentContext*c,uint64_t v,float dt){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 return c&&c->kind==MARVEL_NY_NATIVE_MAIN_MENU&&fixed(m,v,dt)&&m->app->handed_off&&
    current_main(m,c->actual_context,&s);
}
bool marvel_product_context_modal_tick_postboot_debug(MarvelProductContextModalOwner*m,MarvelProductBootContextTailOwner*t,float dt){
 if(!root(m)||!m->app->handed_off||!fixed(m,m->outer->fixed,dt)||!t||!t->prepared||t->failed||
    t->app!=m->app||t->outer!=m->outer||t->overlays!=m->overlay||!t->source||!t->source->tick_actual_debug_menus)return false;
 MarvelProductDebugOwner*d=m->app->globals->debug;
 if(!d||!marvel_product_debug_owns(d)||!t->source->tick_actual_debug_menus(t->source->ctx,d,dt)||
    !isfinite(t->display_shader_timer+dt))return false;
 t->display_shader_timer+=dt;++t->debug_ticks;return true;
}
bool marvel_product_context_modal_tick_postboot_loading(void*u,float dt){
 MarvelProductContextModalOwner*m=u;
 if(!root(m)||!m->app->handed_off||!fixed(m,m->outer->fixed,dt))return false;
 MarvelProductBootOverlayRuntime*r=m->overlay;
 if(!marvel_product_menu_presenter_tick(r->save,dt))return false;
 if(r->save_timer>0)r->save_timer-=dt;
 bool saving=false;
 if(!r->ops->read_actual_save_saving(r->ops->ctx,r->saves,&saving))return false;
 if(saving)r->save_timer=3.f;
 if(r->overlays->loading_visible&&!r->ops->owns_empty_loading_animator(r->ops->ctx,r->overlays))return false;
 ++r->ticks;return true;
}
bool marvel_product_context_modal_tick_postboot_dlc(void*u,float dt){
 MarvelProductContextModalOwner*m=u;
 if(!root(m)||!m->app->handed_off||!fixed(m,m->outer->fixed,dt))return false;
 MarvelProductBootOverlayRuntime*r=m->overlay;
 if(r->overlays->dlc_state!=0||!r->ops->tick_idle_dlc_menu(r->ops->ctx,r->dlc,dt))return false;
 r->just_showed_missing_popup=false;++r->dlc_ticks;return true;
}
bool marvel_product_context_modal_pause_postboot_main(MarvelProductContextModalOwner*m,MarvelProductBootContextTailOwner*t){
 MarvelProductContextSnapshot s={0};
 if(!root(m)||!m->app->handed_off||!fixed(m,m->outer->fixed,m->outer->fixed_dt)||!t||!t->prepared||t->failed||
    t->app!=m->app||t->outer!=m->outer||t->overlays!=m->overlay||
    !current_main(m,m->popup->request.title->main->main->context,&s))return false;
 /* Exact original inherited Context.Pause #19985 literal ret. Only
    actual current retained Main, never a future Stage virtual Pause. */
 ++t->pause_visits;return true;
}
static bool exact_exit_args(float dt,const uint8_t color[4],bool music){
 static const uint8_t black[4]={0,0,0,255};return dt==1.f&&color&&!memcmp(color,black,4)&&!music;
}
static bool actual_refuse(MarvelProductContextModalOwner*m,uint64_t c,uint64_t v,MarvelProductContextSnapshot*s){
 return root(m)&&m->popup_tick_live&&m->popup_visit==v&&fixed(m,v,m->outer->fixed_dt)&&
    marvel_product_context_modal_owns_popup_tick(m,&m->popup->native,v,m->outer->fixed_dt)&&
    m->popup->request.main_context==c&&marvel_product_eula_popup_native_owns_nonaccept(&m->popup->native,&m->popup->request,v,1)&&
    current_main(m,c,s)&&s->loading_state==5;
}
/* Source boot runtime owns fade_mutex through entire original Context.Tick;
 * postboot loader releases its per-method fader lock before Popup.Tick.
 * Respect actual exact scopes, never recursively lock an assumed owner. */
static bool fade_lock(MarvelProductContextModalOwner*m){return !m->app->handed_off||!SDL_LockMutex(m->app->boot->fade_mutex);}
static bool fade_unlock(MarvelProductContextModalOwner*m){return !m->app->handed_off||!SDL_UnlockMutex(m->app->boot->fade_mutex);}
bool marvel_product_context_modal_request_exit(void*u,uint64_t c,uint64_t v,float dt,const uint8_t color[4],bool music){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 if(!exact_exit_args(dt,color,music)||!actual_refuse(m,c,v,&s)||s.exiting||m->exit_written||!fade_lock(m))return false;
 /* Original #20082 StartFade(duration,color), no StopMusic for false,
    then _requestFadeOut=true; native source contextFadeOut owns both.
    Original #20081 writes _exiting after RequestFadeOut returns. */
 contextFadeOut(dt,color);
 bool ok=gContextFade.state==FADER_FADING_OUT&&gContextFade.requestFadeOut&&gContextFade.duration==dt&&gContextFade.timer==dt&&
   !memcmp(gContextFade.color,color,4)&&marvel_product_context_state_mark_exiting(m->app->boot->source_context_state,c,s.ticket,s.actual_source_object);
 if(ok){m->exit_context=c;m->exit_ticket=s.ticket;m->exit_visit=v;m->exit_popup=m->popup->request.id;m->exit_written=true;}
 return fade_unlock(m)&&ok;
}
bool marvel_product_context_modal_owns_exit(void*u,uint64_t c,uint64_t v,float dt,const uint8_t color[4],bool music){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 if(!exact_exit_args(dt,color,music)||!actual_refuse(m,c,v,&s)||!s.exiting||!m->exit_written||m->exit_context!=c||
    m->exit_ticket!=s.ticket||m->exit_visit!=v||m->exit_popup!=m->popup->request.id||!fade_lock(m))return false;
 bool ok=gContextFade.state==FADER_FADING_OUT&&gContextFade.requestFadeOut&&gContextFade.duration==dt&&gContextFade.timer==dt&&
    !memcmp(gContextFade.color,color,4);return fade_unlock(m)&&ok;
}
bool marvel_product_context_modal_read_context_ready(void*u,uint64_t c,bool*out){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 if(!root(m)||!out||!fixed(m,m->outer->fixed,m->outer->fixed_dt)||!current_main(m,c,&s)||!fade_lock(m))return false;
 /* Original ContextManager.Ready #20039 source Fadestate==0.
    Source native enum uses FADER_FADED_IN; never substitute SaveSystem.Ready. */
 *out=gContextFade.state==FADER_FADED_IN;return fade_unlock(m);
}
bool marvel_product_context_modal_read_should_exit(void*u,bool*out){
 MarvelProductContextModalOwner*m=u;MarvelProductContextSnapshot s={0};
 if(!root(m)||!out||!m->outer->outer_live||m->outer->fixed_live||m->outer->thread!=SDL_ThreadID()||
    !m->outer->paris->exit_query_live||m->outer->paris->last_outer!=m->outer->outer||
    !marvel_product_context_state_read(m->app->boot->source_context_state,&s))return false;
 /* Original #20037 does not even read Fadestate when !_exiting. */
 if(!s.exiting)return !m->exit_written&&marvel_context_original_should_exit(false,0,out);
 if(!m->exit_written||s.context!=m->exit_context||s.ticket!=m->exit_ticket||s.worker||
    !m->exit_visit||!m->exit_popup||SDL_LockMutex(m->app->boot->fade_mutex))return false;
 /* Original source Fadestate1 = opaque; native FADER_FADED_OUT is its
    actual representation. No exit just because request or focus changed. */
 bool ok=marvel_context_original_should_exit(true,gContextFade.state,out);
 return !SDL_UnlockMutex(m->app->boot->fade_mutex)&&ok;
}
