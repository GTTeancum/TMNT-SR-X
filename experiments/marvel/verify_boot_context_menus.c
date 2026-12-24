#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes load(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){
 assert(argc==3);const char*key[]={"Menu\\Project\\SavingHUD","Menu\\Project\\DLC"},*name[]={"SaveIcon","MissingDLCPopupGroup"};
 for(size_t i=0;i<2;i++){MarvelCookedBytes b=load(argv[i+1]),k={(const uint8_t*)key[i],strlen(key[i])};
 MarvelFrontendNode nodes[3];MarvelFrontendField fields[80];MarvelFrontendMenu m={.nodes=nodes,.fields=fields,.capacity=3,.field_capacity=80};
 assert(marvel_cooked_frontend_menu_read(k,b,&m)&&m.count==1&&m.roots==1);
 assert(marvel_cooked_string_equals(m.nodes[0].base.name,name[i]));
 printf("actual boot menu %s exact typed EOF %zu bytes, %zu fields\n",key[i],b.size,m.field_count);
 for(size_t j=0;j<b.size;j++){MarvelCookedBytes cut={b.data,j};assert(!marvel_cooked_frontend_menu_read(k,cut,&m));}
 free((void*)b.data);}
 return 0;
}
