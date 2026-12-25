#include "marvel_original_audio_init_owner.h"
#include <string.h>
#include <math.h>
#define KEY(x) ((MarvelCookedBytes){(const uint8_t*)(x),sizeof(x)-1})
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool fail(MarvelOriginalAudioInitOwner*o){if(o){o->failed=true;atomic_store_explicit(&o->failed_ready,1,memory_order_release);}return false;}
static bool storage(MarvelOriginalAudioInitOwner*o)
{return o&&o->prepared&&!atomic_load_explicit(&o->failed_ready,memory_order_acquire)&&o->descriptions&&o->descriptions->accepted&&o->generation==o->descriptions->identities->catalog->generation&&
       o->ops&&(o->ops->owns_prepared_storage?o->ops->owns_prepared_storage(o->ops->ctx,o,o->generation,o->engine_source):
       o->ops->owns_actual_source_manager(o->ops->ctx,o,o->generation,o->engine_source));}
static bool source(MarvelOriginalAudioInitOwner*o)
{return storage(o)&&o->ops->owns_actual_source_manager(o->ops->ctx,o,o->generation,o->engine_source);}
static bool endpoint(MarvelOriginalAudioInitOwner*o)
{return source(o)&&o->frontend&&o->frontend->prepared&&!o->frontend->failed&&o->frontend->backend&&
       o->frontend->catalog==o->descriptions->identities->catalog&&o->ops->owns_actual_endpoint(o->ops->ctx,o,o->frontend);}
