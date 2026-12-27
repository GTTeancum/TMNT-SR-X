#include "marvel_product_postboot_loader.h"
#include "marvel_product_mission_character_receipt.h"
#include "marvel_product_stage_data_runtime.h"
#include "marvel_product_boot_shared_identity.h"
#include "marvel_stage01_source_preload_worker.h"
#include "scene.h"
#include <SDL_timer.h>
#include <math.h>
static bool root(const MarvelProductPostbootLoader*o)
{
 return o&&o->prepared&&o->source&&o->app&&o->app->constructor_complete&&o->app->boot_prepared&&!o->app->failed&&
    o->state&&o->state==o->app->boot->source_context_state&&o->state->boot==o->app->boot&&o->state->globals==o->app->globals&&
    o->source->owns_actual_root(o->source->ctx,o->app);
}
static bool live(const MarvelProductPostbootLoader*o)
{return root(o)&&o->app->handed_off&&o->app->postboot_bound&&o->app->contexts&&o->app->contexts->ops&&
 o->app->contexts->ops->actual_async==&o->ops&&o->app->boot->handed_off;}
static bool identity(void*u,uint64_t*out)
{MarvelProductPostbootLoader*o=u;return live(o)&&marvel_product_boot_next_identity(o->state,o->app->serial,out);}
static bool request(void*u,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket)
{
 MarvelProductPostbootLoader*o=u;
 return live(o)&&o->source_inflight&&o->main_thread==SDL_ThreadID()&&old&&
    marvel_product_context_state_postboot_request(o->state,old->actual_context,old->kind,target,ticket);
}
static bool read_state(void*u,MarvelNYNativeAsyncState*out)
{MarvelProductPostbootLoader*o=u;return live(o)&&marvel_product_context_state_postboot_read_async(o->state,out);}
static bool fader_begin(MarvelProductPostbootLoader*o)
{return live(o)&&o->app->boot->fade_mutex&&!SDL_LockMutex(o->app->boot->fade_mutex);}
static bool fade_out(void*u,float dt,const uint8_t rgba[4])
{
 MarvelProductPostbootLoader*o=u;if(!rgba||!isfinite(dt)||dt<0||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!fader_begin(o))return false;
 contextFadeOut(dt,rgba);return SDL_UnlockMutex(o->app->boot->fade_mutex)==0;
}
static bool clear_fade_out(void*u)
{
 MarvelProductPostbootLoader*o=u;if(!o->source_inflight||o->main_thread!=SDL_ThreadID()||!fader_begin(o))return false;
 gContextFade.requestFadeOut=false;return SDL_UnlockMutex(o->app->boot->fade_mutex)==0;
}
static bool read_fader(void*u,MarvelNYNativeAsyncFader*out)
{
 MarvelProductPostbootLoader*o=u;if(!out||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!fader_begin(o))return false;
 *out=(MarvelNYNativeAsyncFader){(unsigned)gContextFade.state,gContextFade.changed,gContextFade.requestFadeOut};
 return SDL_UnlockMutex(o->app->boot->fade_mutex)==0;
}
static bool tick_fader(void*u,float dt)
{
 MarvelProductPostbootLoader*o=u;if(!isfinite(dt)||dt<0||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!fader_begin(o))return false;
 contextFadeTick(dt);return SDL_UnlockMutex(o->app->boot->fade_mutex)==0;
}
static bool owns_worker(void*u,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket,uint64_t worker)
{
 MarvelProductPostbootLoader*o=u;
 return live(o)&&old&&old->kind==o->old.kind&&old->actual_context==o->old.actual_context&&target==o->target&&
    ticket&&ticket==o->ticket&&worker&&worker==o->worker&&o->native_thread&&o->native_thread==SDL_ThreadID()&&
    o->native_thread!=o->main_thread&&SDL_AtomicGet(&o->status)==1&&
    marvel_product_context_state_postboot_owns_loader(o->state,old->actual_context,old->kind,target,ticket,worker);
}
bool marvel_product_postboot_loader_owns_worker(const MarvelProductPostbootLoader*o,uint64_t ticket,uint64_t worker)
{return o&&owns_worker((void*)o,&o->old,o->target,ticket,worker);}
static int loader(void*u)
{
 MarvelProductPostbootLoader*o=u;o->native_thread=SDL_ThreadID();
 SDL_AtomicSet(&o->diagnostic_phase,1);
 if(!owns_worker(o,&o->old,o->target,o->ticket,o->worker)||!o->source->enter_actual_loader(o->source->ctx,o->worker,o->native_thread))goto failed;
 SDL_AtomicSet(&o->diagnostic_phase,2);
 unsigned state=0;
 do{
    if(!owns_worker(o,&o->old,o->target,o->ticket,o->worker)||!marvel_source_preload_read_loader_pool(o->app->globals->preload,&state))goto failed;
    if(state&4u)break;SDL_Delay(20);
 }while(true);
 SDL_AtomicSet(&o->diagnostic_phase,3);
 if(!o->source->suspend_actual_global_loading(o->source->ctx,true))goto failed;
 bool ok=false,renderer_started=false;
 SDL_AtomicSet(&o->diagnostic_phase,4);
 if(!o->source->begin_actual_renderer_loading(o->source->ctx))goto unsuspend;
 renderer_started=true;
 /* Exact source Renderer.Start covers retirement, construction and
    source Load/RegainFocus only, not later network tail. */
 SDL_AtomicSet(&o->diagnostic_phase,11);
 if(!o->source->kill_actual_current(o->source->ctx,&o->old)||!marvel_product_context_state_postboot_retire(o->state,o->old.actual_context))goto release;
 SDL_AtomicSet(&o->diagnostic_phase,20);
 if(!o->source->reload_actual_asset_packs_if_needed(o->source->ctx))goto release;
 SDL_AtomicSet(&o->diagnostic_phase,21);
 if(!o->source->clear_actual_received_sync(o->source->ctx))goto release;
 SDL_AtomicSet(&o->diagnostic_phase,22);
 MarvelProductContextSnapshot snapshot={0};
 if(o->registry_create_live)goto release;
 o->registry_create_live=true;
 bool created_ok=o->source->create_actual_registered(o->source->ctx,o->target,o->ticket,o->worker,&o->created);
 o->registry_create_live=false;
 if(!created_ok||
    !o->created.context||!o->created.actual_source_object||!o->created.actual_type.data||!o->created.actual_type.size||
    !marvel_product_context_state_read(o->state,&snapshot)||snapshot.context!=o->created.context||
    snapshot.ticket!=o->ticket||snapshot.worker!=o->worker||!snapshot.worker_alive||
    snapshot.postboot_kind!=o->target||snapshot.actual_source_object!=o->created.actual_source_object||
    snapshot.postboot_type.data!=o->created.actual_type.data||snapshot.postboot_type.size!=o->created.actual_type.size)goto release;
 SDL_AtomicSet(&o->diagnostic_phase,30);
 if(!marvel_ny_native_context_loader_entry(o->app->contexts,o->worker,o->ticket,o->target,o->created.context))goto release;
 SDL_AtomicSet(&o->diagnostic_phase,41);
 if(!o->source->finish_actual_load(o->source->ctx,o->target,o->ticket,o->created.context))goto release;
 ok=true;
release:
 if(renderer_started){
    if(ok)SDL_AtomicSet(&o->diagnostic_phase,42);
    if(!o->source->end_actual_renderer_loading(o->source->ctx))ok=false;
 }
 if(ok){
    SDL_AtomicSet(&o->diagnostic_phase,43);
    ok=o->source->finish_actual_load_tail(o->source->ctx,o->target,o->ticket,o->created.context);
 }
unsuspend:
 if(ok)SDL_AtomicSet(&o->diagnostic_phase,44);
 if(!o->source->suspend_actual_global_loading(o->source->ctx,false))ok=false;
 if(!ok||!marvel_product_context_state_postboot_worker_end(o->state,o->worker))goto failed;
 SDL_AtomicSet(&o->diagnostic_phase,100);SDL_AtomicSet(&o->status,2);return 0;
failed:
 SDL_AtomicSet(&o->status,3);return 1;
}
static bool pending_first_mission(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket)
{
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(o->thread||o->worker||SDL_AtomicGet((SDL_atomic_t*)&o->status))return false;
 const MarvelStage01NativeBootContextInfo*m=o->app->boot->registry.current;
 return !o->main_only&&c&&c->pending&&c->pending_is_frontend&&c->pending_ticket==ticket&&
    c->pending_target==MARVEL_NY_NATIVE_MISSION_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    c->current.actual_context==old&&c->pending_frontend.source_context==old&&c->pending_frontend.source_visit&&
    c->pending_frontend.target==MARVEL_NY_NATIVE_MISSION_SELECT&&
    m&&m->registered&&m->loaded&&!m->retired&&
    m->kind==MARVEL_BOOT_MAIN&&m->id==old&&m->ticket&&
    marvel_product_context_state_owns_first_mission_fade(o->state,old,m->ticket,ticket,m->actual_source_object);
}
bool marvel_product_postboot_loader_owns_first_mission_reset(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket,uint64_t visit)
{
 if(!live(o)||!o->before_load_live||!o->source_inflight||o->main_thread!=SDL_ThreadID()||
    !o->app->in_context_visit||!visit||o->last_visit!=visit||o->app->last_context!=visit||
    ticket!=o->before_load_ticket||!o->before_load_worker||!pending_first_mission(o,old,ticket))return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 return c->loader_worker==o->before_load_worker&&c->loader_ticket==ticket&&c->loader_target==MARVEL_NY_NATIVE_MISSION_SELECT&&
    c->loader_old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&c->loader_old.actual_context==old;
}
static bool retained_source_worker(const MarvelProductPostbootLoader*o)
{
 if(!o||!o->worker)return false;
 int status=SDL_AtomicGet((SDL_atomic_t*)&o->status);
 /* Original _loadingThread is still retained when stopped but
    TickCutsceneFinished=false. SDL handle may already have joined. */
 return (o->thread&&(status==1||status==2)&&!o->observed_stopped)||
    (!o->thread&&o->observed_stopped&&status==2);
}
bool marvel_product_postboot_loader_bind_character_receipt(MarvelProductPostbootLoader*o,const MarvelProductMissionCharacterReceipt*r)
{
 if(!live(o)||!r||o->character_receipt||!o->source_inflight||o->main_thread!=SDL_ThreadID()||o->thread||o->worker||
    r->binding==NULL||&r->binding->loader!=o||r->visit!=o->last_visit||o->app->last_dispatch!=r->visit||
    !r->preworker_object||r->reset_complete||!marvel_product_mission_character_receipt_owns(r))return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!c->pending||!c->pending_is_frontend||c->pending_ticket!=r->ticket||c->pending_target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    c->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||c->current.actual_context!=r->old_context||
    c->pending_frontend.source_visit!=r->visit)return false;
 o->character_receipt=r;return true;
}
static bool pending_character(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;const MarvelNYNativeContextOwner*c=o->app->contexts;
 return r&&r->prepared&&!r->failed&&!r->reset_complete&&r->preworker_object&&old==r->old_context&&ticket==r->ticket&&
    !o->main_only&&!o->thread&&!o->worker&&!SDL_AtomicGet((SDL_atomic_t*)&o->status)&&c&&c->pending&&c->pending_is_frontend&&
    c->pending_ticket==ticket&&c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    c->current.actual_context==old&&c->pending_frontend.source_context==old&&c->pending_frontend.source_visit==r->visit&&
    marvel_product_context_state_owns_mission_character_fade(o->state,old,r->old_ticket,ticket,r->preworker_object);
}
static bool worker_character(const MarvelProductPostbootLoader*o)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
 return r&&r->prepared&&!r->failed&&r->reset_complete&&!r->preworker_object&&o->old.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    o->target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->old.actual_context==r->old_context&&o->ticket==r->ticket&&o->worker==r->worker&&
    retained_source_worker(o)&&marvel_product_context_state_owns_mission_character_worker(o->state,r->old_context,r->ticket,r->worker);
}
static bool postload_character(const MarvelProductPostbootLoader*o,MarvelProductPostbootPlayerEarlyPhase phase)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!live(o)||!r||!r->prepared||r->failed||!r->reset_complete||r->preworker_object||o->thread||o->worker||o->ticket||
    o->observed_stopped||SDL_AtomicGet((SDL_atomic_t*)&o->status)||o->target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    o->character_completed_worker!=r->worker||o->character_completed_ticket!=r->ticket||!o->character_completed_context||
    o->created.context!=o->character_completed_context||o->created.context==r->old_context||!o->created.actual_source_object||
    !marvel_cooked_string_equals(o->created.actual_type,r->path)||!c||!c->live||c->failed||c->pending||c->loader_worker||c->loader_ticket||c->ticking||
    c->current.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||c->current.actual_context!=o->created.context||
    c->entered_ticket!=r->ticket||!c->ops||!c->ops->read_active)return false;
 MarvelProductContextSnapshot s={0};MarvelNYNativeCurrentContext actual={0};
 if(!marvel_product_context_state_read(o->state,&s)||!s.handed_off||!s.postboot_bound||s.exiting||s.worker||s.worker_alive||s.postboot_should_render_loading||
    s.postboot_kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||s.context!=o->created.context||s.ticket!=r->ticket||
    s.actual_source_object!=o->created.actual_source_object||s.postboot_type.data!=o->created.actual_type.data||s.postboot_type.size!=o->created.actual_type.size||
    !c->ops->read_active(c->ops->ctx,&actual)||actual.kind!=c->current.kind||actual.actual_context!=c->current.actual_context)return false;
 switch(phase){
 case MARVEL_POSTBOOT_PLAYER_DONE_LOADING:return s.loading_state==4&&s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:return s.loading_state==4&&!s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_FADED_IN:return s.loading_state==5&&!s.just_done&&!s.loading;
 default:return false;
 }
}
static bool postload_first_mission(const MarvelProductPostbootLoader*o,MarvelProductPostbootPlayerEarlyPhase phase)
{
 if(!live(o)||o->main_only||o->thread||o->worker||o->ticket||o->observed_stopped||SDL_AtomicGet((SDL_atomic_t*)&o->status)||
    !o->first_mission_old_context||!o->first_mission_completed_worker||!o->first_mission_completed_ticket||!o->first_mission_completed_context||
    o->first_mission_completed_context==o->first_mission_old_context||
    o->target!=MARVEL_NY_NATIVE_MISSION_SELECT||o->created.context!=o->first_mission_completed_context||
    !o->created.actual_source_object||!o->created.actual_type.data||!o->created.actual_type.size)return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!c||!c->live||c->failed||c->pending||c->loader_worker||c->loader_ticket||c->ticking||
    c->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||c->current.actual_context!=o->created.context||
    c->entered_ticket!=o->first_mission_completed_ticket||!c->ops||!c->ops->read_active)return false;
 MarvelProductContextSnapshot s={0};MarvelNYNativeCurrentContext actual={0};
 if(!marvel_product_context_state_read(o->state,&s)||!s.handed_off||!s.postboot_bound||s.exiting||
    s.worker||s.worker_alive||s.postboot_should_render_loading||s.postboot_kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
    s.context!=o->created.context||s.ticket!=o->first_mission_completed_ticket||s.actual_source_object!=o->created.actual_source_object||
    s.postboot_type.data!=o->created.actual_type.data||s.postboot_type.size!=o->created.actual_type.size||
    !c->ops->read_active(c->ops->ctx,&actual)||actual.kind!=c->current.kind||actual.actual_context!=c->current.actual_context)return false;
 /* Same new actual source ContextInfo, after each distinct source
    early-return state write; no old Main object/path is read. */
 switch(phase){
 case MARVEL_POSTBOOT_PLAYER_DONE_LOADING:return s.loading_state==4&&s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:return s.loading_state==4&&!s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_FADED_IN:return s.loading_state==5&&!s.just_done&&!s.loading;
 default:return false;
 }
}
static bool begin_loader(void*u,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket,uint64_t worker)
{
 MarvelProductPostbootLoader*o=u;
 if(!live(o)||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!old||!worker||!ticket||o->thread||o->worker||SDL_AtomicGet(&o->status))return false;
 /* Original #20091 Stage target invokes current StageData.Init before
    actual ResetReady, source thread creation, and Context object ctor. */
 if(target==MARVEL_NY_NATIVE_STAGE&&(!o->app->globals->stage_data_runtime||
    !marvel_product_stage_data_runtime_switch_init(o->app->globals->stage_data_runtime,o,old,target,ticket)))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(target==MARVEL_NY_NATIVE_PROLOGUE_STAGE){
    const MarvelStageDataObject*d=NULL;
    if(!o->source->read_actual_prologue_stage_data||!o->app->globals->stage_data_runtime||
       !o->source->read_actual_prologue_stage_data(o->source->ctx,old,ticket,&d)||
       !marvel_product_stage_data_runtime_prologue_switch_init(o->app->globals->stage_data_runtime,o,old,ticket,d))return false;
 }
#endif
 if(target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt&&!pending_character(o,old->actual_context,ticket))return false;
 if(o->before_load_live||o->before_load_ticket||o->before_load_worker)return false;
 o->before_load_ticket=ticket;o->before_load_worker=worker;o->before_load_live=true;
 bool before_ok=o->source->before_actual_load(o->source->ctx,old,target,ticket);
 o->before_load_live=false;o->before_load_ticket=o->before_load_worker=0;
 if(!before_ok)return false;
 if(target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt&&(!o->character_receipt->reset_complete||
    o->character_receipt->worker!=worker||o->character_receipt->preworker_object))return false;
 o->character_completed_worker=o->character_completed_ticket=o->character_completed_context=0;
 /* The previous completed new ContextInfo cannot authorize a later
    unrelated transition. Retire the process-only completion receipt. */
 o->first_mission_old_context=o->first_mission_completed_worker=o->first_mission_completed_ticket=o->first_mission_completed_context=0;
 o->old=*old;o->target=target;o->ticket=ticket;o->worker=worker;o->observed_stopped=false;
 o->created=(MarvelProductPostbootCreated){0};o->native_thread=0;
 if(!marvel_product_context_state_postboot_worker_begin(o->state,worker,ticket))return false;
 SDL_AtomicSet(&o->status,1);
 o->thread=SDL_CreateThread(loader,"LoadContext",o);return o->thread!=NULL;
}
static bool observe(void*u,uint64_t worker,uint64_t ticket,MarvelNYNativeAsyncObservation*out)
{
 MarvelProductPostbootLoader*o=u;
 if(!live(o)||!out||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!worker||worker!=o->worker||ticket!=o->ticket)return false;
 const int status=SDL_AtomicGet(&o->status);
 if(status==3)return false;
 if(status==1){*out=(MarvelNYNativeAsyncObservation){.worker=worker,.ticket=ticket,.alive=true};return true;}
 if(status!=2)return false;
 if(!o->observed_stopped){int rc=1;if(!o->thread)return false;SDL_WaitThread(o->thread,&rc);o->thread=NULL;if(rc)return false;o->observed_stopped=true;}
 bool finished=false;if(!o->source->read_actual_loading_finished(o->source->ctx,o->created.context,&finished))return false;
 *out=(MarvelNYNativeAsyncObservation){.worker=worker,.ticket=ticket,.stopped=true,.source_tick_cutscene_finished=finished};return true;
}
static bool done(void*u,uint64_t worker,uint64_t ticket,const MarvelNYNativeCurrentContext*current)
{
 MarvelProductPostbootLoader*o=u;
 if(!live(o)||!o->source_inflight||o->main_thread!=SDL_ThreadID()||!o->observed_stopped||o->thread||SDL_AtomicGet(&o->status)!=2||
    !current||current->kind!=o->target||current->actual_context!=o->created.context||worker!=o->worker||ticket!=o->ticket||
    !marvel_product_context_state_postboot_done(o->state,worker,ticket,current->actual_context)||o->done_loading_source)return false;
 o->done_loading_source=true;
 bool completed=o->source->finish_actual_done_loading(o->source->ctx,worker,ticket,current);
 o->done_loading_source=false;
 MarvelProductContextSnapshot final={0};
 if(!completed||!marvel_product_context_state_read(o->state,&final)||final.postboot_should_render_loading)return false;
 if(!o->main_only&&o->old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&o->target==MARVEL_NY_NATIVE_MISSION_SELECT){
    if(!o->old.actual_context||current->actual_context==o->old.actual_context||!final.handed_off||!final.postboot_bound||
       final.worker||final.worker_alive||!final.just_done||final.loading_state!=4||!final.loading||
       final.context!=current->actual_context||final.ticket!=ticket||final.postboot_kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
       final.actual_source_object!=o->created.actual_source_object||
       final.postboot_type.data!=o->created.actual_type.data||final.postboot_type.size!=o->created.actual_type.size)return false;
    o->first_mission_old_context=o->old.actual_context;o->first_mission_completed_worker=worker;
    o->first_mission_completed_ticket=ticket;o->first_mission_completed_context=current->actual_context;
 }
 if(o->target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt){
    const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
    if(!r->reset_complete||r->preworker_object||r->worker!=worker||r->ticket!=ticket||o->old.actual_context!=r->old_context||
       current->actual_context==r->old_context||!final.handed_off||!final.postboot_bound||final.worker||final.worker_alive||
       !final.just_done||final.loading_state!=4||!final.loading||final.context!=current->actual_context||final.ticket!=ticket||
       final.postboot_kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||final.actual_source_object!=o->created.actual_source_object||
       final.postboot_type.data!=o->created.actual_type.data||final.postboot_type.size!=o->created.actual_type.size||
       !marvel_cooked_string_equals(final.postboot_type,r->path))return false;
    o->character_completed_worker=worker;o->character_completed_ticket=ticket;o->character_completed_context=current->actual_context;
 }
 o->worker=0;o->ticket=0;o->native_thread=0;o->observed_stopped=false;
 SDL_AtomicSet(&o->status,0);return true;
}
bool marvel_product_postboot_loader_clear_render_loading(MarvelProductPostbootLoader*o,uint64_t worker,uint64_t ticket,const MarvelNYNativeCurrentContext*c)
{
 return live(o)&&o->source_inflight&&o->done_loading_source&&o->main_thread==SDL_ThreadID()&&
    SDL_AtomicGet(&o->status)==2&&o->observed_stopped&&!o->thread&&worker==o->worker&&ticket==o->ticket&&
    c&&c->kind==o->target&&c->actual_context==o->created.context&&
    marvel_product_context_state_postboot_clear_render_loading(o->state,c->actual_context,ticket);
}
static bool clear_done(void*u)
{MarvelProductPostbootLoader*o=u;return live(o)&&o->source_inflight&&marvel_product_context_state_postboot_clear_done(o->state);}
static bool faded(void*u)
{MarvelProductPostbootLoader*o=u;return live(o)&&o->source_inflight&&marvel_product_context_state_postboot_faded(o->state);}
bool marvel_product_postboot_loader_prepare_retained_main(MarvelProductPostbootLoader*o,MarvelStage01ProductApplicationOwner*a,MarvelProductContextState*s,const MarvelProductPostbootSourceOps*h)
{
 if(!o||o->prepared||!a||!a->boot_prepared||!s||!h||!h->ctx||!h->owns_actual_root||!h->owns_actual_fixed_visit||
    !h->tick_actual_debug_prefix||!h->tick_actual_loading_overlays||!h->tick_actual_popup_and_read_gates||!h->pause_actual_current||!h->tick_actual_dlc_tail||
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    h->read_actual_prologue_stage_data||
#endif
    h->before_actual_load||h->enter_actual_loader||h->suspend_actual_global_loading||h->begin_actual_renderer_loading||
    h->end_actual_renderer_loading||h->kill_actual_current||h->reload_actual_asset_packs_if_needed||h->clear_actual_received_sync||
    h->create_actual_registered||h->finish_actual_load||h->finish_actual_load_tail||h->read_actual_loading_finished||h->finish_actual_done_loading)return false;
 *o=(MarvelProductPostbootLoader){.source=h,.app=a,.state=s,.main_thread=SDL_ThreadID(),.prepared=true,.main_only=true};
 o->ops=(MarvelNYNativeAsyncOps){.ctx=o,.read_actual_state=read_state,.clear_actual_fade_out_request=clear_fade_out,
    .read_actual_fader=read_fader,.tick_actual_fader=tick_fader};
 return root(o);
}
bool marvel_product_postboot_loader_prepare(MarvelProductPostbootLoader*o,MarvelStage01ProductApplicationOwner*a,MarvelProductContextState*s,const MarvelProductPostbootSourceOps*h)
{
 if(!o||o->prepared||!a||!a->boot_prepared||!s||!h||!h->ctx||!h->owns_actual_root||!h->owns_actual_fixed_visit||
    !h->before_actual_load||!h->enter_actual_loader||!h->suspend_actual_global_loading||
    !h->begin_actual_renderer_loading||!h->end_actual_renderer_loading||!h->kill_actual_current||
    !h->reload_actual_asset_packs_if_needed||!h->clear_actual_received_sync||!h->create_actual_registered||!h->finish_actual_load||!h->finish_actual_load_tail||
    !h->read_actual_loading_finished||!h->finish_actual_done_loading||!h->tick_actual_debug_prefix||!h->tick_actual_loading_overlays||
    !h->tick_actual_popup_and_read_gates||!h->pause_actual_current||!h->tick_actual_dlc_tail)return false;
 *o=(MarvelProductPostbootLoader){.source=h,.app=a,.state=s,.main_thread=SDL_ThreadID(),.prepared=true};
 o->ops=(MarvelNYNativeAsyncOps){.ctx=o,.allocate_actual_identity=identity,.queue_actual_request=request,.read_actual_state=read_state,
    .request_actual_fade_out=fade_out,.clear_actual_fade_out_request=clear_fade_out,.read_actual_fader=read_fader,.tick_actual_fader=tick_fader,
    .begin_actual_loader=begin_loader,.owns_actual_loader=owns_worker,.observe_actual_loader=observe,.finish_actual_loader=done,
    .clear_actual_done=clear_done,.source_faded_in=faded};return root(o);
}
bool marvel_product_postboot_context_tick(void*u,MarvelNYNativeContextOwner*c,uint64_t visit,float dt)
{
 MarvelProductPostbootLoader*o=u;
 if(!live(o)||!o->app->in_context_visit||c!=o->app->contexts||o->source_inflight||o->main_thread!=SDL_ThreadID()||
    !visit||visit<=o->last_visit||!isfinite(dt)||dt<0||!o->source->owns_actual_fixed_visit(o->source->ctx,visit,dt))return false;
 o->source_inflight=true;o->last_visit=visit;bool ok=false;
 o->worker_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 o->pending_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 o->accepted_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 o->character_accepted=o->character_pending=o->character_worker=o->character_postload=(MarvelProductPostbootWorkerPlayerObservation){0};
 MarvelNYNativeAsyncState state={0};MarvelNYNativeAsyncTickResult result={0};
 o->debug_gate_live=true;
 bool debug_ok=o->source->tick_actual_debug_prefix(o->source->ctx,dt);
 o->debug_gate_live=false;
 if(!debug_ok||!read_state(o,&state))goto end;
 if(!state.just_done){
    o->loading_gate_live=true;
    bool loading_ok=o->source->tick_actual_loading_overlays(o->source->ctx,dt);
    o->loading_gate_live=false;
    if(!loading_ok)goto end;
 }
 if(!marvel_ny_native_context_async_tick(c,dt,&result))goto end;
 if(result.source_return_early){
    /* Original #20065 returns before Popup/current/DLC at DoneLoading,
       justDoneLoading clear, and state4->5. Outer Game.Tick still reaches
       PlayerManager.Tick. Preserve each actual early-return occurrence. */
    MarvelProductPostbootPlayerEarlyPhase phase=0;
    if(result.load_done&&state.loading_state==0&&state.worker&&state.worker==o->first_mission_completed_worker&&
       state.ticket==o->first_mission_completed_ticket)phase=MARVEL_POSTBOOT_PLAYER_DONE_LOADING;
    else if(!result.load_done&&!state.worker&&!state.ticket&&state.loading_state==4){
       phase=state.just_done?MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:MARVEL_POSTBOOT_PLAYER_FADED_IN;
    }
    if(phase&&o->app->last_dispatch<visit&&postload_first_mission(o,phase)){
       o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
          .visit=visit,.old_context=o->first_mission_old_context,.ticket=o->first_mission_completed_ticket,.dt=dt,
          .postload=phase,.current_context=o->first_mission_completed_context,.completed_worker=o->first_mission_completed_worker};
    }
    phase=0;
    if(result.load_done&&state.loading_state==0&&state.worker&&state.worker==o->character_completed_worker&&
       state.ticket==o->character_completed_ticket)phase=MARVEL_POSTBOOT_PLAYER_DONE_LOADING;
    else if(!result.load_done&&!state.worker&&!state.ticket&&state.loading_state==4)
       phase=state.just_done?MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:MARVEL_POSTBOOT_PLAYER_FADED_IN;
    if(phase&&o->app->last_dispatch<visit&&postload_character(o,phase)){
       o->character_postload=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=o->character_receipt->old_context,
          .ticket=o->character_completed_ticket,.dt=dt,.postload=phase,.current_context=o->character_completed_context,.completed_worker=o->character_completed_worker};
    }
    ok=true;goto end;
 }
 MarvelBootContextTickGates g={0};
 o->popup_gate_live=true;
 bool gates_ok=o->source->tick_actual_popup_and_read_gates(o->source->ctx,dt,&g);
 o->popup_gate_live=false;
 if(!gates_ok||g.editor||g.network_connected||!read_state(o,&state))goto end;
 bool tick=!result.suppress_current&&!state.worker&&
    (!g.popup_visible||g.popup_tick_base)&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&
    /* Same original #20065 state gate as the preboot ContextManager:
       the source branch passes nonzero state, not pending state 0. */
    !g.debug_multiplayer_paused&&!g.freeze_context&&state.loading_state!=0&&!state.should_render_loading;
 if(tick){
    if(!marvel_stage01_product_application_dispatch_current(o->app,visit,dt))goto end;
    if(!g.game_active&&g.have_local_host){
       o->pause_gate_live=true;
       bool pause_ok=o->source->pause_actual_current(o->source->ctx);
       o->pause_gate_live=false;
       if(!pause_ok)goto end;
    }
 }
 o->dlc_gate_live=true;ok=o->source->tick_actual_dlc_tail(o->source->ctx,dt);o->dlc_gate_live=false;
 /* Original #20065 worker presence suppresses CurrentContext.Tick.
    Record only this actually completed first Mission source occurrence.
    Worker may concurrently retire/register the actual ContextInfo. */
 if(ok&&!o->main_only&&!tick&&result.suppress_current&&state.worker&&state.ticket&&
    state.loading_state==0&&state.should_render_loading&&!state.just_done&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context&&
    o->target==MARVEL_NY_NATIVE_MISSION_SELECT&&o->old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    o->worker==state.worker&&o->ticket==state.ticket&&retained_source_worker(o)&&
    marvel_product_context_state_owns_first_mission_worker(o->state,o->old.actual_context,o->ticket,o->worker)){
    o->worker_player_observation=(MarvelProductPostbootWorkerPlayerObservation){visit,o->old.actual_context,o->ticket,o->worker,dt,result.worker_started};
 }
 /* Pending source loadingState0 suppresses CurrentContext.Tick before
    a worker exists; original Game.Tick still reaches PlayerManager.Tick. */
 if(ok&&!tick&&!result.source_return_early&&!result.worker_started&&!state.worker&&state.ticket&&
    state.loading_state==0&&!state.should_render_loading&&!state.just_done&&!state.worker_alive&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context&&
    !c->loader_worker&&c->pending_frontend.source_visit<visit&&pending_first_mission(o,c->current.actual_context,state.ticket)){
    o->pending_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
      .visit=visit,.old_context=c->current.actual_context,.ticket=state.ticket,.dt=dt,.pending_fade=true};
 }
 /* #20065 the actual Main.Tick or preceding Popup.Tick can queue a new
    string SwitchToContext during this fixed visit. The state captured
    BEFORE dispatch may still be 5; independently re-read actual state
    after the successful DLC tail. No worker or loading receipt is
    fabricated from the earlier snapshot. */
 if(ok&&!o->main_only&&!result.source_return_early&&!result.worker_started&&!c->loader_worker&&
    c->pending&&c->pending_is_frontend&&c->pending_frontend.source_visit==visit&&
    c->pending_target==MARVEL_NY_NATIVE_MISSION_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context){
    MarvelNYNativeAsyncState after={0};
    if(!read_state(o,&after)){ok=false;goto end;}
    if(!after.worker&&!after.worker_alive&&!after.just_done&&!after.should_render_loading&&after.loading_state==0&&
       after.ticket&&c->pending_ticket==after.ticket&&pending_first_mission(o,c->current.actual_context,after.ticket)&&
       (tick?o->app->last_dispatch==visit:o->app->last_dispatch<visit)){
       o->accepted_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
         .visit=visit,.old_context=c->current.actual_context,.ticket=after.ticket,.dt=dt,
         .accepted_fixed=true,.current_dispatched=tick};
    }
 }
 /* R106 distinct actual CharacterSelect transition: observations only
    after genuine original current/DLC completion or suppress branch. */
 if(ok&&o->character_receipt&&!g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context){
    const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
    if(!tick&&result.suppress_current&&state.worker&&state.ticket&&state.loading_state==0&&state.should_render_loading&&!state.just_done&&
       worker_character(o)&&state.worker==r->worker&&state.ticket==r->ticket){
       o->character_worker=(MarvelProductPostbootWorkerPlayerObservation){visit,r->old_context,r->ticket,r->worker,dt,result.worker_started};
    }
    if(!tick&&!result.worker_started&&!result.source_return_early&&!state.worker&&state.ticket==r->ticket&&state.loading_state==0&&
       !state.should_render_loading&&!state.just_done&&!state.worker_alive&&!c->loader_worker&&r->visit<visit&&pending_character(o,r->old_context,r->ticket)){
       o->character_pending=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=r->old_context,.ticket=r->ticket,.dt=dt,.pending_fade=true};
    }
    if(tick&&r->visit==visit&&o->app->last_dispatch==visit&&!c->loader_worker&&pending_character(o,r->old_context,r->ticket)){
       MarvelNYNativeAsyncState after={0};
       if(!read_state(o,&after)){ok=false;goto end;}
       if(after.loading_state==0&&after.ticket==r->ticket&&!after.worker&&!after.worker_alive&&!after.just_done&&!after.should_render_loading)
          o->character_accepted=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=r->old_context,.ticket=r->ticket,.dt=dt,.accepted_fixed=true,.current_dispatched=true};
    }
 }
