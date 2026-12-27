/* Host source parser/math fixture for exact authorized GameSettings.
 * This is not a native source singleton, source flash allocation or render. */
#include "marvel_enemy_ctor_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int main(int argc,char**argv){
 assert(argc==2);
 FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
 void*src=malloc(n);assert(src&&fread(src,1,n,f)==(size_t)n&&!fclose(f));
 MarvelEnemyCtorSettings s={0};assert(marvel_enemy_ctor_settings_read((MarvelCookedBytes){src,(size_t)n},&s));
 assert(!marvel_enemy_ctor_settings_read((MarvelCookedBytes){src,(size_t)n},&s));
 MarvelEnemyCtorSettings bad={0};assert(!marvel_enemy_ctor_settings_read((MarvelCookedBytes){src,(size_t)n-1},&bad));
 MarvelEnemyCtorSettingValue g={0};
 for(unsigned i=1;i<=16;++i){
  assert(marvel_enemy_ctor_settings_value(&s,i,&g));
  printf("%u %s ",i,g.color?"RGBA":g.range?"RANGE":"F32");
  if(g.color)printf("%u %u %u %u\n",g.rgba[0],g.rgba[1],g.rgba[2],g.rgba[3]);else if(g.range)printf("%a %a\n",(double)g.range_values[0],(double)g.range_values[1]);else printf("%a\n",(double)g.seconds);
 }
 assert(!marvel_enemy_ctor_settings_value(&s,0,&g)&&!marvel_enemy_ctor_settings_value(&s,17,&g));
 for(unsigned i=0;i<4;++i){
  unsigned count=0;assert(marvel_enemy_ctor_flash_count(&s,i,&count)&&count);
  uint8_t(*pixels)[4]=calloc(count,4);assert(pixels&&marvel_enemy_ctor_flash_colors(&s,i,pixels,count));
  assert(!marvel_enemy_ctor_flash_colors(&s,i,pixels,count+1));
  printf("slot%u, n%u, first%u,%u,%u,%u, last%u,%u,%u,%u\n",i,count,pixels[0][0],pixels[0][1],pixels[0][2],pixels[0][3],pixels[count-1][0],pixels[count-1][1],pixels[count-1][2],pixels[count-1][3]);
  /* Independently compare original IL arithmetic for every color. */
  const uint8_t*start=i==0?s.armor:i==1?s.reinforced:i==2?s.reinforced_break:s.burn_start;
  const float fade=i==0?s.armor_out:i==1?s.reinforced_out:i==2?s.reinforced_break_out:s.burn_end_time;
  for(unsigned k=0;k<count;++k){
   volatile float time=(float)k*.01f;
   for(unsigned j=0;j<4;++j){
    uint8_t expected;
    if(i<3){volatile float t=time/fade;if(t<0)t=0;if(t>1)t=1;volatile float dx=-(float)start[j]*t;expected=(uint8_t)((float)start[j]+dx);}
    else {volatile float ab=s.burn_start_time+s.burn_blend;volatile float prior=ab+s.burn_hold;
     if(time<s.burn_start_time)expected=start[j];else if(time>=prior)expected=s.burn_end[j];
     else {volatile float t0=time-s.burn_start_time;volatile float t=t0/s.burn_blend;if(t<0)t=0;if(t>1)t=1;expected=(t>=.5f?s.burn_end[j]:start[j]);}}
    assert(expected==pixels[k][j]);
   }
  }
  free(pixels);
 }
 assert(!marvel_enemy_ctor_flash_count(&s,4,&(unsigned){0}));
 free(src);puts("actual source GameSettings fourteen exact typed properties, sixteen getter values and source IL flash frame math host PASS; no native source getter/flash ownership claimed");
}
