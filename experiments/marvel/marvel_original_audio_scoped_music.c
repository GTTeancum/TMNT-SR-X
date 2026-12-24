#include "marvel_original_audio_scoped_music.h"
#include <math.h>
#include <string.h>
static bool owner(void*ctx,uint64_t gen,int ch)
{
    MarvelOriginalScopedMusic*s=ctx;
    return s&&s->catalog&&s->catalog->accepted&&s->catalog->generation==gen&&ch==s->channel&&
        s->ops&&(s->shared_backend?(s->ops->owns_shared_native_audio&&s->ops->owns_shared_native_audio(s->ops->ctx,gen,ch)):
        (s->ops->owns_exclusive_native_audio&&s->ops->owns_exclusive_native_audio(s->ops->ctx,gen)));
}
static bool exact_file(void*ctx,const MarvelOriginalPcmProof*p,FILE*f)
{
    MarvelOriginalScopedMusic*s=ctx;
    return s&&p==&s->variant.pcm&&f&&owner(ctx,p->source_generation,s->channel);
}
static MarvelOriginalPcmFileLease* borrow_file(void*u,const MarvelOriginalPcmProof*p)
{
    MarvelOriginalScopedMusic*s=u;return s&&p==&s->variant.pcm&&owner(s,p->source_generation,s->channel)&&s->ops->borrow_actual_music_file?
        s->ops->borrow_actual_music_file(s->ops->ctx,p):NULL;
}
static bool owns_file(void*u,const MarvelOriginalPcmFileLease*l,const MarvelOriginalPcmProof*p)
{
    MarvelOriginalScopedMusic*s=u;return s&&p==&s->variant.pcm&&owner(s,p->source_generation,s->channel)&&s->ops->owns_actual_music_file&&
        s->ops->owns_actual_music_file(s->ops->ctx,l,p);
}
static bool volume(MarvelOriginalScopedMusic*s)
{
    MarvelOriginalAudioVolumes current;
    return s&&owner(s,s->catalog->generation,s->channel)&&s->ops->read_actual_source_volumes&&
        s->ops->read_actual_source_volumes(s->ops->ctx,&current)&&
        marvel_original_audio_scalar_project(s->scalar,&s->event,&s->plan,&current,&s->projection)&&
        s->projection.scalar_only;
}
static void stage(const MarvelOriginalScopedMusicOps*o,uint32_t v){if(o&&o->diagnostic_stage)*o->diagnostic_stage=v;}
bool marvel_original_scoped_music_resolve_name(const MarvelOriginalAudioCatalog*c,MarvelCookedBytes name,int32_t*out)
{
    if(!c||!c->accepted||!out||!name.data||!name.size||name.size>=128||memchr(name.data,0,name.size))return false;
    *out=-1;bool mus=name.size>=3&&!memcmp(name.data,"MUS",3);
    for(size_t i=0;i<c->event_count;i++){
        MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(c,(int32_t)i+1,&e))return false;
        if(!(e.kind&1)||e.name.size<name.size+(mus?0u:1u)||memcmp(e.name.data+e.name.size-name.size,name.data,name.size))continue;
        if(!mus&&e.name.data[e.name.size-name.size-1]!='/')continue;
        if(*out>=0)return false;*out=e.handle;
    }
    return true;
}
bool marvel_original_scoped_music_same_request(const MarvelOriginalScopedMusic*s,MarvelCookedBytes name)
{return s&&s->active&&name.data&&strlen(s->requested_name)==name.size&&!memcmp(s->requested_name,name.data,name.size);}
static bool start(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*scalar,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name,bool boundary,bool loop,bool resume,bool paused,int channel)
{
    stage(ops,1);if(paused&&!boundary)return false;
    if(!s||!c||!c->accepted||!scalar||!scalar->accepted||scalar->catalog!=c||!ops||
       (!!ops->owns_exclusive_native_audio==!!ops->owns_shared_native_audio)||channel<2||channel>=24||
       (!!ops->borrow_actual_music_file!=!!ops->owns_actual_music_file)||
       (!!ops->before_original_music_start!=!!ops->after_original_music_start)||
       (ops->owns_shared_native_audio?!ops->owns_shared_native_audio(ops->ctx,c->generation,channel):(channel!=2||!ops->owns_exclusive_native_audio(ops->ctx,c->generation)))||
       !ops->read_actual_source_volumes||(boundary&&!loop)||!name.data||!name.size||name.size>=sizeof s->requested_name||
       (!boundary&&(!ops->observed_original_play_music||!ops->observed_original_play_music(ops->ctx,name,loop,resume))))return false;
    stage(ops,2);int32_t handle;
    if(!marvel_original_scoped_music_resolve_name(c,name,&handle)||handle<0)return false;stage(ops,3);
    if(s->active){
        if(!boundary&&resume&&!s->diagnostic_boundary&&s->catalog==c&&s->event.handle==handle&&marvel_original_scoped_music_same_request(s,name)&&s->ops==ops&&
            owner(s,c->generation,s->channel)&&s->channel==channel)return true;
        if(!marvel_original_scoped_music_close(s))return false;
    }
    MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!marvel_original_audio_event_by_handle(c,handle,&e)||!(e.kind&1)||
       !marvel_original_audio_read_plan(c,&e,&p)||p.loop_kind!=2||p.selection||p.variants!=1||p.automation)return false;stage(ops,4);
    memset(s,0,sizeof *s);s->channel=channel;s->catalog=c;s->scalar=scalar;s->ops=ops;s->event=e;s->plan=p;s->diagnostic_boundary=boundary;s->diagnostic_paused=paused;s->shared_backend=ops->owns_shared_native_audio!=NULL;
    if(!marvel_original_audio_read_variant(c,&s->event,&s->plan,0,&s->variant))return false;stage(ops,5);
    if(s->variant.pitch!=0||s->variant.volume_db!=0)return false;stage(ops,6);
    if(!volume(s))return false;stage(ops,7);
    uint32_t first=s->variant.first,event_end=s->variant.first+s->plan.timeline_end;
    if(boundary){
        if(event_end-s->plan.loop_first<=MARVEL_PCM_BLOCK_FRAMES||event_end-first<MARVEL_PCM_BLOCK_FRAMES)return false;
        first=event_end-MARVEL_PCM_BLOCK_FRAMES;
    }
    stage(ops,8);if(!s->shared_backend&&ndspInit()!=0)return false;
    s->pcm_ops=(MarvelOriginalPcmOps){.ctx=s,.verify_actual_file=exact_file,.owns_channel=owner,.diagnostic_stage=ops->pcm_diagnostic_stage,
        .borrow_file_lease=ops->borrow_actual_music_file?borrow_file:NULL,.owns_file_lease=ops->owns_actual_music_file?owns_file:NULL};stage(ops,9);
    tmnxAudioSnapshot(&s->before);
    if(!boundary&&ops->before_original_music_start&&!ops->before_original_music_start(ops->ctx,&s->event,name)){
        if(!s->shared_backend)ndspExit();return false;
    }
    if(!(paused?marvel_original_pcm_open_timeline_paused:marvel_original_pcm_open_timeline)(
       &s->stream,&s->variant.pcm,&s->pcm_ops,channel,first,s->variant.end,event_end,true,
       s->plan.loop_first,48000.f,s->projection.scalar_gain,s->projection.scalar_gain)){
        if(!s->shared_backend)ndspExit();return false;}
    memcpy(s->requested_name,name.data,name.size);s->requested_name[name.size]=0;s->requested_loop=loop;
    s->active=true;
    if(!boundary&&ops->after_original_music_start&&!ops->after_original_music_start(ops->ctx,&s->event,name,s->plan.timeline_end)){
        (void)marvel_original_scoped_music_close(s);return false;
    }
    stage(ops,10);return true;
}
bool marvel_original_scoped_music_start(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name,bool loop,bool resume)
{return start(s,c,m,ops,name,false,loop,resume,false,2);}
bool marvel_original_scoped_music_start_channel(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name,bool loop,bool resume,int channel)
{return start(s,c,m,ops,name,false,loop,resume,false,channel);}
bool marvel_original_scoped_music_boundary(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name)
{return start(s,c,m,ops,name,true,true,false,false,2);}
bool marvel_original_scoped_music_boundary_paused(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name)
{return start(s,c,m,ops,name,true,true,false,true,2);}
bool marvel_original_scoped_music_resume_diagnostic(MarvelOriginalScopedMusic*s)
{
    if(!s||!s->active||!s->diagnostic_boundary||!s->diagnostic_paused||!owner(s,s->catalog->generation,s->channel)||
       s->stream.completed_source_frames||s->stream.completed_wraps)return false;
    ndspChnSetPaused(s->channel,false);s->diagnostic_paused=false;return true;
}
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
bool marvel_original_scoped_music_release_request(MarvelOriginalScopedMusic*s)
{
    if(!s||!s->active||s->diagnostic_boundary||s->diagnostic_paused||s->source_release_pending||s->source_release_scheduled||
       !owner(s,s->catalog->generation,s->channel)||s->plan.source_flags!=0x1641u||s->plan.loop_kind!=2||s->plan.automation||
       s->plan.selection||s->plan.variants!=1||s->variant.pitch||s->variant.volume_db||!s->stream.loop)return false;
    uint64_t played;bool playing;
    if(!tmnxAudioReadUnitPCMProgress(s->channel,&played,&playing)||!playing||played<1024u)return false;
    s->source_release_pending=true;return true;
}
bool marvel_original_scoped_music_release_update(MarvelOriginalScopedMusic*s,uint64_t clock)
{
    if(!s||!s->source_release_pending||s->source_release_scheduled||!s->active||!owner(s,s->catalog->generation,s->channel)||
       !tmnxAudioScheduleSourcePCMRelease(s->channel,clock,UINT64_MAX,&s->release))return false;
    s->source_release_pending=false;s->source_release_scheduled=true;return true;
}
#endif
bool marvel_original_scoped_music_tick(MarvelOriginalScopedMusic*s)
{
    if(!s||!s->active||s->diagnostic_paused||!volume(s))return false;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    if(s->source_release_scheduled){
        if(!tmnxAudioReadSourcePCMRelease(s->channel,&s->release))return false;
    }else
#endif
    if(!marvel_original_pcm_update(&s->stream))return false;
    float mix[12]={s->projection.scalar_gain,s->projection.scalar_gain};ndspChnSetMix(s->channel,mix);
    return true;
}
bool marvel_original_scoped_music_query(MarvelOriginalScopedMusic*s,MarvelOriginalScopedMusicRecord*out)
{
    if(!s||!s->active||!out||!owner(s,s->catalog->generation,s->channel))return false;
    bool playing=false;uint64_t frames,wraps;uint32_t cursor;TmnxAudioStats actual;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    if(s->source_release_scheduled){
        if(!tmnxAudioReadSourcePCMRelease(s->channel,&s->release))return false;
        playing=s->release.playing;
    }else
#endif
    if(!marvel_original_pcm_is_playing(&s->stream,&playing))return false;
    if(
       !marvel_original_pcm_progress(&s->stream,&frames,&wraps,&cursor))return false;
    tmnxAudioSnapshot(&actual);
    if(actual.frames<s->before.frames||actual.audible_frames<s->before.audible_frames||actual.callbacks<s->before.callbacks)return false;
    *out=(MarvelOriginalScopedMusicRecord){.physical_frames=s->variant.pcm.frames,.source_loop_first=s->plan.loop_first,
        .source_loop_end=s->stream.end,.completed_tail_frames=s->stream.completed_tail_frames,.completed_source_cursor=cursor,.completed_source_frames=frames,
        .completed_wraps=wraps,.audible_frames=actual.audible_frames-s->before.audible_frames,
        .output_frames=actual.frames-s->before.frames,.callbacks=actual.callbacks-s->before.callbacks,
        .physical_opens=actual.physical_opens,.static_db=s->projection.static_db,.vca_db=s->projection.vca_db,
        .actual_gain=s->projection.scalar_gain,.actual_source_occurrence=!s->diagnostic_boundary,
        .actual_native_playing=playing,.diagnostic_boundary=s->diagnostic_boundary,.scalar_only=true,.shared_backend=s->shared_backend,.requested_loop=s->requested_loop};
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    if(s->source_release_scheduled){
        out->source_release_scheduled=true;out->source_release_completed=s->release.released;
        out->actual_release_output_frames=s->release.rendered_source_frames;
    }
#endif
    memcpy(out->event_guid,s->event.guid,16);return true;
}
bool marvel_original_scoped_music_close(MarvelOriginalScopedMusic*s)
{
    if(!s)return false;
    if(!s->active)return !marvel_original_pcm_source_live(&s->stream);
    if(!owner(s,s->catalog->generation,s->channel))return false;
    marvel_original_pcm_close(&s->stream);if(marvel_original_pcm_source_live(&s->stream))return false;
    if(!s->shared_backend)ndspExit();s->active=false;return true;
}
