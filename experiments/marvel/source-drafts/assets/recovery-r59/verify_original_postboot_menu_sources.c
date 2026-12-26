#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Actual original decoded menu source files (read from approved private
 * archive/disc inventory independently); no source registry or controller
 * simulated. Exact EOF and bounded typed read, reject incomplete payload. */
int main(int argc,char**argv){
 assert(argc==2);
 static const struct {const char*name;size_t nodes,fields;} cases[]={
  {"MissionSelect",92,920},{"MissionSelectItem",3,31},
  {"CharacterSelect",39,294},{"CharacterSelectPanel",18,150}
 };
 for(size_t i=0;i<sizeof cases/sizeof cases[0];i++){
  char path[1024],key[128];assert(snprintf(path,sizeof path,"%s/%s.decoded",argv[1],cases[i].name)>0);
  assert(snprintf(key,sizeof key,"Menu\\Project\\%s",cases[i].name)>0);
  FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
  uint8_t*b=malloc((size_t)n+1);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);b[n]=0;
  MarvelCookedBytes k={(const uint8_t*)key,strlen(key)};
  MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(2048,sizeof *m.fields),.capacity=128,.field_capacity=2048};
  assert(m.nodes&&m.fields);
  assert(marvel_cooked_frontend_menu_read(k,(MarvelCookedBytes){b,(size_t)n},&m));
  assert(m.source.data==b&&m.source.size==(size_t)n&&m.key.data==k.data&&m.key.size==k.size);
  if(cases[i].nodes)assert(m.count==cases[i].nodes&&m.field_count==cases[i].fields);
  printf("%s exact EOF %ld bytes %zu controls %zu fields\n",cases[i].name,n,m.count,m.field_count);
  assert(!marvel_cooked_frontend_menu_read(k,(MarvelCookedBytes){b,(size_t)n-1},&m));
  assert(!marvel_cooked_frontend_menu_read(k,(MarvelCookedBytes){b,(size_t)n+1},&m));
  free(m.nodes);free(m.fields);free(b);
 }
 puts("Actual original four typed menus EOF + short/extra-byte rejection PASS; no ContextManager/guest claim.");
}
