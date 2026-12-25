#include "marvel_original_product_audio_app_root.h"
#include <string.h>
#include <math.h>
static const char original_game_sound_class[]="Paris.Game.System.Audio.GameSoundEventInstance";
enum { ORIGINAL_GAME_SOUND_TYPE_DEF=0x02000081u, ORIGINAL_GAME_CONTEXT_INIT_METHOD=0x0600008fu };
static bool fail(MarvelOriginalProductAudioAppRoot*r){if(r)r->failed=true;return false;}
static bool live(const MarvelOriginalProductAudioAppRoot*r){
    if(!r||!r->prepared||r->failed||!r->app||!r->app->prepared||!r->app->constructor_complete||
       r->app->failed||!r->app->source||!r->provider||!r->provider->prepared||r->provider->failed||
       !r->app->globals||!r->app->globals->constructed||r->app->globals->failed||
       r->provider!=r->app->source->actual_global_provider||r->provider->globals!=r->app->globals||
       r->audio_app!=r->app->source->actual_audio_app||r->audio!=r->app->source->actual_product_audio||
       r->provider->audio!=r->audio||r->messages!=r->app->source->actual_message_system||
       !r->messages||!r->messages->constructed||r->messages->failed||r->messages->saves9!=2||
       r->messages->identity!=r->messages_identity||r->messages->globals!=r->app->globals||
       r->messages->generation!=r->generation||r->app->generation!=r->generation||
       !r->paris||!r->app->source->owns_actual_application(r->app->source->ctx,r->generation))return false;
    return true;
}
static bool bound(const MarvelOriginalProductAudioAppRoot*r){
    return live(r)&&r->audio_app->prepared&&!r->audio_app->failed&&r->audio_app->app==r->app&&
        r->audio_app->audio==r->audio&&r->audio_app->paris==r->paris&&
        r->audio->prepared&&!r->audio->failed&&r->audio->globals==r->app->globals&&
        r->audio->boot==r->app->boot&&r->messages->boot==r->app->boot&&r->messages->audio==r->audio_app&&
        r->app->boot&&r->app->boot->prepared;
}
static bool context_prefix(const MarvelOriginalProductAudioAppRoot*r){
    return live(r)&&r->context_prefix_storage&&!r->boot_config_bound&&r->provider->context_prefix_bound&&
       !r->provider->source_bound&&r->audio_app->prepared&&!r->audio_app->failed&&r->audio_app->context_prefix_storage&&
       r->audio_app->app==r->app&&r->audio_app->audio==r->audio&&r->audio->prepared&&!r->audio->failed&&
       r->audio->globals==r->app->globals&&!r->audio->boot&&!r->messages->boot&&!r->messages->audio&&
       !r->app->boot_prepared&&r->app->boot&&!r->app->boot->prepared&&!r->app->boot->manager.prepared&&
       !r->app->boot->manager.current&&!r->app->boot->manager.worker&&!r->app->boot->manager.request_pending&&
       r->app->globals->initialize_renderer_prefix_complete&&
       !atomic_load_explicit(&r->audio->manager.endpoint_ready,memory_order_acquire)&&
       !atomic_load_explicit(&r->audio->manager.published_events,memory_order_acquire);
}
static bool class_assignment(void*u,const MarvelProductGlobalServices*g,uint64_t class_id){
    MarvelOriginalProductAudioAppRoot*r=u;
    /* Actual original GameContextManager.Init #143 IL 0x11 ldtoken TypeDef
     * 0x81 -> typeof(GameSoundEventInstance), set SoundEventType immediately
     * before base ContextManager.Init. The native actual class factory is
     * the same ProductAudio game_ops that initializes each actual source
     * event instance in the source worker. New identity already issued by
     * the actual native owner but not yet published by it. */
    if((!bound(r)&&!context_prefix(r))||r->class_assigned||r->class_identity||r->actual_game_sound_factory||
       g!=r->app->globals||(!r->provider->source_bound&&!r->provider->context_prefix_bound)||
       !marvel_product_global_services_step_current(g,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
       g->context_audio_class||g->context_targets||g->context_tail||!class_id||
       r->audio->event_class_identity!=class_id||!r->audio->identity||r->audio->identity==class_id||
       r->audio->activated||r->audio->source_class_selected||
       r->audio->game_ops.ctx!=r->audio||!r->audio->game_ops.owns_actual_source_class||
       !r->audio->game_ops.find_actual_player_character||!r->audio->game_ops.find_actual_loc||
       r->audio->manager.created||r->audio->manager.game_instances)return false;
    r->source_class=original_game_sound_class;
    r->source_class_type_def=ORIGINAL_GAME_SOUND_TYPE_DEF;
    r->source_context_init_method=ORIGINAL_GAME_CONTEXT_INIT_METHOD;
    r->actual_game_sound_factory=&r->audio->game_ops;
    r->class_identity=class_id;r->first_source_manager=r->audio->identity;
    r->class_assigned=true;return true;
}
static bool selected(const MarvelOriginalProductAudioAppRoot*r){
    return bound(r)&&r->class_assigned&&r->source_class==original_game_sound_class&&
        r->source_class_type_def==ORIGINAL_GAME_SOUND_TYPE_DEF&&r->source_context_init_method==ORIGINAL_GAME_CONTEXT_INIT_METHOD&&
        r->actual_game_sound_factory==&r->audio->game_ops&&r->audio->identity==r->first_source_manager&&
        r->class_identity==r->audio->event_class_identity&&r->app->globals->context_audio_class==r->class_identity&&
        marvel_original_product_audio_app_owns_class(r->audio_app,r->class_identity);
}
static bool source_audio_message(void*u,const MarvelOriginalAudioSourceMessage*m){
    MarvelOriginalProductAudioAppRoot*r=u;
    return selected(r)&&marvel_original_product_messages_audio(r->messages,m);
}
static bool prepare_root(MarvelOriginalProductAudioAppRoot*r,MarvelStage01ProductApplicationOwner*app,
    MarvelProductParisTick*paris,bool prefix){
    if(!r||r->prepared||r->failed||!app||!app->prepared||!app->constructor_complete||app->boot_prepared||
       !app->source||!app->globals||!app->globals->constructed||app->globals->step_live||
       !app->source->actual_audio_app||app->source->actual_audio_app->prepared||
       !app->source->actual_product_audio||app->source->actual_product_audio->prepared||
       !app->source->actual_message_system||!app->source->actual_message_system->constructed||
       app->source->actual_message_system->audio||app->source->actual_message_system->boot||
       !app->source->actual_global_provider||!app->source->actual_global_provider->ctor_bound||
       app->source->actual_global_provider->source_bound||(!prefix&&!app->source->actual_main_flow)||
       !paris||!app->boot||app->boot->prepared)return false;
    *r=(MarvelOriginalProductAudioAppRoot){.app=app,.provider=app->source->actual_global_provider,
        .audio_app=app->source->actual_audio_app,.audio=app->source->actual_product_audio,
        .messages=app->source->actual_message_system,.paris=paris,.generation=app->generation,
        .messages_identity=app->source->actual_message_system->identity,.prepared=true,.context_prefix_storage=prefix};
    return (live(r)&&marvel_original_product_audio_current_config(&r->config))||fail(r);
}
static MarvelOriginalProductAudioAppOps source_ops(MarvelOriginalProductAudioAppRoot*r){
    return (MarvelOriginalProductAudioAppOps){.ctx=r,.owns_actual_event_class=class_assignment,
        .send_actual_global_audio_message=source_audio_message};
}
bool marvel_original_product_audio_app_root_prepare(MarvelOriginalProductAudioAppRoot*r,MarvelStage01ProductApplicationOwner*app,
    MarvelProductParisTick*paris,const MarvelStage01NativeBootRuntimeConfig*in,MarvelStage01NativeBootRuntimeConfig*out){
    if(!in||!out||!prepare_root(r,app,paris,false))return false;
    MarvelOriginalProductAudioAppOps source=source_ops(r);
    /* No artificial later cinematic/parameter/replacement playback. Actual
     * source app fails closed on any unsupported reached source request.
     * Logo SFX, independent video PCM, first MainMenu music and source
     * scalar native service have their direct genuine production owners. */
    if(!marvel_original_product_audio_app_prepare(r->audio_app,app,paris,r->audio,&r->config,source,in,out)||
       out->audio!=&r->audio->frontend||out->audio_init!=&r->audio->manager||out->logo_order!=&r->audio->logo_order)return fail(r);
    r->boot_config_bound=true;return live(r);
}
bool marvel_original_product_audio_app_root_prepare_context_prefix(MarvelOriginalProductAudioAppRoot*r,
 MarvelStage01ProductApplicationOwner*app,MarvelProductParisTick*paris){
    if(!app||!app->globals||!app->globals->initialize_renderer_prefix_complete||!app->boot||
       !marvel_source_global_boot_renderer_prefix_owns(&app->boot->global)||!prepare_root(r,app,paris,true))return false;
    return (marvel_original_product_audio_app_prepare_context_prefix(r->audio_app,app,paris,r->audio,&r->config,source_ops(r))&&live(r))||fail(r);
}
bool marvel_original_product_audio_app_root_resume_context_prefix(MarvelOriginalProductAudioAppRoot*r,
 const MarvelStage01NativeBootRuntimeConfig*in,MarvelStage01NativeBootRuntimeConfig*out){
    if(!context_prefix(r)||!in||!out||!r->class_assigned||!r->app->globals->initialize_context_prefix_complete||!r->app->source->actual_main_flow||
       r->app->globals->context_audio_class!=r->class_identity||r->audio->identity!=r->first_source_manager||
       r->actual_game_sound_factory!=&r->audio->game_ops||
       !marvel_original_product_audio_app_owns_class(r->audio_app,r->class_identity)||
       !marvel_product_boot_render_registration_owns_derived(r->provider->render,r->class_identity,r->app->globals->context_tail)||
       !marvel_original_product_audio_app_resume_context_prefix(r->audio_app,in,out))return false;
    r->boot_config_bound=true;return live(r);
}
bool marvel_original_product_audio_app_root_worker_init(void*u,uint64_t*out){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_worker_init(r->audio_app,out);
}
bool marvel_original_product_audio_app_root_worker_owns(void*u,uint64_t id){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_worker_owns(r->audio_app,id);
}
bool marvel_original_product_audio_app_root_menu_music(void*u,const char*k){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_menu_music(r->audio_app,k);
}
bool marvel_original_product_audio_app_root_menu_sound(void*u,const char*k){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_menu_sound(r->audio_app,k);
}
bool marvel_original_product_audio_app_root_read_sound_looped(void*u,MarvelCookedBytes n,bool*out){
    MarvelOriginalProductAudioAppRoot*r=u;
    /* Original SoundID.GetIndex #20433 caches only a nonnegative
     * first category index. The exact currently appended list is stable
     * for such indices; negative is retried against real publication.
     * AudioManager.IsSoundLooped #20327 returns false for negative.
     * Reading complete disk metadata is NOT current authored SFX state. */
    if(!out||(!selected(r)&&(!context_prefix(r)||!r->class_assigned||
       r->app->globals->context_audio_class!=r->class_identity||
       !marvel_original_product_audio_app_owns_class(r->audio_app,r->class_identity))))return false;
    *out=false;if(!n.size)return true;
    if(!n.data)return false;int32_t index=-1;
    if(!marvel_original_audio_init_find_current_sfx_bytes(&r->audio->manager,n,&index))return false;
    if(index<0)return true;
    const MarvelOriginalAudioSourceInstance*x;
    if(!marvel_original_audio_init_current_sfx(&r->audio->manager,index,&x))return false;
    *out=x->is_loop;return true;
}
bool marvel_original_product_audio_app_root_fade_music(void*u,float d){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_boot_stop_music(r->audio_app,d);
}
bool marvel_original_product_audio_app_root_outer_tick(void*u,uint64_t v,float d,bool active,bool frame){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_outer_tick(r->audio_app,v,d,active,frame);
}
bool marvel_original_product_audio_app_root_derived_tick(void*u,uint64_t v,float d,const MarvelProductMultiDashOwner*dash){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_audio_app_derived_tick(r->audio_app,v,d,dash);
}
bool marvel_original_product_audio_app_root_language0(void*u){
    MarvelOriginalProductAudioAppRoot*r=u;return bound(r)&&marvel_original_product_messages_language_changed0(r->messages);
}
bool marvel_original_product_audio_app_root_boot_done14(void*u){
    MarvelOriginalProductAudioAppRoot*r=u;return selected(r)&&marvel_original_product_messages_boot_done14(r->messages);
}
bool marvel_original_product_audio_app_root_saving_hud0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*t){
    MarvelOriginalProductAudioAppRoot*r=u;return (bound(r)||context_prefix(r))&&b==r->provider->overlays&&marvel_original_product_messages_saving_hud0(r->messages,b,t);
}
bool marvel_original_product_audio_app_root_owns_saving_hud0(void*u,const MarvelProductBootOverlays*b,const MarvelBootOverlayTree*t){
    MarvelOriginalProductAudioAppRoot*r=u;return (bound(r)||context_prefix(r))&&b==r->provider->overlays&&marvel_original_product_messages_owns_saving_hud0(r->messages,b,t);
}
bool marvel_original_product_audio_app_root_player_2_1(void*u,const MarvelProductPlayerSaveRegistry*s,const MarvelSourcePlayerManager*p,uint64_t id){
    MarvelOriginalProductAudioAppRoot*r=u;return (bound(r)||context_prefix(r))&&s==r->provider->saves&&marvel_original_product_messages_player_2_1(r->messages,s,p,id);
}
bool marvel_original_product_audio_app_root_owns_player_2_1(void*u,const MarvelProductPlayerSaveRegistry*s,const MarvelSourcePlayerManager*p,uint64_t id){
    MarvelOriginalProductAudioAppRoot*r=u;return (bound(r)||context_prefix(r))&&s==r->provider->saves&&marvel_original_product_messages_owns_player_2_1(r->messages,s,p,id);
}
/* Original AudioManagerBase .cctor sets NoSound=false. The only source
 * explicit writes in the actual assemblies are ParamManager.ParseParams
 * (not reached with the proved empty dashboard source launch arguments)
 * and AudioManager.InternalInitialize backend failure. The native source
 * owner does not claim a muted fallback after an actual backend failure.
 * Source getters are MusicVolume * MasterVolume and stored _gameActive. */
