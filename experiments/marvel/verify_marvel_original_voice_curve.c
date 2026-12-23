/* Isolated host native PCM/VO source waveform test. No original Scene
 * occurrence, guest playback, notification delivery or FMOD DSP claim. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_scoped_sfx.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};}
static void digest(const char*s,uint8_t*d){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(s+i*2,"%2x",&b)==1);d[i]=(uint8_t)b;}}
typedef struct {uint8_t maud[32],mvca[32],mcv[32];MarvelCookedBytes event;unsigned before,after;bool claimed;} Host;
static bool hashed(MarvelCookedBytes b,const uint8_t*expected){uint8_t h[32];marvel_product_sha256(b.data,b.size,h);return !memcmp(h,expected,32);}
static bool catalog(void*u,uint64_t gen,MarvelCookedBytes b,MarvelCookedBytes settings){return gen==1&&settings.data&&hashed(b,((Host*)u)->maud);}
static bool scalar(void*u,uint64_t gen,MarvelCookedBytes b){return gen==1&&hashed(b,((Host*)u)->mvca);}
static bool curve(void*u,uint64_t gen,MarvelCookedBytes b){return gen==1&&hashed(b,((Host*)u)->mcv);}
static bool occurrence(void*u,const MarvelOriginalAudioEvent*e,int32_t player){Host*h=u;return player==-1&&e->name.size==h->event.size&&!memcmp(e->name.data,h->event.data,e->name.size);}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player){Host*h=u;if(!occurrence(u,e,player))return false;h->before++;return true;}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t duration){Host*h=u;if(!duration||!occurrence(u,e,player))return false;h->after++;return true;}
static bool volume(void*u,MarvelOriginalAudioVolumes*out){assert(u);*out=(MarvelOriginalAudioVolumes){1,1,1,1,true};return true;}
static bool claim(void*u,uint64_t gen,int*ch){Host*h=u;if(gen!=1||h->claimed)return false;h->claimed=true;*ch=3;return true;}
static bool owns(void*u,uint64_t gen,int ch){return ((Host*)u)->claimed&&gen==1&&ch==3;}
static void release(void*u,uint64_t gen,int ch){assert(owns(u,gen,ch));((Host*)u)->claimed=false;}
int main(int argc,char**argv)
{
    assert(argc==9);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mcv=load(argv[5]);
    Host h={0};digest(argv[6],h.maud);digest(argv[7],h.mvca);digest(argv[8],h.mcv);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog cat={0};MarvelOriginalAudioScalarMix mix={0};MarvelOriginalVoiceCurves cv={0};
    assert(marvel_original_audio_catalog_admit(&cat,maud,settings,1,offsets,65536,catalog,&h)&&marvel_original_audio_scalar_admit(&mix,&cat,mvca,scalar,&h)&&marvel_original_voice_curves_admit(&cv,&cat,mcv,curve,&h)&&cv.count==6);
    MarvelOriginalScopedSfxOps ops={.ctx=&h,.observed_actual_play_sound=occurrence,.before_source_start=before,.after_source_start=after,.read_actual_source_volumes=volume,.claim_voice=claim,.owns_voice=owns,.release_voice=release};
    static MarvelOriginalScopedSfx scope;const char*names[]={"VO/Bosses/Beetle/01_PerfectCover","VO/NPCs/Watcher/01_NowHisSightsFall","VO/Bosses/Annihilus/01_Laughs","VO/NPCs/Watcher/01_ChaosAndDestruction","VO/NPCs/Watcher/01_MightyEvil","VO/NPCs/Watcher/01_AnnihilusHasEmerged"};
    for(unsigned j=0;j<6;j++){
      h.event=(MarvelCookedBytes){(const uint8_t*)names[j],strlen(names[j])};assert(ndspInit()==0&&marvel_original_scoped_sfx_start(&scope,&cat,&mix,&cv,&ops,h.event,-1)&&scope.curve.accepted);
      MarvelOriginalAudioVariant*v=&scope.variant;assert(v->pitch==0.f);char path[256];dataPath(v->key,path,sizeof path);FILE*f=fopen(path,"rb");assert(f&&fseek(f,44L+(long)v->first*2*v->pcm.channels,SEEK_SET)==0);
      int16_t output[512*2],source[512*2];uint32_t cursor=v->first;MarvelOriginalScopedSfxRecord rec;MarvelOriginalAudioVolumes vol={1,1,1,1,true};MarvelOriginalAudioScalarProjection projection;
      assert(marvel_original_audio_scalar_project(&mix,&scope.event,&scope.plan,&vol,&projection));int qgain=(int)(projection.scalar_gain*powf(10.f,v->volume_db/20.f)*GAIN_ONE);
      do{unsigned frames=v->end-cursor<512?v->end-cursor:512;assert(frames&&fread(source,2*v->pcm.channels,frames,f)==frames);render_stereo(output,frames);
        for(unsigned i=0;i<frames;i++){float g;assert(marvel_original_audio_curve_eval(&scope.curve,cursor-v->first+i,&g));
          for(unsigned k=0;k<2;k++){int16_t raw=source[i*v->pcm.channels+(v->pcm.channels==1?0:k)];int32_t y=(int32_t)lrintf(raw*g);assert(output[2*i+k]==clamp16((y*qgain)>>12));}}
        cursor+=frames;assert(marvel_original_scoped_sfx_tick(&scope,&rec));
      }while(rec.playing);
      assert(rec.actual_cursor==v->end&&rec.completed_source_frames==v->end-v->first&&rec.source_duration_frames==v->end-v->first&&stats.audible_frames>0);
      printf("Actual VO %s native host source PCM [%u,%u), %llu completed, exact fade readback.\n",names[j],v->first,v->end,(unsigned long long)rec.completed_source_frames);
      fclose(f);assert(marvel_original_scoped_sfx_close(&scope)&&!h.claimed);ndspExit();}
    assert(h.before==6&&h.after==6);free((void*)maud.data);free((void*)settings.data);free((void*)mvca.data);free((void*)mcv.data);return 0;
}
