#include "marvel_native_menu_texture_owner.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(n==638&&b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 MarvelNativeMenuTextureOwner o={0};assert(marvel_native_menu_texture_prepare(&o,(MarvelCookedBytes){b,(size_t)n},1)&&o.prepared&&!o.loaded_count);
 const char*k[]={"Menu\\Window\\DarkNinePatch","Menu\\Cursor\\CursorNineSlice","Menu\\Icons\\Locked","Menu\\Window\\CountdownNinePatch"};const size_t w[]={24,56,9,24},h[]={24,26,11,24};
 for(size_t i=0;i<4;i++){const MarvelNativeControllerTexture*t=marvel_native_menu_texture_find(&o,(MarvelCookedBytes){(const uint8_t*)k[i],strlen(k[i])});assert(t==o.entries+i&&t->width==w[i]&&t->height==h[i]&&!t->live&&!t->lease&&!t->resource);}
 assert(marvel_native_menu_texture_release_unloaded(&o));
 for(size_t len=0;len<(size_t)n;len++){MarvelNativeMenuTextureOwner q={0};assert(!marvel_native_menu_texture_prepare(&q,(MarvelCookedBytes){b,len},1));assert(marvel_native_menu_texture_release_unloaded(&q));}
 free(b);puts("Exact existing MMTX4 native owner metadata parser all4 logical dimensions / all638 truncations refuse, no runtime import/lease.");
}
