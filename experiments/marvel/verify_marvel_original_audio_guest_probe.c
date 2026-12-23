/* Host logical native mixer regression. Explicitly must not report guest
 * hardware endpoint proof (TMNX_NDSP_TEST bypasses physical SDL open). */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_guest_probe.h"
#include "marvel_stage01_product_level_format.h"
#include "cooked_boot_settings.h"
#include <assert.h>
#include <stdlib.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
static void digest(const char*s,uint8_t*d){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(s+i*2,"%2x",&b)==1);d[i]=(uint8_t)b;}}
static bool hashed(MarvelCookedBytes b,const uint8_t*h){uint8_t x[32];marvel_product_sha256(b.data,b.size,x);return !memcmp(x,h,32);}
typedef struct {uint8_t h[3][32];MarvelCookedBytes engine;bool active;} Host;
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hashed(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[1]);}
static bool layer(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[2]);}
static bool owns(void*u,uint64_t g){return g==1&&((Host*)u)->active;}
static bool volume(void*u,MarvelOriginalAudioVolumes*out){Host*h=u;MarvelCookedBootEngineSettings e;
    if(!owns(h,1)||!marvel_cooked_boot_engine_settings(h->engine,&e))return false;
    *out=(MarvelOriginalAudioVolumes){1,e.default_music_volume,e.default_sound_volume,e.default_voice_volume,true};return true;}
static bool wait(void*u){static int16_t samples[512*2];if(!owns(u,1))return false;render_stereo(samples,512);return true;}
int main(int argc,char**argv){
    assert(argc==10);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]);
    Host h={.engine=load(argv[6]),.active=true};for(unsigned i=0;i<3;i++)digest(argv[7+i],h.h[i]);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};MarvelOriginalLayerCatalog l={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&
        marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&marvel_original_layer_catalog_admit(&l,&c,mly,layer,&h));
    MarvelOriginalAudioGuestProbeOps ops={.ctx=&h,.owns_exclusive_diagnostic_audio=owns,.read_source_diagnostic_volumes=volume,.wait_actual_guest=wait};
    MarvelOriginalAudioGuestProbeRecord r={0};
    assert(!marvel_original_audio_guest_probe(&r,&c,&m,&l,&ops,500)); /* host can't claim actual guest */
    assert(r.diagnostic_only&&r.scalar_only&&r.retired&&r.step==3&&!r.actual_native_playback&&r.physical_opens==0&&
        r.voices==4&&r.finished==4&&r.source_music_wraps&&r.source_music_frames&&r.actual_audible_frames&&r.callbacks&&r.peak_voices>=5&&r.chosen_laugh<4);
    assert(!logical_live);printf("Host logical native source probe: %llu music source frames, %llu wraps, %u finished Press layers, %u peak voices, %llu audible frames; no physical guest endpoint (correctly refused guest proof).\n",
       (unsigned long long)r.source_music_frames,(unsigned long long)r.source_music_wraps,r.finished,r.peak_voices,(unsigned long long)r.actual_audible_frames);
    return 0;
}
