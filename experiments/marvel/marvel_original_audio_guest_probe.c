#include "marvel_original_audio_guest_probe.h"
#include <string.h>
#include <stdlib.h>
#define KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
typedef struct {
    const MarvelOriginalAudioGuestProbeOps *ops;
    const MarvelOriginalAudioCatalog *catalog;
    const MarvelOriginalLayerCatalog *layers;
    MarvelOriginalSmartRandom random;
    MarvelOriginalScopedMusic music;
    MarvelOriginalLayeredScope group;
    MarvelOriginalScopedMusicOps music_ops;
    MarvelOriginalLayerOps layer_ops;
    uint32_t mask;
    bool backend,armed;
} Probe;
static bool live(Probe*p,uint64_t generation){return p&&p->backend&&p->catalog&&p->catalog->accepted&&p->catalog->generation==generation&&p->ops&&p->ops->owns_exclusive_diagnostic_audio(p->ops->ctx,generation);}
static bool volumes(void*u,MarvelOriginalAudioVolumes*out){Probe*p=u;return live(p,p->catalog->generation)&&p->ops->read_source_diagnostic_volumes(p->ops->ctx,out);}
static bool music_owns(void*u,uint64_t g,int ch){Probe*p=u;return live(p,g)&&ch==2&&(p->mask&(1u<<2));}
static bool owns(void*u,uint64_t g,int ch){Probe*p=u;return live(p,g)&&ch>=3&&ch<24&&(p->mask&(1u<<ch));}
static bool claim(void*u,uint64_t g,int*out){Probe*p=u;if(!out||!live(p,g))return false;
    for(int ch=3;ch<24;ch++)if(!(p->mask&(1u<<ch))){p->mask|=1u<<ch;*out=ch;return true;}return false;}
