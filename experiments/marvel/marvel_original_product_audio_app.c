#include "marvel_original_product_audio_app.h"
#include "marvel_source_sha256.h"
#include "marvel_product_global_provider.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelOriginalProductAudioApp*a){if(a)a->failed=true;return false;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool str_eq(MarvelCookedBytes a,const char*b){return b&&a.data&&a.size==strlen(b)&&!memcmp(a.data,b,a.size);}
static bool live(MarvelOriginalProductAudioApp*a)
{return a&&a->prepared&&!a->failed&&a->app&&a->app->prepared&&!a->app->failed&&a->app->source&&
 a->physical_source_lock&&a->app->source->actual_product_audio==a->audio&&a->app->globals==a->globals&&a->app->generation==a->generation&&
 a->globals&&a->globals->constructed&&!a->globals->failed&&a->globals->generation==a->generation&&
 a->app->source->owns_actual_application(a->app->source->ctx,a->generation);}
static bool epoch(void*u,const MarvelProductGlobalServices*g,uint64_t n){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->globals==g&&n==a->generation;}
static bool class_selected(void*u,const MarvelProductGlobalServices*g,uint64_t id){MarvelOriginalProductAudioApp*a=u;return epoch(a,g,g->generation)&&id&&
 marvel_product_global_services_step_current(g,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&a->source.owns_actual_event_class(a->source.ctx,g,id);}
static bool native_epoch(void*u,uint64_t g){MarvelOriginalProductAudioApp*a=u;return epoch(a,a->globals,g)&&a->audio&&a->audio->activated&&a->app->boot==a->audio->boot;}
static bool manifest(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 const char*keys[]={"manifest/OriginalAudio.maud","manifest/OriginalAudioMix.mvca","manifest/OriginalAudioLayers.mly","manifest/OriginalAudioVoiceCurves.mcv",
 "manifest/OriginalAudioIdentity.maio","manifest/OriginalAudioDescription.madp","manifest/OriginalLogoOrder.mlgo"};
 MarvelOriginalProductAudioApp*a=u;if(!live(a)||g!=a->generation||!k||!b.data||!b.size)return false;
 for(unsigned i=0;i<7;i++)if(!strcmp(keys[i],k)){
   uint8_t h[32];marvel_source_sha256(b.data,b.size,h);return !memcmp(h,a->package.sha[i],32)&&a->audio->manifest[i].data==b.data&&a->audio->manifest[i].size==b.size;}
 return false;
}
bool marvel_original_product_audio_app_bind_menu(MarvelOriginalProductAudioApp*a){
 if(!live(a)||a->menu_bound||!a->app->source->actual_main_flow)return false;
 MarvelFrontendFlow*f=a->app->source->actual_main_flow;
 if(f->failed||f->audio_pending_setting||f->audio_occurrence_serial||f->audio_source_occurrence_required||f->main_items_initialized)return false;
 f->audio_source_occurrence_required=true;a->menu_bound=true;return true;
}
static bool menu(void*u,const char*k,bool music,MarvelCookedBytes actual){
 MarvelOriginalProductAudioApp*a=u;MarvelCookedBytes source;bool source_music;uint64_t visit=0;
 if(!live(a)||!a->menu_bound||!marvel_original_frontend_audio_setting_source(a->globals->data->menu_source,k,&source_music,&source)||
    music!=source_music||!eq(actual,source)||!marvel_frontend_flow_claim_source_audio(a->app->source->actual_main_flow,k,music,&visit)||
    visit!=a->menu_occurrences+1)return false;
 a->menu_occurrences=visit;return true;
}
static bool cine(void*u,MarvelCookedBytes n,bool m,bool l,bool r,int32_t i){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->app->handed_off&&
 a->source.reached_cinematic_request&&a->source.reached_cinematic_request(a->source.ctx,n,m,l,r,i);}
static bool stop_music(void*u,uint64_t id,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,float d){MarvelOriginalProductAudioApp*a=u;return live(a)&&
 a->source.reached_music_stop&&a->source.reached_music_stop(a->source.ctx,id,e,p,d);}
static bool qualify_replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,float d){
 MarvelOriginalProductAudioApp*a=u;return live(a)&&a->source.qualify_music_replacement&&a->source.qualify_music_replacement(a->source.ctx,e,n,d);}
