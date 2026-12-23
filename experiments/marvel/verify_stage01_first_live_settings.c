#include "marvel_stage01_first_live_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int c,char**v){assert(c==2);FILE*f=fopen(v[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);MarvelStage01FirstLiveSettings s;assert(marvel_stage01_first_live_settings_decode((MarvelCookedBytes){b,n},1,&s));const char*keys[]={"HeroSwapAttackLinkTimeWindow","HeroSwapCancelIntoPowerAttackTimeWindow","JumpMoveAcceleration","PlayerMoveSpeedFactorWhenReversing","SprintDeceleration","SprintMinimumDuration","SprintMaxVerticalSpeed"};for(unsigned i=0;i<7;++i){float x;assert(marvel_stage01_first_live_settings_read(&s,keys[i],&x));printf("%s=%g\n",keys[i],x);}assert(!marvel_stage01_first_live_settings_decode((MarvelCookedBytes){b,n-1},1,&s));free(b);}
