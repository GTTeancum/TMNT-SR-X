#include "marvel_product_native_boot_router.h"
#include <math.h>
#include <string.h>
static bool root(const MarvelProductNativeBootRouter*r)
{
    if(!r||!r->prepared||!r->app||!r->app->prepared||!r->app->constructor_complete||r->app->failed||
       !r->app->globals||!r->app->source||!r->app->source->actual_global_provider||!r->app->boot||!r->source||
       !r->source->owns_application(r->source->ctx,r->app))return false;
    const MarvelProductGlobalProvider*p=r->app->source->actual_global_provider;
    return p->globals==r->app->globals&&p->render==r->render&&p->local==r->local&&
       r->app->source->actual_boot_workers==r->workers&&r->app->source->actual_message_system==r->messages&&
       r->disc->globals==r->app->globals&&r->disc->boot==r->app->boot&&
       r->disc->frontend==r->app->globals->frontend&&r->app->source->actual_product_audio==p->audio;
}
static bool live(const MarvelProductNativeBootRouter*r)
{return root(r)&&r->app->boot_prepared&&r->app->boot->prepared&&!r->app->handed_off&&
 r->outer->prepared&&r->outer->app==r->app&&r->outer->render==r->render&&r->outer->workers==r->workers&&
 r->render->prepared&&!r->render->failed&&r->render->globals==r->app->globals&&r->render->boot==r->app->boot&&
 r->workers->prepared&&!r->workers->failed&&r->workers->globals==r->app->globals&&
 r->local->prepared&&!r->local->failed&&r->local->network==r->network&&r->messages->boot==r->app->boot&&
 r->audio->prepared&&!r->audio->failed&&r->audio->app==r->app&&r->audio->provider==r->app->source->actual_global_provider&&
 r->audio->messages==r->messages&&r->main->prepared&&!r->main->failed&&r->main->globals==r->app->globals&&
 r->main->flow==r->app->source->actual_main_flow;}
