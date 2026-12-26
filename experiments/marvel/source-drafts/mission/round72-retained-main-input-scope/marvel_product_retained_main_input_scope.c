#include "marvel_product_retained_main_input_scope.h"
#include "marvel_retained_main_input_phase_guard.h"
#include <math.h>
#include <string.h>
bool marvel_product_retained_main_input_read_current(
 const MarvelProductPostbootRootBinding*b,const MarvelProductNativeOuterFrame*f,
 const MarvelProductMainBootOwner*m,MarvelProductPostbootRegistrySnapshot*out)
{
 if(!b||!f||!m||!out||!b->prepared||!b->bound||b->failed||!b->main_only||
    !b->app||b->main!=m||!b->source||!b->source->owns_actual_application||
    !b->source->owns_actual_application(b->source->ctx,b->app))return false;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 const MarvelStage01NativeBootRuntime*r=a->boot;
 const MarvelProductPostbootRegistry*p=&b->registry;
 const MarvelProductPostbootLoader*l=&b->loader;
 if(!a->prepared||!a->constructor_complete||!a->boot_prepared||a->failed||
    !a->source||a->source->postboot_ctx!=b||!a->main_only||!a->postboot_bound||!a->handed_off||
    !a->globals||!a->globals->data||!r||!r->prepared||!r->handed_off||
    !f->prepared||f->app!=a||!f->outer_live||f->thread!=SDL_ThreadID()||
    !f->paris||f->paris->last_outer!=f->outer||
    !marvel_product_native_outer_owns_frame((void*)f,f->outer,f->elapsed)||
    !p->prepared||!p->main_only||p->app!=a||p->loader!=l||p->state!=r->source_context_state||
    p->main_retired||p->count||p->current||p->inflight||SDL_AtomicGet((SDL_atomic_t*)&p->failed)||
    !l->prepared||!l->main_only||l->app!=a||l->main_thread!=SDL_ThreadID()||
    l->state!=r->source_context_state||l->worker||l->thread||l->ticket||
    SDL_AtomicGet((SDL_atomic_t*)&l->status)||!a->contexts||!a->contexts->live||!a->contexts->main_only||
    !a->contexts->ops||a->contexts->ops->ctx!=b||a->contexts->ops->actual_async!=&l->ops||
    a->contexts->loader_worker||a->contexts->pending||
    a->contexts->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||a->contexts->current.actual_context!=m->context||
    !m->registry||m->registry!=&r->registry||m->globals!=a->globals||!m->flow||
    m->flow!=a->source->actual_main_flow||m->flow->contexts!=a->contexts||
    !m->flow->boot_main_handed_off||m->flow->boot_main_owner!=m||!m->faded||
    !marvel_product_main_boot_ready((void*)m,m->context,m))return false;
 const MarvelStage01NativeBootContextInfo*c=m->registry->current;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!c||c!=m->registry->records+MARVEL_BOOT_MAIN||!c->registered||!c->loaded||
    c->retired||c->base_uninit||c->actual_source_object!=m||!c->id||!c->ticket||
    c->id!=m->context||c->ticket!=m->ticket||r->manager.current!=c->id||
    r->manager.current_kind!=MARVEL_BOOT_MAIN||r->manager.worker||r->manager.request_pending||
    !marvel_product_postboot_registry_read(p,&s)||!s.loaded||s.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    !s.source.handed_off||!s.source.postboot_bound||s.source.kind!=MARVEL_BOOT_MAIN||
    s.source.postboot_kind!=MARVEL_NY_NATIVE_MAIN_MENU||s.source.generation!=a->generation||
    s.source.context!=c->id||s.source.ticket!=c->ticket||s.source.actual_source_object!=m||
    s.source.worker||s.source.worker_alive||s.source.just_done||s.source.loading||
    s.source.loading_state!=5||!s.source.postboot_type.data||!s.source.postboot_type.size||
    s.source.postboot_type.size!=c->type.size||
    memcmp(s.source.postboot_type.data,c->type.data,c->type.size))return false;
 /* Do not infer or alter the source exiting flag. An actual Popup refusal
  * can request FadeOut while the same original Main and PlayerManager
  * still receive their reached fixed source methods. A future new raw
  * join admission must independently require !s.source.exiting. */
 *out=s;return true;
}
static bool phase(const MarvelProductPostbootRootBinding*b,const MarvelProductNativeOuterFrame*f,
 const MarvelProductMainBootOwner*m,MarvelRetainedMainInputPhase k,uint64_t visit,float dt){
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!visit||!isfinite(dt)||dt!=0.01666666753590107f||
    !marvel_product_retained_main_input_read_current(b,f,m,&s))return false;
 const MarvelStage01NativeBootRegistry*r=m->registry;
 const MarvelProductPostbootLoader*l=&b->loader;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 if(f->fixed!=visit||f->fixed_dt!=dt||f->paris->next_fixed!=visit||
    !marvel_retained_main_input_phase_guard(k,visit,l->last_visit,a->last_context,a->last_dispatch,
       f->fixed_live,a->in_context_visit,l->source_inflight,l->popup_gate_live,
       r->postboot_main_tick_ctx!=NULL))return false;
 if(k==MARVEL_RETAINED_MAIN_INPUT_PLAYER)
   return marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_PLAYER_TICK,f->outer,visit,dt)&&
      !r->owns_actual_postboot_main_tick;
 if(!marvel_product_native_outer_owns_fixed((void*)f,visit,dt)||
    !marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_CONTEXT_TICK,f->outer,visit,dt))return false;
 if(k==MARVEL_RETAINED_MAIN_INPUT_POPUP)return !r->owns_actual_postboot_main_tick;
 return r->postboot_main_tick_ctx==b&&r->postboot_main_tick_id==m->context&&
    r->postboot_main_tick_visit==visit&&r->postboot_main_tick_dt==dt&&
    marvel_stage01_native_boot_registry_owns_tick((void*)r,m->context,visit,dt);
}
bool marvel_product_retained_main_input_owns_context_tick(
 const MarvelProductPostbootRootBinding*b,const MarvelProductNativeOuterFrame*f,
 const MarvelProductMainBootOwner*m,uint64_t visit,float dt)
{return phase(b,f,m,MARVEL_RETAINED_MAIN_INPUT_CONTEXT,visit,dt);}
bool marvel_product_retained_main_input_owns_popup_tick(
 const MarvelProductPostbootRootBinding*b,const MarvelProductNativeOuterFrame*f,
 const MarvelProductMainBootOwner*m,uint64_t visit,float dt)
{return phase(b,f,m,MARVEL_RETAINED_MAIN_INPUT_POPUP,visit,dt);}
bool marvel_product_retained_main_input_owns_player_tick(
 const MarvelProductPostbootRootBinding*b,const MarvelProductNativeOuterFrame*f,
 const MarvelProductMainBootOwner*m,uint64_t outer,uint64_t visit,float dt)
{return f&&outer==f->outer&&phase(b,f,m,MARVEL_RETAINED_MAIN_INPUT_PLAYER,visit,dt);}