end:o->source_inflight=false;return ok;
}

bool marvel_product_postboot_loader_read_worker_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->main_only||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||!retained_source_worker(o))return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->worker_player_observation;
 if(v->visit!=visit||v->dt!=dt||v->worker!=o->worker||v->ticket!=o->ticket||
    !marvel_product_context_state_owns_first_mission_worker(o->state,v->old_context,v->ticket,v->worker))return false;
 int status=SDL_AtomicGet((SDL_atomic_t*)&o->status);if(status!=1&&status!=2)return false;
 *out=*v;return true;
}

bool marvel_product_postboot_loader_read_pending_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||o->app->contexts->loader_worker)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->pending_player_observation;
 if(v->visit!=visit||v->dt!=dt||!v->pending_fade||v->worker||v->started||
    !pending_first_mission(o,v->old_context,v->ticket))return false;
 *out=*v;return true;
}

bool marvel_product_postboot_loader_read_accepted_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->main_only||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->contexts->loader_worker)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->accepted_player_observation;
 if(v->visit!=visit||v->dt!=dt||!v->accepted_fixed||v->pending_fade||v->started||v->worker||
    o->app->contexts->pending_frontend.source_visit!=visit||
    (v->current_dispatched?o->app->last_dispatch!=visit:o->app->last_dispatch>=visit)||
    !pending_first_mission(o,v->old_context,v->ticket))return false;
 *out=*v;return true;
}

