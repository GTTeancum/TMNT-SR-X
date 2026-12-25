#include "marvel_product_boot_occurrence_root.h"
#include <string.h>
static bool root(const MarvelProductBootOccurrenceRoot*r)
{
 if(!r||!r->prepared||!r->app||!r->app->constructor_complete||r->app->failed||!r->app->source||
    !r->app->globals||r->app->globals->failed||!r->app->globals->constructed||
    !r->owns_actual_root(r->actual_root,r->app)||r->process->globals!=r->app->globals||r->process->boot!=r->app->boot||
    r->disc->globals!=r->app->globals||r->disc->process!=r->process||r->disc->boot!=r->app->boot||
    r->app->source->actual_boot_workers!=r->workers||r->app->source->actual_audio_app!=r->audio->audio_app)return false;
 return true;
}
static bool step(const MarvelProductBootOccurrenceRoot*r,MarvelSourceGlobalBootStep v)
{return root(r)&&marvel_product_global_services_step_current(r->app->globals,v);}
static bool path(MarvelCookedBytes k,const char*s)
{
 if(!k.data||!s||k.size!=strlen(s))return false;
 for(size_t i=0;i<k.size;++i){char a=(char)k.data[i],b=s[i];if(a=='\\')a='/';if(b=='\\')b='/';if(a!=b)return false;}return true;
}
static bool path_same(MarvelCookedBytes a,MarvelCookedBytes b)
{
 if(!a.data||!b.data||a.size!=b.size)return false;
 for(size_t i=0;i<a.size;++i){uint8_t x=a.data[i],y=b.data[i];if(x=='\\')x='/';if(y=='\\')y='/';if(x!=y)return false;}return true;
}
static bool global_context(const MarvelProductBootOccurrenceRoot*r,const MarvelProductContentContext*c)
{
 MarvelProductContextSnapshot s={0};
 return root(r)&&c&&c->global&&!c->context&&c->manager==r->disc->global_manager&&
    marvel_product_context_state_read(&r->process->source_context_state,&s)&&!s.context&&
    s.manager==r->process->context&&s.generation==r->app->generation;
}
bool marvel_product_boot_occurrence_debug_tick(void*u,MarvelProductDebugOwner*d,float dt)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return root(r)&&r->app->boot_prepared&&d&&d==r->app->globals->debug&&r->app->boot->manager.ticking&&
    marvel_product_native_outer_owns_fixed(r->outer,r->outer->fixed,dt)&&
    marvel_product_debug_tick_closed(d,r->outer->fixed,dt);
}
bool marvel_product_boot_occurrence_network_channel(void*u,uint64_t id,unsigned value)
{MarvelProductBootOccurrenceRoot*r=u;return root(r)&&marvel_product_boot_context_tail_owns_network_channel(r->tail,id,value);}
bool marvel_product_boot_occurrence_network_packet(void*u,uint64_t id,uint64_t v,unsigned p,const void*d,bool rel,const void*recipient)
{MarvelProductBootOccurrenceRoot*r=u;return root(r)&&marvel_product_boot_context_tail_owns_resetready_packet(r->tail,id,v,p,d,rel,recipient);}
bool marvel_product_boot_occurrence_network_tick(void*u,uint64_t id,uint64_t v,float dt)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return root(r)&&r->app->boot_prepared&&r->outer->prepared&&r->outer->app==r->app&&
    r->app->globals->local&&r->app->globals->local->network->manager==id&&v==r->outer->outer&&
    marvel_product_paris_tick_owns_source_visit(r->outer->paris,MARVEL_PARIS_NETWORK_TICK,v,0,dt);
}
bool marvel_product_boot_occurrence_player_getter(void*u)
{MarvelProductBootOccurrenceRoot*r=u;return root(r)&&marvel_product_boot_context_tail_owns_player_getter(r->tail);}
bool marvel_product_boot_occurrence_global_worker(void*u,uint64_t generation)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!root(r)||!r->workers->prepared||r->workers->globals!=r->app->globals||generation!=r->app->generation)return false;
 for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i)
    if(marvel_product_boot_worker_owner_current_role(r->workers,(MarvelOriginalPreloadRole)i))return true;
 return false;
}
bool marvel_product_boot_occurrence_character_getter(void*u)
{
 MarvelProductBootOccurrenceRoot*r=u;
 /* Source original main CharacterManager GetSingleton at StartInit and
    genuine custom preload/Audio source worker accessing same catalog. */
 return step(r,MARVEL_GLOBAL_CHARACTER_MANAGER)||(root(r)&&
    (marvel_product_boot_worker_owner_current_role(r->workers,MARVEL_PRELOAD_CHARACTER_MANAGER)||
     marvel_product_boot_worker_owner_current_role(r->workers,MARVEL_PRELOAD_AUDIO)));
}
bool marvel_product_boot_occurrence_gameinfo_getter(void*u)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(step(r,MARVEL_GLOBAL_GAMEINFO_INIT))return true;
 return root(r)&&r->app->globals->source_singletons&&r->app->globals->source_singletons->game_info_initialized&&
    (marvel_product_boot_worker_owner_current_role(r->workers,MARVEL_PRELOAD_GAME_INFO)||
     (r->outer->outer_live&&marvel_product_paris_tick_owns_source_visit(r->outer->paris,MARVEL_PARIS_GAMEINFO_TICK,r->outer->outer,0,r->outer->paris->source_dt)));
}
bool marvel_product_boot_occurrence_cursor(void*u,uint64_t id,MarvelCookedBytes k)
{
 MarvelProductBootOccurrenceRoot*r=u;MarvelCookedBytes typed={0},field={0};
 return step(r,MARVEL_GLOBAL_CURSOR)&&id==r->app->source->actual_global_provider->platform->renderer&&
    marvel_cooked_boot_engine_cursor(r->app->globals->engine,&typed,&field)&&field.data&&path_same(k,typed);
}
static bool cursor_key(const MarvelProductBootOccurrenceRoot*r,MarvelCookedBytes k)
{
 MarvelCookedBytes typed={0},field={0};
 return step(r,MARVEL_GLOBAL_CURSOR)&&marvel_cooked_boot_engine_cursor(r->app->globals->engine,&typed,&field)&&field.data&&path_same(k,typed);
}
bool marvel_product_boot_occurrence_global_load(void*u,uint64_t gen,MarvelCookedBytes k)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!root(r)||gen!=r->app->generation||!k.data)return false;
 if(cursor_key(r,k)||marvel_product_frontend_disc_owns_logo_global_load(r->disc,gen,k))return true;
 if(step(r,MARVEL_GLOBAL_STAGE_LIST)&&path(k,"Stages/StageData"))return true;
 if(step(r,MARVEL_GLOBAL_ATTACK_LIST)&&path(k,"Attacks/Attacks"))return true;
 if(step(r,MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST)&&path(k,"SpawnSequences/SpawnSequences"))return true;
 if(step(r,MARVEL_GLOBAL_LOC_INIT)){
    for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;++i)if(path(k,marvel_original_loc_languages[i].source_key))return true;
 }
 if(step(r,MARVEL_GLOBAL_FONTS)&&r->disc->font_pending.key[0]&&path(k,r->disc->font_pending.key))return true;
 if(marvel_product_boot_worker_owner_current_role(r->workers,MARVEL_PRELOAD_AUDIO)&&marvel_original_product_audio_owns_sound_settings_read(r->audio->audio,gen,k))return true;
 /* Other original asset/pool/character-worker loads require exact
    separate typed source owner; no key-prefix or arbitrary file access. */
 return false;
}
bool marvel_product_boot_occurrence_video_prepare(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!root(r)||!r->app->boot_prepared||!id||!c||c!=&r->app->boot->video_proof)return false;
 const MarvelStage01NativeBootRuntime*b=r->app->boot;const MarvelStage01NativeBootContextInfo*v=b->registry.current;
 if(!v||v->id!=id||v->kind!=MARVEL_BOOT_VIDEO||v->loaded||v->base_init!=1||v->base_reset||
    !marvel_stage01_native_boot_load_on_worker((void*)&b->worker,v->worker,&b->worker.request))return false;
 return marvel_product_frontend_disc_prepare_video_source(r->disc,c,id,v->ticket,b->global.fields.opening_video,
    b->config.video_manifest,b->config.video_sha);
}
bool marvel_product_boot_occurrence_video_owns(void*u,const MarvelStage01OriginalVideoSourceLease*c,uint64_t id)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return root(r)&&id&&c==&r->app->boot->video_proof.source&&marvel_product_frontend_disc_owns_video_source(r->disc,c,id);
}
bool marvel_product_boot_occurrence_video_retire(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id,uint64_t frame)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return root(r)&&id&&frame&&c==&r->app->boot->video_proof&&marvel_product_frontend_disc_retire_video_source(r->disc,c,id,frame);
}
bool marvel_product_boot_occurrence_logo(void*u,MarvelStage01NativeLogoContent*c,uint64_t id)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!root(r)||!r->app->boot_prepared||!id||!c||c!=&r->app->boot->logo_content)return false;
 const MarvelStage01NativeBootRuntime*b=r->app->boot;
 const MarvelStage01NativeBootContextInfo*v=b->registry.current;
 if(!v||v->id!=id||v->kind!=MARVEL_BOOT_LOGO||v->loaded||v->base_init||
    !marvel_stage01_native_boot_load_on_worker((void*)&b->worker,v->worker,&b->worker.request))return false;
 const MarvelStage01NativeBootRuntimeConfig*k=&b->config;
 return marvel_product_frontend_disc_prepare_logo_content(r->disc,c,id,v->ticket,
    k->logo_anim_manifest,k->logo_anim_sha,k->logo_texture_manifest,k->logo_texture_sha);
}
bool marvel_product_boot_occurrence_cursor_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out)
{
 MarvelProductBootOccurrenceRoot*r=u;MarvelProductContextSnapshot s={0};
 if(!out||!cursor_key(r,k)||!global_context(r,c)||!marvel_product_context_state_read(&r->process->source_context_state,&s)||
    !r->app->globals->source_singletons||!r->app->globals->source_singletons->preloaded_names_initialized)return false;
 /* Original Renderer.SetCursorPath -> Animator.LoadAnimationData(false)
    -> source no-current global route, actual UseGlobal separate. */
 *out=(MarvelProductFrontendLoadRoute){.force_global=s.use_global_content,.use_global=s.use_global_content,
   .uses_default_overload=true,.preloaded_names_present=true};
 return true;
}
bool marvel_product_boot_occurrence_cursor_native(void*u,const MarvelProductAnimatorSource*s,bool paged)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return s&&cursor_key(r,s->key)&&global_context(r,&s->owner)&&s->source_generation==r->app->generation&&
    marvel_stage01_product_global_content_owns(r->process->content,s->key,s->decoded,s->source_generation)&&
    paged; /* actual frontend paged master/source view */
}
bool marvel_product_boot_occurrence_cursor_existing(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a)
{
 MarvelProductBootOccurrenceRoot*r=u;
 return s&&a&&cursor_key(r,s->key)&&global_context(r,&s->owner)&&s->source_generation==r->app->generation&&
    a->live&&a->source_generation==s->source_generation&&a->source_data.data==s->decoded.data&&a->source_data.size==s->decoded.size&&
    path(s->key,a->source_key)&&marvel_stage01_product_global_content_owns(r->process->content,s->key,s->decoded,s->source_generation);
}
static bool source_anim(const MarvelProductBootOccurrenceRoot*r,const Animator*a)
{
 if(!root(r)||!a)return false;
 const MarvelProductGlobalProvider*p=r->app->source->actual_global_provider;
 return p&&a==&p->cursor&&a->set&&a->set==p->cursor_lease.view&&
    marvel_product_frontend_anim_owns(r->app->globals->frontend,p->cursor_key,&p->cursor_lease)&&
    (step(r,MARVEL_GLOBAL_CURSOR)||p->cursor_ready);
}
static bool gate(void*u,const Animator*a,bool*out)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!out||!source_anim(r,a))return false;
 /* Actual Animator2d ctor #16808 offsets34..36 EnableAnimationMessages=true;
    native fireEvents checks its separate reset suppression before gate. */
 *out=true;return true;
}
static bool can(void*u,const Animator*a,const AnimSet*s,uint32_t kind,int32_t type,const char*data)
{(void)u;(void)a;(void)s;(void)kind;(void)type;(void)data;return false; /* no source cursor message owner for unverified authored events */}
const AnimMarvelMessageOps*marvel_product_boot_occurrence_cursor_messages(void*u,const Animator*a)
{MarvelProductBootOccurrenceRoot*r=u;return source_anim(r,a)?&r->cursor_messages:NULL;}
bool marvel_product_boot_occurrence_root_prepare(MarvelProductBootOccurrenceRoot*r,MarvelStage01ProductApplicationOwner*a,
 MarvelProductProcessCtor*p,MarvelProductBootContextTailOwner*t,MarvelProductFrontendDiscProvider*d,MarvelProductNativeOuterFrame*f,
 MarvelProductBootWorkerOwner*w,MarvelOriginalProductAudioAppRoot*audio,void*ctx,bool(*owns)(void*,const MarvelStage01ProductApplicationOwner*))
{
 if(!r||r->prepared||!a||!p||!t||!d||!f||!w||!audio||!ctx||!owns)return false;
 *r=(MarvelProductBootOccurrenceRoot){.app=a,.process=p,.tail=t,.disc=d,.outer=f,.workers=w,.audio=audio,.actual_root=ctx,.owns_actual_root=owns,.prepared=true};
 r->cursor_messages=(AnimMarvelMessageOps){.ctx=r,.gate=gate,.canDeliver=can};return root(r);
}

