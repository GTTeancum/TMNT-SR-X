/* Host original source scalar music request projection only, no actual
 * original menu/Scene occurrence or output media. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_scoped_music.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
typedef struct {uint8_t h[2][32];unsigned visits;} Host;
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[1]);}
static bool endpoint(void*u,uint64_t g,int ch){return u&&g==1&&ch==2&&logical_live;}
static bool volume(void*u,MarvelOriginalAudioVolumes*v){if(!u)return false;*v=(MarvelOriginalAudioVolumes){1,1,1,1,true};return true;}
static bool reached(void*u,MarvelCookedBytes n,bool loop,bool resume){Host*h=u;unsigned i=h->visits++;return marvel_cooked_string_equals(n,"Levels/01_NYC")&&((i==0&&!loop&&!resume)||(i==1&&loop&&resume));}
int main(int argc,char**argv)
{
    assert(argc==7);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]);Host h={0};
    for(unsigned a=0;a<2;a++)for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(argv[5+a]+2*i,"%2x",&b)==1);h.h[a][i]=(uint8_t)b;}
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&ndspInit()==0);
    MarvelOriginalScopedMusic s={0};MarvelOriginalScopedMusicOps o={.ctx=&h,.observed_original_play_music=reached,.read_actual_source_volumes=volume,.owns_shared_native_audio=endpoint};
    MarvelCookedBytes ambiguous={(const uint8_t*)"01_NYC",6};int32_t id;assert(!marvel_original_scoped_music_resolve_name(&c,ambiguous,&id));
    MarvelCookedBytes key={(const uint8_t*)"Levels/01_NYC",13};assert(marvel_original_scoped_music_resolve_name(&c,key,&id)&&id>0);
    assert(marvel_original_scoped_music_start(&s,&c,&m,&o,key,false,false)&&marvel_cooked_string_equals(s.event.name,"MUS/Levels/01_NYC")&&!s.requested_loop&&s.plan.loop_kind==2);
    static int16_t pcm[1024];for(unsigned i=0;i<20;i++){render_stereo(pcm,512);assert(marvel_original_scoped_music_tick(&s));}
    uint64_t queued=s.stream.submitted_serial;assert(marvel_original_scoped_music_start(&s,&c,&m,&o,key,true,true)&&s.stream.submitted_serial==queued&&!s.requested_loop);
    MarvelOriginalScopedMusicRecord r;assert(marvel_original_scoped_music_query(&s,&r)&&r.actual_native_playing&&!r.requested_loop&&r.completed_source_frames>=8192&&h.visits==2);
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    /* Explicit fixture scalar original unmodulated source event release,
     * actual current source waveform, not a product occurrence. */
    TmnxAudioStats at;tmnxAudioSnapshot(&at);assert(marvel_original_scoped_music_release_request(&s)&&marvel_original_scoped_music_release_update(&s,at.frames));
    render_stereo(pcm,512);render_stereo(pcm,512);render_stereo(pcm,1);
    assert(marvel_original_scoped_music_query(&s,&r)&&r.source_release_completed&&!r.actual_native_playing&&r.actual_release_output_frames==at.frames+1024);
    puts("Actual looping source scalar music release at native clock+1024; output count separate from completed source buffers.");
#endif
    assert(marvel_original_scoped_music_close(&s)&&logical_live);ndspExit();
    puts("Actual source music unique suffix Levels/01_NYC (bare 01_NYC ambiguous rejected) resolves canonical event, false requested flag retains intrinsic authored loop, same request resumes without overwriting original flag.");
    free((void*)maud.data);free((void*)settings.data);free((void*)mvca.data);return 0;
}
