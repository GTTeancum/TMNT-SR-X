/* Actual original user soundtrack host-only native PCM readback through
 * real native backend test callback. No source context entered, no legal
 * consent, no guest video/audio playback claim. Reuses independently
 * retained original audio package and source menu test authority. */
#define main previous_frontend_scope_test
#include "verify_marvel_original_frontend_audio_owner.c"
#undef main
#include "marvel_original_video_audio.h"
typedef struct {MarvelOriginalPcmProof proof;bool active,played,stopped,disposed;} VideoHost;
static bool vowns(void*u,uint64_t c,const MarvelOriginalPcmProof*p)
{VideoHost*h=u;return c==17&&h->active&&p&&p->key&&!strcmp(p->key,h->proof.key)&&p->source_generation==h->proof.source_generation&&
 p->frames==h->proof.frames&&p->channels==h->proof.channels&&p->sample_rate==h->proof.sample_rate&&p->extent==h->proof.extent&&!memcmp(p->sha256,h->proof.sha256,32);}
static bool vfile(void*u,uint64_t c,const MarvelOriginalPcmProof*p,FILE*f){return f&&vowns(u,c,p);}
static bool vgain(void*u,uint64_t c,float g){return ((VideoHost*)u)->active&&c==17&&g==.45f;}
static bool vmute(void*u,uint64_t c,bool m){return ((VideoHost*)u)->active&&c==17&&!m;}
static bool vplay(void*u,uint64_t c){VideoHost*h=u;if(!h->active||h->played||c!=17)return false;h->played=true;return true;}
static bool vstop(void*u,uint64_t c,bool natural){VideoHost*h=u;if(!h->played||h->stopped||c!=17||!natural)return false;h->stopped=true;return true;}
static bool vdispose(void*u,uint64_t c){VideoHost*h=u;if(!h->stopped||h->disposed||c!=17)return false;h->disposed=true;return true;}
int main(int argc,char**argv)
{
    assert(argc==13);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]),mcv=load(argv[6]);
    Host h={.menu=load(argv[7]),.active=true};for(unsigned i=0;i<4;i++)digest(argv[8+i],h.h[i]);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};MarvelOriginalLayerCatalog l={0};MarvelOriginalVoiceCurves curves={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&
        marvel_original_layer_catalog_admit(&l,&c,mly,layer,&h)&&marvel_original_voice_curves_admit(&curves,&c,mcv,voice_authority,&h));
    static MarvelOriginalFrontendAudio endpoint;MarvelOriginalFrontendAudioOps ops={.ctx=&h,.owns_audio_session=owns,.owns_menu_source=menu_source,.owns_native_endpoint=owns,
        .read_actual_source_volumes=volumes,.reached_menu_request=menu,.reached_cinematic_request=cinematic,.before_source_sound=before,
        .after_source_sound=after,.qualify_music_replacement=replacement};
    assert(marvel_original_frontend_audio_prepare(&endpoint,&c,&m,&l,&curves,h.menu,&ops));
    static MarvelOriginalVideoAudio v;VideoHost source={.active=true,
      .proof={.key="video/MCI_IntroAnimation.wav",.frames=4787200,.sample_rate=48000,.channels=2,.source_generation=1,.extent=19148844}};
    digest(argv[12],source.proof.sha256);MarvelOriginalVideoAudioOps vops={.ctx=&source,.owns_video_context=vowns,.verify_original_track=vfile,.owns_actual_gain=vgain,
        .owns_actual_mute=vmute,.reached_actual_play=vplay,.reached_actual_stop=vstop,.reached_actual_dispose=vdispose};
    assert(marvel_original_video_audio_prepare(&v,&endpoint,17,&source.proof,&vops)&&marvel_original_video_audio_volume(&v,.45f)&&
        marvel_original_video_audio_muted(&v,false)&&marvel_original_video_audio_play(&v));
    int16_t output[512*2];uint64_t prior=0;MarvelOriginalVideoAudioRecord rec={0};unsigned visits=0;
    do{render_stereo(output,512);assert(marvel_original_video_audio_tick(&v,&rec)&&rec.output_frames>=prior);prior=rec.output_frames;assert(++visits<10000);}while(!rec.natural_end);
    assert(rec.output_frames==source.proof.frames&&rec.completed_source_frames==source.proof.frames&&!rec.native_playing);
    assert(marvel_original_video_audio_stop(&v)&&marvel_original_video_audio_dispose(&v)&&marvel_original_frontend_audio_retire(&endpoint));
    printf("PASS host actual original source video PCM 4787200 mixed frames, exact natural completion, %u callbacks. No guest/actual context claimed.\n",visits);
    return 0;
}
