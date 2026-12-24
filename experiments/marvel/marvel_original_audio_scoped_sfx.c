#include "marvel_original_audio_scoped_sfx.h"
#include <math.h>
#include <string.h>
static bool owns(void*u,uint64_t gen,int ch)
{MarvelOriginalScopedSfx*s=u;return s&&s->claimed&&s->catalog&&s->catalog->accepted&&gen==s->catalog->generation&&ch==s->channel&&s->ops&&s->ops->owns_voice(s->ops->ctx,gen,ch);}
static bool file(void*u,const MarvelOriginalPcmProof*p,FILE*f)
{MarvelOriginalScopedSfx*s=u;return s&&p==&s->variant.pcm&&f&&owns(s,p->source_generation,s->channel);}
static bool transform(void*u,const MarvelOriginalPcmProof*p,uint32_t first,uint8_t*pcm,uint32_t frames,unsigned channels)
{
    MarvelOriginalScopedSfx*s=u;
    return s&&p==&s->variant.pcm&&owns(s,p->source_generation,s->channel)&&s->curve.accepted&&
      marvel_original_voice_curve_transform(s->curves,&s->event,&s->plan,&s->variant,first,pcm,frames,channels);
}
static bool gain(MarvelOriginalScopedSfx*s,float*out)
{
    MarvelOriginalAudioVolumes v;MarvelOriginalAudioScalarProjection p;
    if(!s->ops->read_actual_source_volumes(s->ops->ctx,&v)||!marvel_original_audio_scalar_project(s->scalar,&s->event,&s->plan,&v,&p)||!p.scalar_only)return false;
    *out=p.scalar_gain*powf(10.f,s->variant.volume_db/20.f);return isfinite(*out)&&*out>=0&&*out<=8;
}
bool marvel_original_scoped_sfx_start(MarvelOriginalScopedSfx*s,const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioScalarMix*m,const MarvelOriginalVoiceCurves*curves,
    const MarvelOriginalScopedSfxOps*ops,MarvelCookedBytes name,int32_t player)
{
    if(!s||s->active||s->claimed||!c||!c->accepted||!m||!m->accepted||m->catalog!=c||!ops||!ops->observed_actual_play_sound||!ops->before_source_start||!ops->after_source_start||
       !ops->read_actual_source_volumes||!ops->claim_voice||!ops->owns_voice||!ops->release_voice)return false;
    int32_t handle;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!marvel_original_audio_find_event(c,name,false,&handle)||handle<0||!marvel_original_audio_event_by_handle(c,handle,&e)||e.chance!=1||e.cooldown||
       !marvel_original_audio_read_plan(c,&e,&p)||p.variants!=1||p.selection||p.loop_kind||p.automation>1||!ops->observed_actual_play_sound(ops->ctx,&e,player))return false;
    memset(s,0,sizeof *s);s->catalog=c;s->scalar=m;s->curves=curves;s->ops=ops;s->event=e;s->plan=p;s->player=player;
    if(!marvel_original_audio_read_variant(c,&e,&p,0,&s->variant)||(p.automation==1&&(!curves||!curves->accepted||curves->catalog!=c||
       !marvel_original_voice_curve_bind(curves,&e,&p,&s->variant,&s->curve))))return false;
    float g;if(!gain(s,&g)||!ops->before_source_start(ops->ctx,&e,player)||!ops->claim_voice(ops->ctx,c->generation,&s->channel))return false;
    s->claimed=true;s->pcm_ops=(MarvelOriginalPcmOps){.ctx=s,.verify_actual_file=file,.owns_channel=owns,.transform_pcm=s->curve.accepted?transform:NULL};
    if(!owns(s,c->generation,s->channel)||!marvel_original_pcm_open(&s->stream,&s->variant.pcm,&s->pcm_ops,s->channel,s->variant.first,s->variant.end,false,0,
       s->variant.pcm.sample_rate*powf(2.f,s->variant.pitch/12.f),g,g)){(void)marvel_original_scoped_sfx_close(s);return false;}
    s->active=true;uint32_t duration=p.timeline_end?p.timeline_end:s->variant.end-s->variant.first;
    if(!ops->after_source_start(ops->ctx,&e,player,duration)){s->failed=true;(void)marvel_original_scoped_sfx_close(s);return false;}return true;
}
bool marvel_original_scoped_sfx_tick(MarvelOriginalScopedSfx*s,MarvelOriginalScopedSfxRecord*out)
{
    if(!s||!s->active||s->failed||!out)return false;
    float g;bool playing;uint64_t frames,wraps;uint32_t cursor;
    if(!owns(s,s->catalog->generation,s->channel)||!gain(s,&g)||!marvel_original_pcm_update(&s->stream)||!marvel_original_pcm_is_playing(&s->stream,&playing)||
       !marvel_original_pcm_progress(&s->stream,&frames,&wraps,&cursor)||wraps)return s->failed=true,false;
    float mix[12]={g,g};ndspChnSetMix(s->channel,mix);
    if(!playing&&frames!=s->variant.end-s->variant.first)return s->failed=true,false;
    *out=(MarvelOriginalScopedSfxRecord){.opaque_event=s->event.handle,.physical_first=s->variant.first,.physical_end=s->variant.end,.actual_cursor=cursor,
       .source_duration_frames=s->plan.timeline_end?s->plan.timeline_end:s->variant.end-s->variant.first,.completed_source_frames=frames,.playing=playing,
       .curve_applied=s->curve.accepted,.scalar_only=true};memcpy(out->event_guid,s->event.guid,16);return true;
}
bool marvel_original_scoped_sfx_close(MarvelOriginalScopedSfx*s)
{
    if(!s)return false;
    if(s->claimed){if(!owns(s,s->catalog->generation,s->channel))return false;marvel_original_pcm_close(&s->stream);if(marvel_original_pcm_source_live(&s->stream))return false;s->ops->release_voice(s->ops->ctx,s->catalog->generation,s->channel);}
    memset(s,0,sizeof *s);return true;
}
