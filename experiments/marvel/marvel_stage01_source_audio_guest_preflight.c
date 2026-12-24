#include "marvel_stage01_source_audio_guest_preflight.h"
#include "marvel_stage01_product_level_format.h"
#include "data.h"
#include <string.h>
#include <stdlib.h>
typedef struct {
    const MarvelStage01SourceAdmission*source;
    const MarvelOriginalAudioCatalog*catalog;
    const MarvelStage01SourceAudioGuestOps*actual;
    MarvelCookedBytes scalar_bytes,layer_bytes;
    MarvelOriginalAudioScalarMix scalar;
    MarvelOriginalLayerCatalog layer;
    MarvelOriginalAudioGuestProbeOps probe_ops;
    uint8_t scalar_sha[32],layer_sha[32];
} Scope;
static bool hex(const char*s,uint8_t out[32]){
    if(!s||strlen(s)!=64)return false;
    for(unsigned i=0;i<32;i++){unsigned n=0;for(unsigned j=0;j<2;j++){
        char c=s[i*2+j];if(c>='0'&&c<='9')n=n*16u+(unsigned)(c-'0');else if(c>='a'&&c<='f')n=n*16u+(unsigned)(c-'a'+10);else return false;}
        out[i]=(uint8_t)n;}return true;
}
static bool same_span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool owns(void*u,uint64_t generation){
    Scope*p=u;return p&&p->source&&p->source->admitted&&p->source->status==MARVEL_SOURCE_ADMITTED&&p->catalog&&p->catalog->accepted&&
        generation==p->catalog->generation&&p->actual&&p->actual->owns_exclusive_boot_audio_scope(p->actual->ctx,p->source,p->catalog);
}
static bool verify(Scope*p,uint64_t generation,MarvelCookedBytes m,MarvelCookedBytes actual,const uint8_t expected[32]){
    uint8_t got[32];if(!owns(p,generation)||!same_span(m,actual))return false;
    marvel_product_sha256(actual.data,actual.size,got);return !memcmp(got,expected,32);
}
static bool scalar_auth(void*u,uint64_t g,MarvelCookedBytes b){Scope*p=u;return verify(p,g,b,p->scalar_bytes,p->scalar_sha);}
static bool layer_auth(void*u,uint64_t g,MarvelCookedBytes b){Scope*p=u;return verify(p,g,b,p->layer_bytes,p->layer_sha);}
static bool volumes(void*u,MarvelOriginalAudioVolumes*out){
    Scope*p=u;MarvelCookedBootEngineSettings decoded;
    if(!out||!owns(p,p->catalog->generation)||!p->source->visits[MARVEL_SOURCE_ENGINE].typed||
       !marvel_cooked_boot_engine_settings(p->source->visits[MARVEL_SOURCE_ENGINE].decoded,&decoded)||
       decoded.default_music_volume!=p->source->engine.default_music_volume||
       decoded.default_sound_volume!=p->source->engine.default_sound_volume||
       decoded.default_voice_volume!=p->source->engine.default_voice_volume)return false;
    /* Fresh source playback diagnostic only, no SaveGame/cheat/game occurrence. */
    *out=(MarvelOriginalAudioVolumes){1,decoded.default_music_volume,decoded.default_sound_volume,decoded.default_voice_volume,true};
    return true;
}
static bool wait(void*u){Scope*p=u;return owns(p,p->catalog->generation)&&p->actual->wait_actual_guest(p->actual->ctx);}
bool marvel_stage01_source_audio_guest_preflight(MarvelStage01SourceAudioGuestRecord*r,const MarvelStage01SourceAdmission*source,
    const MarvelOriginalAudioCatalog*c,const MarvelStage01SourceAudioGuestOps*o,const char*sha1,const char*sha2,uint32_t max)
{
    if(!r||r->step||!source||!source->admitted||!c||!c->accepted||!o||!o->owns_exclusive_boot_audio_scope||!o->wait_actual_guest||!max)return false;
    Scope*p=calloc(1,sizeof *p);if(!p)return false;p->source=source;p->catalog=c;p->actual=o;
    if(!hex(sha1,p->scalar_sha)||!hex(sha2,p->layer_sha)||!owns(p,c->generation)||!volumes(p,&r->original_diagnostic_volumes)){free(p);return false;}r->step=1;
    size_t n=0;void*b=dataReadFile("manifest/OriginalAudioMix.mvca",&n);p->scalar_bytes=(MarvelCookedBytes){b,n};
    if(!b||!n||!marvel_original_audio_scalar_admit(&p->scalar,c,p->scalar_bytes,scalar_auth,p))goto fail;
    r->step=2;n=0;b=dataReadFile("manifest/OriginalAudioLayers.mly",&n);p->layer_bytes=(MarvelCookedBytes){b,n};
    if(!b||!n||!marvel_original_layer_catalog_admit(&p->layer,c,p->layer_bytes,layer_auth,p))goto fail;
    r->step=3;r->source_qualified=true;
    p->probe_ops=(MarvelOriginalAudioGuestProbeOps){.ctx=p,.owns_exclusive_diagnostic_audio=owns,.read_source_diagnostic_volumes=volumes,.wait_actual_guest=wait,.progress=o->progress,.detail_progress=o->detail_progress};
    r->accepted=marvel_original_audio_guest_probe(&r->playback,c,&p->scalar,&p->layer,&p->probe_ops,max);
    if(!r->playback.retired&&r->playback.step>=2)return false; /* actual still-live lease may be pinned */
    if(r->accepted)r->step=4;
fail:
    free((void*)p->scalar_bytes.data);free((void*)p->layer_bytes.data);free(p);return r->accepted;
}