static bool replacement(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,MarvelCookedBytes n,float d,uint64_t*id){
 MarvelOriginalProductAudioApp*a=u;return live(a)&&a->source.reached_music_replacement&&a->source.reached_music_replacement(a->source.ctx,e,p,n,d,id);}
static bool source_message(void*u,const MarvelOriginalAudioSourceMessage*m){
 MarvelOriginalProductAudioApp*a=u;if(!live(a)||!m||!a->audio->frontend.pending_live||m->source_event_ordinal>=MARVEL_ORIGINAL_PUBLIC_EVENTS)return false;
 const MarvelOriginalAudioSourceInstance*x=a->audio->instances+m->source_event_ordinal;
 if(m->source_event_ordinal>=atomic_load_explicit(&a->audio->manager.published_events,memory_order_acquire)||x->ordinal!=m->source_event_ordinal||
    !x->game_sound_instance||!x->parse_info_complete||!eq(x->source_name,m->sound)||!eq(a->audio->frontend.pending,m->sound))return false;
 if(m->id==25)return !a->audio->message_pending&&!x->onplay_pending;
 if(m->id==29)return a->audio->message_pending&&a->audio->pending_source_ordinal==x->ordinal&&x->onplay_pending&&
    x->duration==m->original_duration&&(eq(x->source_character_name,m->character)||(!x->source_character_name.size&&!m->character.size))&&eq(x->source_bubble_loc,m->loc);
 return false;
}
static bool message(void*u,const MarvelOriginalAudioSourceMessage*m){
 MarvelOriginalProductAudioApp*a=u;if(!source_message(a,m))return false;
 /* Real normal source path must use same original MessageSystem that
  * was already reached by Save9, rather than a separate audio-only bus. */
 return a->source.send_actual_global_audio_message&&a->source.send_actual_global_audio_message(a->source.ctx,m);
}
/* Preserve actual source bus recipients and source tail ownership from
 * caller; only source audio message occurrence itself is direct Wave-owned. */
static bool msg_owns(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.owns_actual_message_system(a->actual_message_ops.ctx,id);}
static bool msg_link(void*u,const MarvelOriginalGlobalAudioLink*l,bool remove){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.owns_actual_link_visit(a->actual_message_ops.ctx,l,remove);}
static bool msg_state(void*u,const MarvelOriginalGlobalAudioLink*l,bool*f,bool*d){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.read_actual_link_state(a->actual_message_ops.ctx,l,f,d);}
static bool msg_should(void*u,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalAudioSourceMessage*m,bool*out){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.source_should_process(a->actual_message_ops.ctx,l,m,out);}
static bool msg_process(void*u,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalAudioSourceMessage*m){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.source_process(a->actual_message_ops.ctx,l,m);}
static bool msg_context(void*u,const MarvelStage01NativeBootRuntime*b,const MarvelStage01NativeBootContextInfo*c){MarvelOriginalProductAudioApp*a=u;return live(a)&&b==a->app->boot&&a->actual_message_ops.owns_actual_context_tail(a->actual_message_ops.ctx,b,c);}
static bool msg_dash(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.owns_actual_multidash_tail(a->actual_message_ops.ctx,id);}
static bool msg_game(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.owns_actual_gameinfo_tail(a->actual_message_ops.ctx,id);}
static bool msg_achievement(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&a->actual_message_ops.owns_actual_achievement_tail(a->actual_message_ops.ctx,id);}
bool marvel_original_product_audio_app_bind_messages(MarvelOriginalProductAudioApp*a,uint64_t id,MarvelOriginalBootAudioMessageOps actual){
 if(!live(a)||a->messages_bound||!a->app->boot||!a->app->boot->prepared||!id||
 !actual.owns_actual_message_system||!actual.owns_actual_link_visit||!actual.read_actual_link_state||!actual.source_should_process||!actual.source_process||
 !actual.owns_actual_context_tail||!actual.owns_actual_multidash_tail||!actual.owns_actual_gameinfo_tail||!actual.owns_actual_achievement_tail)return false;
 a->actual_message_ops=actual;
 MarvelOriginalBootAudioMessageOps bound={.ctx=a,.owns_actual_message_system=msg_owns,.owns_actual_link_visit=msg_link,.owns_actual_source_message=source_message,
 .read_actual_link_state=msg_state,.source_should_process=msg_should,.source_process=msg_process,.owns_actual_context_tail=msg_context,
 .owns_actual_multidash_tail=msg_dash,.owns_actual_gameinfo_tail=msg_game,.owns_actual_achievement_tail=msg_achievement};
 if(!marvel_original_boot_audio_messages_prepare(&a->global_messages,a->globals,a->app->boot,id,bound))return fail(a);
 a->messages_bound=true;return true;
}
static bool outer(void*u,uint64_t visit,float dt,bool active,bool frame){
 MarvelOriginalProductAudioApp*a=u;return live(a)&&marvel_product_paris_tick_owns_audio_visit(a->paris,visit,dt,active,frame);}
