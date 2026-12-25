#include "marvel_stage01_product_application_owner.h"
#include "marvel_original_product_message_system.h"
#include <math.h>
static bool fail(MarvelStage01ProductApplicationOwner*o){if(o)o->failed=true;return false;}
/* Independent same-instance proof; never allocate a second BootRuntime or
 * use the diagnostic boot source owner as a substitute for actual workers. */
static bool owners(const MarvelStage01ProductApplicationOwner*o)
{
    if(!o||!o->globals||!o->source)return false;
    const MarvelStage01ProductApplicationSourceOps*h=o->source;
    const MarvelProductGlobalServices*g=o->globals;
    const MarvelProductBootWorkerOwner*w=h->actual_boot_workers;
    const MarvelProductPreloadLeaves*l=h->actual_preload_leaves;
    const MarvelProductGlobalProvider*p=h->actual_global_provider;
    const MarvelProductOriginalTypeRegistry*t=h->actual_type_registry;
    const MarvelOriginalProductMessageSystem*m=h->actual_message_system;
    return p&&p->source_bound&&!p->failed&&p->globals==g&&w&&w->prepared&&!w->failed&&
       w->globals==g&&w->generation==g->generation&&w->leaves==l&&l&&l->ready&&
       l->workers==&w->source&&g->preload==&w->source&&
       l->ops&&l->ops->complete_character_setup&&l->ops->owns_character_setup_completion&&
       g->local&&g->local==p->local&&g->overlays&&g->overlays==p->overlays&&
       g->achievements&&g->achievements==p->achievements&&t&&t->prepared&&!t->failed&&t->globals==g&&
       marvel_product_original_types_owns((void*)t,MARVEL_CTOR_PLAYER_TYPES,g->ctor[MARVEL_CTOR_PLAYER_TYPES])&&
       marvel_product_original_types_owns((void*)t,MARVEL_CTOR_SCENE_TYPES,g->ctor[MARVEL_CTOR_SCENE_TYPES])&&
       m&&m->prepared&&!m->failed&&m->globals==g&&m->generation==g->generation;
}
static bool live(const MarvelStage01ProductApplicationOwner*o)
{return o&&o->prepared&&!o->failed&&o->globals&&o->globals->prepared&&o->globals->constructed&&!o->globals->failed&&
    o->boot&&o->boot->prepared&&!SDL_AtomicGet(&o->boot->failed)&&o->globals->generation==o->generation&&owners(o)&&o->source->actual_product_audio&&
    o->source->actual_product_audio->boot==o->boot&&
    o->source->actual_message_system->boot==o->boot&&o->source->actual_message_system->audio==o->source->actual_audio_app&&
    o->source->owns_actual_application(o->source->ctx,o->generation);}
