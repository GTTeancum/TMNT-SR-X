/* Actual source-only host qualification. Native GPU owner remains uninitialized. */
#include "marvel_native_paged_font.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==6);MarvelCookedBytes b[5];
 for(int i=0;i<5;i++)b[i]=file(argv[i+1]);
 MarvelNativePagedFont o={0};
 assert(marvel_native_paged_font_prepare(&o,b[0],b[1],b[2],1,8u<<20));
 assert(o.font_list.count==8&&o.source.glyph_count==32784&&o.page_count==2&&o.tile_count==72);
 assert(!marvel_native_paged_font_source_closure(&o));
 assert(!marvel_native_paged_font_register_page(&o,0,b[4]));
 assert(marvel_native_paged_font_register_page(&o,0,b[3]));
 assert(marvel_native_paged_font_register_page(&o,1,b[4]));
 assert(marvel_native_paged_font_source_closure(&o)&&!marvel_native_paged_font_live(&o));
 assert(o.source_pages[0].width==4096&&o.source_pages[0].height==4096);
 assert(o.source_pages[1].width==4096&&o.source_pages[1].height==299);
 printf("Actual original default FontList+font+2 source page hashes and 72 native slice receipt rows exact; 32784 glyphs, source geometry complete; NO native Init/residency/draw\n");
 assert(marvel_native_paged_font_release_unloaded(&o));for(int i=0;i<5;i++)free((void*)b[i].data);return 0;
}
