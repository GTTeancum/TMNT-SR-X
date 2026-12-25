/* Verify actual admitted original Loc source ordinals against independent
 * ordered IndexOf. No source language selection or message/playback. */
#include "marvel_original_localization.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));
 long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc((size_t)n);
 assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
static int ordered(const MarvelOriginalLocOwner*o,MarvelCookedBytes id){
 if(!id.data||!id.size)return -1;
 for(size_t i=0;i<o->languages[0].count;i++){
  MarvelCookedBytes r=o->languages[0].rows[i].id;
  if(r.size==id.size&&!memcmp(r.data,id.data,id.size))return (int)i;
 }
 return -1;
}
int main(int argc,char**argv){
 assert(argc==2);MarvelOriginalLocOwner o={0};MarvelCookedBytes inputs[MARVEL_ORIGINAL_LANGUAGE_COUNT];
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  char path[512];int n=snprintf(path,sizeof path,"%s/%s.decoded",argv[1],marvel_original_loc_languages[i].id);
  assert(n>0&&(size_t)n<sizeof path);inputs[i]=file(path);
  assert(marvel_original_loc_load(&o,i,inputs[i],1));
 }
 assert(marvel_original_loc_source_closure(&o)&&o.languages[0].count==1815);
 size_t checks=0,collision_pairs=0;
 uint8_t *scratch=NULL;
 for(size_t i=0;i<o.languages[0].count;i++){
  MarvelCookedBytes id=o.languages[0].rows[i].id;
  assert(marvel_original_loc_index(&o,id)==ordered(&o,id));++checks;
  scratch=realloc(scratch,id.size+1);assert(scratch);memcpy(scratch,id.data,id.size);
  scratch[id.size]=0x1F;MarvelCookedBytes changed={scratch,id.size+1};
  assert(marvel_original_loc_index(&o,changed)==ordered(&o,changed));++checks;
  scratch[0]=(uint8_t)(scratch[0]^0x20);
  changed.size=id.size;assert(marvel_original_loc_index(&o,changed)==ordered(&o,changed));++checks;
  for(size_t j=0;j<i;j++)if(o.languages[0].rows[j].id.size==id.size)++collision_pairs;
 }
 assert(marvel_original_loc_index(&o,(MarvelCookedBytes){0})==-1);
 /* Mutate a second actual first-language entry to an equal-length prior
  * exact source ID; the existing strict duplicate admission still fails. */
 bool rejected=false;
 for(size_t i=1;i<o.languages[0].count&&!rejected;i++)for(size_t j=0;j<i;j++){
  MarvelCookedBytes a=o.languages[0].rows[j].id,b=o.languages[0].rows[i].id;
  if(a.size!=b.size)continue;
  uint8_t*bad=malloc(inputs[0].size);assert(bad);memcpy(bad,inputs[0].data,inputs[0].size);
  memcpy(bad+(size_t)(b.data-inputs[0].data),a.data,a.size);
  MarvelOriginalLocOwner mutant={0};assert(!marvel_original_loc_load(&mutant,0,(MarvelCookedBytes){bad,inputs[0].size},1));
  assert(!mutant.source_index&&!mutant.loaded);free(bad);rejected=true;break;
 }
 assert(rejected&&collision_pairs);
 printf("Exact original 13 x1815 source rows; %zu native indexed versus independent source ordered checks, same strict duplicate rejection; %zu index buckets\n",checks,o.source_index_capacity);
 free(scratch);marvel_original_loc_release(&o);assert(!o.source_index&&!o.source_index_capacity);
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)free((void*)inputs[i].data);
 return 0;
}
