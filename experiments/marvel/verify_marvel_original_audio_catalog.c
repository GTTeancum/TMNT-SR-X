/* Host-only original source package readback, no source mixer/guest claim. */
#include "marvel_original_audio_event_catalog.h"
#include "marvel_stage01_product_level_format.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
static MarvelCookedBytes read_file(const char*path)
{
    FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);
    assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
static bool authority(void*ctx,uint64_t gen,MarvelCookedBytes bytes,MarvelCookedBytes settings)
{
    uint8_t digest[32];marvel_product_sha256(bytes.data,bytes.size,digest);
    return gen==1&&settings.data&&settings.size&&!memcmp(digest,ctx,32);
}
static int nibble(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;return -1;}
int main(int argc,char**argv)
{
    assert(argc==4&&strlen(argv[3])==64);uint8_t expected[32];
    for(unsigned i=0;i<32;i++){int a=nibble(argv[3][2*i]),b=nibble(argv[3][2*i+1]);assert(a>=0&&b>=0);expected[i]=(uint8_t)((a<<4)|b);}
    MarvelCookedBytes bytes=read_file(argv[1]),settings=read_file(argv[2]);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog catalog={0};
    assert(marvel_original_audio_catalog_admit(&catalog,bytes,settings,1,offsets,65536,authority,expected));
    size_t n=0;for(size_t i=0;i<catalog.event_count;i++){
        MarvelOriginalAudioEvent e;int32_t h;
        assert(marvel_original_audio_event_by_handle(&catalog,(int32_t)i+1,&e)&&
            marvel_original_audio_find_event(&catalog,e.name,(e.kind&1)!=0,&h)&&h==e.handle);
        if(!e.plan)continue;++n;MarvelOriginalAudioPlan p;assert(marvel_original_audio_read_plan(&catalog,&e,&p));
        printf("%.*s: native opaque handle %d, variants %u, loop kind %u, timeline %u, loop start %u, automation %u, static dB %.2f\n",
            (int)e.name.size,e.name.data,h,p.variants,p.loop_kind,p.timeline_end,p.loop_first,p.automation,p.static_db);
        for(unsigned j=0;j<p.variants;j++){MarvelOriginalAudioVariant v;assert(marvel_original_audio_read_variant(&catalog,&e,&p,j,&v));
            printf("  %s [%u,%u), physical %u frames; pitch %.3f weight %.1f\n",v.key,v.first,v.end,v.pcm.frames,v.pitch,v.weight);}
    }assert(n==catalog.plan_count);
    int32_t none;assert(marvel_original_audio_find_event(&catalog,(MarvelCookedBytes){(const uint8_t*)"",0},false,&none)&&none==-1);
    ((uint8_t*)bytes.data)[16]^=1;
    MarvelOriginalAudioCatalog bad={0};assert(!marvel_original_audio_catalog_admit(&bad,bytes,settings,1,offsets,65536,authority,expected));
    printf("Actual original native audio catalog %zu named identities, %zu bounded exact source plans. Corruption rejected.\n",catalog.event_count,n);
    free((void*)bytes.data);free((void*)settings.data);
}
