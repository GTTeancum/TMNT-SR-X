/* Host exact original independently authenticated metadata.
 * No source audio instance/player occurrence or full DSP claim. */
#include "marvel_original_audio_description_source.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define KEY(x) ((MarvelCookedBytes){(const uint8_t*)(x),sizeof(x)-1})
typedef struct {uint8_t hashes[3][32];} Test;
static MarvelCookedBytes load(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static void hex(const char*s,uint8_t*out){for(size_t j=0;j<32;j++){unsigned x;assert(sscanf(s+2*j,"%2x",&x)==1);out[j]=(uint8_t)x;}}
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(d,h,32);}
static bool catalog(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Test*)u)->hashes[0]);}
static bool identity(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){return c&&c->accepted&&hash(b,((Test*)u)->hashes[1]);}
static bool description(void*u,const MarvelOriginalAudioIdentityOrder*i,MarvelCookedBytes b){return i&&i->accepted&&hash(b,((Test*)u)->hashes[2]);}
int main(int argc,char**argv)
{
    assert(argc==8);MarvelCookedBytes maud=load(argv[1]),settings=load(argv[2]),maio=load(argv[3]),madp=load(argv[4]);Test t;
    for(size_t i=0;i<3;i++)hex(argv[5+i],t.hashes[i]);
    static uint32_t offsets[65536];static MarvelOriginalAudioCatalog c;static MarvelOriginalAudioIdentityOrder i;static MarvelOriginalAudioDescriptionSource d;
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,catalog,&t)&&
       marvel_original_audio_identity_order_admit(&i,&c,maio,&t,identity)&&
       marvel_original_audio_description_source_admit(&d,&i,madp,&t,description));
    size_t nz=0,params=0;for(size_t j=0;j<d.event_count;j++){
        MarvelOriginalAudioSourceDescription e;assert(marvel_original_audio_description_source_event(&d,j,&e));
        nz+=e.timeline_ticks!=0;
        if(e.parameter_slot>=0){MarvelOriginalAudioSourceParameter p;assert(marvel_original_audio_description_source_event_parameter(&d,&e,0,&p));params++;}
    }
    assert(nz==617&&params==180&&d.global_parameters==8);
    MarvelOriginalAudioSourceDescription e;assert(marvel_original_audio_description_source_sfx(&d,2,&e)&&
       marvel_cooked_string_equals(e.identity.name,"LogoScreen/DotemuLogoSFX")&&e.timeline_ticks==0&&e.length_ms==0&&e.properties.oneshot&&e.parameter_slot==-1);
    assert(marvel_original_audio_description_source_sfx(&d,1574,&e)&&marvel_cooked_string_equals(e.identity.name,"SFX/UI/PressAnyButton")&&e.timeline_ticks==145500&&e.length_ms==3031);
    assert(marvel_original_audio_description_source_music(&d,14,&e)&&marvel_cooked_string_equals(e.identity.name,"MUS/Menus/MainMenu")&&e.timeline_ticks==2236236&&e.length_ms==46588);
    assert(marvel_original_audio_description_source_sfx(&d,2301,&e)&&!e.properties.oneshot&&e.timeline_ticks==0);
    assert(marvel_original_audio_description_source_music(&d,33,&e)&&e.timeline_ticks==7230638&&e.length_ms==150638&&e.parameter_slot>=0);
    MarvelOriginalAudioSourceParameter p;assert(marvel_original_audio_description_source_event_parameter(&d,&e,0,&p)&&marvel_cooked_string_equals(p.name,"MusicMarkers")&&p.id[0]==0xf6332aaeu&&p.id[1]==0x22612edfu);
    assert(marvel_original_audio_description_source_global(&d,KEY("BossEnraged"),&p)&&p.default_value==0&&p.minimum==0&&p.maximum==1&&p.id[0]==0x2f9e199bu&&p.id[1]==0x5c88d4e9u);
    assert(!marvel_original_audio_description_source_global(&d,KEY("CharActive"),&p));
    printf("Original source descriptions all %zu, 617 nonzero timelines, 180 exact parameter rows, 8 global definitions; original Logo timeline0; Press timeline3031ms and original native music 46588ms.\n",d.event_count);
    free((void*)maud.data);free((void*)settings.data);free((void*)maio.data);free((void*)madp.data);return 0;
}
