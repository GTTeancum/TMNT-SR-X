/* Actual source file-backed host test. Temporary decoded/raw bytes freed
 * per original font/page; native GPU Init/draw intentionally not claimed. */
#include "marvel_native_font_manager.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Files {const char*decoded,*content;} Files;
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static MarvelCookedBytes join(const char*r,const char*k,const char*ext){
 char p[1024];int n=snprintf(p,sizeof p,"%s/%s%s",r,k,ext);assert(n>0&&(size_t)n<sizeof p);return file(p);
}
static bool owns(void*u,const char*k,const uint8_t sha[32],bool decoded,uint64_t gen){
 Files*f=u;if(gen!=1||!k)return false;
 const char*base=k;
 for(const char*p=k;*p;p++)if(*p=='\\'||*p=='/')base=p+1;
 char normalized[256];size_t len=strlen(k);if(len>=sizeof normalized)return false;
 memcpy(normalized,k,len+1);for(char*p=normalized;*p;p++)if(*p=='\\')*p='/';
 MarvelCookedBytes b=decoded?join(f->decoded,!strcmp(k,"Global\\Fonts")?"FontList":base,".decoded"):join(f->content,normalized,".zxnb");
 uint8_t actual[32];marvel_source_sha256(b.data,b.size,actual);free((void*)b.data);return !memcmp(actual,sha,32);
}
int main(int argc,char**argv){
 assert(argc==4);
 const char*mn[]={"grab-default-font","font-hudnumbers","font-averagejoe","font-groundhog","font-pommetilt","font-pommetiltthin","font-rivet","font-virtue"};
 const char*fn[]={"NutshellNewsSettings","HUDNumbersSettings","AverageJoeSettings","GroundhogSettings","PommeTiltSettings","PommeTiltThinSettings","RivetSettings","VirtueSettings"};
 Files disk={argv[1],argv[3]};MarvelNativeFontSourceAuthority authority={&disk,owns};
 MarvelCookedBytes list=join(argv[1],"FontList",".decoded");
 MarvelNativeFontManager m={0};assert(marvel_native_font_manager_prepare(&m,list,1,8u<<20));size_t glyphs=0,compact_bytes=0;
 for(size_t i=0;i<8;i++){
  MarvelCookedBytes font=join(argv[1],fn[i],".decoded"),manifest=join(argv[2],mn[i],"-private.mfnb");
  assert(marvel_native_font_manager_prepare_next(&m,manifest,font,1u<<20));
  MarvelNativePagedFont*f=m.fonts+i;
  assert(marvel_native_paged_font_enable_streamed(f,&authority));free((void*)font.data);free((void*)manifest.data);
  for(size_t j=0;j<f->page_count;j++){
   MarvelCookedBytes page=join(argv[3],f->pages[j].source_key,".zxnb");
   assert(marvel_native_paged_font_register_page_streamed(f,j,page));free((void*)page.data);
  }
  size_t bytes=f->source.glyph_count*sizeof(MarvelOriginalFontGlyph);
  uint8_t before[32],after[32];marvel_source_sha256((const uint8_t*)f->glyphs,bytes,before);
  assert(marvel_native_paged_font_compact_source(f)&&!f->glyphs&&!f->font_source.data);
  MarvelOriginalFontGlyph*reconstructed=malloc(bytes);assert(reconstructed);
  for(size_t j=0;j<f->source.glyph_count;j++)assert(marvel_native_paged_font_source_glyph_at(f,j,reconstructed+j));
  marvel_source_sha256((const uint8_t*)reconstructed,bytes,after);free(reconstructed);assert(!memcmp(before,after,32));
  glyphs+=f->source.glyph_count;compact_bytes+=f->source.glyph_count*sizeof(MarvelCompactFontGlyph);
 }
 assert(glyphs==229778&&compact_bytes==229778u*36u&&marvel_native_font_manager_source_closure(&m));
 for(size_t i=0;i<8;i++)for(size_t j=0;j<m.fonts[i].page_count;j++)assert(!m.fonts[i].pages[j].source_raw.data);
 printf("Actual 8 fonts, %zu complete exact reconstructed glyph records; %zu compact bytes, no retained duplicate decoded fonts/raw page buffers; source file hashes verified, no GPU Init/draw\n",glyphs,compact_bytes);
 assert(marvel_native_font_manager_release_unloaded(&m));free((void*)list.data);return 0;
}
