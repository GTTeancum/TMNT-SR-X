/* Actual original input plan only; no fake worker or pool callbacks. */
#include "marvel_gameinfo_preload_plan.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){assert(argc==3);MarvelCookedBytes e=file(argv[1]),b=file(argv[2]);MarvelGameInfoPreloadPlan p={0};
 assert(marvel_gameinfo_preload_plan_read(e,b,1,&p)&&p.count==13);
 const char*keys[]={"FX\\FallenHero","FX\\SlowFX","FX\\SlowFX","FX\\Webbed","FX\\CosmicHold","FX\\CosmicHold","FX\\SlowFX","FX\\SlowFX","FX\\CosmicHold","FX\\ParticleHitLight","FX\\ParticleHitBlocked","FX\\ParticleHitElectric","FX\\ParticleHitFire"};
 const size_t source_index[]={0,10,17,18,21,22,27,28,29,0,0,0,0};
 for(size_t i=0;i<p.count;i++){const MarvelGameInfoPreloadVisit*v=p.visits+i;assert(marvel_cooked_string_equals(v->key,keys[i])&&v->source_index==source_index[i]&&v->persistent&&v->count==(i==0?4:i<=8?16:20));}
 MarvelGameInfoPreloadPlan bad={0};assert(!marvel_gameinfo_preload_plan_read(e,(MarvelCookedBytes){b.data,b.size-1},1,&bad)&&!bad.prepared);
 assert(!marvel_gameinfo_preload_plan_read((MarvelCookedBytes){e.data,e.size-1},b,1,&bad));
 printf("Exact source GameInfoPreloadables 13 visits/8 unique/132 physical target count, no actual pool visits or worker completion\n");free((void*)e.data);free((void*)b.data);}
