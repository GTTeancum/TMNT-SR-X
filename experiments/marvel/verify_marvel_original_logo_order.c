/* Host exact private source manifest readback. No actual original frontend
 * occurrence or consent simulated. Negative tests change only private
 * in-memory receipt copies. */
#include "marvel_original_logo_order.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes readfile(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long size=ftell(f);assert(size>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)size);assert(b&&fread(b,1,(size_t)size,f)==(size_t)size&&!fclose(f));return(MarvelCookedBytes){b,(size_t)size};}
static void digest(const char*s,uint8_t*out){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned v;assert(sscanf(s+i*2,"%2x",&v)==1);out[i]=(uint8_t)v;}}
typedef struct {uint8_t mau[32],logo[32];} Authority;
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){uint8_t hash[32];marvel_product_sha256(b.data,b.size,hash);return g==1&&s.size&&!memcmp(hash,((Authority*)u)->mau,32);}
static bool order(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){uint8_t hash[32];marvel_product_sha256(b.data,b.size,hash);return c&&c->accepted&&!memcmp(hash,((Authority*)u)->logo,32);}
int main(int argc,char**argv)
{
    assert(argc==6);MarvelCookedBytes a=readfile(argv[1]),s=readfile(argv[2]),b=readfile(argv[3]);Authority auth;
    digest(argv[4],auth.mau);digest(argv[5],auth.logo);static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalLogoOrder o={0};
    assert(marvel_original_audio_catalog_admit(&c,a,s,1,offsets,65536,cat,&auth));
    assert(marvel_original_logo_order_admit(&o,&c,b,&auth,order));
    int32_t i,h;assert(marvel_original_logo_source_index(&o,"LogoScreen/DotemuLogoSFX",&i,&h)&&i==2&&h!=i);printf("Dotemu actual original SFX index %d, opaque native handle %d\n",i,h);
    assert(marvel_original_logo_source_index(&o,"LogoScreen/TributeLogoSFX",&i,&h)&&i==5&&h!=i);printf("Tribute actual original SFX index %d, opaque native handle %d\n",i,h);
    assert(marvel_original_logo_source_index(&o,"",&i,&h)&&i==-1&&h==-1);
    assert(!marvel_original_logo_source_index(&o,"unknown",&i,&h));
    uint8_t*changed=malloc(b.size);assert(changed);memcpy(changed,b.data,b.size);changed[140+16]^=1;
    MarvelOriginalLogoOrder wrong={0};assert(!marvel_original_logo_order_admit(&wrong,&c,(MarvelCookedBytes){changed,b.size},&auth,order));
    puts("PASS original Master order and empty SoundID, unchanged opaque native event identity, mutated receipt rejected.");
    free(changed);free((void*)a.data);free((void*)s.data);free((void*)b.data);return 0;
}