static bool in_outer(MarvelOriginalProductAudioApp*a){return live(a)&&a->paris&&marvel_product_paris_tick_owns_audio_visit(a->paris,a->paris->last_outer,a->paris->audio_dt,a->paris->audio_game_active,a->paris->audio_frame_changed)&&
 a->audio->outer.updating&&a->audio->outer.outer==a->paris->last_outer;}
static bool bus(void*u,bool ready,bool changed,float gain){
 MarvelOriginalProductAudioApp*a=u;if(!in_outer(a)||gain!=(a->paris->audio_game_active?1.f:0.f)||a->root_bus_attempts==UINT64_MAX)return false;
 ++a->root_bus_attempts;
 if(!ready){++a->root_bus_unavailable;return true;} /* actual source getBus unavailable before physical prefix */
#ifdef TMNX_MARVEL_AUDIO_EXCLUSIVE_SOURCE_ENDPOINT
 bool physical=false;if(!tmnxAudioProductEndpointRead(&a->audio->frontend,&physical)||!physical)return false;
 if(changed){if(!tmnxAudioProductEndpointRootGain(&a->audio->frontend,gain!=0.f))return false;++a->root_bus_writes;}
 return true;
#else
 return false;
#endif
}
static bool loops(void*u,const MarvelOriginalAudioSourceInstance*x){
 MarvelOriginalProductAudioApp*a=u;return in_outer(a)&&x&&x->is_loop&&!x->is_music&&x->physical_requested&&!x->play_called_this_update&&
 a->source.stop_actual_unreplayed_loop&&a->source.stop_actual_unreplayed_loop(a->source.ctx,x);}
static bool update(void*u,uint64_t visit){
 MarvelOriginalProductAudioApp*a=u;if(!in_outer(a)||visit!=a->paris->last_outer)return false;
 /* Same source update owns actual native PCM service; repeated release
  * callbacks in this synchronous update reprove, not count a second update. */
 if(a->audio->outer.studio_update_inflight)return a->scalar_updates==a->audio->outer.studio_updates;
 if(a->scalar_updates!=a->audio->outer.studio_updates||a->scalar_updates==UINT64_MAX)return false;
 ++a->scalar_updates;return true;
}
/* Original UpdateMusicVolume #20350 updates actual _musicVolParameter
 * Vol_MUS only if current song and initialized; CheatManager.IsActive(3)
 * #13970 in the actual retail assembly is literal false. Master is a
 * separate global parameter. Native scalar projection updates the real
 * same physical voice from these exact logical source volumes. */
