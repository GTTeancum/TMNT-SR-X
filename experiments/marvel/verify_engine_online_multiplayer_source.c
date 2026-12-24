#include "cooked_boot_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 bool online=false;MarvelCookedBytes raw={0};assert(marvel_cooked_boot_engine_has_online_multiplayer((MarvelCookedBytes){b,(size_t)n},&online,&raw)&&raw.size==1&&raw.data>=b&&raw.data<b+n);
 printf("Actual strict original EngineSettings %ld bytes HasOnlineMultiplayer=%d source byte=%u offset=%zu\n",n,online,(unsigned)raw.data[0],(size_t)(raw.data-b));
 assert(!marvel_cooked_boot_engine_has_online_multiplayer((MarvelCookedBytes){b,(size_t)n-1},&online,&raw));free(b);}