bool marvel_original_audio_init_prepare(MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioDescriptionSource*d,
    MarvelOriginalFrontendAudio*f,MarvelCookedBytes engine,MarvelOriginalAudioSourceInstance*instances,size_t capacity,const MarvelOriginalAudioInitOps*ops)
{
    if(!o||o->prepared||!d||!d->accepted||!f||f->prepared||!engine.data||!instances||capacity<MARVEL_ORIGINAL_PUBLIC_EVENTS||
       !ops||!ops->owns_actual_source_manager||!ops->owns_actual_init_visit||!ops->prepare_actual_endpoint||
       !ops->owns_actual_endpoint||!ops->owns_actual_global_write||!ops->read_actual_playback_state)return false;
    MarvelCookedBootEngineSettings e;float music,sound,voice;
    if(!marvel_cooked_boot_engine_settings(engine,&e)||!marvel_cooked_boot_engine_audio_defaults(engine,&music,&sound,&voice)||
       !isfinite(music)||!isfinite(sound)||!isfinite(voice)||music<0||music>1||sound<0||sound>1||voice<0||voice>1)return false;
    memset(o,0,sizeof*o);memset(instances,0,MARVEL_ORIGINAL_PUBLIC_EVENTS*sizeof*instances);
    o->descriptions=d;o->frontend=f;o->ops=ops;o->engine_source=engine;o->engine=e;o->generation=d->identities->catalog->generation;
    o->instances=instances;o->capacity=capacity;
    o->volumes=(MarvelOriginalAudioVolumes){1,music,sound,voice,true};
    atomic_init(&o->published_events,0);atomic_init(&o->published_sfx,0);atomic_init(&o->published_music,0);
    atomic_init(&o->endpoint_ready,0);atomic_init(&o->source_initialized,0);atomic_init(&o->manager_ready,0);atomic_init(&o->failed_ready,0);atomic_init(&o->game_active,1);o->prepared=true;
    return storage(o)||fail(o);
}
static bool create(MarvelOriginalAudioInitOwner*o,size_t j,unsigned bank)
{
    MarvelOriginalAudioSourceDescription d;
    if(!source(o)||!o->initializing||j!=o->created||!marvel_original_audio_description_source_event(o->descriptions,j,&d)||
       d.identity.bank!=bank||d.identity.source_event_index!=j)return false;
    MarvelOriginalAudioSourceInstance*x=o->instances+j;
    if(x->initialized)return false;
    *x=(MarvelOriginalAudioSourceInstance){.source_name=d.identity.name,.ordinal=(uint32_t)j,.category_index=(int32_t)d.identity.source_category_index,.native_handle=d.identity.opaque_handle,
        .callback_mask=d.identity.kind&1?0:2080,.duration=(float)d.length_ms/1000.f,.chance=1,.parameter_slot=d.parameter_slot,.state=MARVEL_SOURCE_AUDIO_STOPPED,
        .is_music=(d.identity.kind&1)!=0,.is_vo=(d.identity.kind&2)!=0,.is_loop=!d.properties.oneshot};
    atomic_init(&x->chance_bits,0x3f800000u);atomic_init(&x->cooldown_bits,0);
    if(d.parameter_slot>=0){
        MarvelOriginalAudioSourceParameter p;if(!marvel_original_audio_description_source_event_parameter(o->descriptions,&d,0,&p))return false;
        x->parameter_value=p.default_value;o->parameter_rows++;
    }
    if(o->ops->init_actual_game_sound_instance){
        if(!o->ops->init_actual_game_sound_instance(o->ops->ctx,o,x)||!x->game_sound_instance||!x->parse_info_complete)return false;
        o->game_instances++;if(x->source_bubble_loc.size)o->bubble_instances++;
    }
    /* Concrete native logical event carrier: immutable original source
     * description + stopped state, never a fabricated FMOD handle.
     * No physical waveform is playing merely because Init constructed it. */
    x->initialized=true;
    if(x->is_music){if((size_t)x->category_index!=o->music++)return false;}
    else{if((size_t)x->category_index!=o->sfx++)return false;o->callbacks++;}
    o->created++;
    atomic_store_explicit(&o->published_events,(unsigned)o->created,memory_order_release);
    if(x->is_music)atomic_store_explicit(&o->published_music,(unsigned)o->music,memory_order_release);
    else atomic_store_explicit(&o->published_sfx,(unsigned)o->sfx,memory_order_release);
    return true;
}
static bool settings(MarvelOriginalAudioInitOwner*o)
{
    MarvelCookedReader r={.bytes=o->descriptions->identities->catalog->source_sound_settings};MarvelCookedBytes tag;
    int32_t zero,count;
    if(!marvel_cooked_string(&r,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.SoundSettingsReadWriter")||
       !marvel_cooked_i32(&r,&zero)||zero||!marvel_cooked_i32(&r,&count)||count!=2709)return false;
    for(int32_t j=0;j<count;j++){
        float chance,cooldown;if(!marvel_cooked_f32(&r,&chance)||!marvel_cooked_f32(&r,&cooldown)||
          !marvel_cooked_i32(&r,&zero)||zero||!marvel_cooked_string(&r,&tag)||!tag.size||!isfinite(chance)||chance<0||!isfinite(cooldown)||cooldown<0)return false;
        /* Original nested SoundSettings rows x all nonmusic event list:
         * not a named-handle assumption; duplicate source snapshots
         * would each receive settings if source name exactly matches. */
        for(size_t k=0;k<o->sfx;k++){
            size_t ordinal=o->descriptions->identities->sfx_rows[k];if(ordinal>=o->created)return false;
            MarvelOriginalAudioSourceInstance*x=o->instances+ordinal;
            if(!x->initialized||x->is_music||x->ordinal!=ordinal||x->category_index!=(int32_t)k)return false;
            if(!eq(x->source_name,tag))continue;
            x->chance=chance;x->cooldown=cooldown;x->settings_written=true;
            uint32_t c,d;memcpy(&c,&chance,4);memcpy(&d,&cooldown,4);
            atomic_store_explicit(&x->chance_bits,c,memory_order_release);atomic_store_explicit(&x->cooldown_bits,d,memory_order_release);
            o->settings_writes++;
        }
        o->settings_rows++;
    }
    if(r.at!=r.bytes.size)return false;
    for(size_t j=0;j<o->created;j++){
        MarvelOriginalAudioSourceInstance*x=o->instances+j;
        if(x->native_handle&&!x->is_music){
            MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(o->descriptions->identities->catalog,x->native_handle,&e)||
               !eq(e.name,x->source_name)||e.chance!=x->chance||e.cooldown!=x->cooldown)return false;
        }
    }
    return true;
}
static bool global_write(MarvelOriginalAudioInitOwner*o,MarvelCookedBytes name,float value,bool initial)
{
    if(!endpoint(o)||!o->initialized||!isfinite(value))return false;
    for(size_t i=0;i<o->global_count;i++){
      MarvelOriginalAudioSourceGlobal*g=o->globals+i;if(!eq(g->source.name,name))continue;
      if(value<g->source.minimum||value>g->source.maximum||!o->ops->owns_actual_global_write(o->ops->ctx,o,&g->source,value,initial))return false;
      g->value=value;if(initial)o->initial_volume_writes++;return true;
    }return false;
}
bool marvel_original_audio_init_worker(void*u)
{
    MarvelOriginalAudioInitOwner*o=u;
    if(!source(o)||!o->ops->owns_actual_init_visit(o->ops->ctx,o)||o->initializing)return false;
    if(o->initialized)return marvel_original_audio_init_owns(o);
    o->initializing=true;
    if(!o->ops->prepare_actual_endpoint(o->ops->ctx,o,o->frontend)||!endpoint(o))return fail(o);
    atomic_store_explicit(&o->endpoint_ready,1,memory_order_release);
    const size_t ends[3]={8,54,MARVEL_ORIGINAL_PUBLIC_EVENTS};
    for(unsigned bank=0;bank<3;bank++){
        while(o->created<ends[bank])if(!create(o,o->created,bank))return fail(o);
        o->bank_visits++;
    }
    for(size_t j=0;j<o->descriptions->parameter_count;j++){
        MarvelOriginalAudioSourceParameter p;if(!marvel_original_audio_description_source_parameter(o->descriptions,j,&p))return fail(o);
        if(!(p.bank_mask&1)||!(p.source_flags&1))continue;
        if(o->global_count>=8)return fail(o);
        o->globals[o->global_count++]=(MarvelOriginalAudioSourceGlobal){p,p.default_value};
    }
    if(o->global_count!=8||(o->ops->load_actual_sound_settings&&!o->ops->load_actual_sound_settings(o->ops->ctx,o,o->descriptions->identities->catalog->source_sound_settings))||!settings(o)||o->created!=2790||o->sfx!=2746||o->music!=44||o->callbacks!=2746||o->parameter_rows!=180)return fail(o);
    /* Original InternalInitialize sets initialized before calls
     * UpdateMasterVolume, UpdateMusicVolume, UpdateSFXVolume, UpdateVO.
     * Current song is null at this sole initialization: Music update
     * genuinely performs no global write. Source volume backing exists. */
    o->initialized=true;atomic_store_explicit(&o->source_initialized,1,memory_order_release);
    if(o->frontend->current_music||!global_write(o,KEY("Vol_Master"),o->volumes.master,true)||
       !global_write(o,KEY("Vol_SFX"),o->volumes.sfx,true)||!global_write(o,KEY("Vol_VO"),o->volumes.vo,true))return fail(o);
    o->initializing=false;atomic_store_explicit(&o->manager_ready,1,memory_order_release);
    return marvel_original_audio_init_owns(o)||fail(o);
}
bool marvel_original_audio_init_owns(void*u)
{
    MarvelOriginalAudioInitOwner*o=u;
    return o&&atomic_load_explicit(&o->manager_ready,memory_order_acquire)&&endpoint(o)&&o->initialized&&!o->initializing&&o->created==2790&&o->sfx==2746&&o->music==44&&o->callbacks==2746&&
      o->settings_rows==2709&&o->settings_writes==2700&&o->bank_visits==3&&o->global_count==8&&o->parameter_rows==180&&o->initial_volume_writes==3&&(!o->ops->init_actual_game_sound_instance||o->game_instances==o->created);
}
bool marvel_original_audio_init_read_volumes(void*u,MarvelOriginalAudioVolumes*out)
{
    MarvelOriginalAudioInitOwner*o=u;
    if(!out||!source(o))return false;*out=o->volumes;out->game_active=atomic_load_explicit(&o->game_active,memory_order_acquire)!=0;return true;
}
bool marvel_original_audio_init_owns_prepared(MarvelOriginalAudioInitOwner*o)
{return storage(o);}
bool marvel_original_audio_init_endpoint_ready(MarvelOriginalAudioInitOwner*o)
{return o&&atomic_load_explicit(&o->endpoint_ready,memory_order_acquire)&&endpoint(o);}
bool marvel_original_audio_init_current_sfx(MarvelOriginalAudioInitOwner*o,int32_t index,const MarvelOriginalAudioSourceInstance**out)
{
    if(!out||!source(o)||index<0||(unsigned)index>=atomic_load_explicit(&o->published_sfx,memory_order_acquire))return false;
    size_t ordinal=o->descriptions->identities->sfx_rows[index];
    if(ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire))return false;
    MarvelOriginalAudioSourceInstance*x=o->instances+ordinal;
    if(!x->initialized||x->is_music||x->category_index!=index||x->ordinal!=ordinal||x->callback_mask!=2080)return false;
    *out=x;return true;
}
bool marvel_original_audio_init_find_current_sfx_bytes(MarvelOriginalAudioInitOwner*o,MarvelCookedBytes name,int32_t*out)
{
    if(!out||!source(o)||!name.data)return false;*out=-1;
    if(!name.size)return true;
    /* Original lookup compares all currently appended source names in
     * category order. Atomic publication preserves each instance's
     * completed Init and actual category append; no lookup into future
     * immutable catalog entries just because they exist on disk. */
    unsigned count=atomic_load_explicit(&o->published_sfx,memory_order_acquire);
    for(unsigned j=0;j<count;j++){
      const MarvelOriginalAudioSourceInstance*x;
      if(!marvel_original_audio_init_current_sfx(o,(int32_t)j,&x))return false;
      if(eq(x->source_name,name)){*out=(int32_t)j;return true;}
    }return true;
}
bool marvel_original_audio_init_find_current_sfx(MarvelOriginalAudioInitOwner*o,const char*n,int32_t*out)
{return n&&marvel_original_audio_init_find_current_sfx_bytes(o,(MarvelCookedBytes){(const uint8_t*)n,strlen(n)},out);}
bool marvel_original_audio_init_prefix_endpoint(MarvelOriginalAudioInitOwner*o)
{return marvel_original_audio_init_endpoint_ready(o);}
bool marvel_original_audio_init_read_play_settings(MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceInstance*x,float*chance,float*cooldown)
{
    if(!source(o)||!x||!chance||!cooldown||x->ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire)||
       x!=o->instances+x->ordinal||!x->initialized)return false;
    uint32_t a=atomic_load_explicit(&x->chance_bits,memory_order_acquire),b=atomic_load_explicit(&x->cooldown_bits,memory_order_acquire);
    memcpy(chance,&a,4);memcpy(cooldown,&b,4);return isfinite(*chance)&&isfinite(*cooldown);
}
bool marvel_original_audio_init_sfx(MarvelOriginalAudioInitOwner*o,int32_t index,const MarvelOriginalAudioSourceInstance**out)
{return marvel_original_audio_init_owns(o)&&marvel_original_audio_init_current_sfx(o,index,out);}
bool marvel_original_audio_init_is_playing(MarvelOriginalAudioInitOwner*o,int32_t index,bool*out)
{
    const MarvelOriginalAudioSourceInstance*x;uint32_t state;
    if(!out||!marvel_original_audio_init_current_sfx(o,index,&x))return false;
    if(!x->physical_requested){if(x->state!=MARVEL_SOURCE_AUDIO_STOPPED)return false;*out=false;return true;}
    if(!o->ops->read_actual_playback_state(o->ops->ctx,o,x,&state)||state>4)return false;
    *out=state==MARVEL_SOURCE_AUDIO_PLAYING;return true;
}
bool marvel_original_audio_init_global(MarvelOriginalAudioInitOwner*o,MarvelCookedBytes name,float value)
{return marvel_original_audio_init_owns(o)&&global_write(o,name,value,false);}

