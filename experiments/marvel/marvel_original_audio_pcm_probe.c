#include "marvel_original_audio_pcm_probe.h"
#include <math.h>
#include <string.h>
typedef struct {
    const MarvelOriginalAudioCatalog*c;
    MarvelOriginalAudioEvent event;
    MarvelOriginalAudioPlan plan;
    MarvelOriginalAudioVariant variant;
    bool(*owns)(void*);
    void*ctx;
} Probe;
static bool owner(void*ctx,uint64_t generation,int ch)
{
    Probe*p=ctx;
    return p&&p->c&&p->c->accepted&&generation==p->c->generation&&ch==2&&p->owns&&p->owns(p->ctx);
}
static bool file(void*ctx,const MarvelOriginalPcmProof*proof,FILE*f)
{
    Probe*p=ctx;
    return p&&proof==&p->variant.pcm&&f&&owner(ctx,proof->source_generation,2);
}
bool marvel_original_audio_pcm_probe(const MarvelOriginalAudioCatalog*c,MarvelCookedBytes name,
    uint32_t max_polls,bool(*wait_guest)(void*),void*ctx,bool(*owns)(void*),MarvelOriginalAudioPcmProbeRecord*out)
{
    if(!c||!c->accepted||!max_polls||!wait_guest||!owns||!owns(ctx)||!out)return false;
    static Probe p;static MarvelOriginalPcmStream stream;
    if(marvel_original_pcm_source_live(&stream)||stream.started)return false;
    memset(out,0,sizeof *out);p=(Probe){.c=c,.owns=owns,.ctx=ctx};int32_t handle;
    if(!marvel_original_audio_find_event(c,name,false,&handle)||handle<0||
       !marvel_original_audio_event_by_handle(c,handle,&p.event)||
       !marvel_original_audio_read_plan(c,&p.event,&p.plan)||p.plan.variants!=1||p.plan.selection||
       p.plan.loop_kind||p.plan.automation||
       !marvel_original_audio_read_variant(c,&p.event,&p.plan,0,&p.variant))return false;
    /* Only a genuine original simple source event waveform and actual
     * retained static source fader gain. Source bus DSP/VCA and source
     * notification/lifecycle are deliberately excluded from this test. */
    if(ndspInit()!=0)return false;
    MarvelOriginalPcmOps ops={.ctx=&p,.verify_actual_file=file,.owns_channel=owner};
    float rate=p.variant.pcm.sample_rate*powf(2.f,p.variant.pitch/12.f);
    float gain=powf(10.f,(p.plan.static_db+p.variant.volume_db)/20.f);
    TmnxAudioStats before,after;tmnxAudioSnapshot(&before);
    if(!marvel_original_pcm_open(&stream,&p.variant.pcm,&ops,2,p.variant.first,p.variant.end,false,0,rate,gain,gain)){
        ndspExit();return false;}
    bool playing=true,ok=true;out->actual_source_pcm=true;
    for(uint32_t i=0;i<max_polls&&playing;i++){
        if(!wait_guest(ctx)||!owns(ctx)||!marvel_original_pcm_update(&stream)||!marvel_original_pcm_is_playing(&stream,&playing)){
            ok=false;break;
        }
    }
    if(!owns(ctx))return false; /* keep exact stream/proof pinned until actual diagnostic owner retires */
    tmnxAudioSnapshot(&after);marvel_original_pcm_close(&stream);ndspExit();
    memcpy(out->event_guid,p.event.guid,16);out->source_frames=p.variant.end-p.variant.first;
    out->pcm_frames=p.variant.pcm.frames;out->channels=p.variant.pcm.channels;out->source_static_db=p.plan.static_db;
    out->audible_frames=after.audible_frames-before.audible_frames;out->output_frames=after.frames-before.frames;
    out->callbacks=after.callbacks-before.callbacks;out->physical_opens=after.physical_opens;
    out->completed=ok&&!playing&&out->physical_opens>0&&out->audible_frames>0&&out->callbacks>0;
    return out->completed;
}
