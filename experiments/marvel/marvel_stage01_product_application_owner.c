#include "marvel_stage01_product_application_owner.h"
#include "marvel_original_product_message_system.h"
#include "marvel_stage01_product_scene_info.h"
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
{return o&&o->prepared&&o->constructor_complete&&o->boot_prepared&&!o->failed&&o->globals&&o->globals->prepared&&o->globals->constructed&&!o->globals->failed&&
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
static bool boot_inputs(const MarvelStage01ProductApplicationSourceOps*h,const MarvelStage01NativeBootRuntimeOps*boot,
    const MarvelStage01NativeBootRuntimeConfig*config)
{
    return h&&boot&&config&&h->actual_product_audio&&h->actual_audio_app&&h->actual_multidash&&h->actual_main_flow&&h->actual_main_flow->contexts&&
       h->actual_boot_workers&&h->actual_preload_leaves&&h->prepare_boot_after_constructor;
}
static bool postboot_inputs(const MarvelProductGlobalServices*g,const MarvelStage01ProductApplicationSourceOps*h,
    MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,
    MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame)
{
    return g&&h&&c&&s&&so&&sb&&f&&stage&&stage->prepared&&stage->global==g->data&&stage->story==s&&stage->contexts==c&&frame&&
       h->context.read_active&&h->context.fade_original_music&&h->context.switch_active&&h->context.owns_frontend_switch&&
       h->enter_actual_frontend&&h->owns_actual_fixed_context_visit&&h->tick_actual_frontend&&h->tick_actual_illustration_prefix&&
       h->tick_postboot_manager&&h->actual_main_flow&&h->actual_main_flow->contexts==c&&!so->room_intro&&
       (!so->product_stage||so->product_stage==&stage->ops);
}
bool marvel_stage01_product_application_construct_original(MarvelStage01ProductApplicationOwner*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,
    const MarvelStage01ProductApplicationSourceOps*h,uint64_t*serial)
{
    if(!o||o->prepared||o->failed||!g||!g->prepared||g->constructed||!b||b->prepared||!h||!h->ctx||!h->owns_actual_application||
       !h->actual_global_provider||!h->actual_global_provider->prepared||!h->actual_global_provider->source||h->actual_global_provider->failed||
       h->actual_global_provider->globals!=g||g->ops!=&h->actual_global_provider->ops||
       h->actual_global_provider->ctor_bound||h->actual_global_provider->source_bound||
       !h->actual_type_registry||h->actual_type_registry->prepared||!h->actual_message_system||h->actual_message_system->prepared||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].ctx!=h->actual_type_registry||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].visit!=marvel_product_original_types_ctor||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_PLAYER_TYPES].owns!=marvel_product_original_types_owns||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].ctx!=h->actual_type_registry||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].visit!=marvel_product_original_types_ctor||
       h->actual_global_provider->source->ctor[MARVEL_CTOR_SCENE_TYPES].owns!=marvel_product_original_types_owns||
       !h->prepare_global_source_bindings||!serial||serial!=g->serial||!h->owns_actual_application(h->ctx,g->generation))return false;
    *o=(MarvelStage01ProductApplicationOwner){.globals=g,.boot=b,.source=h,.generation=g->generation,.serial=serial,.prepared=true};
    if(!marvel_product_original_types_prepare(h->actual_type_registry,g,g->generation,serial)||
       !marvel_stage01_product_scene_info_bind_type(h->actual_type_registry)||
       !marvel_product_global_provider_bind_ctors(h->actual_global_provider)||
       !h->prepare_global_source_bindings(h->ctx,g)||g->constructed||
       !h->actual_message_system->prepared||h->actual_message_system->globals!=g||
       h->actual_message_system->generation!=g->generation||h->actual_message_system->boot||h->actual_message_system->audio||
       !marvel_product_global_services_construct(g)||!g->constructed||
       !marvel_product_original_types_owns(h->actual_type_registry,MARVEL_CTOR_PLAYER_TYPES,g->ctor[MARVEL_CTOR_PLAYER_TYPES])||
       !marvel_product_original_types_owns(h->actual_type_registry,MARVEL_CTOR_SCENE_TYPES,g->ctor[MARVEL_CTOR_SCENE_TYPES]))return fail(o);
    o->constructor_complete=true;return true;
}
bool marvel_stage01_product_application_initialize_renderer_prefix(MarvelStage01ProductApplicationOwner*o)
{
    MarvelProductGlobalServices*g=o?o->globals:NULL;const MarvelStage01ProductApplicationSourceOps*h=o?o->source:NULL;
    if(!o||!o->prepared||!o->constructor_complete||o->failed||o->boot_prepared||!g||!g->constructed||g->failed||
       !h||!h->actual_global_provider||!h->owns_actual_application(h->ctx,o->generation)||!o->boot||o->boot->prepared||
       o->boot->global.prepared||g->initialize_renderer_prefix_complete)return false;
    if(!marvel_product_global_provider_bind_renderer_prefix(h->actual_global_provider)||
       !marvel_source_global_boot_prepare(&o->boot->global,&g->boot_ops,g->engine,g->game,g->generation)||
       !marvel_source_global_boot_initialize_renderer_prefix(&o->boot->global)||
       !marvel_product_global_services_commit_renderer_prefix(g,&o->boot->global))return fail(o);
    return true;
}
bool marvel_stage01_product_application_initialize_context_prefix(MarvelStage01ProductApplicationOwner*o)
{
    MarvelProductGlobalServices*g=o?o->globals:NULL;const MarvelStage01ProductApplicationSourceOps*h=o?o->source:NULL;
    if(!o||!o->prepared||!o->constructor_complete||o->failed||o->boot_prepared||!g||!g->constructed||g->failed||
       !h||!h->actual_global_provider||!h->owns_actual_application(h->ctx,o->generation)||!o->boot||o->boot->prepared||
       !g->initialize_renderer_prefix_complete||g->initialize_context_prefix_complete||
       !marvel_source_global_boot_renderer_prefix_owns(&o->boot->global)||
       !h->actual_audio_app||!h->actual_audio_app->prepared||h->actual_audio_app->failed||h->actual_audio_app->app!=o||
       h->actual_audio_app->globals!=g||h->actual_audio_app->audio!=h->actual_product_audio)return false;
    if(!marvel_product_global_provider_bind_context_prefix(h->actual_global_provider)||
       !marvel_source_global_boot_initialize_context_prefix(&o->boot->global)||
       !marvel_product_global_services_commit_context_prefix(g,&o->boot->global))return fail(o);
    return true;
}
bool marvel_stage01_product_application_startinit_fonts_prefix(MarvelStage01ProductApplicationOwner*o)
{
 MarvelProductGlobalServices*g=o?o->globals:NULL;const MarvelStage01ProductApplicationSourceOps*h=o?o->source:NULL;
 if(!o||!o->prepared||!o->constructor_complete||o->failed||o->boot_prepared||!g||!g->constructed||g->failed||
    !h||!h->actual_global_provider||!h->owns_actual_application(h->ctx,o->generation)||!o->boot||o->boot->prepared||
    !g->initialize_context_prefix_complete||g->start_prefix_complete||!marvel_source_global_boot_context_prefix_owns(&o->boot->global))return false;
 if(!marvel_product_global_provider_bind_start_prefix(h->actual_global_provider)||
    !marvel_source_global_boot_start_prefix(&o->boot->global)||
    !marvel_product_global_services_commit_start_prefix(g,&o->boot->global))return fail(o);
 return true;
}
bool marvel_stage01_product_application_prepare_native_boot(MarvelStage01ProductApplicationOwner*o,
    const MarvelStage01NativeBootRuntimeOps*boot,const MarvelStage01NativeBootRuntimeConfig*config)
{
    MarvelProductGlobalServices*g=o?o->globals:NULL;const MarvelStage01ProductApplicationSourceOps*h=o?o->source:NULL;
    if(!o||!o->prepared||!o->constructor_complete||o->boot_prepared||o->failed||!g||!g->constructed||g->failed||
       g->generation!=o->generation||g->serial!=o->serial||!o->boot||o->boot->prepared||
       !boot_inputs(h,boot,config)||!h->owns_actual_application(h->ctx,o->generation)||
       !h->actual_global_provider->ctor_bound||h->actual_global_provider->source_bound||
       h->actual_global_provider->audio!=h->actual_product_audio||
       h->actual_boot_workers->prepared||h->actual_preload_leaves->ready||
       (h->actual_audio_app->prepared!=g->initialize_context_prefix_complete)||
       (o->contexts&&o->contexts!=h->actual_main_flow->contexts))return false;
    o->contexts=h->actual_main_flow->contexts; /* same eventual ContextOwner storage, not prematurely attached */
    if(!h->prepare_boot_after_constructor(h->ctx,g,config,&o->boot_config)||
       !h->actual_audio_app->prepared||h->actual_audio_app->failed||h->actual_audio_app->app!=o||
       h->actual_audio_app->globals!=g||h->actual_audio_app->audio!=h->actual_product_audio||
       !marvel_product_global_provider_bind_source(h->actual_global_provider)||!owners(o)||
       (h->actual_preload_leaves->global->source_lazy_reserved&&!h->bind_actual_preloaded_players))return fail(o);
    o->boot_ops=*boot;o->boot_ops.global=g->boot_ops;
    if(!marvel_stage01_native_boot_runtime_prepare(o->boot,&o->boot_ops,&o->boot_config,g->engine,g->game,g->generation,o->serial)||
       !marvel_original_product_audio_bind_boot(h->actual_product_audio,o->boot)||
       !marvel_original_product_messages_bind_audio(h->actual_message_system,h->actual_audio_app,o->boot))return fail(o);
    o->boot_prepared=true;return live(o)||fail(o);
}
bool marvel_stage01_product_application_bind_postboot_context(MarvelStage01ProductApplicationOwner*o,
    MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,
    MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame)
{
    if(!o||!o->prepared||!o->constructor_complete||o->failed||o->postboot_bound||o->handed_off||o->in_context_visit||
       !postboot_inputs(o->globals,o->source,c,s,so,sb,f,stage,frame)||(o->contexts&&o->contexts!=c)||
       !o->source->owns_actual_application(o->source->ctx,o->generation))return false;
    o->contexts=c;o->story=s;o->story_ops=so;o->story_buffers=sb;o->frontend=f;o->stage=stage;o->stage_frame=frame;
    so->product_stage=&stage->ops;
    o->context_ops=(MarvelNYNativeContextOps){o,read_active,fade,switch_ctx,reached,switch_owns};
    o->postboot_bound=true;return true;
}
bool marvel_stage01_product_application_prepare_after_constructor(MarvelStage01ProductApplicationOwner*o,
    const MarvelStage01NativeBootRuntimeOps*boot,const MarvelStage01NativeBootRuntimeConfig*config,MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,
    MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame)
{
    return o&&boot_inputs(o->source,boot,config)&&
       marvel_stage01_product_application_bind_postboot_context(o,c,s,so,sb,f,stage,frame)&&
       marvel_stage01_product_application_prepare_native_boot(o,boot,config);
}
bool marvel_stage01_product_application_prepare(MarvelStage01ProductApplicationOwner*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,
    const MarvelStage01NativeBootRuntimeOps*boot,const MarvelStage01NativeBootRuntimeConfig*config,MarvelNYNativeContextOwner*c,MarvelNYStoryStartup*s,
    MarvelNYStoryOps*so,MarvelNYStoryBuffers*sb,MarvelSourceStoryFrontend*f,MarvelStage01ProductStageContextOwner*stage,MarvelStage01ProductStageFrame*frame,
    const MarvelStage01ProductApplicationSourceOps*h,uint64_t*serial)
{
    return boot_inputs(h,boot,config)&&postboot_inputs(g,h,c,s,so,sb,f,stage,frame)&&
       marvel_stage01_product_application_construct_original(o,g,b,h,serial)&&
       marvel_stage01_product_application_prepare_after_constructor(o,boot,config,c,s,so,sb,f,stage,frame);
}
bool marvel_stage01_product_application_read_init(void*u,bool*out,bool*initializing)
{
 MarvelStage01ProductApplicationOwner*o=u;
 if(!live(o)||!out||!initializing||(o->boot->global.initialized&&o->source->bind_actual_preloaded_players&&!o->preloaded_players_bound))return false;
 *out=o->boot->global.initialized;*initializing=o->boot->global.initializing;return true;
}
bool marvel_stage01_product_application_start_init(void*u)
{MarvelStage01ProductApplicationOwner*o=u;return (live(o)&&marvel_stage01_native_boot_runtime_start(o->boot))||fail(o);}
bool marvel_stage01_product_application_finish_init(void*u)
{
 MarvelStage01ProductApplicationOwner*o=u;bool done=false;
 if(!live(o)||!marvel_stage01_native_boot_runtime_finish_init(o->boot,&done))return fail(o);
 if(done&&o->source->bind_actual_preloaded_players){
    if(o->preloaded_players_bound||!o->boot->global.initialized||
       !o->boot->global.receipts[MARVEL_GLOBAL_LOAD_ALL_SAVES]||
       !o->source->bind_actual_preloaded_players(o->source->ctx,o->globals))return fail(o);
    o->preloaded_players_bound=true;
 }
 return true;
}
static bool ready_main(const MarvelStage01NativeBootRuntime*b)
{return b&&b->manager.current_kind==MARVEL_BOOT_MAIN&&b->manager.loading_state==5&&!b->manager.worker&&!b->manager.request_pending&&
       !b->manager.just_done_loading&&gContextFade.state==FADER_FADED_IN&&!gContextFade.requestFadeOut;}