bool marvel_original_audio_init_begin_actual_onplay(MarvelOriginalAudioInitOwner*o,size_t ordinal,int32_t h)
{
    if(!marvel_original_audio_init_endpoint_ready(o)||ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire)||h<=0)return false;
    MarvelOriginalAudioSourceInstance*x=o->instances+ordinal;MarvelOriginalAudioSourceDescription d;uint32_t state;
    if(!x->initialized||x->paused_on_start||x->onplay_pending||x->ordinal!=ordinal||x->native_handle!=h||
       !marvel_original_audio_description_source_event(o->descriptions,ordinal,&d)||d.identity.opaque_handle!=h||
       !o->ops->read_actual_playback_state(o->ops->ctx,o,x,&state)||(state!=MARVEL_SOURCE_AUDIO_PLAYING&&state!=3u))return false;
    float chance,cooldown;
    if(!marvel_original_audio_init_read_play_settings(o,x,&chance,&cooldown))return false;
    x->physical_requested=true;x->state=state;x->cooldown_timer=cooldown;x->onplay_pending=true;return true;
}
bool marvel_original_audio_init_finish_actual_onplay(MarvelOriginalAudioInitOwner*o,size_t ordinal)
{
    if(!source(o)||ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire))return false;
    MarvelOriginalAudioSourceInstance*x=o->instances+ordinal;
    if(!x->onplay_pending||!x->physical_requested)return false;
    x->play_called_this_update=true;x->onplay_pending=false;return true;
}
bool marvel_original_audio_init_mark_actual_playback(MarvelOriginalAudioInitOwner*o,size_t ordinal,int32_t h)
{
    return marvel_original_audio_init_begin_actual_onplay(o,ordinal,h)&&marvel_original_audio_init_finish_actual_onplay(o,ordinal);
}

