/* Strict original loose FX/ParticleFX actor resource discovery; no pool
 * allocation or effect playback. */
#include "marvel_particle_fx_native.h"
#include "marvel_stage01_attack_fx_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc>=3&&(argc&1));
 for(int i=1;i<argc;i+=2){
  MarvelCookedBytes key={(const uint8_t*)argv[i],strlen(argv[i])};FILE*f=fopen(argv[i+1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
  uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);MarvelCookedBytes source={b,(size_t)n};
  MarvelParticleFXSource p;MarvelStage01AttackFXInput fx;
  if(marvel_particle_fx_loose_read(source,1,1,&p)){
   printf("PARTICLE %s DEFINITIONS %zu TIME %g AUTOSCROLL %d\n",argv[i],p.count,p.time_limit,p.start_auto_scroll);
   for(size_t j=0;j<p.count;j++)printf(" PROJECT %.*s DELAY %g LIMIT %g\n",(int)p.defs[j].project_key.size,p.defs[j].project_key.data,p.defs[j].delay,p.defs[j].time_limit);
   assert(!marvel_particle_fx_loose_read((MarvelCookedBytes){b,(size_t)n-1},1,1,&p));
  }else{
   assert(marvel_stage01_attack_fx_input_read(source,key,&fx));
   printf("FX %s ANIM %.*s START %.*s END %.*s PERSISTENT %d\n",argv[i],(int)fx.animator_key.size,fx.animator_key.data,
     (int)fx.start_animation.size,fx.start_animation.data,(int)fx.end_animation.size,fx.end_animation.data,fx.persistent);
   assert(!marvel_stage01_attack_fx_input_read((MarvelCookedBytes){b,(size_t)n-1},key,&fx));
  }
  free(b);
 }
 return 0;
}