static bool read_active(void*u,MarvelNYNativeCurrentContext*out)
{MarvelStage01ProductApplicationOwner*o=u;return live(o)&&o->source->context.read_active(o->source->context.ctx,out);}
static bool fade(void*u,float dt)
{MarvelStage01ProductApplicationOwner*o=u;return live(o)&&o->source->context.fade_original_music(o->source->context.ctx,dt);}
static bool switch_ctx(void*u,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind k,MarvelStage01Id ticket)
{MarvelStage01ProductApplicationOwner*o=u;return live(o)&&o->handed_off&&o->in_context_visit&&o->source->context.switch_active(o->source->context.ctx,old,k,ticket);}
static bool switch_owns(void*u,const MarvelNYNativeCurrentContext*c,const MarvelNYNativeFrontendSwitch*s,MarvelStage01Id ticket)
{MarvelStage01ProductApplicationOwner*o=u;return live(o)&&o->handed_off&&o->source->context.owns_frontend_switch(o->source->context.ctx,c,s,ticket);}
static bool reached(void*u,MarvelNYNativeContextKind k,MarvelStage01Id ticket,MarvelStage01Id id)
{
    MarvelStage01ProductApplicationOwner*o=u;MarvelNYNativeCurrentContext actual;
    if(!live(o)||!o->handed_off||!o->in_context_visit||!o->contexts->ticking||
       o->contexts->entered_ticket!=ticket||!read_active(o,&actual)||actual.kind!=k||actual.actual_context!=id)return fail(o);
    if(k==MARVEL_NY_NATIVE_STAGE)return marvel_stage01_product_stage_reached_entry(o->stage,ticket,id)||fail(o);
    if(k==MARVEL_NY_NATIVE_ILLUSTRATION)return (marvel_ny_story_illustration_init(o->story,id)&&marvel_ny_story_illustration_reset(o->story,id))||fail(o);
    return o->source->enter_actual_frontend(o->source->ctx,k,ticket,id)||fail(o);
}
bool marvel_stage01_product_application_prepare(MarvelStage01ProductApplicationOwner*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,
    const MarvelStage01NativeBootRuntimeOps*boot,const MarvelStage01NativeBootRuntimeConfig*config,MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,
    MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame,
    const MarvelStage01ProductApplicationSourceOps*h,uint64_t*serial)
{
    if(!o||o->prepared||!g||!g->prepared||g->constructed||!b||!boot||!config||!c||!s||!so||!sb||!f||!stage||!stage->prepared||
       stage->global!=g->data||stage->story!=s||stage->contexts!=c||!frame||!h||!h->ctx||!h->owns_actual_application||
       !h->context.read_active||!h->context.fade_original_music||!h->context.switch_active||!h->context.owns_frontend_switch||
       !h->enter_actual_frontend||!h->owns_actual_fixed_context_visit||!h->tick_actual_frontend||!h->tick_actual_illustration_prefix||
       !h->tick_postboot_manager||!h->actual_product_audio||!h->actual_global_provider||
       !h->actual_boot_workers||!h->actual_preload_leaves||h->actual_boot_workers->prepared||h->actual_preload_leaves->ready||
       !h->actual_type_registry||h->actual_type_registry->prepared||
       !h->actual_message_system||!h->actual_audio_app||h->actual_message_system->prepared||
       h->actual_audio_app->prepared||
       !h->actual_global_provider->prepared||!h->actual_global_provider->source||h->actual_global_provider->failed||h->actual_global_provider->globals!=g||
       h->actual_global_provider->audio!=h->actual_product_audio||g->ops!=&h->actual_global_provider->ops||
       h->actual_global_provider->ctor_bound||h->actual_global_provider->source_bound||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].ctx!=h->actual_type_registry||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].visit!=marvel_product_original_types_ctor||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].owns!=marvel_product_original_types_owns||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].ctx!=h->actual_type_registry||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].visit!=marvel_product_original_types_ctor||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].owns!=marvel_product_original_types_owns||
       !h->actual_main_flow||h->actual_main_flow->contexts!=c||!h->prepare_global_source_bindings||!h->prepare_boot_after_constructor||!serial||!h->owns_actual_application(h->ctx,g->generation)||so->room_intro||
       (so->product_stage&&so->product_stage!=&stage->ops))return false;
    *o=(MarvelStage01ProductApplicationOwner){.globals=g,.boot=b,.contexts=c,.story=s,.story_ops=so,.story_buffers=sb,.frontend=f,
       .stage=stage,.stage_frame=frame,.source=h,.generation=g->generation,.serial=serial,.prepared=true};
    so->product_stage=&stage->ops;
    if(!marvel_product_original_types_prepare(h->actual_type_registry,g,g->generation,serial)||
       !h->prepare_global_source_bindings(h->ctx,g)||g->constructed||
       !h->actual_message_system->prepared||h->actual_message_system->globals!=g||
       h->actual_message_system->generation!=g->generation||h->actual_message_system->boot||
       h->actual_message_system->audio||
       !marvel_product_global_provider_bind_ctors(h->actual_global_provider)||
       !marvel_product_global_services_construct(g)||!g->constructed||
       !h->prepare_boot_after_constructor(h->ctx,g,config,&o->boot_config)||
       !h->actual_audio_app->prepared||h->actual_audio_app->failed||h->actual_audio_app->app!=o||
       h->actual_audio_app->globals!=g||h->actual_audio_app->audio!=h->actual_product_audio||
       !marvel_product_global_provider_bind_source(h->actual_global_provider)||!owners(o))return fail(o);
    o->boot_ops=*boot;o->boot_ops.global=g->boot_ops;
    o->context_ops=(MarvelNYNativeContextOps){o,read_active,fade,switch_ctx,reached,switch_owns};
    return (marvel_stage01_native_boot_runtime_prepare(b,&o->boot_ops,&o->boot_config,
       g->engine,g->game,g->generation,serial)&&
       marvel_original_product_audio_bind_boot(h->actual_product_audio,b)&&
       marvel_original_product_messages_bind_audio(h->actual_message_system,h->actual_audio_app,b))||fail(o);
}
bool marvel_stage01_product_application_read_init(void*u,bool*out,bool*initializing)
{MarvelStage01ProductApplicationOwner*o=u;if(!live(o)||!out||!initializing)return false;*out=o->boot->global.initialized;*initializing=o->boot->global.initializing;return true;}
bool marvel_stage01_product_application_start_init(void*u)
{MarvelStage01ProductApplicationOwner*o=u;return (live(o)&&marvel_stage01_native_boot_runtime_start(o->boot))||fail(o);}
bool marvel_stage01_product_application_finish_init(void*u)
{MarvelStage01ProductApplicationOwner*o=u;bool done;return (live(o)&&marvel_stage01_native_boot_runtime_finish_init(o->boot,&done))||fail(o);}
static bool ready_main(const MarvelStage01NativeBootRuntime*b)
{return b&&b->manager.current_kind==MARVEL_BOOT_MAIN&&b->manager.loading_state==5&&!b->manager.worker&&!b->manager.request_pending&&
       !b->manager.just_done_loading&&gContextFade.state==FADER_FADED_IN&&!gContextFade.requestFadeOut;}