bool marvel_original_audio_init_read_manager(void*u,bool*initialized,bool*active)
{
    MarvelOriginalAudioInitOwner*o=u;
    if(!initialized||!active||!source(o))return false;
    *initialized=atomic_load_explicit(&o->source_initialized,memory_order_acquire)!=0;
    *active=atomic_load_explicit(&o->game_active,memory_order_acquire)!=0;
    return true;
}
bool marvel_original_audio_init_write_game_active(void*u,bool active)
{
    MarvelOriginalAudioInitOwner*o=u;if(!source(o))return false;
    atomic_store_explicit(&o->game_active,active,memory_order_release);return true;
}
bool marvel_original_audio_init_note_loop_play(MarvelOriginalAudioInitOwner*o,size_t ordinal)
{
    if(!source(o)||ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire))return false;
    MarvelOriginalAudioSourceInstance*x=o->instances+ordinal;uint32_t state;
    if(!x->is_loop||!x->physical_requested||!o->ops->read_actual_playback_state(o->ops->ctx,o,x,&state)||state!=MARVEL_SOURCE_AUDIO_PLAYING)return false;
    x->play_called_this_update=true;return true;
}
bool marvel_original_audio_init_tick_instances(MarvelOriginalAudioInitOwner*o,float dt,bool frame_changed,void*ctx,bool(*stop)(void*,const MarvelOriginalAudioSourceInstance*))
{
    if(!source(o)||!isfinite(dt)||dt<0||!stop)return false;
    unsigned count=atomic_load_explicit(&o->published_events,memory_order_acquire);
    for(unsigned j=0;j<count;j++){
        MarvelOriginalAudioSourceInstance*x=o->instances+j;
        if(!x->initialized||x->ordinal!=j||!isfinite(x->cooldown_timer))return false;
        if(x->cooldown_timer>0)x->cooldown_timer-=dt;
        if(frame_changed){
            if(x->is_loop&&!x->is_music&&!x->play_called_this_update&&x->physical_requested){
                uint32_t state;if(!o->ops->read_actual_playback_state(o->ops->ctx,o,x,&state)||state>4)return false;
                if(state==MARVEL_SOURCE_AUDIO_PLAYING&&!stop(ctx,x))return false;
            }
            x->play_called_this_update=false;
        }
    }
    return true;
}

