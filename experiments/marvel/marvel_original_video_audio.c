#include "marvel_original_video_audio.h"
#include "ndsp_xbox.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelOriginalVideoAudio*v){if(v)v->failed=true;return false;}
static bool live(const MarvelOriginalVideoAudio*v)
{
    return v&&v->prepared&&!v->failed&&v->endpoint&&v->ops&&v->context&&
        marvel_original_frontend_audio_shared_endpoint(v->endpoint,v->proof.source_generation)&&
        v->ops->owns_video_context(v->ops->ctx,v->context,&v->proof);
}
static bool owns_channel(void*u,uint64_t generation,int ch)
{
    MarvelOriginalVideoAudio*v=u;return v&&v->prepared&&v->claimed&&v->channel==ch&&generation==v->proof.source_generation&&
       marvel_original_frontend_audio_shared_voice(v->endpoint,generation,ch);
}
static bool verify(void*u,const MarvelOriginalPcmProof*p,FILE*f)
{
    MarvelOriginalVideoAudio*v=u;return live(v)&&p==&v->proof&&f&&v->ops->verify_original_track(v->ops->ctx,v->context,p,f);
}
static bool gain(MarvelOriginalVideoAudio*v)
{
    if(!v->gain_set)return false;if(!v->claimed)return true;
    if(!owns_channel(v,v->proof.source_generation,v->channel))return false;
    float g=v->muted?0:v->source_gain;float mix[12]={g,g};ndspChnSetMix(v->channel,mix);return true;
}
bool marvel_original_video_audio_prepare(MarvelOriginalVideoAudio*v,MarvelOriginalFrontendAudio*endpoint,uint64_t ctx,
    const MarvelOriginalPcmProof*p,const MarvelOriginalVideoAudioOps*ops)
{
#ifndef TMNX_MARVEL_UNIT_PCM_OUTPUT_CLOCK
    (void)v;(void)endpoint;(void)ctx;(void)p;(void)ops;return false;
#else
    if(!v||v->prepared||v->failed||!endpoint||!ctx||!p||!p->key||strcmp(p->key,"video/MCI_IntroAnimation.wav")||
       p->sample_rate!=48000||p->channels!=2||!p->frames||p->frames>(SIZE_MAX-44)/4||p->extent!=44+(size_t)p->frames*4||
       !ops||!ops->owns_video_context||!ops->verify_original_track||!ops->owns_actual_gain||!ops->owns_actual_mute||
       !ops->reached_actual_play||!ops->reached_actual_stop||!ops->reached_actual_dispose||
       !marvel_original_frontend_audio_shared_endpoint(endpoint,p->source_generation))return false;
    uint8_t hash=0;for(unsigned i=0;i<32;i++)hash|=p->sha256[i];if(!hash)return false;
    memset(v,0,sizeof *v);v->endpoint=endpoint;v->context=ctx;v->ops=ops;v->proof=*p;
    v->proof.key="video/MCI_IntroAnimation.wav";v->channel=-1;v->prepared=true;
    v->pcm_ops=(MarvelOriginalPcmOps){.ctx=v,.verify_actual_file=verify,.owns_channel=owns_channel};
    return live(v)||fail(v);
#endif
}
bool marvel_original_video_audio_volume(MarvelOriginalVideoAudio*v,float source_gain)
{
    if(!live(v)||v->stopped||!isfinite(source_gain)||source_gain<0||source_gain>1||
       !v->ops->owns_actual_gain(v->ops->ctx,v->context,source_gain))return fail(v);
    v->source_gain=source_gain;v->gain_set=true;return gain(v)||fail(v);
}
bool marvel_original_video_audio_muted(MarvelOriginalVideoAudio*v,bool muted)
{
    if(!live(v)||v->stopped||!v->ops->owns_actual_mute(v->ops->ctx,v->context,muted))return fail(v);
    v->muted=muted;return !v->gain_set||gain(v)||fail(v);
}
bool marvel_original_video_audio_play(MarvelOriginalVideoAudio*v)
{
    if(!live(v)||v->claimed||v->started||v->stopped||!v->gain_set||
       !v->ops->reached_actual_play(v->ops->ctx,v->context)||
       !marvel_original_frontend_audio_shared_claim(v->endpoint,v->proof.source_generation,&v->channel))return fail(v);
    v->claimed=true;
    float g=v->muted?0:v->source_gain;
    if(!marvel_original_pcm_open_video_paused(&v->stream,&v->proof,&v->pcm_ops,v->channel,g,g)||
       !tmnxAudioStartPCMGroup(&v->channel,1,&v->output_start))return fail(v);
    v->started=true;return true;
}
bool marvel_original_video_audio_tick(MarvelOriginalVideoAudio*v,MarvelOriginalVideoAudioRecord*r)
{
#ifndef TMNX_MARVEL_UNIT_PCM_OUTPUT_CLOCK
    (void)v;(void)r;return false;
#else
    if(!live(v)||!v->started||v->stopped||!r||!owns_channel(v,v->proof.source_generation,v->channel)||
       !marvel_original_pcm_update(&v->stream))return fail(v);
    uint64_t frames,wraps,rendered;uint32_t cursor;bool playing;
    if(!marvel_original_pcm_progress(&v->stream,&frames,&wraps,&cursor)||wraps||cursor!=frames||
       !tmnxAudioReadUnitPCMProgress(v->channel,&rendered,&playing)||
       frames<v->completed_source_frames||rendered<v->output_frames||rendered>v->proof.frames||
       frames>v->proof.frames||(rendered<frames&&frames-rendered>1))return fail(v);
    /* The backend counter only advances for actually mixed unit PCM
     * source sample frames, not words read into bounded producer buffers.
     * Last source DONE can precede rendering the lookahead by one frame. */
    v->completed_source_frames=frames;v->output_frames=rendered;
    if(!playing){
        /* A native callback can finish between producer DONE receipt
         * snapshot and physical voice cursor read. Reconcile genuine
         * newly DONE buffers once; do not fabricate source completion. */
        if(!v->stream.exhausted||rendered!=v->proof.frames||
           !marvel_original_pcm_update(&v->stream)||
           !marvel_original_pcm_progress(&v->stream,&frames,&wraps,&cursor)||wraps||
           frames!=v->proof.frames||cursor!=frames)return fail(v);
        v->completed_source_frames=frames;v->natural_end=true;
    }
    *r=(MarvelOriginalVideoAudioRecord){v->output_start,rendered,frames,(double)rendered/48000.0,playing,v->natural_end};
    return true;
#endif
}
bool marvel_original_video_audio_stop(MarvelOriginalVideoAudio*v)
{
    if(!live(v)||v->stopped||!v->ops->reached_actual_stop(v->ops->ctx,v->context,v->natural_end))return fail(v);
    if(v->claimed){
        if(!owns_channel(v,v->proof.source_generation,v->channel))return fail(v);
        marvel_original_pcm_close(&v->stream);
        if(marvel_original_pcm_source_live(&v->stream)||ndspChnIsPlaying(v->channel))return fail(v);
        marvel_original_frontend_audio_shared_release(v->endpoint,v->proof.source_generation,v->channel);
        if(marvel_original_frontend_audio_shared_voice(v->endpoint,v->proof.source_generation,v->channel))return fail(v);
        v->claimed=false;v->channel=-1;
    }
    v->stopped=true;return true;
}
bool marvel_original_video_audio_dispose(MarvelOriginalVideoAudio*v)
{
    if(!live(v)||v->claimed||marvel_original_pcm_source_live(&v->stream)||
       (v->started&&!v->stopped)||!v->ops->reached_actual_dispose(v->ops->ctx,v->context))return fail(v);
    memset(v,0,sizeof *v);return true;
}