static void release(void*u,uint64_t g,int ch){Probe*p=u;if(owns(p,g,ch))p->mask&=~(1u<<ch);}
static bool diag_group(void*u,const MarvelOriginalLayerPlan*plan){
    Probe*p=u;MarvelOriginalLayerPlan actual;
    return p->armed&&live(p,p->catalog->generation)&&plan&&plan->direct==3&&plan->alternatives==4&&
        marvel_cooked_string_equals(plan->event.name,"SFX/UI/PressAnyButton")&&
        marvel_original_layer_find(p->layers,plan->event.name,&actual)&&actual.rows==plan->rows&&!memcmp(actual.event.guid,plan->event.guid,16);
}
static bool choose(void*u,const MarvelOriginalLayerPlan*plan,unsigned*out){Probe*p=u;return diag_group(p,plan)&&marvel_original_audio_smart_random_choose(&p->random,plan,out);}
static void progress(const MarvelOriginalAudioGuestProbeOps*o,MarvelOriginalAudioGuestProbeRecord*r,uint32_t step){
    r->step=step;if(o->progress)*o->progress=step;
}
bool marvel_original_audio_guest_probe(MarvelOriginalAudioGuestProbeRecord*r,const MarvelOriginalAudioCatalog*c,
    const MarvelOriginalAudioScalarMix*s,const MarvelOriginalLayerCatalog*l,const MarvelOriginalAudioGuestProbeOps*o,uint32_t max)
{
    if(!r||r->step||!c||!c->accepted||!s||!s->accepted||s->catalog!=c||!l||!l->accepted||l->catalog!=c||!o||
       !o->owns_exclusive_diagnostic_audio||!o->read_source_diagnostic_volumes||!o->wait_actual_guest||!max||
       !o->owns_exclusive_diagnostic_audio(o->ctx,c->generation))return false;
    Probe*p=calloc(1,sizeof *p);if(!p)return false;p->ops=o;p->catalog=c;p->layers=l;
    progress(o,r,1);r->diagnostic_only=true;r->scalar_only=true;
    if(!marvel_original_audio_smart_random_prepare(&p->random,l,KEY("SFX/UI/PressAnyButton"))||ndspInit()!=0){free(p);return false;}
    p->backend=true;p->mask=1u<<2;p->armed=true;
    volatile uint32_t *detail=o->detail_progress;
    if(detail)for(unsigned i=0;i<6;i++)detail[i]=0;
    p->music_ops=(MarvelOriginalScopedMusicOps){.ctx=p,.read_actual_source_volumes=volumes,.owns_shared_native_audio=music_owns,.diagnostic_stage=detail?detail+0:&r->music_stage,.pcm_diagnostic_stage=detail?detail+1:&r->pcm_stage};
    p->layer_ops=(MarvelOriginalLayerOps){.ctx=p,.owns_scoped_diagnostic=diag_group,.read_actual_source_volumes=volumes,.choose_actual_smart_random=choose,.claim_voice=claim,.owns_voice=owns,.release_voice=release,.diagnostic_stage=detail?detail+2:&r->layer_stage,.diagnostic_pcm_stage=detail?detail+3:&r->layer_pcm_stage,.diagnostic_row=detail?detail+4:&r->layer_row,.diagnostic_channel=detail?detail+5:&r->layer_channel};
    TmnxAudioStats before={0},after={0};tmnxAudioSnapshot(&before);
    bool ok=marvel_original_scoped_music_boundary_paused(&p->music,c,s,&p->music_ops,KEY("MUS/Menus/MainMenu"));
    if(ok){progress(o,r,2);ok=marvel_original_layered_start_diagnostic(&p->group,l,s,&p->layer_ops,KEY("SFX/UI/PressAnyButton"));}
    if(ok)ok=marvel_original_scoped_music_resume_diagnostic(&p->music);
    if(ok)progress(o,r,3);
    MarvelOriginalScopedMusicRecord m={0};MarvelOriginalLayeredRecord group={0};
    for(uint32_t i=0;ok&&i<max;i++){
        if(!o->wait_actual_guest(o->ctx)||!live(p,c->generation)||!marvel_original_scoped_music_tick(&p->music)||
           !marvel_original_scoped_music_query(&p->music,&m)||!marvel_original_layered_tick(&p->group,&group)){ok=false;break;}
        r->polls=i+1;r->source_music_frames=m.completed_source_frames;r->source_music_wraps=m.completed_wraps;
        r->voices=(uint32_t)group.voices;r->finished=(uint32_t)group.finished;
        for(unsigned j=0;j<4;j++)r->source_layer_frames[j]=group.source_complete[j];
        if(!group.playing&&m.completed_wraps)break;
    }
    if(detail){r->music_stage=detail[0];r->pcm_stage=detail[1];r->layer_stage=detail[2];r->layer_pcm_stage=detail[3];r->layer_row=detail[4];r->layer_channel=detail[5];}
    tmnxAudioSnapshot(&after);
    r->actual_output_frames=after.frames-before.frames;r->actual_audible_frames=after.audible_frames-before.audible_frames;
    r->callbacks=after.callbacks-before.callbacks;r->physical_opens=after.physical_opens;r->peak_voices=after.peak_voices;r->chosen_laugh=(uint32_t)p->random.last;
    r->actual_native_playback=ok&&m.diagnostic_boundary&&!m.actual_source_occurrence&&m.actual_native_playing&&
       group.diagnostic_only&&!group.playing&&r->voices==4&&r->finished==4&&r->source_music_wraps>0&&
       r->source_music_frames>0&&r->actual_audible_frames>0&&r->callbacks>0&&r->peak_voices>=5&&r->physical_opens>0&&p->random.visits==1;
    if(!live(p,c->generation))return false; /* keep actual state pinned when scope loses authority */
    bool a=marvel_original_layered_close(&p->group),b=marvel_original_scoped_music_close(&p->music);
    if(!a||!b||p->mask!=(1u<<2))return false;
    p->mask=0;ndspExit();p->backend=false;p->armed=false;free(p);r->retired=true;
    if(r->actual_native_playback)progress(o,r,4);return r->actual_native_playback;
}
