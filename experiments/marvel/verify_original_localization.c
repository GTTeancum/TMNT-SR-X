#include "marvel_original_localization.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==2);MarvelOriginalLocOwner o={0};MarvelCookedBytes inputs[MARVEL_ORIGINAL_LANGUAGE_COUNT];
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  char path[512];int n=snprintf(path,sizeof path,"%s/%s.decoded",argv[1],marvel_original_loc_languages[i].id);
  assert(n>0&&(size_t)n<sizeof path);inputs[i]=file(path);
  assert(marvel_original_loc_load(&o,i,inputs[i],1));
 }
 assert(marvel_original_loc_source_closure(&o)&&!o.initialized&&o.languages[0].count==1815);
 const char*ids[]={"mnuTitleLegal","mnuPressAnyButton","mnuStory","mnuExtras","mnuReady","mnuCustomModifiers"};
 for(size_t j=0;j<sizeof ids/sizeof *ids;j++)assert(marvel_original_loc_index(&o,(MarvelCookedBytes){(const uint8_t*)ids[j],strlen(ids[j])})>=0);
 assert(marvel_original_loc_os_index(B("sp-lat"))==6&&marvel_original_loc_os_index(B("en-US"))==0);
 assert(marvel_original_loc_named_index(B("Japanese"))==2&&marvel_original_loc_named_index(B("NotARealLanguage"))<0);
 printf("Actual 13 original language tables ×1815 exact global ID order, all typed EOF, frontend source IDs present; no live language selection or message dispatch\n");
 marvel_original_loc_release(&o);for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)free((void*)inputs[i].data);return 0;
}
