#include "cooked_boot_settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 MarvelCookedEngineUIColor colors[1024];MarvelCookedEngineUISettings s={0};MarvelCookedBootEngineSettings e={0};
 assert(marvel_cooked_boot_engine_settings((MarvelCookedBytes){b,(size_t)n},&e)&&
 marvel_cooked_boot_engine_ui_settings((MarvelCookedBytes){b,(size_t)n},colors,1024,&s));
 assert(e.logical_resolution[0]==s.resolution[0]&&e.logical_resolution[1]==s.resolution[1]);
 printf("Actual original engine UI resolution %.0fx%.0f text offset %.2f,%.2f button offset %.2f,%.2f vertical=%d ignore=%d case=%d colors=%zu\n",s.resolution[0],s.resolution[1],s.button_text_offset[0],s.button_text_offset[1],s.button_offset[0],s.button_offset[1],s.vertical_center,s.ignore_button_size,s.button_text_case,s.color_count);
 for(size_t i=0;i<s.color_count;i++){uint32_t rgba;assert(marvel_cooked_boot_engine_ui_color(&s,colors[i].name,&rgba));printf("%.*s %08x\n",(int)colors[i].name.size,colors[i].name.data,rgba);}
 float volume=-1;MarvelCookedBytes raw={0};assert(marvel_cooked_boot_engine_video_volume_factor((MarvelCookedBytes){b,(size_t)n},&volume,&raw)&&volume==.45f&&raw.data==b+n-4&&raw.size==4);
 printf("Actual original VideoVolumeFactor %.8f, exact final source extent %zu\n",volume,raw.size);
 assert(!marvel_cooked_boot_engine_video_volume_factor((MarvelCookedBytes){b,(size_t)n-1},&volume,&raw)&&volume==.45f&&raw.data==b+n-4);
 assert(!marvel_cooked_boot_engine_ui_settings((MarvelCookedBytes){b,(size_t)n-1},colors,1024,&s));free(b);return 0;
}
