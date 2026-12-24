#include "marvel_original_audio_encounter_projection.h"
#include "marvel_stage01_product_level_format.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>
typedef struct {uint8_t digest[32];float u;unsigned draws;} Test;
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
static bool verify(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes settings){uint8_t h[32];marvel_product_sha256(b.data,b.size,h);return g==1&&settings.data&&!memcmp(h,((Test*)u)->digest,32);}
static bool owns(void*u,uint64_t g){return u&&g==1;}
static bool unit(void*u,float*out){Test*t=u;*out=t->u;t->draws++;return true;}
int main(int argc,char**argv)
{
    assert(argc==4);MarvelCookedBytes maud=load(argv[1]),settings=load(argv[2]);Test t={0};
    for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(argv[3]+2*i,"%2x",&b)==1);t.digest[i]=(uint8_t)b;}
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,verify,&t));
    MarvelOriginalEncounterProjection o={&c,&t,owns,unit};
    const char*names[]={"SFX/Enemies/Bugs/BugM_EatingGarbage","SFX/Enemies/Bugs/BugM_EatingMeat_Lp","SFX/Enemies/BugsFlying/BugF_Idle_Lp","SFX/Enemies/BugsFlying/BugF_Attack01"};
    size_t variants=0;
    for(unsigned n=0;n<4;n++){
       int32_t h;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
       assert(marvel_original_audio_find_event(&c,(MarvelCookedBytes){(const uint8_t*)names[n],strlen(names[n])},false,&h)&&h>0&&marvel_original_audio_event_by_handle(&c,h,&e)&&marvel_original_audio_read_plan(&c,&e,&p)&&marvel_original_encounter_projection_route(&o,&e,&p));
       for(unsigned i=0;i<p.variants;i++){
          MarvelOriginalAudioVariant v;assert(marvel_original_audio_read_variant(&c,&e,&p,i,&v));variants++;
          for(unsigned j=0;j<3;j++){
             t.u=.5f*j;uint32_t first=v.first;float pitch=v.pitch;unsigned before=t.draws;
             assert(marvel_original_encounter_projection_modulation(&o,&e,&p,&v,&first,&pitch));
             assert(t.draws==before+(n!=0));
             if(n==1||n==2){double seek=10+40*j;assert(first==v.first+(uint32_t)((v.end-v.first)*seek/100.)&&pitch==v.pitch);}
             else if(n==3)assert(first==v.first&&pitch==v.pitch+(float)((int)j-1));
             else assert(first==v.first&&pitch==v.pitch);
          }
       }
    }
    assert(variants==14&&t.draws==30);printf("Actual 4 source encounter events / %zu variants / %u property draws exact range projection; external audio RNG and native sample quantization, no actual source playback occurrence.\n",variants,t.draws);
    const char*preview="SFX/Players/Spiderman/SelectIdle";int32_t h;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    assert(marvel_original_audio_find_event(&c,(MarvelCookedBytes){(const uint8_t*)preview,strlen(preview)},false,&h)&&h>0&&marvel_original_audio_event_by_handle(&c,h,&e));
    if(e.plan){
        assert(marvel_original_audio_read_plan(&c,&e,&p)&&!marvel_original_encounter_projection_route(&o,&e,&p)&&marvel_original_preview_projection_route(&o,&e,&p));
        unsigned before=t.draws;
        for(unsigned i=0;i<4;i++){
            MarvelOriginalAudioVariant v;assert(marvel_original_audio_read_variant(&c,&e,&p,i,&v)&&v.pitch==2.5f);
            for(unsigned j=0;j<3;j++){
                t.u=.5f*j;uint32_t first=v.first;float pitch=v.pitch;
                assert(marvel_original_preview_projection_modulation(&o,&e,&p,&v,&first,&pitch)&&first==v.first&&pitch==1.5f+j);
            }
        }
        assert(t.draws==before+12);puts("Actual source preview four variants, mapped pitch1.5-3.5,12 property draws, Enemy route rejects");
    }
    free((void*)maud.data);free((void*)settings.data);return 0;
}
