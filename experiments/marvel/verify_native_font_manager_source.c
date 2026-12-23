#include "marvel_native_font_manager.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static MarvelCookedBytes join_file(const char*root,const char*name,const char*ext){
 char p[1024];int n=snprintf(p,sizeof p,"%s/%s%s",root,name,ext);assert(n>0&&(size_t)n<sizeof p);return file(p);
}
int main(int argc,char**argv){
 assert(argc==4);
 const char*manifest_names[]={"grab-default-font","font-hudnumbers","font-averagejoe","font-groundhog","font-pommetilt","font-pommetiltthin","font-rivet","font-virtue"};
 const char*font_names[]={"NutshellNewsSettings","HUDNumbersSettings","AverageJoeSettings","GroundhogSettings","PommeTiltSettings","PommeTiltThinSettings","RivetSettings","VirtueSettings"};
 MarvelCookedBytes list=join_file(argv[1],"FontList",".decoded"),fonts[8],manifests[8],pages[64];size_t n=0,glyphs=0,tiles=0;
 MarvelNativeFontManager m={0};assert(marvel_native_font_manager_prepare(&m,list,1,16u<<20));
 for(size_t i=0;i<8;i++){
  fonts[i]=join_file(argv[1],font_names[i],".decoded");manifests[i]=join_file(argv[2],manifest_names[i],"-private.mfnb");
  assert(marvel_native_font_manager_prepare_next(&m,manifests[i],fonts[i],2u<<20));
  MarvelNativePagedFont*f=m.fonts+i;assert(f->font_index==i);
  for(size_t j=0;j<f->page_count;j++){
   assert(n<64);pages[n]=join_file(argv[3],f->pages[j].source_key,".zxnb");
   assert(marvel_native_paged_font_register_page(f,j,pages[n++])); 
  }
  glyphs+=f->source.glyph_count;tiles+=f->tile_count;
 }
 assert(marvel_native_font_manager_source_closure(&m)&&!marvel_native_font_manager_live(&m));
 assert(glyphs==229778&&n==14&&tiles==585);
 assert(marvel_native_font_manager_index(&m,B(""))==0&&marvel_native_font_manager_index(&m,B("AverageJoe"))==2&&
     marvel_native_font_manager_index(&m,B("Groundhog"))==3&&marvel_native_font_manager_index(&m,B("PommeTilt"))==4&&
     marvel_native_font_manager_index(&m,B("PommeTiltThin"))==5&&marvel_native_font_manager_index(&m,B("NotAnActualFont"))==0);
 printf("Actual all 8 source font entries exact row order, %zu glyphs, %zu original source page hashes, %zu exact native slice rows; no native Init/residency/draw\n",glyphs,n,tiles);
 assert(marvel_native_font_manager_release_unloaded(&m));
 for(size_t i=0;i<8;i++){free((void*)fonts[i].data);free((void*)manifests[i].data);}
 for(size_t i=0;i<n;i++)free((void*)pages[i].data);
 free((void*)list.data);return 0;
}
