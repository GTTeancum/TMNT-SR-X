#include "marvel_original_audio_parameter_owner.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct {uint8_t h[2][32];const void*actual;size_t active;unsigned applied;bool reached;} Host;
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
static bool hashed(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hashed(b,((Host*)u)->h[0]);}
static bool source(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[1]);}
static bool owns(void*u,const MarvelOriginalAudioParameterOwner*o,uint64_t g){return u&&o&&g==1;}
static bool reached(void*u,const void*source,const MarvelOriginalAudioParameter*p,float value){Host*h=u;return h->reached&&source==h->actual&&marvel_cooked_string_equals(p->name,"BossEnraged")&&(value==0||value==1);}
static bool count(void*u,size_t*out){*out=((Host*)u)->active;return true;}
int main(int argc,char**argv)
{
    assert(argc==6);Host h={0};h.actual=&h;
    for(unsigned a=0;a<2;a++)for(unsigned i=0;i<32;i++){unsigned n;assert(sscanf(argv[4+a]+2*i,"%2x",&n)==1);h.h[a][i]=(uint8_t)n;}
    MarvelCookedBytes maud=load(argv[1]),settings=load(argv[2]),raw=load(argv[3]);static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h));
    MarvelOriginalAudioParameterOps ops={.ctx=&h,.owns_actual_parameter_registry=owns,.reached_original_parameter_set=reached,.read_actual_source_voice_count=count};
    MarvelOriginalAudioParameterOwner o={0};assert(marvel_original_audio_parameters_admit(&o,&c,raw,source,&h,&ops));MarvelOriginalAudioParameter p;
    assert(marvel_original_audio_parameter_read(&o,"Pause",&p)&&p.flags==1&&p.bank_mask==5&&p.seek==3&&!p.current);
    assert(marvel_original_audio_parameter_read(&o,"BossEnraged",&p)&&p.flags==9&&p.bank_mask==3&&!p.seek&&!p.current);
    assert(!marvel_original_audio_parameter_set(&o,&h,"BossEnraged",0));
    h.reached=true;assert(marvel_original_audio_parameter_set(&o,&h,"BossEnraged",0));
    assert(marvel_original_audio_parameter_read(&o,"BossEnraged",&p)&&p.writes==1&&!p.current&&o.serial==1);
    h.active=1;assert(!marvel_original_audio_parameter_set(&o,&h,"BossEnraged",1));
    assert(marvel_original_audio_parameter_read(&o,"BossEnraged",&p)&&p.writes==1&&!p.current);
    h.active=0;assert(!marvel_original_audio_parameter_set(&o,&h,"BossEnraged",.5f)&&marvel_original_audio_parameter_set(&o,&h,"BossEnraged",1));
    assert(marvel_original_audio_parameter_read(&o,"BossEnraged",&p)&&p.writes==2&&p.current==1&&p.target==1);
    assert(marvel_original_audio_parameter_set(&o,&h,"BossEnraged",0)&&o.serial==3);
    assert(!marvel_original_audio_parameter_set(&o,&h,"Pause",1)&&!marvel_original_audio_parameter_set(&o,&c,"BossEnraged",0));
    printf("Actual original Pause/BossEnraged registry; exact default, range, authored no-seek Boss parameter writes; rejects unauthorized source and active DSP without owner. Host only.\n");
    free((void*)maud.data);free((void*)settings.data);free((void*)raw.data);return 0;
}
