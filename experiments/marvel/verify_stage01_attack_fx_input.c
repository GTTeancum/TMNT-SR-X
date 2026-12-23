#include "marvel_stage01_attack_fx_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==7);
 for(int i=1;i<argc;i+=2){
 FILE*f=fopen(argv[i],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01AttackFXInput x={0};MarvelCookedBytes key={(const uint8_t*)argv[i+1],strlen(argv[i+1])};
 assert(marvel_stage01_attack_fx_input_read((MarvelCookedBytes){b,(size_t)n},key,&x));
 printf("%.*s: exact typed EOF %ld, animator=%.*s, start=%.*s end=%.*s, messages=%d dieAnimation=%d dieTimer=%d persistent=%d time=[%g,%g]\n",
  (int)key.size,key.data,n,(int)x.animator_key.size,x.animator_key.data,(int)x.start_animation.size,x.start_animation.data,
  (int)x.end_animation.size,x.end_animation.data,x.enable_messages,x.die_animation,x.die_timer,x.persistent,x.time_min,x.time_max);
 assert(!marvel_stage01_attack_fx_input_read((MarvelCookedBytes){b,(size_t)n-1},key,&x));free(b);
 }
 return 0;
}