static bool current_music_volume(MarvelOriginalProductAudioApp*a,MarvelOriginalScopedMusic*m,bool initial){
 if(!live(a)||!m||a->music_volume_inflight||m!=a->audio->frontend.current_music||
    (m!=&a->audio->frontend.music&&m!=&a->audio->frontend.music_alt)||m==a->audio->frontend.retiring_music)return false;
 MarvelOriginalAudioVolumes v;bool initialized,active;
 if(!marvel_original_audio_init_read_manager(&a->audio->manager,&initialized,&active)||
    !marvel_original_audio_init_read_volumes(&a->audio->manager,&v)||v.game_active!=active)return false;
 if(!initialized)return !initial; /* exact original initialized gate */
 a->music_volume_inflight=true;a->music_volume_initial=initial;
 bool ok=marvel_original_audio_init_write_music_volume(&a->audio->manager,v.music,initial)&&
     marvel_original_scoped_music_update_volume(m);
 a->music_volume_inflight=false;a->music_volume_initial=false;
 if(ok)++a->source_music_volume_updates;
 return ok;
}
static bool initial_music_volume(void*u,const MarvelOriginalAudioInitOwner*owner){
 MarvelOriginalProductAudioApp*a=u;
 if(!live(a)||owner!=&a->audio->manager||!owner->initialized||!owner->initializing||owner->initial_volume_writes!=1||
    a->initial_music_volume_visits||!marvel_original_audio_init_prefix_endpoint(&a->audio->manager)||
    SDL_LockMutex(a->physical_source_lock))return false;
 MarvelOriginalFrontendAudio*f=&a->audio->frontend;
 bool ok=f->prepared&&f->backend&&!f->failed;
 if(ok&&f->current_music){
    MarvelOriginalScopedMusic*m=f->current_music;
    ok=(m==&f->music||m==&f->music_alt)&&m!=f->retiring_music&&
       current_music_volume(a,m,true);
    if(ok)++a->initial_music_volume_song_writes;
 }
 if(ok)++a->initial_music_volume_visits;
 if(SDL_UnlockMutex(a->physical_source_lock))ok=false;
 return ok;
}
static bool parameter(void*u,const MarvelOriginalAudioSourceParameter*p,float v,bool initial){
 MarvelOriginalProductAudioApp*a=u;if(!live(a)||!p||!isfinite(v)||!a->audio->manager.initialized)return false;
 bool actual=false;for(size_t i=0;i<a->audio->manager.global_count;i++)if(p==&a->audio->manager.globals[i].source)actual=true;
 if(!actual||v<p->minimum||v>p->maximum)return false;
 if(str_eq(p->name,"Vol_MUS")){
   MarvelOriginalAudioVolumes x;
   return a->music_volume_inflight&&a->music_volume_initial==initial&&
      a->audio->frontend.current_music&&marvel_original_audio_init_read_volumes(&a->audio->manager,&x)&&v==x.music&&
      (initial?a->audio->manager.initial_volume_writes==1:
       a->app->source->actual_main_flow&&a->app->source->actual_main_flow->audio_pending_claimed&&a->app->source->actual_main_flow->audio_pending_music);
 }
 if(initial){
   MarvelOriginalAudioVolumes x;if(!marvel_original_audio_init_read_volumes(&a->audio->manager,&x))return false;
   if(str_eq(p->name,"Vol_Master"))return v==x.master;
   if(str_eq(p->name,"Vol_SFX"))return v==x.sfx;
   if(str_eq(p->name,"Vol_VO"))return v==x.vo;
   return false;
 }
 return a->source.owns_actual_noninitial_parameter&&a->source.owns_actual_noninitial_parameter(a->source.ctx,p,v);
}
static bool prepare_owner(MarvelOriginalProductAudioApp*a,MarvelStage01ProductApplicationOwner*app,MarvelProductParisTick*paris,
 MarvelOriginalProductAudio*audio,const MarvelOriginalProductAudioConfig*package,MarvelOriginalProductAudioAppOps source,bool prefix){
 if(!a||a->prepared||!app||!app->prepared||!app->globals||!app->globals->constructed||!app->source||
    app->source->actual_product_audio!=audio||!audio||audio->prepared||!paris||!package||!source.owns_actual_event_class||!source.send_actual_global_audio_message)return false;
 *a=(MarvelOriginalProductAudioApp){.app=app,.globals=app->globals,.paris=paris,.audio=audio,.source=source,.package=*package,.generation=app->generation,.prepared=true,.context_prefix_storage=prefix};
 a->physical_source_lock=SDL_CreateMutex();if(!a->physical_source_lock)return fail(a);
 MarvelOriginalProductAudioOps ops={.ctx=a,.owns_actual_boot_epoch=epoch,.owns_actual_audio_class_selection=class_selected,.owns_actual_native_endpoint=native_epoch,
   .owns_actual_manifest=manifest,.reached_menu_request=menu,.reached_cinematic_request=cine,.reached_music_stop=stop_music,.reached_music_replacement=replacement,
   .qualify_music_replacement=qualify_replacement,.send_actual_audio_message=message,.owns_outer_visit=outer,.attempt_actual_root_bus=bus,
   .stop_actual_unreplayed_loop=loops,.owns_actual_scalar_update=update,.update_actual_initial_music_volume=initial_music_volume,.owns_actual_global_parameter=parameter};
 return (live(a)&&marvel_original_product_audio_prepare(audio,a->globals,a->globals->preload,package,ops))||fail(a);
}
static bool boot_config(MarvelOriginalProductAudioApp*a,const MarvelStage01NativeBootRuntimeConfig*incoming,MarvelStage01NativeBootRuntimeConfig*out){
 if(!live(a)||a->boot_config_bound||!incoming||!out||!a->audio->prepared||
    a->audio->boot||a->app->boot_prepared||!a->app->boot||a->app->boot->prepared||
    !marvel_original_product_audio_app_bind_menu(a))return false;
 *out=*incoming;out->audio=&a->audio->frontend;out->audio_init=&a->audio->manager;out->logo_order=&a->audio->logo_order;
 a->boot_config_bound=true;return true;
}
bool marvel_original_product_audio_app_prepare(MarvelOriginalProductAudioApp*a,MarvelStage01ProductApplicationOwner*app,MarvelProductParisTick*paris,
 MarvelOriginalProductAudio*audio,const MarvelOriginalProductAudioConfig*package,MarvelOriginalProductAudioAppOps source,
 const MarvelStage01NativeBootRuntimeConfig*incoming,MarvelStage01NativeBootRuntimeConfig*out){
 if(!incoming||!out)return false;
 return (prepare_owner(a,app,paris,audio,package,source,false)&&boot_config(a,incoming,out))||fail(a);
}
bool marvel_original_product_audio_app_prepare_context_prefix(MarvelOriginalProductAudioApp*a,MarvelStage01ProductApplicationOwner*app,
 MarvelProductParisTick*paris,MarvelOriginalProductAudio*audio,const MarvelOriginalProductAudioConfig*package,MarvelOriginalProductAudioAppOps source){
 if(!app||!app->constructor_complete||app->boot_prepared||!app->boot||app->boot->prepared||app->boot->manager.prepared||
    !app->globals||!app->globals->initialize_renderer_prefix_complete||app->globals->step_live||
    !marvel_source_global_boot_renderer_prefix_owns(&app->boot->global))return false;
 return prepare_owner(a,app,paris,audio,package,source,true);
}
bool marvel_original_product_audio_app_resume_context_prefix(MarvelOriginalProductAudioApp*a,
 const MarvelStage01NativeBootRuntimeConfig*incoming,MarvelStage01NativeBootRuntimeConfig*out){
 if(!live(a)||!a->context_prefix_storage||a->boot_config_bound||a->menu_bound||
    !a->audio->activated||!a->audio->source_class_selected||!a->globals->initialize_context_prefix_complete||
    a->globals->context_audio_class!=a->audio->event_class_identity||!a->globals->context_targets||!a->globals->context_tail||
    !a->globals->receipt[MARVEL_GLOBAL_CONTEXT_MANAGER_INIT]||!a->globals->receipt[MARVEL_GLOBAL_APPLY_DISPLAY_FILTER]||
    !a->globals->receipt[MARVEL_GLOBAL_DLC_INIT]||
    atomic_load_explicit(&a->audio->manager.endpoint_ready,memory_order_acquire)||
    atomic_load_explicit(&a->audio->manager.published_events,memory_order_acquire))return false;
 return boot_config(a,incoming,out)||fail(a);
}
bool marvel_original_product_audio_app_select_class(void*u,uint64_t*out){MarvelOriginalProductAudioApp*a=u;return live(a)&&marvel_original_product_audio_select_class(a->audio,out);}
bool marvel_original_product_audio_app_owns_class(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&marvel_original_product_audio_owns_class(a->audio,id);}
bool marvel_original_product_audio_app_worker_init(void*u,uint64_t*out){MarvelOriginalProductAudioApp*a=u;return live(a)&&marvel_original_product_audio_init_worker(a->audio,out);}
bool marvel_original_product_audio_app_worker_owns(void*u,uint64_t id){MarvelOriginalProductAudioApp*a=u;return live(a)&&marvel_original_product_audio_owns_worker(a->audio,id);}
static bool menu_call(MarvelOriginalProductAudioApp*a,const char*k,bool music){
 if(!live(a)||!a->menu_bound||SDL_LockMutex(a->physical_source_lock))return false;
 bool source_music=false;MarvelCookedBytes n={0};int32_t index=-1,known=-1;
 bool ok=marvel_original_frontend_audio_setting_source(a->globals->data->menu_source,k,&source_music,&n)&&source_music==music;
 if(ok){
    /* Proven known source event in immutable complete original catalog
     * is not permission to play it before original category publication. */
    ok=music?marvel_original_scoped_music_resolve_name(&a->audio->catalog,n,&known):
             marvel_original_audio_find_event(&a->audio->catalog,n,false,&known);
    ok=ok&&known>0;
 }
 if(ok)ok=music?marvel_original_audio_init_find_current_music(&a->audio->manager,n,&index):
                 marvel_original_audio_init_find_current_sfx_bytes(&a->audio->manager,n,&index);
 if(ok&&index<0){
    /* Only genuine early frontend first requests have source current-song
     * null and no physical previous release. Original PlayMusic .2 Stop
     * checks null; sets currentSongLoop, then no matching currently
     * appended row means no Play/Message25/CurrentMusicName. SFX negative
     * original SoundID.GetIndex similarly never calls PlaySound. */
    bool early=!a->app->handed_off&&((music&&!strcmp(k,"PressAnyButtonMusic")&&!a->menu_occurrences)||
        (!music&&!strcmp(k,"PressAnyButtonSound")));
    if(music&&atomic_load_explicit(&a->audio->manager.endpoint_ready,memory_order_acquire)){
       const MarvelOriginalFrontendAudio*f=&a->audio->frontend;
       early=early&&f->prepared&&f->backend&&!f->failed&&!f->current_music&&!f->retiring_music&&!f->pending_live;
    }
    ok=early&&menu(a,k,music,n);
    if(ok){if(music){a->source_current_song_loop=true;++a->menu_unpublished_music;}else ++a->menu_unpublished_sfx;}
 }else if(ok){
    const MarvelOriginalAudioSourceInstance*x=NULL;
    ok=(music?marvel_original_audio_init_current_music(&a->audio->manager,index,&x):marvel_original_audio_init_current_sfx(&a->audio->manager,index,&x))&&
       x&&x->native_handle==known&&eq(x->source_name,n)&&marvel_original_audio_init_prefix_endpoint(&a->audio->manager);
    /* If current event is already published, original Play is reached
     * without an invented complete Audio.Init wait. Any subsequent actual
     * worker UpdateMusicVolume reads same current slot under same lock. */
    if(ok){
       MarvelOriginalScopedMusic*old=music?a->audio->frontend.current_music:NULL;
       bool same=music&&old&&marvel_original_scoped_music_same_request(old,n);
       ok=music?marvel_original_frontend_audio_menu_music(&a->audio->frontend,k):marvel_original_frontend_audio_menu_sound(&a->audio->frontend,k);
       if(ok&&music){
          a->source_current_song_loop=true;
          /* Source same-name + resume branch returns without source
           * UpdateMusicVolume; new original song calls it after field write. */
          if(!same)ok=current_music_volume(a,a->audio->frontend.current_music,false);
       }
    }
 }
 if(SDL_UnlockMutex(a->physical_source_lock))ok=false;return ok||fail(a);
}
bool marvel_original_product_audio_app_menu_music(void*u,const char*k){return menu_call(u,k,true);}
bool marvel_original_product_audio_app_menu_sound(void*u,const char*k){return menu_call(u,k,false);}
bool marvel_original_product_audio_app_outer_tick(void*u,uint64_t visit,float dt,bool active,bool frame){
 MarvelOriginalProductAudioApp*a=u;if(!outer(a,visit,dt,active,frame)||visit<=a->last_outer||SDL_LockMutex(a->physical_source_lock))return fail(a);
 bool ok=marvel_original_product_audio_outer_tick(a->audio,visit,dt,active,frame);
 if(SDL_UnlockMutex(a->physical_source_lock))ok=false;if(!ok)return fail(a);
 a->last_outer=visit;return true;
}

