#include "marvel_original_popup_confirm_source.h"
#include <string.h>
static bool key(MarvelCookedBytes b,const char*k){return b.data&&b.size==strlen(k)&&!memcmp(b.data,k,b.size);}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static const uint8_t event_guid[]={0x9c,0x80,0xd3,0xbc,0x7f,0x6b,0xa5,0x4e,0x9e,0xfd,0xcb,0x38,0x32,0xd9,0xe2,0xa7};
static const struct {
    uint8_t instrument[16],waveform[16],sha[32];
    uint32_t sub,frames,channels,extent;
    float pitch;
    const char *path;
} exact[2]={
 {{0x78,0x1b,0xe4,0x0e,0xe2,0x30,0x82,0x4e,0x81,0x15,0x49,0xe8,0x1c,0xd3,0x2e,0x4e},
  {0x5c,0x96,0xaa,0xdd,0x1b,0xc7,0x97,0x43,0x87,0xb3,0xde,0x5d,0x9c,0x46,0x81,0xdd},
  {0xab,0x8d,0xb6,0x4e,0x8d,0xd2,0x3f,0xcb,0xe4,0x87,0x9d,0x33,0x66,0x6d,0x5d,0xda,0x09,0xdf,0x1e,0xfd,0x63,0x2c,0x03,0xc9,0x77,0xf9,0x51,0x53,0xcc,0x03,0xb6,0x3d},
  1962,38400,2,153644,0.f,"audio/Original/FSB/SFX/01962.wav"},
 {{0xeb,0x06,0x8b,0x6c,0x22,0x83,0xf0,0x48,0x96,0x38,0xf8,0x3d,0xb1,0x7d,0xf7,0x31},
  {0x08,0xf3,0x4d,0xf3,0x40,0xd6,0xf5,0x4d,0x8c,0xeb,0xb7,0x63,0xff,0x61,0xe6,0x02},
  {0xcf,0x6f,0x4b,0x2b,0xfa,0x80,0x06,0xbc,0x90,0x89,0x7c,0xa9,0x4d,0x57,0x36,0x9f,0x10,0x20,0xb7,0xbc,0xe2,0x68,0x95,0x84,0xf8,0x19,0x9a,0x95,0xda,0xaa,0x87,0xb5},
  181,2400,1,4844,-1.f,"audio/Original/FSB/SFX/00181.wav"}
};
bool marvel_original_popup_confirm_inputs(const MarvelOriginalLayerCatalog*l,const MarvelOriginalPcmResident*resident,size_t count,const MarvelOriginalAudioEvent*e,MarvelOriginalPopupConfirmSource*out)
{
    if(!l||!l->accepted||!l->catalog||!l->catalog->accepted||!l->catalog->generation||!resident||!count||count>32u||!e||!out||
       !key(e->name,"SFX/UI/Confirm")||e->bank!=2||e->kind||e->plan||e->chance!=1.f||e->cooldown||memcmp(e->guid,event_guid,16))return false;
    MarvelOriginalAudioEvent current;
    if(!marvel_original_audio_event_by_handle(l->catalog,e->handle,&current)||!equal(current.name,e->name)||
       memcmp(current.guid,e->guid,16)||current.bank!=e->bank||current.kind!=e->kind||current.plan||current.chance!=1.f||current.cooldown)return false;
    MarvelOriginalPopupConfirmSource t={.generation=l->catalog->generation,.event=current,
       .source_pause=0.f,.source_controller_point=-6.5f,.source_mapping_point=-6.5f,
       .source_master_base=-10.f,.source_downstream_static=-17.f,
       .source_timeline=0,.source_property_method=2,.source_property_type=1};
    for(unsigned i=0;i<2;i++){
        MarvelOriginalPopupConfirmInput*r=t.rows+i;
        memcpy(r->instrument,exact[i].instrument,16);memcpy(r->waveform,exact[i].waveform,16);
        r->subsound=exact[i].sub;r->pitch_semitones=exact[i].pitch;
        r->pcm=(MarvelOriginalPcmProof){.key=exact[i].path,.frames=exact[i].frames,.sample_rate=48000,
          .channels=exact[i].channels,.extent=exact[i].extent,.source_generation=t.generation};
        memcpy(r->pcm.sha256,exact[i].sha,32);
        /* Same original waveform occurrence already independently admitted
         * from the pinned original MLY source package; only sample identity
         * is shared, never the other event's instrument or gain. */
        bool matched=false;
        for(size_t a=0;a<l->count;a++){
            MarvelOriginalLayerPlan p;if(!marvel_original_layer_plan_at(l,a,&p))return false;
            for(size_t b=0;b<p.direct+p.alternatives;b++){
                MarvelOriginalLayerRow x;if(!marvel_original_layer_read_row(l,&p,b,&x))return false;
                if(x.subsound!=r->subsound)continue;
                if(memcmp(x.waveform,r->waveform,16)||strcmp(x.pcm.key,r->pcm.key)||
                   memcmp(x.pcm.sha256,r->pcm.sha256,32)||x.pcm.frames!=r->pcm.frames||
                   x.pcm.sample_rate!=r->pcm.sample_rate||x.pcm.channels!=r->pcm.channels||
                   x.pcm.extent!=r->pcm.extent||x.pcm.source_generation!=t.generation)return false;
                matched=true;
            }
        }
        if(!matched)return false;
        for(size_t j=0;j<count;j++)if(marvel_original_pcm_resident_matches(resident+j,&r->pcm)){
            if(r->resident)return false;r->resident=resident+j;}
        if(!r->resident)return false;
    }
    if(t.rows[0].resident==t.rows[1].resident)return false;
    *out=t;return true;
}
