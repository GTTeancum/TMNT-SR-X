#include "marvel_stage01_native_boot_runtime.h"
#include <string.h>
#include "scene.h"
#include <SDL_timer.h>
#include "marvel_product_context_state.h"
#include "marvel_stage01_product_global_services.h"
static bool fail(MarvelStage01NativeBootRuntime*r){if(r)SDL_AtomicSet(&r->failed,1);return false;}
static bool live(MarvelStage01NativeBootRuntime*r){return r&&r->prepared&&!SDL_AtomicGet(&r->failed)&&r->ops&&r->generation&&r->serial;}
static bool global(void*u,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes e,uint64_t g){
    MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_source_global_boot_owns(&r->global,f,e,g);
}
static bool fields(void*u,const MarvelSourceBootFrontendFields*f){MarvelStage01NativeBootRuntime*r=u;return live(r)&&f==&r->global.fields;}
#define REG0(name,target) static bool name(void*u,uint64_t id){MarvelStage01NativeBootRuntime*r=u;return live(r)&&target(&r->registry,id);}
REG0(base_init,marvel_stage01_native_boot_registry_base_init)
REG0(base_reset,marvel_stage01_native_boot_registry_base_reset)
REG0(base_uninit,marvel_stage01_native_boot_registry_base_uninit)
REG0(fade_virtual,marvel_stage01_native_boot_registry_fade_in)
#undef REG0
static bool reg_context(void*u,MarvelSourceBootKind k,uint64_t id){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_context(&r->registry,k,id);}
static bool reg_initial(void*u,uint64_t id,uint64_t ticket){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_initial(&r->registry,id,ticket);}
static bool reg_transition(void*u,MarvelSourceBootKind a,uint64_t old,MarvelSourceBootKind b,uint64_t id,uint64_t t){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_transition(&r->registry,a,old,b,id,t);}
static bool reg_tick(void*u,uint64_t id,uint64_t visit,float dt){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_tick(&r->registry,id,visit,dt);}
static bool reg_base_tick(void*u,uint64_t id,float dt){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_base_tick(&r->registry,id,dt);}
static bool reg_draw(void*u,uint64_t id,const uint8_t color[4]){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_draw_base(&r->registry,id,color);}
static bool reg_main(void*u,uint64_t id,uint64_t ticket,MarvelCookedBytes type){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_enter_main(&r->registry,id,ticket,type);}
static bool source_switch_video(void*u,uint64_t id,MarvelCookedBytes path,MarvelCookedBytes after,float d,const uint8_t c[4],bool add,bool music){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_boot_context_manager_switch_video(&r->manager,id,path,after,d,c,add,music);}
static bool source_switch_main(void*u,uint64_t id,MarvelCookedBytes type,float d,const uint8_t c[4],bool add,bool music){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_boot_context_manager_switch_main(&r->manager,id,type,d,c,add,music);}
/* SDL mutex is recursive: actual source subtype Tick can make these
 * requests synchronously inside ContextManager.Tick. Actual Loader Init
 * can request the same shared source FadeFX, so synchronize all accesses. */