bool marvel_product_postboot_loader_read_postload_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->postload_player_observation;
 if(v->visit!=visit||v->dt!=dt||v->worker||v->started||v->pending_fade||v->accepted_fixed||v->current_dispatched||
    v->old_context!=o->first_mission_old_context||v->ticket!=o->first_mission_completed_ticket||
    v->current_context!=o->first_mission_completed_context||v->completed_worker!=o->first_mission_completed_worker||
    !postload_first_mission(o,v->postload))return false;
 *out=*v;return true;
}

static bool character_read(const MarvelProductPostbootLoader*o,uint64_t v,float dt,const MarvelProductPostbootWorkerPlayerObservation*obs)
{return live(o)&&o->character_receipt&&!o->source_inflight&&!o->app->in_context_visit&&o->main_thread==SDL_ThreadID()&&v&&
    o->last_visit==v&&o->app->last_context==v&&obs->visit==v&&obs->dt==dt&&
    obs->old_context==o->character_receipt->old_context&&obs->ticket==o->character_receipt->ticket;}
bool marvel_product_postboot_loader_read_character_accepted(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_accepted)||o->app->last_dispatch!=v||!o->character_accepted.accepted_fixed||
    !o->character_accepted.current_dispatched||!pending_character(o,o->character_accepted.old_context,o->character_accepted.ticket))return false;
 *out=o->character_accepted;return true;
}
bool marvel_product_postboot_loader_read_character_pending(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_pending)||o->app->last_dispatch>=v||!o->character_pending.pending_fade||
    !pending_character(o,o->character_pending.old_context,o->character_pending.ticket))return false;
 *out=o->character_pending;return true;
}
bool marvel_product_postboot_loader_read_character_worker(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_worker)||o->app->last_dispatch>=v||
    o->character_worker.worker!=o->worker||!worker_character(o))return false;
 *out=o->character_worker;return true;
}
bool marvel_product_postboot_loader_read_character_postload(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_postload)||o->app->last_dispatch>=v||
    o->character_postload.current_context!=o->character_completed_context||o->character_postload.completed_worker!=o->character_completed_worker||
    !postload_character(o,o->character_postload.postload))return false;
 *out=o->character_postload;return true;
}
