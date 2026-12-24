#include "marvel_original_audio_identity_order.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {uint8_t h[2][32];} Test;
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Test*)u)->h[0]);}
static bool identity(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){return c&&c->accepted&&hash(b,((Test*)u)->h[1]);}
#define KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
int main(int argc,char**argv)
{
    assert(argc==6);MarvelCookedBytes maud=load(argv[1]),settings=load(argv[2]),maio=load(argv[3]);Test t={0};
    for(unsigned a=0;a<2;a++)for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(argv[4+a]+2*i,"%2x",&b)==1);t.h[a][i]=(uint8_t)b;}
    static uint32_t offsets[65536];static MarvelOriginalAudioIdentityOrder o;MarvelOriginalAudioCatalog c={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&t)&&marvel_original_audio_identity_order_admit(&o,&c,maio,&t,identity));
    int32_t i;MarvelOriginalAudioIdentity r;bool loop;
    assert(o.event_count==2790&&o.sfx_count==2746&&o.music_count==44&&o.named_count==2780&&o.snapshot_count==10);
    assert(marvel_original_audio_identity_find_sfx(&o,KEY("LogoScreen/DotemuLogoSFX"),&i)&&i==2&&marvel_original_audio_identity_sfx(&o,i,&r)&&r.opaque_handle>0&&r.opaque_handle!=i);
    assert(marvel_original_audio_identity_scalar_looped(&o,i,&loop)&&!loop);
    assert(marvel_original_audio_identity_find_sfx(&o,KEY("LogoScreen/TributeLogoSFX"),&i)&&i==5);
    assert(marvel_original_audio_identity_find_sfx(&o,KEY("snapshot:/IntCold"),&i)&&i==0&&marvel_original_audio_identity_sfx(&o,i,&r)&&!r.opaque_handle&&!marvel_original_audio_identity_scalar_looped(&o,i,&loop));
    assert(marvel_original_audio_identity_find_sfx(&o,KEY(""),&i)&&i==-1);
    assert(marvel_original_audio_identity_find_sfx(&o,KEY("SFX/Enemies/BugsFlying/BugF_Idle_Lp"),&i)&&i>=0&&marvel_original_audio_identity_scalar_looped(&o,i,&loop)&&loop);
    size_t oneshot=0,stream=0,three_d=0,looped=0;
    for(size_t j=0;j<o.event_count;j++){
        MarvelOriginalAudioDescriptionProperties prop;assert(marvel_original_audio_identity_description(&o,j,&prop));
        oneshot+=prop.oneshot;stream+=prop.stream;three_d+=prop.is3d;
    }
    for(size_t j=0;j<o.sfx_count;j++){
        bool source_loop;assert(marvel_original_audio_identity_source_looped(&o,(int32_t)j,&source_loop));looped+=source_loop;
        if(marvel_original_audio_identity_scalar_looped(&o,(int32_t)j,&loop))assert(loop==source_loop);
    }
    assert(oneshot==2625&&stream==90&&three_d==1&&looped==123);
    printf("Original cached source desc properties all %zu: oneshot=%zu stream=%zu 3D=%zu SFX IsLoop=%zu.\n",o.event_count,oneshot,stream,three_d,looped);
    size_t unresolved=0;for(size_t j=0;j<o.sfx_count;j++)if(!marvel_original_audio_identity_scalar_looped(&o,(int32_t)j,&loop))++unresolved;
    printf("Original public source identities %zu, SFX %zu/music %zu, named %zu/snapshot %zu; source original Logo indices2/5 and snapshot0; %zu SFX loop/property owners still not scalar-qualified.\n",o.event_count,o.sfx_count,o.music_count,o.named_count,o.snapshot_count,unresolved);
    free((void*)maud.data);free((void*)settings.data);free((void*)maio.data);return 0;
}
