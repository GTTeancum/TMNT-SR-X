#include "marvel_original_frontend_audio_owner.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool live(const MarvelOriginalFrontendAudio*a)
{return a&&a->prepared&&!a->failed&&a->backend&&a->catalog&&a->catalog->accepted&&a->mix&&a->mix->accepted&&a->mix->catalog==a->catalog&&
    a->layers&&a->layers->accepted&&a->layers->catalog==a->catalog&&a->curves&&a->curves->accepted&&a->curves->catalog==a->catalog&&a->ops&&
    a->ops->owns_audio_session(a->ops->ctx,a->catalog->generation)&&a->ops->owns_menu_source(a->ops->ctx,a->menu_source,a->catalog->generation)&&
    a->ops->owns_native_endpoint(a->ops->ctx,a->catalog->generation);}
static bool fail(MarvelOriginalFrontendAudio*a){if(a)a->failed=true;return false;}
static bool backend(void*u,uint64_t gen,int ch)
{MarvelOriginalFrontendAudio*a=u;return a&&a->backend&&a->catalog&&a->catalog->accepted&&gen==a->catalog->generation&&ch>=2&&ch<24&&
    (a->voice_mask&(1u<<ch))&&a->ops&&a->ops->owns_native_endpoint(a->ops->ctx,gen);}