bool marvel_original_product_audio_app_root_video_mix(void*u,bool*no_sound,float*final_music,float*factor,float*app_volume){
    MarvelOriginalProductAudioAppRoot*r=u;
    if(!selected(r)||r->app->handed_off||!no_sound||!final_music||!factor||!app_volume||
       !r->provider->platform||!r->provider->platform->prepared||r->provider->platform->failed||
       !r->provider->platform->no_startup_args||r->provider->platform->globals!=r->app->globals||
       !marvel_product_native_platform_ctor_owns(r->provider->platform,MARVEL_CTOR_RENDERER_FLAGS,r->provider->platform->flags)||
       atomic_load_explicit(&r->audio->manager.failed_ready,memory_order_acquire))return false;
    MarvelStage01NativeBootRuntime*b=r->app->boot;
    if(b->session.kind!=MARVEL_BOOT_VIDEO||!b->session.context||b->session.context!=b->session.video_context||
       !b->session.opening.live||b->session.opening.failed||b->session.opening.context!=b->session.context||
       !marvel_boot_context_manager_owns_context(&b->manager,MARVEL_BOOT_VIDEO,b->session.context))return false;
    MarvelOriginalAudioVolumes v;MarvelCookedBytes raw={0};float f;
    if(!marvel_original_audio_init_read_volumes(&r->audio->manager,&v)||
       !marvel_cooked_boot_engine_video_volume_factor(r->app->globals->engine,&f,&raw)||!raw.data||raw.size!=4||
       !isfinite(v.music)||!isfinite(v.master)||!isfinite(f)||v.music<0||v.master<0||f<0)return false;
    *no_sound=false;*final_music=v.music*v.master;*factor=f;*app_volume=v.game_active?1.f:0.f;
    return isfinite(*final_music);
}
