/* Actual source metadata/PCM native mixer isolated host structural proof.
 * Does not impersonate the original frontend event or claim nonlinear
 * FMOD curve/DSP parity. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_layers.h"
#include "marvel_original_audio_smart_random.h"
#include "marvel_stage01_product_level_format.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};}
static void digest(const char*s,uint8_t*d){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(s+i*2,"%2x",&b)==1);d[i]=(uint8_t)b;}}
typedef struct {uint8_t maud[32],mvca[32],mly[32];MarvelCookedBytes event;unsigned claimed;uint32_t mask;MarvelOriginalSmartRandom smart;} Host;
static bool hashed(MarvelCookedBytes b,const uint8_t*expected){uint8_t h[32];marvel_product_sha256(b.data,b.size,h);return !memcmp(h,expected,32);}
static bool catalog(void*u,uint64_t gen,MarvelCookedBytes b,MarvelCookedBytes settings){return gen==1&&settings.data&&hashed(b,((Host*)u)->maud);}
static bool scalar(void*u,uint64_t gen,MarvelCookedBytes b){return gen==1&&hashed(b,((Host*)u)->mvca);}
static bool layers(void*u,uint64_t gen,MarvelCookedBytes b){return gen==1&&hashed(b,((Host*)u)->mly);}
static bool occurrence(void*u,const MarvelOriginalAudioEvent*e){Host*h=u;return e->name.size==h->event.size&&!memcmp(e->name.data,h->event.data,e->name.size); /* host scope ONLY */}
static bool volume(void*u,MarvelOriginalAudioVolumes*out){assert(u);*out=(MarvelOriginalAudioVolumes){1,1,1,1,true};return true;}
static bool claim(void*u,uint64_t gen,int*out){Host*h=u;assert(gen==1&&h->claimed<MARVEL_LAYER_MAX_VOICES);/* Deliberately invoke exact native callback while other layers already queued paused. */
 int16_t sample[128*2];render_stereo(sample,128);for(size_t i=0;i<128*2;i++)assert(!sample[i]);
 for(int j=2;j<2+(int)h->claimed;j++)assert(voice[j].paused&&!voice[j].began&&!voice[j].pos);
 *out=2+(int)h->claimed++;h->mask|=1u<<*out;return true;}
static bool choose(void*u,const MarvelOriginalLayerPlan*p,unsigned*out){return marvel_original_audio_smart_random_choose(&((Host*)u)->smart,p,out);}
static bool owns(void*u,uint64_t gen,int ch){Host*h=u;return gen==1&&ch>=2&&ch<6&&(h->mask&(1u<<ch));}
static void release(void*u,uint64_t gen,int ch){Host*h=u;assert(owns(u,gen,ch));h->mask&=~(1u<<ch);}
int main(int argc,char**argv)
{
    assert(argc==9);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]);
    Host h={0};digest(argv[6],h.maud);digest(argv[7],h.mvca);digest(argv[8],h.mly);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog cat={0};MarvelOriginalAudioScalarMix mix={0};MarvelOriginalLayerCatalog lc={0};
    assert(marvel_original_audio_catalog_admit(&cat,maud,settings,1,offsets,65536,catalog,&h)&&marvel_original_audio_scalar_admit(&mix,&cat,mvca,scalar,&h)&&marvel_original_layer_catalog_admit(&lc,&cat,mly,layers,&h));
    assert(lc.count==4);MarvelOriginalLayerOps ops={.ctx=&h,.observed_actual_source_play=occurrence,.read_actual_source_volumes=volume,.choose_actual_smart_random=choose,.claim_voice=claim,.owns_voice=owns,.release_voice=release};
    static MarvelOriginalLayeredScope run;
    const char*names[]={"SFX/UI/CursorMove_CharSelect","SFX/UI/PaletteChange","SFX/UI/Confirm_CharSelect","SFX/UI/PressAnyButton"};
    for(unsigned j=0;j<4;j++){
      h.event=(MarvelCookedBytes){(const uint8_t*)names[j],strlen(names[j])};h.claimed=0;
      assert(ndspInit()==0);MarvelOriginalLayerPlan p;assert(marvel_original_layer_find(&lc,h.event,&p));
      if(p.alternatives){assert(p.direct==3&&p.alternatives==4&&p.timeline_end==145500&&p.points[0].position==66000&&p.points[0].shape<0);
        /* Complete one shuffle bag of real source event samples. Independent
         * audio source RNG chooses actual four variants, no fixed samples. */
        assert(marvel_original_audio_smart_random_prepare(&h.smart,&lc,h.event));
        uint32_t seen=0;int last=-1;for(unsigned visit=0;visit<5;visit++){
          h.claimed=0;assert(marvel_original_layered_start(&run,&lc,&mix,&ops,h.event)&&run.count==4&&run.source_curve.accepted);
          int picked=h.smart.last;assert(picked>=0&&picked<4&&picked!=last);
          if(visit<4){assert(!(seen&(1u<<picked)));seen|=1u<<picked;}else assert(seen==15);
          last=picked;int16_t buffer[512*2];MarvelOriginalLayeredRecord rec;unsigned ticks=0;
          do{render_stereo(buffer,512);assert(marvel_original_layered_tick(&run,&rec));assert(++ticks<2000);}while(rec.playing);
          assert(rec.voices==4&&rec.finished==4&&rec.actual_output_frames>=145500&&stats.peak_voices==4&&stats.audible_frames>0);
          for(size_t k=0;k<4;k++)assert(rec.source_complete[k]==run.voices[k].row.end);
          printf("Actual source %s: genuine 4 simultaneous native source voices, shuffle member %d, actual laugh source frames %llu, source timeline %llu, exact mode0 nonlinear envelope, complete.\n",names[j],picked,(unsigned long long)rec.source_complete[3],(unsigned long long)rec.actual_output_frames);
          assert(marvel_original_layered_close(&run)&&!h.mask);
        }ndspExit();continue;}
      assert(marvel_original_layered_start(&run,&lc,&mix,&ops,h.event)&&run.active&&run.count==p.direct&&h.claimed==p.direct);
      for(size_t i=0;i<run.count;i++)assert(!voice[run.voices[i].channel].paused&&!voice[run.voices[i].channel].began);
      int16_t samples[512*2];MarvelOriginalLayeredRecord rec;unsigned ticks=0;
      do{render_stereo(samples,512);assert(marvel_original_layered_tick(&run,&rec));assert(++ticks<2000);}while(rec.playing);
      assert(rec.finished==run.count&&stats.peak_voices==run.count&&stats.audible_frames>0);
      for(size_t i=0;i<run.count;i++)assert(rec.source_complete[i]==run.voices[i].row.end);
      printf("Actual source %s: %zu simultaneous native PCM voices, %llu output frames, %llu audible frames, exact complete source waveform receipts, no prepublication playback.\n",names[j],run.count,(unsigned long long)rec.actual_output_frames,(unsigned long long)stats.audible_frames);
      assert(marvel_original_layered_close(&run)&&!h.mask);ndspExit();
    }
    free((void*)maud.data);free((void*)settings.data);free((void*)mvca.data);free((void*)mly.data);return 0;
}