static bool fixed(const MarvelProductNativeBootRouter*r,float dt)
{return live(r)&&marvel_product_native_outer_owns_fixed((void*)r->outer,r->outer->fixed,dt);}
static bool actual_worker(const MarvelProductNativeBootRouter*r)
{
    if(!live(r)||!r->worker_entered||r->worker_thread!=SDL_ThreadID()||!r->current_worker||
       !r->worker_source_culture||strcmp(r->worker_source_culture,"en-US")||!r->worker_affinity_skipped)return false;
    MarvelStage01NativeBootLoadWorker*w=&r->app->boot->worker;
    return marvel_stage01_native_boot_load_on_worker(w,r->current_worker,&w->request);
}
static bool current(const MarvelProductNativeBootRouter*r,uint64_t id)
{
    if(!live(r)||!id)return false;
    const MarvelStage01NativeBootContextInfo*c=r->app->boot->registry.current;
    return c&&c->id==id&&c->actual_source_object&&(actual_worker(r)||fixed(r,r->outer->fixed_dt));
}
static bool fade(void*u,float dt)
{
    MarvelProductNativeBootRouter*r=u;MarvelBootContextRequest q={0};bool switching=false;
    if(!live(r)||!marvel_boot_context_manager_owns_music_visit(&r->app->boot->manager,dt,&q,&switching))return false;
    /* Actual source Paris.StartInit queues initial Logo outside any outer
       fixed Tick; later switches are source actual ContextManager.Tick. */
    if(q.initial){
        if(!switching||!r->app->boot->global.queue_in_flight||r->app->boot->queued||
           r->outer->fixed_live||r->outer->thread!=SDL_ThreadID())return false;
    }else if(!fixed(r,r->outer->fixed_dt))return false;
    return marvel_original_product_audio_app_root_fade_music(r->audio,dt);
}
#define FIXED_WRAP(name,member) static bool name(void*u,float dt){MarvelProductNativeBootRouter*r=u;return fixed(r,dt)&&r->source->member(r->source->ctx,dt);}
FIXED_WRAP(debug,tick_debug_prefix)
FIXED_WRAP(overlays,tick_loading_overlays)
FIXED_WRAP(dlc,tick_dlc)
#undef FIXED_WRAP
static bool gates(void*u,float dt,MarvelBootContextTickGates*g){MarvelProductNativeBootRouter*r=u;return g&&fixed(r,dt)&&r->source->tick_popup_gates(r->source->ctx,dt,g);}
static bool pause_(void*u){MarvelProductNativeBootRouter*r=u;return fixed(r,r->outer->fixed_dt)&&r->source->pause_context(r->source->ctx);}
static bool frame(void*u,uint64_t v,float dt){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_native_outer_owns_fixed(r->outer,v,dt);}
static bool loading(void*u,bool visible){MarvelProductNativeBootRouter*r=u;return fixed(r,r->outer->fixed_dt)&&r->source->loading_animation_visible(r->source->ctx,visible);}
static bool done14(void*u){MarvelProductNativeBootRouter*r=u;return fixed(r,r->outer->fixed_dt)&&marvel_original_product_messages_boot_done14(r->messages);}
static bool cutscene_done(void*u,uint64_t id,bool*out){MarvelProductNativeBootRouter*r=u;return out&&current(r,id)&&r->source->tick_cutscene_finished(r->source->ctx,id,out);}
static bool channel(void*u,unsigned v){MarvelProductNativeBootRouter*r=u;return actual_worker(r)&&marvel_product_local_network_set_channel(r->network,v);}
static bool before_load(void*u,const MarvelBootContextRequest*q)
{
    MarvelProductNativeBootRouter*r=u;
    return q&&fixed(r,r->outer->fixed_dt)&&r->source->before_actual_load(r->source->ctx,q);
}
static bool worker_enter(void*u,uint64_t id)
{
    MarvelProductNativeBootRouter*r=u;
    if(!live(r)||r->worker_entered||r->worker_suspended||!id||id<=r->current_worker||r->workers->cpu_count!=1||
       r->outer->thread==SDL_ThreadID())return false;
    MarvelStage01NativeBootLoadWorker*w=&r->app->boot->worker;
    if(!marvel_stage01_native_boot_load_on_worker(w,id,&w->request))return false;
    /* Original LoadContext sets current thread culture en-US, then
       Threading.SetThreadType(2). On actual single native CPU the source
       affinity method returns immediately; retain exact source culture
       identity on this actual loader thread, not a fake worker. */
    r->current_worker=id;r->worker_thread=SDL_ThreadID();r->worker_source_culture="en-US";
    r->worker_affinity_skipped=true;r->worker_entered=true;++r->worker_enters;return true;
}
static bool suspend(void*u,bool v)
{
    MarvelProductNativeBootRouter*r=u;
    if(!actual_worker(r)||r->worker_suspended==v||
       !marvel_product_native_outer_loader_suspend(r->outer,v))return false;
    r->worker_suspended=v;
    if(v)++r->worker_suspends;
    else{++r->worker_resumes;r->worker_entered=false;r->worker_thread=0;r->worker_source_culture=NULL;}
    return true;
}
static bool reload(void*u)
{
    MarvelProductNativeBootRouter*r=u;if(!actual_worker(r)||!r->worker_suspended||!r->local->asset_packs_created||!r->local->packs_checked)return false;
    /* Original source ShouldReload gate. Genuine absent/disabled pack
       owner yields no reload; nonempty source request requires own handler. */
    return !r->local->pack_should_reload||(r->source->reload_actual_asset_packs(r->source->ctx)&&!r->local->pack_should_reload);
}
static bool sync_(void*u,bool v){MarvelProductNativeBootRouter*r=u;return !v&&actual_worker(r)&&r->worker_suspended&&r->source->set_received_game_sync(r->source->ctx,v);}
static bool content(void*u,const MarvelBootContextRequest*q){MarvelProductNativeBootRouter*r=u;return q&&actual_worker(r)&&r->worker_suspended&&marvel_product_frontend_disc_create_context(r->disc,q);}
static bool logo_content(void*u,MarvelStage01NativeLogoContent*c,uint64_t id)
{
    MarvelProductNativeBootRouter*r=u;
    const MarvelStage01NativeBootContextInfo*v=r&&r->app?r->app->boot->registry.current:NULL;
    return actual_worker(r)&&r->worker_suspended&&current(r,id)&&v&&v->kind==MARVEL_BOOT_LOGO&&!v->loaded&&
      c==&r->app->boot->logo_content&&r->source->prepare_actual_logo_content(r->source->ctx,c,id);
}
static bool video_source_prepare(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id)
{
    MarvelProductNativeBootRouter*r=u;const MarvelStage01NativeBootContextInfo*v=r&&r->app?r->app->boot->registry.current:NULL;
    return actual_worker(r)&&r->worker_suspended&&current(r,id)&&v&&v->kind==MARVEL_BOOT_VIDEO&&!v->loaded&&
      v->base_init==1&&!v->base_reset&&c==&r->app->boot->video_proof&&r->source->prepare_actual_video_source(r->source->ctx,c,id);
}
static bool video_source_owns(void*u,const MarvelStage01OriginalVideoSourceLease*c,uint64_t id)
{
    MarvelProductNativeBootRouter*r=u;
    const MarvelStage01NativeBootContextInfo*v=r&&r->app?r->app->boot->registry.current:NULL;
    return live(r)&&v&&v->kind==MARVEL_BOOT_VIDEO&&v->id==id&&c==&r->app->boot->video_proof.source&&
      r->source->owns_actual_video_source(r->source->ctx,c,id);
}
static bool video_source_retire(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id,uint64_t frame)
{
    MarvelProductNativeBootRouter*r=u;
    const MarvelStage01NativeBootContextInfo*v=r&&r->app?r->app->boot->registry.current:NULL;
    return actual_worker(r)&&r->worker_suspended&&v&&v->kind==MARVEL_BOOT_VIDEO&&v->id==id&&v->base_uninit==1&&
       c==&r->app->boot->video_proof&&frame&&r->source->retire_actual_video_source(r->source->ctx,c,id,frame);
}
SDL_atomic_t marvel_router_finish_diagnostic;
static bool load_finish(void*u,uint64_t id,const MarvelBootContextRequest*q)
{
    MarvelProductNativeBootRouter*r=u;MarvelProductContentContext c={0};
    SDL_AtomicSet(&marvel_router_finish_diagnostic,1);
    if(!q||!actual_worker(r)||!r->worker_suspended||!current(r,id)||!r->app->boot->registry.current->loaded)return false;
    SDL_AtomicSet(&marvel_router_finish_diagnostic,2);
    if(!marvel_product_frontend_disc_read_context(r->disc,&c)||c.global||c.context!=id)return false;
    SDL_AtomicSet(&marvel_router_finish_diagnostic,3);
    if(!r->source->finish_source_load(r->source->ctx,id,q))return false;
    ++r->load_finishes;SDL_AtomicSet(&marvel_router_finish_diagnostic,100);return true;
}
static bool shader(void*u,uint64_t id,bool v){MarvelProductNativeBootRouter*r=u;return current(r,id)&&r->source->display_shader(r->source->ctx,id,v);}
static bool sampler(void*u,uint64_t id,bool v){MarvelProductNativeBootRouter*r=u;return current(r,id)&&r->source->video_sampler(r->source->ctx,id,v);}
static bool save(void*u,bool*out){MarvelProductNativeBootRouter*r=u;return out&&live(r)&&r->source->save_loading(r->source->ctx,out);}
static bool video_mix(void*u,bool*n,float*m,float*v,float*a){MarvelProductNativeBootRouter*r=u;return n&&m&&v&&a&&live(r)&&marvel_original_product_audio_app_root_video_mix(r->audio,n,m,v,a);}
static bool input(void*u,unsigned i,const TmnxOriginalPadSample*p,unsigned*t,bool*j){MarvelProductNativeBootRouter*r=u;return p&&t&&j&&fixed(r,r->outer->fixed_dt)&&r->source->read_original_button_type(r->source->ctx,i,p,t,j);}
static bool tex_update(void*u,uint64_t id){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_owns_texture_update(&r->render->renderer,id);}
static bool tex_retire(void*u,uint64_t id){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_owns_texture_retired(&r->render->renderer,id);}
static bool logo_geom(void*u,uint64_t id,MarvelStage01NativeLogoGeometry*g){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_logo_geometry(&r->render->renderer,id,g);}
static bool video_geom(void*u,uint64_t id,float*w,float*h){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_video_geometry(&r->render->renderer,id,w,h);}
static bool clear(void*u,uint64_t id,const uint8_t rgba[4]){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_clear(&r->render->renderer,id,rgba);}
static bool completed(void*u,uint64_t*out){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_read_completed_frame(&r->render->renderer,out);}
static bool logo_retired(void*u,const MarvelStage01NativeLogoContent*c,uint64_t v){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_boot_renderer_owns_logo_retired(&r->render->renderer,c,v);}
static bool retired(void*u,MarvelSourceBootKind kind,uint64_t id,const void*body)
{
    MarvelProductNativeBootRouter*r=u;uint64_t v=0;
    const MarvelStage01NativeBootContextInfo*c=r&&r->app&&r->app->boot?r->app->boot->registry.current:NULL;
    if(!actual_worker(r)||!r->worker_suspended||!c||c->id!=id||c->kind!=kind||c->actual_source_object!=body||
       !completed(r,&v)||!marvel_product_frontend_disc_retire_context(r->disc,id,v))return false;
    ++r->context_retires;return true;
}
static bool allocate_main(void*u,const void**out){MarvelProductNativeBootRouter*r=u;return actual_worker(r)&&r->worker_suspended&&marvel_product_main_boot_allocate(r->main,out);}
static bool enter_main(void*u,uint64_t id,uint64_t ticket,MarvelCookedBytes key,const void*body,MarvelStage01NativeBootRegistry*reg)
{MarvelProductNativeBootRouter*r=u;return actual_worker(r)&&r->worker_suspended&&reg==&r->app->boot->registry&&marvel_product_main_boot_enter(r->main,id,ticket,key,body,reg);}
static bool main_ready(void*u,uint64_t id,const void*body){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_main_boot_ready(r->main,id,body);}
static bool main_fade(void*u,uint64_t id,const void*body){MarvelProductNativeBootRouter*r=u;return current(r,id)&&marvel_product_main_boot_fade(r->main,id,body);}
static bool main_tick(void*u,uint64_t id,uint64_t v,float dt,const void*body){MarvelProductNativeBootRouter*r=u;return frame(r,v,dt)&&marvel_product_main_boot_tick(r->main,id,v,dt,body);}
static bool main_draw(void*u,uint64_t id,const void*body){MarvelProductNativeBootRouter*r=u;return live(r)&&marvel_product_main_boot_draw(r->main,id,body);}
bool marvel_product_native_boot_router_prepare(MarvelProductNativeBootRouter*r,const MarvelProductNativeBootSource*s,
    MarvelStage01ProductApplicationOwner*a,MarvelProductNativeOuterFrame*outer,MarvelProductBootRenderRegistration*render,MarvelProductBootWorkerOwner*workers,
    MarvelProductFrontendDiscProvider*disc,MarvelProductLocalServices*local,MarvelProductLocalNetwork*network,MarvelOriginalProductMessageSystem*messages,
    MarvelOriginalProductAudioAppRoot*audio,MarvelProductMainBootOwner*main)
{
    if(!r||r->prepared||!s||!s->ctx||!s->owns_application||!s->before_actual_load||!s->tick_debug_prefix||!s->tick_loading_overlays||!s->tick_popup_gates||
       !s->tick_dlc||!s->pause_context||!s->loading_animation_visible||!s->tick_cutscene_finished||!s->reload_actual_asset_packs||
       !s->set_received_game_sync||!s->prepare_actual_logo_content||!s->prepare_actual_video_source||!s->owns_actual_video_source||!s->retire_actual_video_source||!s->finish_source_load||!s->display_shader||!s->video_sampler||!s->save_loading||
       !s->read_original_button_type||!a||!outer||!render||!workers||!disc||!local||!network||!messages||!audio||!main)return false;
    *r=(MarvelProductNativeBootRouter){.source=s,.app=a,.outer=outer,.render=render,.workers=workers,.disc=disc,.local=local,.network=network,
       .messages=messages,.audio=audio,.main=main,.prepared=true};
    if(!root(r)||a->boot_prepared)return false;
    r->ops=(MarvelStage01NativeBootRuntimeOps){.ctx=r,.global=a->globals->boot_ops,.fade_music=fade,.tick_debug_prefix=debug,
       .tick_loading_overlays=overlays,.tick_popup_gates=gates,.tick_dlc=dlc,.pause_context=pause_,.owns_frame=frame,
       .loading_animation_visible=loading,.send_message14=done14,.tick_cutscene_finished=cutscene_done,.network_set_channel=channel,
       .before_actual_load=before_load,.source_worker_enter=worker_enter,.suspend_global_loading=suspend,.reload_asset_packs_if_needed=reload,.set_received_game_sync=sync_,
       .create_context_content=content,.prepare_actual_logo_content=logo_content,.prepare_actual_video_source=video_source_prepare,
       .owns_actual_video_source=video_source_owns,.retire_actual_video_source=video_source_retire,.finish_source_load=load_finish,.display_shader=shader,.video_sampler=sampler,.save_loading=save,
       .video_mix=video_mix,.read_original_button_type=input,.owns_texture_update=tex_update,.owns_texture_retired=tex_retire,
       .logo_geometry=logo_geom,.video_geometry=video_geom,.draw_context_clear=clear,.read_completed_frame=completed,
       .owns_logo_content_retired=logo_retired,.context_content_retired=retired,.allocate_main=allocate_main,.enter_main=enter_main,
       .owns_main_ready=main_ready,.main_fade_in=main_fade,.main_tick=main_tick,.main_draw=main_draw};
    return true;
}
const MarvelStage01NativeBootRuntimeOps *marvel_product_native_boot_router_ops(const MarvelProductNativeBootRouter*r)
{return root(r)?&r->ops:NULL;}
