#include "marvel_product_global_provider.h"
#include <string.h>
static bool fail(MarvelProductGlobalProvider*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductGlobalProvider*p){return p&&p->prepared&&!p->failed&&p->globals&&p->source;}
static bool owns_epoch(void*u,uint64_t g){MarvelProductGlobalProvider*p=u;return live(p)&&g&&p->source->owns_actual_application(p->source->ctx,g);}
static bool ctor_visit(void*u,MarvelProductCtorStep s,MarvelCookedBytes bytes,uint64_t*out){
 MarvelProductGlobalProvider*p=u;if(!live(p)||!p->ctor_bound||!out||!marvel_product_global_services_ctor_current(p->globals,s)||s>=MARVEL_CTOR_COUNT)return false;
 if(marvel_product_native_platform_ctor_supports(s))return marvel_product_native_platform_ctor_visit(p->platform,s,bytes,out);
 if(marvel_product_settings_ctor_supports(s))return marvel_product_settings_ctor_visit(p->settings,s,bytes,out);
 const MarvelProductCtorLeaf*l=p->source->ctor+s;return l->visit&&l->owns&&l->visit(l->ctx,s,bytes,out)&&*out&&l->owns(l->ctx,s,*out);
}
static bool ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){
 MarvelProductGlobalProvider*p=u;if(!live(p)||!p->ctor_bound||!id||s>=MARVEL_CTOR_COUNT)return false;
 if(marvel_product_native_platform_ctor_supports(s))return marvel_product_native_platform_ctor_owns(p->platform,s,id);
 if(marvel_product_settings_ctor_supports(s))return marvel_product_settings_ctor_owns(p->settings,s,id);
 const MarvelProductCtorLeaf*l=p->source->ctor+s;return l->owns&&l->owns(l->ctx,s,id);
}
static bool settings_id(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&p->source->read_settings_identity(p->source->ctx,out);}
static bool renderer_prefix(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->renderer_prefix_bound)&&marvel_product_boot_render_registration_prefix(p->render,out);}
static bool renderer_tail(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->renderer_prefix_bound)&&marvel_product_boot_render_registration_tail(p->render,out);}
static bool renderer_owns(void*u,uint64_t a,uint64_t b,uint64_t c){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->renderer_prefix_bound)&&marvel_product_boot_render_registration_owns_init(p->render,a,b,c);}
static bool audio_class(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->context_prefix_bound)&&marvel_original_product_audio_select_class(p->audio,out);}
static bool ctx_targets(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->context_prefix_bound)&&marvel_product_boot_render_registration_targets(p->render,out);}
static bool ctx_targets_owns(void*u,uint64_t id){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->context_prefix_bound)&&marvel_product_boot_render_registration_owns_targets(p->render,id);}
static bool ctx_tail(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->context_prefix_bound)&&marvel_product_boot_render_registration_derived(p->render,out);}
static bool ctx_owns(void*u,uint64_t a,uint64_t t){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->context_prefix_bound)&&marvel_original_product_audio_owns_class(p->audio,a)&&marvel_product_boot_render_registration_owns_derived(p->render,a,t);}
static bool character(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&marvel_product_source_character_singleton(p->singletons,out);}
static bool player(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&marvel_product_source_player_singleton(p->singletons,out);}
static bool character_init(void*u,uint64_t id,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&marvel_product_source_character_init(p->singletons,id,out);}
static bool character_owns(void*u,uint64_t id,uint64_t receipt){MarvelProductGlobalProvider*p=u;return live(p)&&marvel_product_source_character_owns_init(p->singletons,id,receipt);}
static bool branches(void*u,bool*online,size_t*debug){
 MarvelProductGlobalProvider*p=u;MarvelCookedBytes raw={0};return live(p)&&(p->source_bound||p->start_prefix_bound)&&online&&debug&&
 marvel_cooked_boot_engine_has_online_multiplayer(p->globals->engine,online,&raw)&&raw.size==1&&p->local->ops->source_debug_pack_count(p->local->ops->ctx,debug);
}
static bool packs(void*u,bool*out){MarvelProductGlobalProvider*p=u;return live(p)&&(p->source_bound||p->start_prefix_bound)&&marvel_product_local_services_read_packs_enabled(p->local,out);}
static bool cursor_load(MarvelProductGlobalProvider*p,uint64_t*out){
 MarvelCookedBytes raw={0};if(p->cursor_ready||!marvel_cooked_boot_engine_cursor(p->globals->engine,&p->cursor_key,&raw)||!raw.data||!p->cursor_key.size||
 !p->source->owns_actual_cursor_visit(p->source->ctx,p->platform->renderer,p->cursor_key)||
 !marvel_product_frontend_anim_acquire(p->globals->frontend,p->cursor_key,(MarvelCookedBytes){0},0,&p->cursor_lease)||
 !p->cursor_lease.view||!marvel_product_frontend_anim_owns(p->globals->frontend,p->cursor_key,&p->cursor_lease))return fail(p);
 /* Original Renderer.SetCursorPath allocates actual Animator2d then
  * set_AnimationSetPath: disable audio, LoadAnimationData, SetAnimationData
  * and restore. Source message owner and any reached first frame real. */
 animatorInit(&p->cursor,p->cursor_lease.view);const AnimMarvelMessageOps*m=p->source->cursor_actual_messages(p->source->ctx,&p->cursor);
 if(!m||!animatorBindMarvelMessages(&p->cursor,m)||!animatorRequireMarvelClip(&p->cursor,0))return fail(p);
 p->cursor.audioOff=true;animatorSetData(&p->cursor,p->cursor_lease.view);p->cursor.audioOff=false;
 if(animatorMarvelMessageFault(&p->cursor)||!marvel_product_global_services_identity_begin(p->globals))return fail(p);
 bool ok=*p->globals->serial<UINT64_MAX;if(ok)p->cursor_id=++*p->globals->serial;
 if(!marvel_product_global_services_identity_end(p->globals)||!ok)return fail(p);
 p->cursor_ready=true;*out=p->cursor_id;return true;
}
static bool cursor_owns(MarvelProductGlobalProvider*p,uint64_t id){return live(p)&&p->cursor_ready&&id&&id==p->cursor_id&&
 p->cursor.set==p->cursor_lease.view&&!animatorMarvelMessageFault(&p->cursor)&&marvel_product_frontend_anim_owns(p->globals->frontend,p->cursor_key,&p->cursor_lease);}
