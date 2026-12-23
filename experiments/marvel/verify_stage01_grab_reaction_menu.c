/* Actual original full source menu read, not a fake loaded native menu. */
#include "marvel_stage01_grab_reaction_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
int main(int argc,char **argv){
 if(argc!=2)return 2;
 FILE*f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);if(n<=0)return 1;
 uint8_t*b=malloc((size_t)n+1);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelCookedBytes k=key("Menu\\Project\\GrabReaction");MarvelStage01GrabReactionMenu menu={0};
 assert(marvel_stage01_grab_menu_read(k,(MarvelCookedBytes){b,(size_t)n},&menu));
 printf("Actual typed GrabReaction GameMenu full EOF %ld bytes, one group %.*s, exact child %.*s\n",
   n,(int)menu.group.name.size,(const char*)menu.group.name.data,(int)menu.button.name.size,(const char*)menu.button.name.data);
 printf("Actual child pose %.5g,%.5g,%.5g, scale %.5g, alignment %d, authored override %.*s\n",
   menu.button.x,menu.button.y,menu.button.z,menu.scale,menu.alignment,(int)menu.override_string.size,(const char*)menu.override_string.data);
 printf("Source font ID bytes %zu loc bytes %zu (not substitute/default owner proof)\n",menu.font_id.size,menu.localization_id.size);
 MarvelStage01GrabMenuLease l={0};assert(!marvel_stage01_grab_menu_bind(&menu,NULL,&l));
 MarvelStage01GrabReactionMenu before=menu;b[n]=0;
 assert(!marvel_stage01_grab_menu_read(k,(MarvelCookedBytes){b,(size_t)n+1},&before));
 assert(before.exact_payload.data==b&&before.exact_payload.size==(size_t)n);
 assert(!marvel_stage01_grab_menu_read(k,(MarvelCookedBytes){b,(size_t)n-1},&before));
 assert(!marvel_stage01_grab_menu_read(key("Menu\\Project\\NotOriginal"),(MarvelCookedBytes){b,(size_t)n},&before));
 puts("Wrong source key, truncation, trailing data and absent native owner rejected");
 free(b);return 0;
}
