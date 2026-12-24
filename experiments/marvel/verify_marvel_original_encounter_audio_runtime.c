/* Host logical native mixer test of actual private source event package.
 * Test actor/tick occurrence fixture only, not actual original gameplay. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_encounter_audio_runtime.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
const AudioHooks*gAudioHooks;void(*gPlaySoundHook)(const char*);
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
typedef struct {uint8_t h[2][32];uint32_t voices;size_t before,after,occurrences;bool allowed;} Host;
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[1]);}
static bool endpoint(void*u,uint64_t g){return u&&g==1&&logical_live;}
static bool event(void*u,const void*a,const MarvelOriginalAudioEvent*e,int32_t player){Host*h=u;if(!h->allowed||a!=u||!e||player!=-1)return false;h->occurrences++;return true;}
static bool tick(void*u,float d,bool check){return u&&d>=0&&!check;}
static bool vol(void*u,MarvelOriginalAudioVolumes*v){if(!u)return false;*v=(MarvelOriginalAudioVolumes){1,1,1,1,true};return true;}
static bool mix_scope(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p){return u&&e&&p;} /* explicit host scalar test fixture */
static bool rng(void*u,unsigned max,unsigned*out){if(!u)return false;*out=max;return true;}
static bool unit(void*u,float*out){if(!u)return false;*out=.5f;return true;}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player){((Host*)u)->before++;return e&&player==-1;}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t d){((Host*)u)->after++;return e&&player==-1&&d>0;}
static bool stop(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,bool fade,float requested,float*out){(void)fade;(void)requested;*out=0;return u&&e&&p;}
static bool claim(void*u,uint64_t g,int*out){Host*h=u;if(!endpoint(u,g))return false;for(unsigned c=3;c<24;c++)if(!(h->voices&(1u<<c))){h->voices|=1u<<c;*out=c;return true;}return false;}
static bool owns(void*u,uint64_t g,int c){return endpoint(u,g)&&c>=3&&c<24&&(((Host*)u)->voices&(1u<<c));}
static void release(void*u,uint64_t g,int c){Host*h=u;assert(owns(u,g,c)&&!ndspChnIsPlaying(c));h->voices&=~(1u<<c);}
int main(int argc,char**argv)
{
    assert(argc==7);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]);Host h={0};
    for(unsigned a=0;a<2;a++)for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(argv[5+a]+2*i,"%2x",&b)==1);h.h[a][i]=(uint8_t)b;}
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&ndspInit()==0);
    static MarvelOriginalAudioState states[32];MarvelOriginalEncounterAudioRuntime o={0};
    MarvelOriginalEncounterAudioOps ops={&h,endpoint,endpoint,event,tick,vol,mix_scope,rng,unit,unit,before,after,stop,claim,owns,release};
    assert(marvel_original_encounter_audio_prepare(&o,&c,&m,&ops,states,32));
    const char*names[]={"SFX/Enemies/Bugs/BugM_EatingGarbage","SFX/Enemies/Bugs/BugM_EatingMeat_Lp","SFX/Enemies/BugsFlying/BugF_Idle_Lp","SFX/Enemies/BugsFlying/BugF_Attack01"};
    for(size_t i=0;i<4;i++){
        MarvelCookedBytes name={(const uint8_t*)names[i],strlen(names[i])};
        h.allowed=false;assert(!marvel_original_encounter_audio_play(&o,&h,name,-1));
        h.allowed=true;assert(marvel_original_encounter_audio_play(&o,&h,name,-1));
    }
    static int16_t pcm[1024];for(unsigned i=0;i<70;i++){render_stereo(pcm,512);assert(marvel_original_encounter_audio_tick(&o,512.f/48000.f,false));}
    assert(h.occurrences==4&&h.before==4&&h.after==4&&o.source_occurrences==4&&stats.peak_voices==4&&stats.audible_frames>0);
    printf("Native host shared endpoint actual first four original encounter scalar waveforms, %llu audible frames, peak4, source occurrence fixture only.\n",(unsigned long long)stats.audible_frames);
    assert(marvel_original_encounter_audio_retire(&o)&&logical_live&&!h.voices);ndspExit();
    const char*preview="SFX/Players/Spiderman/SelectIdle";MarvelCookedBytes key={(const uint8_t*)preview,strlen(preview)};int32_t hnd;
    MarvelOriginalAudioEvent ev;
    assert(marvel_original_audio_find_event(&c,key,false,&hnd)&&hnd>0&&marvel_original_audio_event_by_handle(&c,hnd,&ev));
    if(ev.plan){
        static MarvelOriginalAudioState preview_state;
        assert(ndspInit()==0&&marvel_original_preview_audio_prepare(&o,&c,&m,&ops,&preview_state,1)&&o.manager.count==1&&o.manager.single_source_handle==hnd);
        unsigned mask=0;int prior=-1;unsigned before_count=(unsigned)h.before;
        for(unsigned i=0;i<5;i++){
            h.allowed=true;assert(marvel_original_encounter_audio_play(&o,&h,key,-1));
            MarvelOriginalAudioState*state=&preview_state;assert(state->last_variant>=0&&state->last_variant<4&&state->last_variant!=prior);
            if(i<4){assert(!(mask&(1u<<state->last_variant)));mask|=1u<<state->last_variant;}
            prior=state->last_variant;render_stereo(pcm,512);assert(marvel_original_encounter_audio_tick(&o,512.f/48000.f,false));
        }
        assert(mask==15&&h.before==before_count+5&&h.after==before_count+5&&stats.audible_frames>0&&o.source_occurrences==5);
        puts("Actual source preview PCM scalar shared endpoint: 5 fixture occurrences, every original variant once then no repeat, source owner independent");
        assert(marvel_original_encounter_audio_retire(&o)&&logical_live&&!h.voices);ndspExit();
    }
    free((void*)maud.data);free((void*)settings.data);free((void*)mvca.data);return 0;
}