bool marvel_original_audio_init_read_frontend_playback(void*u,const MarvelOriginalAudioInitOwner*owner,const MarvelOriginalAudioSourceInstance*x,uint32_t*out)
{
    MarvelOriginalAudioInitOwner*o=u;
    if(o!=owner||!x||!out||!marvel_original_audio_init_endpoint_ready(o)||
       x->ordinal>=atomic_load_explicit(&o->published_events,memory_order_acquire)||x!=o->instances+x->ordinal||x->native_handle<=0)return false;
    MarvelOriginalFrontendAudio*a=o->frontend;
    if(x->is_music){
        MarvelOriginalScopedMusic*items[]={&a->music,&a->music_alt};
        for(unsigned i=0;i<2;i++){
            MarvelOriginalScopedMusic*s=items[i];
            if(!s->active||!eq(s->event.name,x->source_name))continue;
            MarvelOriginalScopedMusicRecord r;
            if(!marvel_original_scoped_music_query(s,&r))return false;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
            if((s->source_release_pending||s->source_release_scheduled)&&!r.source_release_completed){*out=4;return true;}
#endif
            *out=r.actual_native_playing?0:2;return true;
        }
    }else{
        for(unsigned i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++){
            MarvelOriginalFrontendSoundSlot*s=a->sounds+i;
            if(s->handle!=x->native_handle)continue;
            if(s->simple){
                MarvelOriginalScopedSfxRecord r;
                if(!s->simple->active||!eq(s->simple->event.name,x->source_name)||!marvel_original_scoped_sfx_tick(s->simple,&r))return false;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
                if((s->simple->logo_release_pending||s->simple->logo_release_scheduled)&&!r.source_release_completed){*out=4;return true;}
#endif
                *out=r.playing?0:2;return true;
            }
            if(s->layer){
                MarvelOriginalLayeredRecord r;
                if(!s->layer->active||!marvel_original_layered_tick(s->layer,&r))return false;
                *out=r.playing?0:2;return true;
            }
            return false;
        }
    }
    /* Current actual shared frontend endpoint has retired that physical
     * source event. Other encounter owners must provide their own
     * state reader; this function never qualifies those voices. */
    if(!x->physical_requested)return false;*out=2;return true;
}
bool marvel_original_audio_init_mark_frontend_event(MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioEvent*e)
{
    if(!e||!marvel_original_audio_init_endpoint_ready(o)||!o->frontend->pending_live||
       !eq(o->frontend->pending,e->name)||e->handle<=0)return false;
    unsigned count=atomic_load_explicit(&o->published_events,memory_order_acquire);
    for(unsigned i=0;i<count;i++){
        const MarvelOriginalAudioSourceInstance*x=o->instances+i;
        if(x->native_handle==e->handle&&eq(x->source_name,e->name))
            return marvel_original_audio_init_mark_actual_playback(o,i,e->handle);
    }
    return false;
}