bool marvel_product_global_provider_cursor_hidden(const MarvelProductGlobalProvider*p){
 /* Actual Renderer.RenderCursor returns before position/render when
  * original Engine.MenuAllowMouse=false. No fabricated mouse edge. */
 return p&&cursor_owns((MarvelProductGlobalProvider*)p,p->cursor_id)&&!p->globals->data->engine.menu_allow_mouse;
}
static const char spawn_key[]="SpawnSequences\\SpawnSequences";
static MarvelCookedBytes skey(void){return (MarvelCookedBytes){(const uint8_t*)spawn_key,sizeof spawn_key-1};}
static bool spawn_next(void*u,uint64_t*out){
 MarvelProductGlobalProvider*p=u;if(!live(p)||!out||!marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST)||
    !marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->globals->serial<UINT64_MAX;if(ok)*out=++*p->globals->serial;
 return marvel_product_global_services_identity_end(p->globals)&&ok;
}
static bool spawn_owns(MarvelProductGlobalProvider*p,uint64_t id){
 return live(p)&&p->spawn&&id&&id==p->spawn->lease&&p->spawn->source_generation==p->globals->generation&&
 p->spawn->catalog.source.data==p->spawn_source.data&&p->spawn->catalog.source.size==p->spawn_source.size&&p->spawn_ops->owns_source(p->spawn_ops->ctx,skey(),p->spawn_source,p->globals->generation);
}
static bool external(void*u,MarvelSourceGlobalBootStep s,uint64_t*out){
 MarvelProductGlobalProvider*p=u;if(!live(p)||(!p->source_bound&&!(p->renderer_prefix_bound&&s==MARVEL_GLOBAL_ENGINE_INITIALIZE)&&!(p->context_prefix_bound&&s==MARVEL_GLOBAL_APPLY_DISPLAY_FILTER)&&!(p->start_prefix_bound&&(s==MARVEL_GLOBAL_PLATFORM_INIT||s==MARVEL_GLOBAL_CURSOR)))||
 !out||!marvel_product_global_services_step_current(p->globals,s))return false;
 switch(s){
 case MARVEL_GLOBAL_ENGINE_INITIALIZE:return marvel_product_engine_initialize_visit(&p->engine_initialize,out);
 case MARVEL_GLOBAL_APPLY_DISPLAY_FILTER:{int mode=-1;if(!marvel_product_settings_display_filter(&p->platform->settings,&mode)||mode<0||
    !marvel_original_boot_display_filter(&p->render->composition,(unsigned)mode))return false;*out=p->platform->renderer;return *out!=0;}
 case MARVEL_GLOBAL_PLATFORM_INIT:return marvel_product_native_platform_init(p->platform,p->controllers,out);
 case MARVEL_GLOBAL_CURSOR:return cursor_load(p,out);
 case MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST:
    if(SDL_AtomicGet(&p->spawn_published)||p->spawn->lease||!marvel_stage01_product_global_content_read(p->globals->content,skey(),4u*1024u*1024u,&p->spawn_source)||
       !marvel_native_spawn_sequence_load_source_identity(p->spawn,p->spawn_ops,skey(),p->spawn_source,p->globals->generation,p,spawn_next))return false;
    *out=p->spawn->lease;if(!spawn_owns(p,*out))return fail(p);
    /* Actual original Load singleton now published. Custom Setup worker
     * observes release/acquire before reading typed list/lease/source. */
    SDL_AtomicSet(&p->spawn_published,1);return true;
 default:return false; /* no service catch-all */
 }
}
static bool external_owns(void*u,MarvelSourceGlobalBootStep s,uint64_t id){
 MarvelProductGlobalProvider*p=u;if(!live(p)||(!p->source_bound&&!(p->renderer_prefix_bound&&s==MARVEL_GLOBAL_ENGINE_INITIALIZE)&&!(p->context_prefix_bound&&s==MARVEL_GLOBAL_APPLY_DISPLAY_FILTER)&&!(p->start_prefix_bound&&(s==MARVEL_GLOBAL_PLATFORM_INIT||s==MARVEL_GLOBAL_CURSOR)))||!id)return false;
 switch(s){
 case MARVEL_GLOBAL_ENGINE_INITIALIZE:return marvel_product_engine_initialize_owns(&p->engine_initialize,id);
 case MARVEL_GLOBAL_APPLY_DISPLAY_FILTER:{int mode=-1;return id==p->platform->renderer&&p->render->composition.filter_applied&&
    marvel_product_settings_display_filter(&p->platform->settings,&mode)&&mode>=0&&p->render->composition.display_filter==(unsigned)mode;}
 case MARVEL_GLOBAL_PLATFORM_INIT:return marvel_product_native_platform_owns_init(p->platform,id);
 case MARVEL_GLOBAL_CURSOR:return cursor_owns(p,id);
 case MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST:return SDL_AtomicGet(&p->spawn_published)!=0&&spawn_owns(p,id);
 default:return false;
 }
}
static bool animation_id(void*u,uint64_t*out){MarvelProductGlobalProvider*p=u;return live(p)&&p->source->read_actual_animation_message_singleton(p->source->ctx,out);}
bool marvel_product_global_provider_prepare(MarvelProductGlobalProvider*p,const MarvelProductGlobalProviderOps*o,MarvelProductGlobalServices*g,
 MarvelProductNativePlatformCtor*platform,MarvelProductSettingsCtor*settings,MarvelProductPlatformController*controllers,MarvelProductBootRenderRegistration*render,
 MarvelOriginalProductAudio*audio,MarvelProductSourceSingletons*singletons,MarvelProductPlayerSaveRegistry*saves,MarvelProductLocalServices*local,
 MarvelProductBootOverlays*overlays,MarvelProductAchievementOwner*achievements,MarvelProductDebugOwner*debug,MarvelProductAnimationMessageOwner*anim,
 const MarvelProductAnimationMessageOwnerOps*anim_ops,MarvelProductAttackLoadOwner*attack,MarvelNativeSpawnSequenceOwner*spawn,const MarvelNativeSpawnSequenceOps*spawn_ops){
 if(!p||p->prepared||!o||!g||!platform||!settings||!controllers||!render||!audio||!singletons||!saves||!local||!overlays||!achievements||!debug||!anim||!anim_ops||!attack||!spawn||!spawn_ops||!spawn_ops->owns_source||
 !o->owns_actual_application||!o->read_settings_identity||!o->read_actual_animation_message_singleton||!o->owns_actual_cursor_visit||!o->cursor_actual_messages)return false;
 for(unsigned i=0;i<MARVEL_CTOR_COUNT;++i)if(!marvel_product_native_platform_ctor_supports((MarvelProductCtorStep)i)&&!marvel_product_settings_ctor_supports((MarvelProductCtorStep)i)&&(!o->ctor[i].visit||!o->ctor[i].owns))return false;
 *p=(MarvelProductGlobalProvider){.source=o,.globals=g,.platform=platform,.settings=settings,.controllers=controllers,.render=render,.audio=audio,.singletons=singletons,.saves=saves,.local=local,.overlays=overlays,.achievements=achievements,.debug=debug,.animation_message=anim,.animation_ops=anim_ops,.attack=attack,.spawn=spawn,.spawn_ops=spawn_ops,.prepared=true};
 p->ops=(MarvelProductGlobalServicesOps){.ctx=p,.owns_epoch=owns_epoch,.ctor_visit=ctor_visit,.owns_ctor=ctor_owns,.read_settings_identity=settings_id,.visit_external=external,.owns_external=external_owns,
 .renderer_init_prefix=renderer_prefix,.renderer_init_tail=renderer_tail,.owns_renderer_init=renderer_owns,.character_singleton=character,.player_singleton=player,
 .character_noneditor_init=character_init,.owns_character_init=character_owns,.read_boot_branches=branches,.read_asset_pack_enabled=packs,
 .game_context_init_audio_event_class=audio_class,.context_manager_init_render_targets=ctx_targets,.owns_context_manager_init_render_targets=ctx_targets_owns,
 .game_context_init_tail=ctx_tail,.owns_game_context_init=ctx_owns};
 return true;
}
bool marvel_product_global_provider_bind_ctors(MarvelProductGlobalProvider*p){
 if(!live(p)||p->ctor_bound||!p->globals->prepared||p->globals->constructed||p->globals->ops!=&p->ops||
 !marvel_product_native_platform_ctor_prepare(p->platform,p->globals)||!marvel_product_settings_ctor_prepare(p->settings,p->globals))return fail(p);
 p->ctor_bound=true;return true;
}
bool marvel_product_global_provider_bind_renderer_prefix(MarvelProductGlobalProvider*p)
{
 if(!live(p)||!p->ctor_bound||p->renderer_prefix_bound||p->source_bound||!p->globals->constructed||p->globals->step_live||
    !p->render->prepared||p->render->globals!=p->globals||!p->local->prepared||p->local->failed||
    p->engine_initialize.prepared)return fail(p);
 if(p->globals->local?p->globals->local!=p->local:!marvel_product_global_services_bind_local(p->globals,p->local))return fail(p);
 if(!marvel_product_engine_initialize_prepare(&p->engine_initialize,p->globals,p->platform))return fail(p);
 p->renderer_prefix_bound=true;return true;
}
bool marvel_product_global_provider_bind_context_prefix(MarvelProductGlobalProvider*p)
{
 if(!live(p)||!p->ctor_bound||!p->renderer_prefix_bound||p->context_prefix_bound||p->source_bound||!p->globals->constructed||
    !p->globals->initialize_renderer_prefix_complete||p->globals->initialize_context_prefix_complete||p->globals->step_live||
    !p->render->prepared||p->render->globals!=p->globals||!p->audio->prepared||p->audio->globals!=p->globals||
    !p->overlays->source_order||!p->singletons->prepared||p->singletons->globals!=p->globals||
    !p->saves->prepared||p->saves->globals!=p->globals)return fail(p);
 if(p->globals->overlays?p->globals->overlays!=p->overlays:!marvel_product_global_services_bind_context_prefix(p->globals,p->overlays))return fail(p);
 if(p->globals->source_singletons?p->globals->source_singletons!=p->singletons:!marvel_product_global_services_bind_singletons(p->globals,p->singletons))return fail(p);
 if(p->globals->data->player_saves?p->globals->data->player_saves!=p->saves:!marvel_stage01_product_global_bind_player_saves(p->globals->data,p->saves))return fail(p);
 if(!p->overlays->source_context_state&&p->render->boot->source_context_state&&
    !marvel_product_boot_overlays_bind_context_state(p->overlays,p->render->boot->source_context_state))return fail(p);
 p->context_prefix_bound=true;return true;
}
bool marvel_product_global_provider_bind_start_prefix(MarvelProductGlobalProvider*p)
{
 if(!live(p)||!p->ctor_bound||!p->renderer_prefix_bound||!p->context_prefix_bound||p->start_prefix_bound||p->source_bound||
    !p->globals->constructed||p->globals->step_live||!p->globals->initialize_context_prefix_complete||p->globals->start_prefix_complete||
    !p->debug->prepared||p->debug->failed||!p->globals->debug_font_spec||!p->globals->source_singletons||
    p->globals->source_singletons!=p->singletons||!p->globals->local||!p->globals->overlays||!p->audio->source_class_selected)return fail(p);
 if(p->globals->debug?p->globals->debug!=p->debug:
    !marvel_product_global_services_bind_debug_animation(p->globals,p->debug,p->animation_message,p->animation_ops,animation_id))return fail(p);
 p->start_prefix_bound=true;return true;
}
bool marvel_product_global_provider_bind_source(MarvelProductGlobalProvider*p){
 if(!live(p)||!p->ctor_bound||p->source_bound||!p->globals->constructed||p->globals->step_live||
 !p->singletons->prepared||p->singletons->globals!=p->globals||!p->saves->prepared||p->saves->globals!=p->globals||
 !p->render->prepared||p->render->globals!=p->globals||!p->audio->prepared||p->audio->globals!=p->globals||
 !p->overlays->source_order||!p->attack->prepared||p->attack->globals!=p->globals||
 (p->globals->local?p->globals->local!=p->local:!marvel_product_global_services_bind_local(p->globals,p->local))||
 (p->globals->achievements?(p->globals->overlays!=p->overlays||p->globals->achievements!=p->achievements):!marvel_product_global_services_bind_source_extras(p->globals,p->overlays,p->achievements))||
 ((p->globals->debug||p->globals->animation_message)?(p->globals->debug!=p->debug||p->globals->animation_message!=p->animation_message||p->globals->animation_message_ops!=p->animation_ops||p->globals->read_actual_animation_message_singleton!=animation_id):!marvel_product_global_services_bind_debug_animation(p->globals,p->debug,p->animation_message,p->animation_ops,animation_id))||
 (p->globals->source_singletons?p->globals->source_singletons!=p->singletons:!marvel_product_global_services_bind_singletons(p->globals,p->singletons))||
 (p->globals->data->player_saves?p->globals->data->player_saves!=p->saves:!marvel_stage01_product_global_bind_player_saves(p->globals->data,p->saves))||
 (p->globals->attack_load?p->globals->attack_load!=p->attack:!marvel_product_global_services_bind_attack_load(p->globals,p->attack)))return fail(p);
 if(p->start_prefix_bound&&!p->globals->start_prefix_complete)return fail(p);
 if(p->context_prefix_bound&&!p->globals->initialize_context_prefix_complete)return fail(p);
 if(p->renderer_prefix_bound){
    if(!p->globals->initialize_renderer_prefix_complete||!marvel_product_engine_initialize_owns(&p->engine_initialize,p->globals->receipt[MARVEL_GLOBAL_ENGINE_INITIALIZE]))return fail(p);
 }else if(!marvel_product_engine_initialize_prepare(&p->engine_initialize,p->globals,p->platform))return fail(p);
 if(!p->overlays->source_context_state&&p->render->boot->source_context_state&&
    !marvel_product_boot_overlays_bind_context_state(p->overlays,p->render->boot->source_context_state))return fail(p);
 p->source_bound=true;return true;
}
bool marvel_product_global_provider_read_singleton(void*u,MarvelOriginalPreloadRole role,bool*out){
 MarvelProductGlobalProvider*p=u;if(!live(p)||!p->source_bound||!out)return false;
 if(role==MARVEL_PRELOAD_ATTACK_LIST)return marvel_product_attack_load_read_published(p->attack,out);
 if(role==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST){*out=SDL_AtomicGet(&p->spawn_published)!=0;return !*out||spawn_owns(p,p->spawn->lease);}
 return false;
}