volatile unsigned marvel_app_context_diagnostic_phase;
static bool derived_context(MarvelStage01ProductApplicationOwner*o,uint64_t visit,float dt)
{
    marvel_app_context_diagnostic_phase=10;
    bool editor=true;
    const MarvelStage01ProductApplicationSourceOps*h=o->source;
    const MarvelProductGlobalProvider*p=h->actual_global_provider;
    /* Original GameContextManager.Tick #145: after actual base Tick,
       noneditor _multiDash.Context.Tick, then AudioManager.IsInitialized
       and one-shot InitializeSoundProperties. No extra fixed Tick. */
    return live(o)&&p&&p->singletons&&p->singletons->ops&&p->singletons->ops->read_actual_editor_mode&&
       p->singletons->ops->read_actual_editor_mode(p->singletons->ops->ctx,&editor)&&!editor&&
       p->render&&p->render->dash==h->actual_multidash&&
       (marvel_app_context_diagnostic_phase=11,marvel_product_multidash_tick_closed(h->actual_multidash,visit,dt))&&
       (marvel_app_context_diagnostic_phase=12,marvel_original_product_audio_app_derived_tick(h->actual_audio_app,visit,dt,h->actual_multidash));
}
bool marvel_stage01_product_application_context_tick(MarvelStage01ProductApplicationOwner*o,uint64_t v,float dt)
{
    marvel_app_context_diagnostic_phase=1;
    if(!live(o)||o->in_context_visit||!v||v<=o->last_context||!isfinite(dt)||dt<0)return fail(o);
    o->last_context=v;
    if(!o->handed_off){
        marvel_app_context_diagnostic_phase=2;
        if(!marvel_stage01_native_boot_runtime_tick(o->boot,v,dt)||!derived_context(o,v,dt))return fail(o);
        marvel_app_context_diagnostic_phase=100;
        if(!ready_main(o->boot)||!o->postboot_bound)return true;
        /* The current original Main stays with the native boot owner
           until actual same Context/Story/Stage providers are registered.
           No guessed transition, fake selected roster or forced input. */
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
    const bool ok=o->source->tick_postboot_manager(o->source->ctx,o->contexts,v,dt)&&derived_context(o,v,dt);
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
