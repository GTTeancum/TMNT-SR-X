#include "marvel_original_audio_scoped_music.h"
#include <math.h>
#include <string.h>
static bool owner(void*ctx,uint64_t gen,int ch)
{
    MarvelOriginalScopedMusic*s=ctx;
    return s&&s->catalog&&s->catalog->accepted&&s->catalog->generation==gen&&ch==2&&
        s->ops&&(s->shared_backend?(s->ops->owns_shared_native_audio&&s->ops->owns_shared_native_audio(s->ops->ctx,gen,ch)):
        (s->ops->owns_exclusive_native_audio&&s->ops->owns_exclusive_native_audio(s->ops->ctx,gen)));
}
static bool exact_file(void*ctx,const MarvelOriginalPcmProof*p,FILE*f)
{
    MarvelOriginalScopedMusic*s=ctx;
    return s&&p==&s->variant.pcm&&f&&owner(ctx,p->source_generation,2);
}
static bool volume(MarvelOriginalScopedMusic*s)
{
    MarvelOriginalAudioVolumes current;
    return s&&owner(s,s->catalog->generation,2)&&s->ops->read_actual_source_volumes&&
        s->ops->read_actual_source_volumes(s->ops->ctx,&current)&&
        marvel_original_audio_scalar_project(s->scalar,&s->event,&s->plan,&current,&s->projection)&&
        s->projection.scalar_only;
}
static void stage(const MarvelOriginalScopedMusicOps*o,uint32_t v){if(o&&o->diagnostic_stage)*o->diagnostic_stage=v;}
static bool start(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*scalar,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name,bool boundary,bool loop,bool resume,bool paused)
{
    stage(ops,1);if(paused&&!boundary)return false;
    if(!s||!c||!c->accepted||!scalar||!scalar->accepted||scalar->catalog!=c||!ops||
       (!!ops->owns_exclusive_native_audio==!!ops->owns_shared_native_audio)||
       (ops->owns_shared_native_audio?!ops->owns_shared_native_audio(ops->ctx,c->generation,2):!ops->owns_exclusive_native_audio(ops->ctx,c->generation))||
       !ops->read_actual_source_volumes||!loop||!name.data||!name.size||
       (!boundary&&(!ops->observed_original_play_music||!ops->observed_original_play_music(ops->ctx,name,loop,resume))))return false;
    stage(ops,2);int32_t handle;
    if(!marvel_original_audio_find_event(c,name,true,&handle)||handle<0)return false;stage(ops,3);
    if(s->active){
        if(!boundary&&resume&&!s->diagnostic_boundary&&s->catalog==c&&s->event.handle==handle&&s->ops==ops&&
            owner(s,c->generation,2))return true;
        if(!marvel_original_scoped_music_close(s))return false;
    }
    MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!marvel_original_audio_event_by_handle(c,handle,&e)||!(e.kind&1)||
       !marvel_original_audio_read_plan(c,&e,&p)||p.loop_kind!=2||p.selection||p.variants!=1||p.automation)return false;stage(ops,4);
    memset(s,0,sizeof *s);s->catalog=c;s->scalar=scalar;s->ops=ops;s->event=e;s->plan=p;s->diagnostic_boundary=boundary;s->diagnostic_paused=paused;s->shared_backend=ops->owns_shared_native_audio!=NULL;
    if(!marvel_original_audio_read_variant(c,&s->event,&s->plan,0,&s->variant))return false;stage(ops,5);
    if(s->variant.pitch!=0||s->variant.volume_db!=0)return false;stage(ops,6);
    if(!volume(s))return false;stage(ops,7);
    uint32_t first=s->variant.first,event_end=s->variant.first+s->plan.timeline_end;
    if(boundary){
        if(event_end-s->plan.loop_first<=MARVEL_PCM_BLOCK_FRAMES||event_end-first<MARVEL_PCM_BLOCK_FRAMES)return false;
        first=event_end-MARVEL_PCM_BLOCK_FRAMES;
    }
    stage(ops,8);if(!s->shared_backend&&ndspInit()!=0)return false;
    s->pcm_ops=(MarvelOriginalPcmOps){.ctx=s,.verify_actual_file=exact_file,.owns_channel=owner,.diagnostic_stage=ops->pcm_diagnostic_stage};stage(ops,9);
    tmnxAudioSnapshot(&s->before);
    if(!(paused?marvel_original_pcm_open_timeline_paused:marvel_original_pcm_open_timeline)(
       &s->stream,&s->variant.pcm,&s->pcm_ops,2,first,s->variant.end,event_end,true,
       s->plan.loop_first,48000.f,s->projection.scalar_gain,s->projection.scalar_gain)){
        if(!s->shared_backend)ndspExit();return false;}
    s->active=true;stage(ops,10);return true;
}
bool marvel_original_scoped_music_start(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name,bool loop,bool resume)
{return start(s,c,m,ops,name,false,loop,resume,false);}
bool marvel_original_scoped_music_boundary(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name)
{return start(s,c,m,ops,name,true,true,false,false);}
bool marvel_original_scoped_music_boundary_paused(MarvelOriginalScopedMusic*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalScopedMusicOps*ops,MarvelCookedBytes name)
{return start(s,c,m,ops,name,true,true,false,true);}
bool marvel_original_scoped_music_resume_diagnostic(MarvelOriginalScopedMusic*s)
{
    if(!s||!s->active||!s->diagnostic_boundary||!s->diagnostic_paused||!owner(s,s->catalog->generation,2)||
       s->stream.completed_source_frames||s->stream.completed_wraps)return false;
    ndspChnSetPaused(2,false);s->diagnostic_paused=false;return true;
}
bool marvel_original_scoped_music_tick(MarvelOriginalScopedMusic*s)
{
    if(!s||!s->active||s->diagnostic_paused||!volume(s)||!marvel_original_pcm_update(&s->stream))return false;
    float mix[12]={s->projection.scalar_gain,s->projection.scalar_gain};ndspChnSetMix(2,mix);
    return true;
}
bool marvel_original_scoped_music_query(MarvelOriginalScopedMusic*s,MarvelOriginalScopedMusicRecord*out)
{
    if(!s||!s->active||!out||!owner(s,s->catalog->generation,2))return false;
    bool playing=false;uint64_t frames,wraps;uint32_t cursor;TmnxAudioStats actual;
    if(!marvel_original_pcm_is_playing(&s->stream,&playing)||
       !marvel_original_pcm_progress(&s->stream,&frames,&wraps,&cursor))return false;
    tmnxAudioSnapshot(&actual);
    if(actual.frames<s->before.frames||actual.audible_frames<s->before.audible_frames||actual.callbacks<s->before.callbacks)return false;
    *out=(MarvelOriginalScopedMusicRecord){.physical_frames=s->variant.pcm.frames,.source_loop_first=s->plan.loop_first,
        .source_loop_end=s->stream.end,.completed_tail_frames=s->stream.completed_tail_frames,.completed_source_cursor=cursor,.completed_source_frames=frames,
        .completed_wraps=wraps,.audible_frames=actual.audible_frames-s->before.audible_frames,
        .output_frames=actual.frames-s->before.frames,.callbacks=actual.callbacks-s->before.callbacks,
        .physical_opens=actual.physical_opens,.static_db=s->projection.static_db,.vca_db=s->projection.vca_db,
        .actual_gain=s->projection.scalar_gain,.actual_source_occurrence=!s->diagnostic_boundary,
        .actual_native_playing=playing,.diagnostic_boundary=s->diagnostic_boundary,.scalar_only=true,.shared_backend=s->shared_backend};
    memcpy(out->event_guid,s->event.guid,16);return true;
}
bool marvel_original_scoped_music_close(MarvelOriginalScopedMusic*s)
{
    if(!s)return false;
    if(!s->active)return !marvel_original_pcm_source_live(&s->stream);
    if(!owner(s,s->catalog->generation,2))return false;
    marvel_original_pcm_close(&s->stream);if(marvel_original_pcm_source_live(&s->stream))return false;
    if(!s->shared_backend)ndspExit();s->active=false;return true;
}
