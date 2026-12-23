#include "marvel_stage01_source_hero_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv)
{
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 uint8_t*p=malloc(n);assert(p&&fread(p,1,n,f)==(size_t)n);fclose(f);
 MarvelSourceHeroTickSettings s;
 assert(marvel_source_hero_tick_settings_decode((MarvelCookedBytes){p,n},&s));
 printf("source EnergyRegen interval=%g count=%d concentration=%d bar=%d vampire=%d/%g ShowID=%g\n",
 s.energy_regen_interval,s.energy_regen_count,s.energy_concentration_multiplier,s.energy_per_bar,s.vampire_hp_loss,s.vampire_loss_interval,s.show_id_doubletap);
 assert(!marvel_source_hero_tick_settings_decode((MarvelCookedBytes){p,n-1},&s));free(p);
}