/* Original LogoScreen and VideoContext fade requests occur before the first
 * actual MainMenu.Reset music request. AudioManager.StopMusic reads null
 * _currentMusicInstance and returns. This is distinct from physical video
 * soundtrack playback and from SFX release. No endpoint readiness wait is
 * introduced at the original context switch. */
bool marvel_original_product_audio_app_boot_stop_music(void*u,float d){
    MarvelOriginalProductAudioApp*a=u;
    if(!live(a)||a->app->handed_off||!a->audio->activated||a->audio->boot!=a->app->boot||
       !a->audio->source_class_selected||a->menu_occurrences||!a->audio->boot||SDL_LockMutex(a->physical_source_lock))return false;
    MarvelStage01NativeBootRuntime*b=a->audio->boot;
    MarvelBootContextRequest q={0};bool switching=false;
    bool ok=marvel_boot_context_manager_owns_music_visit(&b->manager,d,&q,&switching);
    if(ok){
        if(q.initial)ok=switching&&b->global.queue_in_flight&&!b->queued;
        else if(q.from==MARVEL_BOOT_LOGO)ok=b->manager.ticking&&
            (switching?q.target==MARVEL_BOOT_VIDEO&&d==.5f:(d==.5f||d==.1f));
        else if(q.from==MARVEL_BOOT_VIDEO)ok=b->manager.ticking&&switching&&q.target==MARVEL_BOOT_MAIN&&d==0;
        else ok=false;
    }
    /* On the real worker before release-publishing endpoint_ready the
     * frontend structure is being initialized; not reading it is required.
     * The same source app has admitted zero actual music occurrences.
     * After publication independently check actual stable physical state. */
    if(ok&&atomic_load_explicit(&a->audio->manager.endpoint_ready,memory_order_acquire)){
        const MarvelOriginalFrontendAudio*f=&a->audio->frontend;
        ok=f->prepared&&f->backend&&!f->failed&&!f->current_music&&!f->retiring_music&&
           !f->music.active&&!f->music_alt.active&&!(f->pending_live&&f->pending_music);
    }
    if(ok)++a->boot_null_music_stops;
    if(SDL_UnlockMutex(a->physical_source_lock))ok=false;
    return ok||fail(a);
}