bool marvel_stage01_product_application_context_tick(MarvelStage01ProductApplicationOwner*o,uint64_t v,float dt)
{
    if(!live(o)||o->in_context_visit||!v||v<=o->last_context||!isfinite(dt)||dt<0)return fail(o);
    o->last_context=v;
    if(!o->handed_off){
        if(!marvel_stage01_native_boot_runtime_tick(o->boot,v,dt))return fail(o);
        if(!ready_main(o->boot))return true;
        /* Real completed source MainMenu and same actual global catalog;
           prepare Story without choosing Stage, participant or legal state. */
        if(!marvel_stage01_product_global_prepare_story(o->globals->data,o->story,o->story_ops,o->story_buffers)||
           !marvel_ny_native_context_attach(o->contexts,o->story,&o->context_ops,o->serial)||
           !marvel_stage01_native_boot_runtime_handoff_main(o->boot,o->contexts)||
           o->source->actual_main_flow->contexts!=o->contexts||
           !marvel_frontend_flow_handoff_boot_main(o->source->actual_main_flow))return fail(o);
        o->handed_off=true;return true;
    }
    o->in_context_visit=true;
    const bool ok=o->source->tick_postboot_manager(o->source->ctx,o->contexts,v,dt);
    o->in_context_visit=false;return ok||fail(o);
}
bool marvel_stage01_product_application_dispatch_current(MarvelStage01ProductApplicationOwner*o,uint64_t v,float dt)
{
    MarvelNYNativeCurrentContext c;
    if(!live(o)||!o->handed_off||!o->in_context_visit||v!=o->last_context||v<=o->last_dispatch||
       !read_active(o,&c)||c.kind!=o->contexts->current.kind||c.actual_context!=o->contexts->current.actual_context||
       !o->source->owns_actual_fixed_context_visit(o->source->ctx,&c,v,dt))return fail(o);
    o->last_dispatch=v;
    if(c.kind==MARVEL_NY_NATIVE_STAGE)return marvel_stage01_product_stage_frame_tick(o->stage_frame,v,dt)||fail(o);
    if(c.kind==MARVEL_NY_NATIVE_ILLUSTRATION)
        return (o->source->tick_actual_illustration_prefix(o->source->ctx,&c,v,dt)&&
           marvel_source_story_frontend_illustration_tail(o->frontend,c.actual_context,v))||fail(o);
    return o->source->tick_actual_frontend(o->source->ctx,&c,v,dt)||fail(o);
}
bool marvel_stage01_product_application_request_story(MarvelStage01ProductApplicationOwner*o,const MarvelNYStorySwitch*s,MarvelStage01Id*out)
{return live(o)&&o->handed_off&&o->in_context_visit&&marvel_ny_native_context_request(o->contexts,s,out);}
bool marvel_stage01_product_application_owns_entered(MarvelStage01ProductApplicationOwner*o,MarvelNYStoryContext k,MarvelStage01Id ticket,MarvelStage01Id context)
{return live(o)&&o->handed_off&&marvel_ny_native_context_owns(o->contexts,k,ticket,context);}
bool marvel_stage01_product_application_stage_loading_done(MarvelStage01ProductApplicationOwner*o)
{return live(o)&&o->handed_off&&o->stage->mounted&&marvel_stage01_product_story_launch_loading(o->stage->launch,false);}