static bool source_fade_in(void*u,uint64_t id,float d){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    bool ok=marvel_boot_context_manager_fade_in(&r->manager,id,d);if(SDL_UnlockMutex(r->fade_mutex))ok=false;return ok;
}
static bool source_fade_out(void*u,uint64_t id,float d,const uint8_t c[4],bool music){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    bool ok=marvel_boot_context_manager_fade_out(&r->manager,id,d,c,music);if(SDL_UnlockMutex(r->fade_mutex))ok=false;return ok;
}
static bool source_fade_read(void*u,uint64_t id,unsigned*out){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    bool ok=marvel_boot_context_manager_read_fade(&r->manager,id,out);if(SDL_UnlockMutex(r->fade_mutex))ok=false;return ok;
}
static bool source_logo_play(void*u,uint64_t id,const char*k,int32_t p){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_audio_logo_play(&r->audio,id,k,p);}
static bool source_logo_stop(void*u,uint64_t id,const char*k,bool f){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_audio_logo_stop(&r->audio,id,k,f);}
bool marvel_stage01_native_boot_runtime_reached_logo(void*u,uint64_t id,const char*k,bool stop,int32_t p,bool f,int32_t index){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_audio_reached_logo(&r->audio,id,k,stop,p,f,index);}
static bool source_pressed(void*u,uint64_t id,bool a,bool b,bool*out){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_input_someone_pressed(&r->input,id,a,b,out);}
static bool source_skip(void*u,uint64_t id,bool*out){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_input_a_or_start(&r->input,id,out);}
#define FWD0(name,member) static bool name(void*u){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->member(r->ops->ctx);}
FWD0(pause_,pause_context)
FWD0(message14,send_message14)
#undef FWD0
#define FWDF(name,member) static bool name(void*u,float d){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->member(r->ops->ctx,d);}
FWDF(music,fade_music)
FWDF(debug_tick,tick_debug_prefix)
FWDF(overlays,tick_loading_overlays)
FWDF(dlc_tick,tick_dlc)
#undef FWDF
static bool frame(void*u,uint64_t v,float d){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->owns_frame(r->ops->ctx,v,d);}
static bool gates(void*u,float d,MarvelBootContextTickGates*g){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->tick_popup_gates(r->ops->ctx,d,g);}
static bool load_visible(void*u,bool v){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->loading_animation_visible(r->ops->ctx,v);}
static bool network(void*u,unsigned channel){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->network_set_channel(r->ops->ctx,channel);}
static bool shader(void*u,uint64_t id,bool v){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->display_shader(r->ops->ctx,id,v);}
static bool sampler(void*u,uint64_t id,bool v){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->video_sampler(r->ops->ctx,id,v);}
static bool save_loading(void*u,bool*v){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->save_loading(r->ops->ctx,v);}
static bool mix(void*u,bool*m,float*a,float*b,float*c){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->video_mix(r->ops->ctx,m,a,b,c);}
static bool reg_content_retired(void*u,MarvelSourceBootKind k,uint64_t id,const void*o){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->context_content_retired(r->ops->ctx,k,id,o);}
static bool enter_main(void*u,uint64_t id,uint64_t t,MarvelCookedBytes type,const void*o){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->enter_main(r->ops->ctx,id,t,type,o,&r->registry);}
static bool main_ready(void*u,uint64_t id,const void*o){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->owns_main_ready(r->ops->ctx,id,o);}
static bool main_fade(void*u,uint64_t id,const void*o){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->main_fade_in(r->ops->ctx,id,o);}
static bool clear(void*u,uint64_t id,const uint8_t c[4]){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->draw_context_clear(r->ops->ctx,id,c);}
static bool input_visit(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t v,uint64_t epoch){
    MarvelStage01NativeBootRuntime*r=u;return epoch&&reg_context(r,k,id)&&r->manager.last_visit==v&&r->manager.ticking&&r->manager.current==id&&!r->manager.worker;
}
static bool input_type(void*u,unsigned n,const TmnxOriginalPadSample*p,unsigned*t,bool*j){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->read_original_button_type(r->ops->ctx,n,p,t,j);}
static bool owns_logo(void*u,uint64_t id){return reg_context(u,MARVEL_BOOT_LOGO,id);}
static bool texture_update(void*u,uint64_t id){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->owns_texture_update(r->ops->ctx,id);}
static bool texture_retire(void*u,uint64_t id){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->owns_texture_retired(r->ops->ctx,id);}
static bool logo_geom(void*u,uint64_t id,MarvelStage01NativeLogoGeometry*g){MarvelStage01NativeBootRuntime*r=u;return owns_logo(r,id)&&r->ops->logo_geometry(r->ops->ctx,id,g);}
static bool owns_video(void*u,uint64_t id,const MarvelStage01OriginalVideoSourceLease*p){
    MarvelStage01NativeBootRuntime*r=u;return reg_context(r,MARVEL_BOOT_VIDEO,id)&&p==&r->video_proof.source&&p->verified&&!p->failed&&
        (!r->ops->owns_actual_video_source||r->ops->owns_actual_video_source(r->ops->ctx,p,id));
}
static bool prepare_video_source(void*u,uint64_t id,const MarvelStage01OriginalVideoSourceLease*source)
{
    MarvelStage01NativeBootRuntime*r=u;
    if(!live(r)||!r->ops->prepare_actual_video_source||source!=&r->video_proof.source||r->video_proof.prepared||
       source->verified||source->failed||source->proof||source->generation||
       !marvel_stage01_native_boot_load_on_worker(&r->worker,r->worker.worker,&r->worker.request))return false;
    const MarvelStage01NativeBootContextInfo*c=r->registry.current;
    if(!c||c->id!=id||c->kind!=MARVEL_BOOT_VIDEO||c->loaded||c->base_init!=1||c->base_reset||
       r->session.context!=id||r->session.video_source!=source||!r->session.opening.live)return false;
    return r->ops->prepare_actual_video_source(r->ops->ctx,&r->video_proof,id)&&
       owns_video(r,id,source)&&marvel_stage01_native_boot_audio_bind_video(&r->audio,&r->video_proof);
}
static bool video_geom(void*u,uint64_t id,float*w,float*h){MarvelStage01NativeBootRuntime*r=u;return owns_video(r,id,&r->video_proof.source)&&r->ops->video_geometry(r->ops->ctx,id,w,h);}
static bool source_owns_logo_retired(void*u,const MarvelStage01NativeLogoContent*c,uint64_t frame){MarvelStage01NativeBootRuntime*r=u;return live(r)&&c==&r->logo_content&&r->ops->owns_logo_content_retired(r->ops->ctx,c,frame);}
static bool owns_request(void*u,const MarvelBootContextRequest*q){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!q||!q->ticket)return false;
    if(q->initial)return !r->registry.count&&q->target==MARVEL_BOOT_LOGO&&!q->source_context&&q->duration==0&&
        (r->global.queue_in_flight||r->global.initial_request_reached);
    if(q->target==MARVEL_BOOT_VIDEO){
        return q->from==MARVEL_BOOT_LOGO&&q->source_context==r->session.logo_context&&
            (r->session.logo.transition_requested||
             (r->session.kind==MARVEL_BOOT_LOGO&&r->session.logo.live&&r->session.logo.logo==2&&r->session.logo.remaining<=0));
    }
    return q->target==MARVEL_BOOT_MAIN&&q->from==MARVEL_BOOT_VIDEO&&q->source_context==r->session.video_context&&
        (r->session.opening.transition_requested||r->session.opening.phase==MARVEL_VIDEO_DONE);
}
static bool worker_identity(void*u,uint64_t id,const MarvelBootContextRequest*q){
    MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_load_on_worker(&r->worker,id,q);
}
static bool reg_registered(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t t){
    MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_registered(&r->registry,k,id,t);
}
static bool worker_done(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t t){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_registry_owns_loaded(&r->registry,k,id,t);}
static bool cutscene_done(void*u,uint64_t id,bool*out){MarvelStage01NativeBootRuntime*r=u;return live(r)&&r->ops->tick_cutscene_finished(r->ops->ctx,id,out);}
static bool worker_load_inner(void*u,const MarvelBootContextRequest*q,uint64_t worker,uint64_t*out){
    MarvelStage01NativeBootRuntime*r=u;
    SDL_AtomicSet(&r->source_loader_progress,10);
    if(!live(r)){SDL_AtomicSet(&r->source_loader_inner_gate,21);return false;}
    if(!worker_identity(r,worker,q)){SDL_AtomicSet(&r->source_loader_inner_gate,22);return false;}
    const unsigned allowed=marvel_source_global_boot_loader_gate(&r->global);
    SDL_AtomicSet(&r->source_loader_inner_gate,(int)allowed);
    if(allowed!=100)return false;
    if(!out){SDL_AtomicSet(&r->source_loader_inner_gate,23);return false;}
    if(q->source_context){
        SDL_AtomicSet(&r->source_loader_progress,11);
        uint64_t old=q->source_context;
        if(q->from==MARVEL_BOOT_LOGO){
            if(!marvel_stage01_native_boot_session_retire_logo(&r->session))return false;
            SDL_AtomicSet(&r->source_loader_progress,12);
            uint64_t frame=0;
            if(!r->ops->read_completed_frame(r->ops->ctx,&frame)||!frame||
               !marvel_stage01_native_logo_content_retire(&r->logo_content,r,frame,source_owns_logo_retired))return false;
        }else if(q->from==MARVEL_BOOT_VIDEO){
            SDL_AtomicSet(&r->source_loader_progress,13);
            if(!marvel_stage01_native_boot_session_retire_video(&r->session))return false;
            if(r->ops->retire_actual_video_source){
                SDL_AtomicSet(&r->source_loader_progress,14);
                uint64_t frame=0;
                /* Genuine source native decoder and audio disposed first,
                   then withdraw the exact source proof borrows, before
                   actual ContentManager/registry retirement. */
                if(r->audio.video_proof!=&r->video_proof||r->session.video_source!=&r->video_proof.source||
                   r->session.video.source!=&r->video_proof.source||r->session.video.prepared||r->session.video.texture_live||
                   r->session.video.frame_file||r->session.video.audio.prepared||r->session.opening.live||
                   !r->ops->read_completed_frame(r->ops->ctx,&frame)||!frame)return false;
                r->audio.video_proof=NULL;r->session.video_source=NULL;r->session.video.source=NULL;
                r->session.video_ops=NULL;r->session.video.ops=NULL;r->session.audio_endpoint=NULL;r->session.video_audio_ops=NULL;
                if(!r->ops->retire_actual_video_source(r->ops->ctx,&r->video_proof,old,frame))return false;
            }
        }else return false;
        SDL_AtomicSet(&r->source_loader_progress,15);
        if(!marvel_stage01_native_boot_registry_retire(&r->registry,old))return false;
    }
    /* Source LoadContext after KillCurrentContext: complete pending actual
     * source AssetPack reload if reached, clear ReceivedGameSync, create
     * actual new source ContextInfo.Content owner before subtype Init. */
    SDL_AtomicSet(&r->source_loader_progress,20);
    if(!r->ops->reload_asset_packs_if_needed(r->ops->ctx))return false;
    SDL_AtomicSet(&r->source_loader_progress,21);
    if(!r->ops->set_received_game_sync(r->ops->ctx,false))return false;
    SDL_AtomicSet(&r->source_loader_progress,22);
    if(!r->ops->create_context_content(r->ops->ctx,q))return false;
    const void*main=NULL;
    SDL_AtomicSet(&r->source_loader_progress,23);
    if(q->target==MARVEL_BOOT_MAIN&&(!r->ops->allocate_main(r->ops->ctx,&main)||!main))return false;
    SDL_AtomicSet(&r->source_loader_progress,24);
    uint64_t id=0;
    if(!marvel_stage01_native_boot_registry_register(&r->registry,q,worker,main,&id))return false;
    const MarvelStage01NativeBootRuntimeConfig*c=&r->config;
    if(q->target==MARVEL_BOOT_LOGO){
        SDL_AtomicSet(&r->source_loader_progress,30);
        if(!(r->ops->prepare_actual_logo_content?
             r->ops->prepare_actual_logo_content(r->ops->ctx,&r->logo_content,id):
             marvel_stage01_native_logo_content_prepare(&r->logo_content,c->logo_anim_manifest,c->logo_anim_sha,c->logo_texture_manifest,c->logo_texture_sha,r->generation)))return false;
        SDL_AtomicSet(&r->source_loader_progress,31);
        if(!marvel_stage01_native_logo_content_bind(&r->logo_content,&r->logo_ops,id,r->serial))return false;
        SDL_AtomicSet(&r->source_loader_progress,32);
        if(!marvel_stage01_native_boot_session_enter_logo(&r->session,&r->logo_content.visual,id,q->ticket))return false;
    }else if(q->target==MARVEL_BOOT_VIDEO){
        SDL_AtomicSet(&r->source_loader_progress,33);
        if((!r->ops->prepare_actual_video_source&&
            (!marvel_stage01_opening_video_proof_prepare_disc(&r->video_proof,c->video_manifest,c->video_sha,r->generation)||
             !marvel_stage01_native_boot_audio_bind_video(&r->audio,&r->video_proof)))||
           !marvel_stage01_native_boot_session_enter_video(&r->session,&r->video_proof.source,&r->video_ops,c->audio,&r->audio.video_ops,id,q->ticket))return false;
    }else if(q->target==MARVEL_BOOT_MAIN){
        SDL_AtomicSet(&r->source_loader_progress,34);
        if(!marvel_stage01_native_boot_session_enter_main(&r->session,id,q->ticket))return false;
    }else return false;
    SDL_AtomicSet(&r->source_loader_progress,40);
    if(!marvel_stage01_native_boot_registry_finish_load(&r->registry,id))return false;
    SDL_AtomicSet(&r->source_loader_progress,41);
    if(!r->ops->finish_source_load(r->ops->ctx,id,q))return false;
    SDL_AtomicSet(&r->source_loader_progress,42);
    *out=id;return true;
}
static bool worker_load(void*u,const MarvelBootContextRequest*q,uint64_t id,uint64_t*out){
    MarvelStage01NativeBootRuntime*r=u;
    if(r)SDL_AtomicSet(&r->source_loader_progress,1);
    if(!live(r)||!worker_identity(r,id,q)||!r->ops->source_worker_enter(r->ops->ctx,id))return false;
    SDL_AtomicSet(&r->source_loader_progress,2);
    /* Exact original ContextManager.LoadContext non-editor source type
     * waits until actual _preloadingState bit4 is set, 20ms sleep between
     * actual reads. Never infer readiness from elapsed time. */
    unsigned state=0;
    do {
        SDL_AtomicSet(&r->source_loader_wait_gate,1);
        if(!live(r)||!worker_identity(r,id,q)){SDL_AtomicSet(&r->source_loader_wait_gate,11);return false;}
        if(r->source_context_state){
            /* Only actual product source ContextManager uses this
               original LoadContext bit4 getter. FinishInit keeps its
               independent complete all-nine-read ownership proof. */
            const MarvelProductContextState*cs=r->source_context_state;
            const MarvelProductGlobalServices*g=cs->globals;
            SDL_AtomicSet(&r->source_loader_wait_gate,2);
            if(!g||!g->prepared||!g->constructed||g->failed||g->generation!=r->generation||
               !g->preload||g->preload->manager!=cs->manager||g->preload->generation!=r->generation||
               !marvel_product_context_state_owns_loader_wait(cs,r,id,q->ticket,q->source_context,q->target)){
                SDL_AtomicSet(&r->source_loader_wait_gate,12);return false;
            }
            SDL_AtomicSet(&r->source_loader_wait_gate,3);
            if(!marvel_source_preload_read_loader_pool(g->preload,&state)){
                SDL_AtomicSet(&r->source_loader_wait_gate,13);return false;
            }
        }else if(!r->global_ops.read_actual_preload_state(r,&state)){
            /* Earlier independently qualified native diagnostic owners
               retain their strict existing completion getter. */
            SDL_AtomicSet(&r->source_loader_wait_gate,14);return false;
        }
        if(state&4u){SDL_AtomicSet(&r->source_loader_wait_gate,4);break;}
        SDL_Delay(20);
    } while(true);
    SDL_AtomicSet(&r->source_loader_progress,3);
    if(!r->ops->suspend_global_loading(r->ops->ctx,true))return false;
    bool ok=worker_load_inner(r,q,id,out);
    /* Original source finally clears _suspendGlobalLoading even on failed
     * native load. Actual provider must perform both state transitions. */
    if(!r->ops->suspend_global_loading(r->ops->ctx,false)){
        if(ok)SDL_AtomicSet(&r->source_loader_progress,98);ok=false;
    }
    if(ok)SDL_AtomicSet(&r->source_loader_progress,100);
    return ok;
}
static bool worker_begin(void*u,const MarvelBootContextRequest*q,uint64_t*w){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_source_global_boot_loader_allowed(&r->global)&&r->ops->before_actual_load(r->ops->ctx,q)&&marvel_stage01_native_boot_load_begin(&r->worker,q,w);}
static bool worker_observe(void*u,uint64_t id,MarvelBootContextLoadObservation*out){MarvelStage01NativeBootRuntime*r=u;return live(r)&&marvel_stage01_native_boot_load_observe(&r->worker,id,out);}
static bool tick_context(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t v,float dt){
    MarvelStage01NativeBootRuntime*r=u;
    if(!reg_tick(r,id,v,dt))return false;
    if(k==MARVEL_BOOT_MAIN)return r->ops->main_tick(r->ops->ctx,id,v,dt,r->registry.current->actual_source_object);
    return marvel_stage01_native_boot_input_begin(&r->input,k,id,v)&&marvel_stage01_native_boot_session_tick(&r->session,v,dt);
}
static bool manager_global(void*u,const MarvelSourceBootFrontendFields*f){MarvelStage01NativeBootRuntime*r=u;return global(r,f,r->global.engine,r->generation);}
static bool setup(MarvelStage01NativeBootRuntime*r){
    if(r->queued||!r->global.queue_in_flight||r->fade_mutex)return fail(r);
    r->fade_mutex=SDL_CreateMutex();if(!r->fade_mutex)return fail(r);
    r->registry_ops=(MarvelStage01NativeBootRegistryOps){r,global,worker_identity,network,reg_content_retired,enter_main,main_ready,main_fade,clear};
    r->worker_ops=(MarvelStage01NativeBootLoadOps){r,owns_request,worker_load,worker_done,cutscene_done};
    r->worker_ops.source_context_state=r->source_context_state;r->registry_ops.source_context_state=r->source_context_state;
    r->input_ops=(MarvelStage01NativeBootInputOps){r,input_visit,marvel_stage01_native_boot_input_actual_xid_topology,input_type};
    r->logo_ops=(MarvelStage01NativeLogoVisualOps){r,owns_logo,texture_update,logo_geom,texture_retire};
    r->video_ops=(MarvelStage01NativeOpeningVideoOps){r,owns_video,texture_update,video_geom,texture_retire};
    r->authority=(MarvelStage01NativeBootAuthority){.ctx=r,.owns_actual_global_boot=global,.owns_initial_logo_entry=reg_initial,
       .owns_reached_transition=reg_transition,.owns_actual_tick=reg_tick,.draw_original_context_base=reg_draw,
       .prepare_actual_video_source=r->ops->prepare_actual_video_source?prepare_video_source:NULL,.enter_actual_main_menu=reg_main};
    r->source_ops=(MarvelSourceBootFrontendOps){.ctx=r,.owns_fields=fields,.owns_context=reg_context,.context_init=base_init,
        .context_reset=base_reset,.context_tick=reg_base_tick,.context_uninit=base_uninit,.display_shader=shader,.logo_sound_play=source_logo_play,
        .logo_sound_stop=source_logo_stop,.read_context_fade=source_fade_read,.fade_in=source_fade_in,.fade_out=source_fade_out,
        .save_loading=save_loading,.someone_pressed=source_pressed,.switch_to_video=source_switch_video,.switch_to_main=source_switch_main,
        .video_sampler=sampler,.video_mix=mix,.video_a_or_start=source_skip};
    r->manager_ops=(MarvelBootContextManagerOps){r,manager_global,owns_request,music,worker_begin,worker_observe,reg_registered,
        fade_virtual,load_visible,message14,frame,debug_tick,overlays,gates,tick_context,pause_,dlc_tick};
    r->manager_ops.source_context_state=r->source_context_state;
    if(!marvel_stage01_native_boot_registry_prepare(&r->registry,&r->registry_ops,&r->manager,&r->session,&r->global.fields,r->global.engine,r->generation,r->serial)||
       !marvel_stage01_native_boot_load_prepare(&r->worker,&r->worker_ops,r->serial)||
       !marvel_stage01_native_boot_input_prepare(&r->input,&r->input_ops)||
       !marvel_stage01_native_boot_session_prepare(&r->session,&r->authority,&r->source_ops,&r->global.fields,r->global.engine,r->generation)||
       !marvel_stage01_native_boot_audio_prepare(&r->audio,&r->session,r->config.audio_init,r->config.logo_order,r->generation)||
       !marvel_boot_context_manager_prepare(&r->manager,&r->manager_ops,&r->global.fields,r->serial))return fail(r);
    r->initial_ticket=r->manager.next.ticket;r->queued=true;return true;
}
static bool g_settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){MarvelStage01NativeBootRuntime*r=u;const MarvelSourceGlobalBootOps*o=&r->ops->global;return live(r)&&o->owns_original_settings(o->ctx,e,g,gen);}
static bool g_visit(void*u,MarvelSourceGlobalBootStep s,uint64_t*out){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!out)return false;
    if(s==MARVEL_GLOBAL_INITIAL_CONTEXT){if(!setup(r))return false;*out=r->initial_ticket;return true;}
    const MarvelSourceGlobalBootOps*o=&r->ops->global;return o->visit(o->ctx,s,out);
}
static bool g_step(void*u,MarvelSourceGlobalBootStep s,uint64_t id){
    MarvelStage01NativeBootRuntime*r=u;if(!live(r)||!id)return false;
    if(s==MARVEL_GLOBAL_INITIAL_CONTEXT)return r->queued&&r->initial_ticket==id;
    const MarvelSourceGlobalBootOps*o=&r->ops->global;return o->owns_step(o->ctx,s,id);
}
static bool g_branches(void*u,bool*a,size_t*b){MarvelStage01NativeBootRuntime*r=u;const MarvelSourceGlobalBootOps*o=&r->ops->global;return live(r)&&o->read_original_boot_branches(o->ctx,a,b);}
static bool g_packs(void*u,bool*v){MarvelStage01NativeBootRuntime*r=u;const MarvelSourceGlobalBootOps*o=&r->ops->global;return live(r)&&o->read_actual_asset_packs_enabled(o->ctx,v);}
static bool g_preload(void*u,unsigned*v){MarvelStage01NativeBootRuntime*r=u;const MarvelSourceGlobalBootOps*o=&r->ops->global;return live(r)&&o->read_actual_preload_state(o->ctx,v);}
static bool g_epoch(void*u,uint64_t gen){MarvelStage01NativeBootRuntime*r=u;const MarvelSourceGlobalBootOps*o=&r->ops->global;return live(r)&&o->owns_live_boot_epoch(o->ctx,gen);}
bool marvel_stage01_native_boot_current_config(MarvelStage01NativeBootRuntimeConfig*c,MarvelOriginalAudioInitOwner*a,const MarvelOriginalLogoOrder*o){
    if(!c||!a||!o||!marvel_original_audio_init_owns_prepared(a)||!a->frontend||!o->accepted||o->catalog!=a->descriptions->identities->catalog)return false;
    *c=(MarvelStage01NativeBootRuntimeConfig){.logo_anim_manifest="manifest/OriginalLogoAnimations.manb",
        .logo_texture_manifest="manifest/OriginalLogoStatic.mltx",.video_manifest="manifest/OriginalOpeningVideo.mvop",.audio=a->frontend,.audio_init=a,.logo_order=o,
        .logo_anim_sha={0xd6,0x86,0x84,0x11,0xd9,0xef,0x07,0x12,0xaa,0x1b,0x3a,0x5e,0xc3,0x4a,0x0d,0x51,
            0x93,0x79,0xec,0x92,0x39,0xe6,0x95,0x54,0xbb,0x77,0x78,0x1f,0xc7,0x2a,0xb1,0x57},
        .logo_texture_sha={0x73,0xa2,0xd5,0x8b,0xcc,0xe6,0x39,0x87,0xd9,0x55,0x1f,0xc5,0xbc,0x48,0x07,0x55,
            0xcc,0x6d,0x01,0x68,0xa4,0x60,0x9e,0x99,0x33,0xfa,0x39,0xdf,0x22,0x35,0x5c,0x88},
        .video_sha={0xa2,0xf5,0x15,0xd2,0x1f,0x78,0x6b,0x7c,0x5d,0xbb,0xc4,0xc5,0x4b,0x51,0x78,0xc8,
            0x5e,0x87,0x8d,0x55,0x6a,0x83,0x00,0xdd,0x5a,0x8b,0x19,0x09,0x23,0x7f,0x5f,0x96}};
    return true;
}
bool marvel_stage01_native_boot_runtime_prepare(MarvelStage01NativeBootRuntime*r,const MarvelStage01NativeBootRuntimeOps*o,
    const MarvelStage01NativeBootRuntimeConfig*c,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen,uint64_t*serial){
    if(!r||r->prepared||SDL_AtomicGet(&r->failed)||!o||!c||!gen||!serial||!c->logo_anim_manifest||!c->logo_texture_manifest||!c->video_manifest||!c->audio||!c->audio_init||!c->logo_order||c->audio_init->frontend!=c->audio||
       c->audio_init->generation!=gen||!marvel_original_audio_init_owns_prepared(c->audio_init)||
       !o->global.owns_original_settings||!o->global.visit||!o->global.owns_step||!o->global.read_original_boot_branches||
       !o->global.read_actual_asset_packs_enabled||!o->global.read_actual_preload_state||!o->global.owns_live_boot_epoch||
       !o->fade_music||!o->tick_debug_prefix||!o->tick_loading_overlays||!o->tick_popup_gates||!o->tick_dlc||!o->pause_context||!o->owns_frame||
       !o->loading_animation_visible||!o->send_message14||!o->tick_cutscene_finished||!o->network_set_channel||
       !o->before_actual_load||!o->source_worker_enter||!o->suspend_global_loading||!o->reload_asset_packs_if_needed||!o->set_received_game_sync||
       !o->create_context_content||!o->finish_source_load||!o->display_shader||!o->video_sampler||
       !o->save_loading||!o->video_mix||!o->read_original_button_type||!o->owns_texture_update||!o->owns_texture_retired||
       !o->logo_geometry||!o->video_geometry||!o->draw_context_clear||!o->read_completed_frame||!o->owns_logo_content_retired||
       !o->context_content_retired||!o->allocate_main||!o->enter_main||!o->owns_main_ready||!o->main_fade_in||!o->main_tick||!o->main_draw)return false;
if(!!o->prepare_actual_video_source!=!!o->owns_actual_video_source||!!o->prepare_actual_video_source!=!!o->retire_actual_video_source)return false;
#ifdef TMNX_MARVEL_SOURCE_LOADING_ATOMIC
    if(!o->prepare_actual_logo_content||!o->prepare_actual_video_source||!o->owns_actual_video_source||!o->retire_actual_video_source)
        return false; /* normal root never private eager Logo/Video */
    if(!r->source_context_state||r->source_context_state->generation!=gen||
       !marvel_product_context_state_owns_boot(r->source_context_state,r,r->source_context_state->globals))return false;
#endif
    r->ops=o;r->config=*c;r->generation=gen;r->serial=serial;r->prepared=true;
    r->global_ops=(MarvelSourceGlobalBootOps){r,g_settings,g_visit,g_step,g_branches,g_packs,g_preload,g_epoch};
    return (r->global.prepared?marvel_source_global_boot_resume_ops(&r->global,&r->global_ops,e,g,gen):
       marvel_source_global_boot_prepare(&r->global,&r->global_ops,e,g,gen))||fail(r);
}
bool marvel_stage01_native_boot_runtime_start(MarvelStage01NativeBootRuntime*r){return (live(r)&&marvel_source_global_boot_start(&r->global)&&r->queued)||fail(r);}
bool marvel_stage01_native_boot_runtime_finish_init(MarvelStage01NativeBootRuntime*r,bool*out){return (live(r)&&marvel_source_global_boot_finish_init(&r->global,out))||fail(r);}
volatile unsigned marvel_runtime_context_diagnostic_phase;
bool marvel_stage01_native_boot_runtime_tick(MarvelStage01NativeBootRuntime*r,uint64_t v,float dt){
    marvel_runtime_context_diagnostic_phase=1;
    if(!live(r)||!r->queued||r->handed_off||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    marvel_runtime_context_diagnostic_phase=2;
    bool ok=marvel_boot_context_manager_tick(&r->manager,v,dt);
    if(ok)marvel_runtime_context_diagnostic_phase=3;
    if(SDL_UnlockMutex(r->fade_mutex))ok=false;
    if(ok)marvel_runtime_context_diagnostic_phase=100;
    return ok||fail(r);
}
bool marvel_stage01_native_boot_runtime_draw_context(MarvelStage01NativeBootRuntime*r){
    if(!live(r)||r->handed_off||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    /* Read actual worker gate before touching worker-mutated registry. */
    bool ok=false;
    if(!r->manager.worker&&r->registry.current&&r->registry.current->loaded&&r->manager.current==r->registry.current->id){
        if(r->manager.current_kind==MARVEL_BOOT_MAIN)ok=r->ops->main_draw(r->ops->ctx,r->manager.current,r->registry.current->actual_source_object);
        else ok=marvel_stage01_native_boot_session_draw(&r->session);
    }
    if(SDL_UnlockMutex(r->fade_mutex))ok=false;return ok;
}
bool marvel_stage01_native_boot_runtime_read_fade(MarvelStage01NativeBootRuntime*r,MarvelStage01NativeBootFadeSnapshot*out){
    if(!live(r)||!out||!r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    out->state=gContextFade.state;out->intensity=contextFadeIntensity();memcpy(out->rgba,gContextFade.color,4);
    return !SDL_UnlockMutex(r->fade_mutex);
}
bool marvel_stage01_native_boot_runtime_handoff_main(MarvelStage01NativeBootRuntime*r,MarvelNYNativeContextOwner*o){
    if(!live(r)||r->handed_off||!o||!o->live||o->failed||o->pending||o->ticking||!o->ops||!o->ops->read_active||
       !r->fade_mutex||SDL_LockMutex(r->fade_mutex))return false;
    MarvelNYNativeCurrentContext actual={0};
    bool ok=!r->manager.worker&&!r->manager.request_pending&&!r->manager.ticking&&
        r->manager.current_kind==MARVEL_BOOT_MAIN&&r->manager.loading_state==5&&!r->manager.just_done_loading&&
        gContextFade.state==FADER_FADED_IN&&!gContextFade.requestFadeOut&&r->session.main_entered&&
        r->registry.current&&r->registry.current->loaded&&r->registry.current->id==r->manager.current&&
        r->ops->owns_main_ready(r->ops->ctx,r->manager.current,r->registry.current->actual_source_object)&&
        o->current.kind==MARVEL_NY_NATIVE_MAIN_MENU&&o->current.actual_context==r->manager.current&&
        o->ops->read_active(o->ops->ctx,&actual)&&actual.kind==o->current.kind&&actual.actual_context==o->current.actual_context;
    if(ok&&r->source_context_state)ok=marvel_product_context_state_handoff(r->source_context_state,r->manager.current,r->manager.entered_ticket);
    if(ok)r->handed_off=true;
    if(SDL_UnlockMutex(r->fade_mutex))ok=false;return ok;
}
bool marvel_stage01_native_boot_runtime_drain_failed(MarvelStage01NativeBootRuntime*r){
    if(!r||!SDL_AtomicGet(&r->failed))return false;
    if(!r->worker.thread)return true;
    int state=SDL_AtomicGet(&r->worker.status);
    if(state!=2&&state!=3)return false;
    MarvelBootContextLoadObservation observed={0};
    /* No FadeFX lock held; actual completed loader is genuinely joined
     * by worker.observe even when source result/registry validation fails. */
    (void)marvel_stage01_native_boot_load_observe(&r->worker,r->worker.worker,&observed);
    return !r->worker.thread&&r->worker.joined;
}