/* Original GameContextManager.InitializeSoundProperties reached after
 * actual base ContextManager.Tick and the same global MultiDash.Tick.
 * Its own source IsInitialized test is independent of physical endpoint
 * readiness; never promote worker prefix into whole Audio.Init. */
volatile unsigned marvel_original_audio_derived_diagnostic_phase;
volatile unsigned marvel_original_audio_derived_diagnostic_qualify;
static bool derived_current(MarvelOriginalProductAudioApp*a,uint64_t visit,float dt,const MarvelProductMultiDashOwner*d){
    marvel_original_audio_derived_diagnostic_qualify=1;
    if(!live(a)||!d||!visit||a->app->last_context!=visit||!isfinite(dt)||dt<0||
       (marvel_original_audio_derived_diagnostic_qualify=2,!a->app->source->actual_global_provider)||!a->app->source->actual_global_provider->render||
       a->app->source->actual_global_provider->render->dash!=d||
       (marvel_original_audio_derived_diagnostic_qualify=3,!a->globals->context_tail)||!marvel_product_multidash_owns(d)||d->last_visit!=visit||
       (marvel_original_audio_derived_diagnostic_qualify=4,!d->ops->owns_actual_derived_visit(d->ops->ctx,visit,dt)))return false;
    /* Before Story handoff, proof is the exact completed base BootManager
     * Tick. The postboot outer source owns the synchronous context visit. */
    marvel_original_audio_derived_diagnostic_qualify=5;
    return (a->app->boot->manager.last_visit==visit&&!a->app->boot->manager.ticking)||
           (a->app->handed_off&&a->app->in_context_visit);
}
static bool owns_derived_sound(void*u,const MarvelOriginalAudioInitOwner*owner,uint64_t visit){
    MarvelOriginalProductAudioApp*a=u;
    return a&&owner==&a->audio->manager&&a->derived_visit==visit&&
           derived_current(a,visit,a->derived_dt,a->derived_dash);
}
bool marvel_original_product_audio_app_derived_tick(void*u,uint64_t visit,float dt,const MarvelProductMultiDashOwner*d){
    MarvelOriginalProductAudioApp*a=u;
    marvel_original_audio_derived_diagnostic_phase=1;
    if(!derived_current(a,visit,dt,d)||a->derived_visit)return false;
    marvel_original_audio_derived_diagnostic_phase=2;
    if(!a->sound_properties.audio)a->sound_properties=(MarvelOriginalAudioContextSoundProperties){
        .audio=&a->audio->manager,.ctx=a,.owns_actual_visit=owns_derived_sound};
    a->derived_dash=d;a->derived_visit=visit;a->derived_dt=dt;
    marvel_original_audio_derived_diagnostic_phase=3;
    bool ok=marvel_original_audio_context_sound_properties_tick(&a->sound_properties,visit);
    if(ok)marvel_original_audio_derived_diagnostic_phase=100;
    a->derived_dash=NULL;a->derived_visit=0;a->derived_dt=0;
    return ok||fail(a);
}