static bool claim(void*u,uint64_t gen,int*out)
{
    MarvelOriginalFrontendAudio*a=u;if(!live(a)||!out||gen!=a->catalog->generation)return false;
    for(int i=3;i<24;i++)if(!(a->voice_mask&(1u<<i))){if(ndspChnIsPlaying(i))return false;a->voice_mask|=1u<<i;*out=i;return true;}return false;
}
static void release(void*u,uint64_t gen,int ch)
{MarvelOriginalFrontendAudio*a=u;if(!backend(a,gen,ch)||ch==2||ndspChnIsPlaying(ch)){if(a)a->failed=true;return;}a->voice_mask&=~(1u<<ch);}
static bool volumes(void*u,MarvelOriginalAudioVolumes*out)
{MarvelOriginalFrontendAudio*a=u;return live(a)&&a->ops->read_actual_source_volumes(a->ops->ctx,out);}
static bool observed_music(void*u,MarvelCookedBytes name,bool loop,bool resume)
{MarvelOriginalFrontendAudio*a=u;return live(a)&&a->pending_live&&a->pending_music&&eq(name,a->pending)&&loop==a->pending_loop&&resume==a->pending_resume;}
static bool before_music(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name)
{
    MarvelOriginalFrontendAudio*a=u;
    return live(a)&&a->pending_live&&a->pending_music&&eq(a->pending,name)&&e&&(e->kind&1)&&a->ops->before_source_music&&
        a->ops->before_source_music(a->ops->ctx,e,name);
}
static bool after_music(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name,uint32_t duration)
{
    MarvelOriginalFrontendAudio*a=u;
    return live(a)&&a->pending_live&&a->pending_music&&eq(a->pending,name)&&e&&(e->kind&1)&&duration&&a->ops->after_source_music&&
        a->ops->after_source_music(a->ops->ctx,e,name,duration);
}
static bool observed_layer(void*u,const MarvelOriginalAudioEvent*event)
{MarvelOriginalFrontendAudio*a=u;return live(a)&&a->pending_live&&!a->pending_music&&event&&eq(event->name,a->pending);}
static bool observed_sfx(void*u,const MarvelOriginalAudioEvent*event,int32_t player)
{MarvelOriginalFrontendAudio*a=u;return observed_layer(u,event)&&player==a->pending_player;}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player)
{MarvelOriginalFrontendAudio*a=u;return observed_sfx(u,e,player)&&a->ops->before_source_sound(a->ops->ctx,e,player);}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t duration)
{MarvelOriginalFrontendAudio*a=u;return observed_sfx(u,e,player)&&a->ops->after_source_sound(a->ops->ctx,e,player,duration);}
static bool choose(void*u,const MarvelOriginalLayerPlan*p,unsigned*out)
{
    MarvelOriginalFrontendAudio*a=u;
    if(!live(a)||!p||!eq(p->event.name,a->menu.press_any_button_sound))return false;
    return marvel_original_audio_smart_random_choose(&a->title_random,p,out);
}
static MarvelCookedBytes menu_name(const MarvelCookedBootMenuSettings*m,const char*setting,bool*music)
{
    *music=false;if(!setting)return (MarvelCookedBytes){0};
    if(!strcmp(setting,"PressAnyButtonMusic")){*music=true;return m->press_any_button_music;}
    if(!strcmp(setting,"MainMenuMusic")){*music=true;return m->main_menu_music;}
    if(!strcmp(setting,"HeroAndMapSelectionMusic")){*music=true;return m->hero_and_map_music;}
    if(!strcmp(setting,"PressAnyButtonSound"))return m->press_any_button_sound;
    if(!strcmp(setting,"MenuConfirmSound"))return m->menu_confirm;
    if(!strcmp(setting,"MenuMoveCursorSound"))return m->cursor_move;
    if(!strcmp(setting,"MenuHorizontalMoveCursorSound"))return m->menu_horizontal_move;
    if(!strcmp(setting,"CharacterSelectConfirmSound"))return m->character_confirm;
    if(!strcmp(setting,"CharacterSelectMoveCursorSound"))return m->character_move;
    if(!strcmp(setting,"PaletteChangeSound"))return m->palette_change;
    if(!strcmp(setting,"MenuExitSound"))return m->menu_exit;
    return (MarvelCookedBytes){0};
}
bool marvel_original_frontend_audio_setting(const MarvelOriginalFrontendAudio*a,const char*setting,bool*music,MarvelCookedBytes*out)
{
    if(!live(a)||!music||!out)return false;
    *out=menu_name(&a->menu,setting,music);return out->data&&out->size;
}
static bool release_layer_samples(MarvelOriginalFrontendAudio*a)
{
    if(!a)return false;
    for(size_t i=0;i<a->layer_sample_count;i++)marvel_original_pcm_resident_release(a->layer_samples+i);
    a->layer_sample_count=a->layer_sample_bytes=0;return true;
}
static bool load_layer_samples(MarvelOriginalFrontendAudio*a)
{
    /* Actual MLY source owner enumerates 4 layered UI events and exact
     * authored instruments/alternatives; no inferred missing sample.
     * Deduplicate only same authenticated waveform key+full proof. */
    const MarvelOriginalLayerCatalog*l=a->layers;
    if(!l||!l->accepted||!l->catalog)return false;
    size_t seen=0;
    for(size_t k=0;k<l->count;k++){
        MarvelOriginalLayerPlan p;if(!marvel_original_layer_plan_at(l,k,&p))goto fail;
        ++seen;
        for(size_t j=0;j<p.direct+p.alternatives;j++){
            MarvelOriginalLayerRow row;if(!marvel_original_layer_read_row(l,&p,j,&row))goto fail;
            bool found=false;
            for(size_t z=0;z<a->layer_sample_count;z++){
                MarvelOriginalPcmResident*r=a->layer_samples+z;
                if(strcmp(r->key,row.key))continue;
                if(found||!marvel_original_pcm_resident_matches(r,&row.pcm))goto fail;
                found=true;
            }
            if(found)continue;
            if(a->layer_sample_count>=MARVEL_FRONTEND_SOURCE_LAYER_SAMPLES||a->layer_sample_bytes>=MARVEL_FRONTEND_SOURCE_LAYER_BYTES||
               !marvel_original_pcm_resident_load(a->layer_samples+a->layer_sample_count,&row.pcm,
                   MARVEL_FRONTEND_SOURCE_LAYER_BYTES-a->layer_sample_bytes))goto fail;
            a->layer_sample_count++;a->layer_sample_bytes+=row.pcm.extent;
        }
    }
    if(seen!=l->count||!a->layer_sample_count)goto fail;
    return true;
fail:
    release_layer_samples(a);return false;
}
static const MarvelOriginalPcmResident* borrow_layer_sample(void*u,const MarvelOriginalLayerPlan*p,const MarvelOriginalLayerRow*row)
{
    MarvelOriginalFrontendAudio*a=u;if(!live(a)||!p||!row)return NULL;
    /* Actual resident immutable source sample retained by this AudioManager,
     * same source manifest generation. Distinct event requests share bytes,
     * but retain independent original choice/curve/voice instances. */
    for(size_t i=0;i<a->layer_sample_count;i++)if(marvel_original_pcm_resident_matches(a->layer_samples+i,&row->pcm))return a->layer_samples+i;
    return NULL;
}
static bool owns_layer_sample(void*u,const MarvelOriginalLayerPlan*p,const MarvelOriginalLayerRow*row,const MarvelOriginalPcmResident*r)
{return r&&borrow_layer_sample(u,p,row)==r;}
static bool release_music_files(MarvelOriginalFrontendAudio*a)
{
    if(!a)return false;
    for(size_t i=0;i<a->music_file_count;i++)if(!marvel_original_pcm_file_lease_release(a->music_files+i))return false;
    a->music_file_count=0;return true;
}
static bool load_music_files(MarvelOriginalFrontendAudio*a)
{
    const char*names[]={"MUS/Menus/MainMenu","MUS/Menus/HeroMapSelection","MUS/Menus/Cutscenes","MUS/Levels/01_NYC"};
    for(size_t i=0;i<4;i++){
        int32_t h;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;MarvelOriginalAudioVariant v;
        if(!marvel_original_audio_find_event(a->catalog,(MarvelCookedBytes){(const uint8_t*)names[i],strlen(names[i])},true,&h)||h<=0||
           !marvel_original_audio_event_by_handle(a->catalog,h,&e)||!marvel_original_audio_read_plan(a->catalog,&e,&p)||
           p.loop_kind!=2||p.variants!=1||p.selection||p.automation||!marvel_original_audio_read_variant(a->catalog,&e,&p,0,&v)||
           !marvel_original_pcm_file_lease_load(a->music_files+a->music_file_count,&v.pcm))goto fail;
        ++a->music_file_count;
    }
    return true;
fail:
    release_music_files(a);return false;
}
static MarvelOriginalPcmFileLease*borrow_music(void*u,const MarvelOriginalPcmProof*p)
{
    MarvelOriginalFrontendAudio*a=u;if(!live(a)||!p)return NULL;
    MarvelOriginalPcmFileLease*found=NULL;
    for(size_t i=0;i<a->music_file_count;i++)if(marvel_original_pcm_file_lease_matches(a->music_files+i,p)){
        if(found)return NULL;found=a->music_files+i;}
    return found;
}
static bool owns_music_file(void*u,const MarvelOriginalPcmFileLease*l,const MarvelOriginalPcmProof*p)
{return l&&borrow_music(u,p)==l;}
bool marvel_original_frontend_audio_prepare(MarvelOriginalFrontendAudio*a,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalLayerCatalog*l,const MarvelOriginalVoiceCurves*v,MarvelCookedBytes menu,const MarvelOriginalFrontendAudioOps*o)
{
    if(!a||a->prepared||!c||!c->accepted||!m||!m->accepted||m->catalog!=c||!l||!l->accepted||l->catalog!=c||!v||!v->accepted||v->catalog!=c||
       !o||!o->owns_audio_session||!o->owns_menu_source||!o->owns_native_endpoint||!o->read_actual_source_volumes||!o->reached_menu_request||
       (!!o->before_source_music!=!!o->after_source_music)||(o->reached_music_replacement&&(!o->before_source_music||!o->after_source_music))||
       !o->reached_cinematic_request||!o->before_source_sound||!o->after_source_sound||!o->qualify_music_replacement||
       !o->owns_audio_session(o->ctx,c->generation)||!o->owns_menu_source(o->ctx,menu,c->generation)||!o->owns_native_endpoint(o->ctx,c->generation))return false;
    MarvelCookedBootMenuSettings settings;if(!marvel_cooked_boot_menu_settings(menu,&settings)||!settings.press_any_button_music.size||!settings.press_any_button_sound.size)return false;
    memset(a,0,sizeof *a);a->catalog=c;a->mix=m;a->layers=l;a->curves=v;a->ops=o;a->menu_source=menu;a->menu=settings;
    if(!marvel_original_audio_smart_random_prepare(&a->title_random,l,settings.press_any_button_sound)||!load_layer_samples(a))return false;
    if(!load_music_files(a)){release_layer_samples(a);return false;}
    if(ndspInit()!=0){release_music_files(a);release_layer_samples(a);return false;}
    a->backend=true;a->voice_mask=1u<<2;
    a->music_ops=(MarvelOriginalScopedMusicOps){.ctx=a,.observed_original_play_music=observed_music,.read_actual_source_volumes=volumes,.owns_shared_native_audio=backend,
        .borrow_actual_music_file=borrow_music,.owns_actual_music_file=owns_music_file,
        .before_original_music_start=o->before_source_music?before_music:NULL,.after_original_music_start=o->after_source_music?after_music:NULL};
    a->layer_ops=(MarvelOriginalLayerOps){.ctx=a,.observed_actual_source_play=observed_layer,.read_actual_source_volumes=volumes,.choose_actual_smart_random=choose,.claim_voice=claim,.owns_voice=backend,.release_voice=release,.borrow_source_sample=borrow_layer_sample,.owns_source_sample=owns_layer_sample};
    a->sfx_ops=(MarvelOriginalScopedSfxOps){.ctx=a,.observed_actual_play_sound=observed_sfx,.before_source_start=before,.after_source_start=after,.read_actual_source_volumes=volumes,.claim_voice=claim,.owns_voice=backend,.release_voice=release};
    a->prepared=true;return live(a)||fail(a);
}
static bool pending(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,bool music,bool loop,bool resume,int32_t player)
{
    if(!live(a)||a->pending_live||!name.data||!name.size)return false;
    a->pending=name;a->pending_music=music;a->pending_loop=loop;a->pending_resume=resume;a->pending_player=player;a->pending_live=true;return true;
}
static bool music_close(MarvelOriginalFrontendAudio*a,MarvelOriginalScopedMusic*s)
{
    if(!s)return true;int channel=s->channel;
    if(!s->active||!marvel_original_scoped_music_close(s))return false;
    if(channel>2)release(a,a->catalog->generation,channel);
    return !a->failed;
}
static bool music_play(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,bool loop,bool resume)
{
    if(!a||!a->pending_live||!a->pending_music)return false;
    MarvelOriginalScopedMusic*old=a->current_music;
    if(old&&resume&&marvel_original_scoped_music_same_request(old,name))
        return marvel_original_scoped_music_start_channel(old,a->catalog,a->mix,&a->music_ops,name,loop,resume,old->channel);
    if(!a->ops->before_source_music||!a->ops->after_source_music)return false; /* actual source occurrence mandatory */
    /* Source PlayMusic stops old logical current song before new start.
     * Preserve native physical old release queue at its original address,
     * and allocate second stable voice only while old release remains. */
    if(old){
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
        uint64_t context=0;
        if(a->retiring_music||!old->active||!a->ops->qualify_music_replacement(a->ops->ctx,&old->event,name,.2f)||
           !a->ops->reached_music_replacement||!a->ops->reached_music_release_update||
           !a->ops->reached_music_replacement(a->ops->ctx,&old->event,&old->plan,name,.2f,&context)||!context||
           !marvel_original_scoped_music_release_request(old))return false;
        a->retiring_music=old;a->current_music=NULL;a->music_stop_context=context;
#else
        return false;
#endif
    }
    MarvelOriginalScopedMusic*next=!a->music.active?&a->music:(!a->music_alt.active?&a->music_alt:NULL);
    if(!next||next==a->retiring_music)return false;
    int channel=2;
    if(a->retiring_music&&a->retiring_music->channel==2&&!claim(a,a->catalog->generation,&channel))return false;
    if(!marvel_original_scoped_music_start_channel(next,a->catalog,a->mix,&a->music_ops,name,loop,resume,channel)){
        if(channel>2&&!ndspChnIsPlaying(channel)&&!marvel_original_pcm_source_live(&next->stream))release(a,a->catalog->generation,channel);
        return false;
    }
    a->current_music=next;return true;
}
static bool retire_slot(MarvelOriginalFrontendSoundSlot*x)
{
    if(x->layer){if(!marvel_original_layered_close(x->layer))return false;free(x->layer);}
    if(x->simple){if(!marvel_original_scoped_sfx_close(x->simple))return false;free(x->simple);}
    memset(x,0,sizeof *x);return true;
}
static MarvelOriginalFrontendSoundSlot* slot(MarvelOriginalFrontendAudio*a,int32_t h)
{
    MarvelOriginalFrontendSoundSlot*empty=NULL;
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++){MarvelOriginalFrontendSoundSlot*x=a->sounds+i;
      if(x->handle==h)return x;if(!empty&&!x->handle&&!x->layer&&!x->simple)empty=x;}
    return empty;
}
static bool sound_play(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,int32_t player)
{
    int32_t h;if(!a||!a->pending_live||a->pending_music||!marvel_original_audio_find_event(a->catalog,name,false,&h)||h<=0)return false;
    MarvelOriginalFrontendSoundSlot*x=slot(a,h);if(!x||!retire_slot(x))return false;
    MarvelOriginalLayerPlan plan;
    if(marvel_original_layer_find(a->layers,name,&plan)){
      x->layer=calloc(1,sizeof *x->layer);if(!x->layer)return false;x->handle=h;
      if(!before(a,&plan.event,player)||!marvel_original_layered_start(x->layer,a->layers,a->mix,&a->layer_ops,name)||
         !after(a,&plan.event,player,plan.timeline_end))return false;
      x->playing=true;return true;
    }
    x->simple=calloc(1,sizeof *x->simple);if(!x->simple)return false;x->handle=h;
    if(!marvel_original_scoped_sfx_start(x->simple,a->catalog,a->mix,a->curves,&a->sfx_ops,name,player))return false;
    x->playing=true;return true;
}
bool marvel_original_frontend_audio_menu_music(void*u,const char*s)
{
    MarvelOriginalFrontendAudio*a=u;bool music;if(!live(a))return false;MarvelCookedBytes n=menu_name(&a->menu,s,&music);
    if(!music||!n.size||!a->ops->reached_menu_request(a->ops->ctx,s,true,n)||!pending(a,n,true,true,true,-1))return fail(a);
    bool ok=music_play(a,n,true,true);a->pending_live=false;return ok||fail(a);
}
bool marvel_original_frontend_audio_menu_sound(void*u,const char*s)
{
    MarvelOriginalFrontendAudio*a=u;bool music;if(!live(a))return false;MarvelCookedBytes n=menu_name(&a->menu,s,&music);
    if(music||!n.size||!a->ops->reached_menu_request(a->ops->ctx,s,false,n)||!pending(a,n,false,false,false,-1))return fail(a);
    bool ok=sound_play(a,n,-1);a->pending_live=false;return ok||fail(a);
}
bool marvel_original_frontend_audio_cinematic_music(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,bool loop,bool resume)
{
    if(!live(a)||!a->ops->reached_cinematic_request(a->ops->ctx,name,true,loop,resume,-1)||!pending(a,name,true,loop,resume,-1))return fail(a);
    bool ok=music_play(a,name,loop,resume);a->pending_live=false;return ok||fail(a);
}
bool marvel_original_frontend_audio_cinematic_sound(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,int32_t player)
{
    if(!live(a)||!a->ops->reached_cinematic_request(a->ops->ctx,name,false,false,false,player)||!pending(a,name,false,false,false,player))return fail(a);
    bool ok=sound_play(a,name,player);a->pending_live=false;return ok||fail(a);
}
bool marvel_original_frontend_audio_cinematic_sound_index(MarvelOriginalFrontendAudio*a,int32_t h,int32_t player)
{
    MarvelOriginalAudioEvent e;
    /* The original caller uses lookup result only as opaque later
     * PlaySound/index query; unknown/negative is not a source occurrence. */
    if(!live(a)||h<0||!marvel_original_audio_event_by_handle(a->catalog,h,&e)||e.kind&1)return false;
    return marvel_original_frontend_audio_cinematic_sound(a,e.name,player);
}
bool marvel_original_frontend_audio_sound_looped(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,bool*out)
{
    int32_t h;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!live(a)||!out||!marvel_original_audio_find_event(a->catalog,name,false,&h))return false;
    if(h<0){*out=false;return true;}
    if(!marvel_original_audio_event_by_handle(a->catalog,h,&e)||!marvel_original_audio_read_plan(a->catalog,&e,&p))return false;
    *out=p.loop_kind!=0;return true;
}
bool marvel_original_frontend_audio_sound_playing(MarvelOriginalFrontendAudio*a,MarvelCookedBytes name,bool*out)
{
    int32_t h;return live(a)&&marvel_original_audio_find_event(a->catalog,name,false,&h)&&marvel_original_frontend_audio_index_playing(a,h,out);
}
bool marvel_original_frontend_audio_music_playing(MarvelOriginalFrontendAudio*a,bool*out)
{
    if(!live(a)||!out)return false;
    if(!a->current_music){*out=false;return true;}
    MarvelOriginalScopedMusicRecord r; if(!marvel_original_scoped_music_query(a->current_music,&r))return false;
    *out=r.actual_native_playing;return true;
}
const MarvelOriginalScopedMusic*marvel_original_frontend_audio_current_music(const MarvelOriginalFrontendAudio*a)
{return live(a)?a->current_music:NULL;}
bool marvel_original_frontend_audio_logo_play(MarvelOriginalFrontendAudio*a,const MarvelOriginalLogoOrder*order,uint64_t ctx,const char*name,int32_t player)
{
    int32_t source,handle;
    if(!live(a)||!ctx||!name||player!=-1||!order||order->catalog!=a->catalog||
       !marvel_original_logo_source_index(order,name,&source,&handle)||!a->ops->reached_logo_request||
       !a->ops->reached_logo_request(a->ops->ctx,ctx,name,false,player,false,source))return fail(a);
    if(source<0)return !*name&&handle==-1; /* genuine empty FMOD SoundID */
    MarvelCookedBytes n={(const uint8_t*)name,strlen(name)};
    if(!pending(a,n,false,false,false,player))return fail(a);
    bool ok=sound_play(a,n,player);a->pending_live=false;return ok||fail(a);
}
bool marvel_original_frontend_audio_logo_stop(MarvelOriginalFrontendAudio*a,const MarvelOriginalLogoOrder*order,uint64_t ctx,const char*name,bool fade)
{
    int32_t source,handle;
    if(!live(a)||!ctx||!name||!order||order->catalog!=a->catalog||!marvel_original_logo_source_index(order,name,&source,&handle)||
       !a->ops->reached_logo_request||!a->ops->reached_logo_request(a->ops->ctx,ctx,name,true,-1,fade,source))return fail(a);
    if(source<0)return !*name&&handle==-1; /* original Source StopSound missing-ID branch */
    if(!source)return true; /* original source AudioManager.StopSound index0 branch; never opaque handle */
    bool playing;if(!marvel_original_frontend_audio_index_playing(a,handle,&playing))return fail(a);
    if(!playing)return true; /* no active scalar event instance */
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++)if(a->sounds[i].handle==handle){
        MarvelOriginalFrontendSoundSlot*x=a->sounds+i;
        if(!x->simple||x->layer||!x->simple->active)return fail(a);
        if(!fade)return retire_slot(x)||fail(a);
        /* Actual ALLOWFADEOUT mode on source Stop(true), even if the
         * event uses a simple playlist. No fabricated release duration. */
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
        if(a->ops->reached_logo_release_update){
            if(x->logo_stop_context||!marvel_original_scoped_sfx_logo_release_request(x->simple,source))return fail(a);
            x->logo_stop_context=ctx;return true;
        }
#endif
        return (a->ops->begin_logo_release&&a->ops->begin_logo_release(a->ops->ctx,ctx,&x->simple->event,source,x->simple))||fail(a);
    }return fail(a);
}
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
bool marvel_original_frontend_audio_cinematic_stop_music(MarvelOriginalFrontendAudio*a,uint64_t ctx,float fade)
{
    if(!live(a)||!ctx||!isfinite(fade)||fade<0||!a->ops->reached_music_stop||
       !a->ops->reached_music_stop(a->ops->ctx,ctx,a->current_music?&a->current_music->event:NULL,a->current_music?&a->current_music->plan:NULL,fade))return fail(a);
    if(!a->current_music)return true; /* original logical current song null */
    if(a->retiring_music||!a->ops->reached_music_release_update||!marvel_original_scoped_music_release_request(a->current_music))return fail(a);
    a->retiring_music=a->current_music;a->current_music=NULL;a->music_stop_context=ctx;return true;
}
bool marvel_original_frontend_audio_pending_music_context(const MarvelOriginalFrontendAudio*a,uint64_t*ctx,bool*pending)
{
    if(!live(a)||!ctx||!pending)return false;
    *pending=a->retiring_music&&a->retiring_music->active&&a->retiring_music->source_release_pending;*ctx=*pending?a->music_stop_context:0;
    return !*pending||*ctx!=0;
}
bool marvel_original_frontend_audio_music_release_update(MarvelOriginalFrontendAudio*a,uint64_t ctx,uint64_t clock)
{
    uint64_t origin;bool pending;
    return (live(a)&&ctx&&marvel_original_frontend_audio_pending_music_context(a,&origin,&pending)&&pending&&ctx==origin&&
       a->ops->reached_music_release_update&&a->ops->reached_music_release_update(a->ops->ctx,ctx,clock)&&
       marvel_original_scoped_music_release_update(a->retiring_music,clock))||fail(a);
}
#endif
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
bool marvel_original_frontend_audio_pending_logo_context(const MarvelOriginalFrontendAudio*a,uint64_t*ctx,bool*pending)
{
    if(!live(a)||!ctx||!pending)return false;*ctx=0;*pending=false;
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++){
        const MarvelOriginalFrontendSoundSlot*x=a->sounds+i;
        const MarvelOriginalScopedSfx*s=x->simple;
        if(s&&s->logo_release_pending){
            if(!x->logo_stop_context||(*pending&&*ctx!=x->logo_stop_context))return false;
            *ctx=x->logo_stop_context;*pending=true;
        }
    }
    return true;
}
bool marvel_original_frontend_audio_logo_release_update(MarvelOriginalFrontendAudio*a,uint64_t ctx,uint64_t clock)
{
    uint64_t source_ctx=0;bool pending=false;
    /* Source occurrence belongs to the actual Stop requester, not
     * necessarily current Context after original fixed-step transitions. */
    if(!live(a)||!ctx||!marvel_original_frontend_audio_pending_logo_context(a,&source_ctx,&pending)||!pending||source_ctx!=ctx||
       !a->ops->reached_logo_release_update||
       !a->ops->reached_logo_release_update(a->ops->ctx,ctx,clock))return fail(a);
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++){
        MarvelOriginalFrontendSoundSlot*x=a->sounds+i;MarvelOriginalScopedSfx*s=x->simple;
        if(s&&s->logo_release_pending){
            if(x->logo_stop_context!=ctx||!marvel_original_scoped_sfx_logo_release_update(s,clock))return fail(a);
            x->logo_stop_context=0;
        }
    }
    return true;
}
#endif
bool marvel_original_frontend_audio_sound_index(MarvelOriginalFrontendAudio*a,MarvelCookedBytes n,int32_t*out)
{return live(a)&&marvel_original_audio_find_event(a->catalog,n,false,out);}
bool marvel_original_frontend_audio_index_playing(MarvelOriginalFrontendAudio*a,int32_t h,bool*out)
{
    if(!live(a)||!out)return false;*out=false;if(h<0)return true;
    MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(a->catalog,h,&e)||e.kind&1)return false;
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++)if(a->sounds[i].handle==h){MarvelOriginalFrontendSoundSlot*x=a->sounds+i;
      if(x->layer){MarvelOriginalLayeredRecord r;if(!marvel_original_layered_tick(x->layer,&r))return fail(a);x->playing=r.playing;}
      else if(x->simple){MarvelOriginalScopedSfxRecord r;if(!marvel_original_scoped_sfx_tick(x->simple,&r))return fail(a);x->playing=r.playing;}
      *out=x->playing;return true;}return true;
}
bool marvel_original_frontend_audio_tick(MarvelOriginalFrontendAudio*a,MarvelOriginalFrontendAudioRecord*r)
{
    if(!live(a)||!r||a->pending_live)return false;memset(r,0,sizeof *r);r->scalar_only=true;
    if(a->current_music){
        if(!marvel_original_scoped_music_tick(a->current_music)||!marvel_original_scoped_music_query(a->current_music,&r->music))return fail(a);
        r->music_live=r->music.actual_native_playing;r->completed_music_frames=r->music.completed_source_frames;
    }
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    if(a->retiring_music){
        if(!a->music_stop_context||a->retiring_music==a->current_music||!marvel_original_scoped_music_tick(a->retiring_music)||
           !marvel_original_scoped_music_query(a->retiring_music,&r->retiring_music))return fail(a);
        r->retiring_music_live=r->retiring_music.actual_native_playing;
        if(r->retiring_music.source_release_completed){
            if(!music_close(a,a->retiring_music))return fail(a);
            a->retiring_music=NULL;a->music_stop_context=0;
        }
    }
#endif
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++){MarvelOriginalFrontendSoundSlot*x=a->sounds+i;if(!x->handle)continue;
      bool playing;if(!marvel_original_frontend_audio_index_playing(a,x->handle,&playing))return fail(a);
      if(playing){r->live_sound_events++;r->live_sfx_voices+=x->layer?x->layer->count:1;}
      else if(!retire_slot(x))return fail(a);}
    return true;
}
bool marvel_original_frontend_audio_shared_endpoint(void*u,uint64_t generation)
{
    MarvelOriginalFrontendAudio*a=u;return live(a)&&generation==a->catalog->generation;
}
bool marvel_original_frontend_audio_shared_claim(void*u,uint64_t generation,int*out)
{return marvel_original_frontend_audio_shared_endpoint(u,generation)&&claim(u,generation,out);}
bool marvel_original_frontend_audio_shared_voice(void*u,uint64_t generation,int ch)
{return ch>=3&&marvel_original_frontend_audio_shared_endpoint(u,generation)&&backend(u,generation,ch);}
void marvel_original_frontend_audio_shared_release(void*u,uint64_t generation,int ch)
{if(marvel_original_frontend_audio_shared_voice(u,generation,ch))release(u,generation,ch);else fail(u);}
bool marvel_original_frontend_audio_retire(MarvelOriginalFrontendAudio*a)
{
    if(!a||!a->backend||a->pending_live||!a->catalog||!a->ops->owns_native_endpoint(a->ops->ctx,a->catalog->generation))return false;
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++)if(!retire_slot(a->sounds+i))return false;
    if((a->music.active&&!music_close(a,&a->music))||(a->music_alt.active&&!music_close(a,&a->music_alt))||
       a->voice_mask!=(1u<<2)||!release_music_files(a))return false;
    ndspExit();if(!release_layer_samples(a))return false;memset(a,0,sizeof *a);return true;
}