static bool contains(MarvelCookedBytes b,const char*n,size_t size)
{
    if(!b.data||!size||size>b.size)return false;
    for(size_t i=0;i<=b.size-size;i++)if(!memcmp(b.data+i,n,size))return true;
    return false;
}
bool marvel_original_audio_context_sound_properties_tick(MarvelOriginalAudioContextSoundProperties*p,uint64_t visit)
{
    bool initialized,active;
    if(!p||!p->audio||!p->owns_actual_visit||!visit||visit<=p->actual_visit||
       !p->owns_actual_visit(p->ctx,p->audio,visit)||!marvel_original_audio_init_read_manager(p->audio,&initialized,&active))return false;
    p->actual_visit=visit;
    if(!initialized||p->initialized_sound_properties)return true;
    MarvelOriginalAudioInitOwner*o=p->audio;
    unsigned count=atomic_load_explicit(&o->published_sfx,memory_order_acquire);
    if(count!=2746||p->inspected||p->writes)return false;
    for(unsigned i=0;i<count;i++){
        const MarvelOriginalAudioSourceInstance*x;if(!marvel_original_audio_init_current_sfx(o,(int32_t)i,&x))return false;
        if(contains(x->source_name,"VOBubble",8)){
            /* Source AudioManager.SetSFXPausedOnStart writes the actual
             * existing instance property, no event creation or playback. */
            o->instances[x->ordinal].paused_on_start=true;p->writes++;
        }
        p->inspected++;
    }
    p->initialized_sound_properties=true;return true;
}
