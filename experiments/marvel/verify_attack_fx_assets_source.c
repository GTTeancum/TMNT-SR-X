/* Host source receipt/actual body+Animator matching only. No fake native
 * C3D view and no claim that native asset loader accepted physical data. */
#include "marvel_attack_fx_assets.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 return (MarvelCookedBytes){b,(size_t)n};
}
typedef struct SourceRows {MarvelCookedBytes*spans;bool wrong;} SourceRows;
static bool immutable_source(void*u,const char*key,MarvelCookedBytes b,uint64_t g){
 SourceRows*r=u;
 const char*keys[]={"Actor2d\\FX\\SlowFX","Animations/FX/Status/Slowed/Slowed","Actor2d\\FX\\Webbed","Animations/FX/Status/Webbed/Webbed","Actor2d\\FX\\CosmicHold","Animations/FX/Status/Cosmic/Cosmic"};
 if(!r||r->wrong||g!=1)return false;
 for(size_t i=0;i<6;i++)if(!strcmp(keys[i],key))return b.data==r->spans[i].data&&b.size==r->spans[i].size;
 return false;
}
int main(int argc,char**argv){
 assert(argc==8);MarvelAttackFXAssets *o=calloc(1,sizeof *o);assert(o);
 MarvelCookedBytes manifest=file(argv[1]),source[6];
 assert(marvel_attack_fx_assets_read_receipt(o,manifest));
 const char*keys[]={"FX\\SlowFX","FX\\Webbed","FX\\CosmicHold"};
 for(size_t i=0;i<3;i++){
  source[i*2]=file(argv[2+i*2]);source[i*2+1]=file(argv[3+i*2]);MarvelCookedBytes key={(const uint8_t*)keys[i],strlen(keys[i])};
  uint8_t *mutable=(uint8_t*)source[i*2+1].data;mutable[0]^=1u;
  assert(!marvel_attack_fx_assets_register_source(o,key,source[i*2],source[i*2+1],1));
  mutable[0]^=1u;
  assert(marvel_attack_fx_assets_register_source(o,key,source[i*2],source[i*2+1],1));
  assert(o->rows[i].source_exact&&!o->rows[i].native_live);
  printf("%s exact original actor and Animator source SHA/typed body PASS; native artifact expected %zu\n",keys[i],o->rows[i].receipt.backing.blob_bytes);
 }
 SourceRows retained={source,true};const MarvelAttackFXImmutableSourceOps auth={&retained,immutable_source};
 assert(!marvel_attack_fx_assets_bind_immutable_source(o,&auth));retained.wrong=false;
 assert(marvel_attack_fx_assets_bind_immutable_source(o,&auth));
 for(size_t i=0;i<3;i++){MarvelStage01AttackFXPoolResource absent;MarvelCookedBytes k={(const uint8_t*)keys[i],strlen(keys[i])};assert(!marvel_attack_fx_assets_read_resource(o,k,&absent));}
 puts("Actual original source file spans independently hash-verified and immutable owner membership bound; no native backing or Init claim.");
 for(size_t i=0;i<6;i++)free((void*)source[i].data);
 free((void*)manifest.data);free(o);return 0;
}