bool marvel_product_boot_occurrence_completed_frame(void*u,uint64_t f)
{
 MarvelProductBootOccurrenceRoot*r=u;uint64_t actual=0;
 if(!root(r)||!r->app->boot_prepared||!r->outer->prepared||!r->outer->render||
    r->outer->app!=r->app||!f)return false;
 return marvel_product_boot_renderer_read_completed_frame(&r->outer->render->renderer,&actual)&&actual==f;
}
static bool same_source_context(const MarvelProductContentContext*a,const MarvelProductContentContext*b)
{return a&&b&&!a->global&&!b->global&&a->context&&a->context==b->context&&a->manager&&a->manager==b->manager;}
bool marvel_product_boot_occurrence_context_retire(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a)
{
 MarvelProductBootOccurrenceRoot*r=u;
 if(!root(r)||!r->app->boot_prepared||!r->outer->prepared||!r->outer->worker_render||!c||c->global||!c->context||!c->manager)return false;
 const MarvelStage01NativeBootRuntime*b=r->app->boot;const MarvelStage01NativeBootContextInfo*v=b->registry.current;
 MarvelProductBootRenderer*render=&r->outer->render->renderer;
 MarvelProductContextSnapshot actual={0};
 if(!v||v->id!=c->context||!v->registered||!v->loaded||v->retired||v->base_uninit!=1||
    !marvel_stage01_native_boot_load_on_worker((void*)&b->worker,b->worker.worker,&b->worker.request)||
    b->worker.request.source_context!=v->id||b->worker.request.from!=v->kind||
    !marvel_product_context_state_read(&r->process->source_context_state,&actual)||actual.context!=v->id||actual.ticket!=v->ticket||
    actual.actual_source_object!=v->actual_source_object||actual.kind!=v->kind||
    !render->worker_live||render->worker_thread!=SDL_ThreadID()||render->completed_context!=v->id||
    !marvel_product_boot_occurrence_completed_frame(r,render->completed_frame))return false;
 /* Exact current retained source ContentManager. No synthetic local
    scope or naked asset/pointer proof. Asset registry lock is already
    held by provider during this synchronous retirement callback. */
 const MarvelProductFrontendDiscContext*owner=NULL;
 for(size_t i=0;i<r->disc->contexts_used;++i){
    const MarvelProductFrontendDiscContext*z=r->disc->contexts+i;
    if(z->allocated&&z->attached&&!z->retired&&same_source_context(c,&z->source)){
       if(owner)return false;owner=z;
    }
 }
 if(!owner||owner->record!=v||owner->ticket!=v->ticket||owner->worker!=v->worker)return false;
 if(v->kind==MARVEL_BOOT_LOGO){
    if(v->actual_source_object!=&b->session.logo||!b->session.logo_retired||b->session.logo.live||
       b->session.logo_visual!=&b->logo_content.visual||b->session.logo_visual->prepared||
       b->session.logo_visual->animated_owned||r->disc->logo_source.inflight)return false;
 }else if(v->kind==MARVEL_BOOT_VIDEO){
    if(v->actual_source_object!=&b->session.opening||!b->session.video_retired||b->session.opening.live||
       b->session.video.prepared||b->session.video.playing||b->session.video.texture_live||b->session.video.frame_file||
       b->session.video.audio.prepared||b->session.video.audio.claimed||b->session.video.source||b->session.video_source||b->audio.video_proof)return false;
 }else return false; /* actual Main/Stage uninitialization requires its own real source leaves. */
 const MarvelProductFrontendContentOwner*f=r->disc->frontend;
 if(!f||f!=r->app->globals->frontend||!f->prepared||f->failed)return false;
 for(size_t i=0;i<f->lease_count;++i)if(f->leases[i].live&&same_source_context(c,&f->leases[i].consumer))return false;
 if(!a)return true; /* current source local raw/cache retirement after real native consumers gone */
 if(!a->live||a->active_views||!marvel_retained_anim_owns(f->master,a))return false;
 const MarvelProductAnimatorRecord*record=NULL;
 for(size_t i=0;i<f->asset_count;++i){
    const MarvelProductAnimatorRecord*z=f->assets+i;
    if(z->live&&z->asset==a&&same_source_context(c,&z->source.owner)){if(record)return false;record=z;}
 }
 return record&&record->source.source_generation==r->app->generation;
}
