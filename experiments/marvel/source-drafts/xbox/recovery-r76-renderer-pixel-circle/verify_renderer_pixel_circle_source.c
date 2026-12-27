#include "marvel_renderer_pixel_circle_source.h"
#include "marvel_source_object_cache.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(n+1);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes raw[2]={file(argv[1]),file(argv[2])};
 MarvelSourceObjectCache c={0};MarvelSourceObjectCacheItem*item[2]={0};unsigned genuine_source_projection[2]={1,25};
 assert(marvel_source_object_cache_construct(&c,11,2));
 for(unsigned i=0;i<2;i++){
  const MarvelRendererPixelSource*p=marvel_renderer_pixel_source(i);assert(p&&marvel_renderer_pixel_source_verify(i,raw[i]));
  assert(!marvel_renderer_pixel_source_verify(i^1,raw[i]));
  assert(!marvel_renderer_pixel_source_verify(i,(MarvelCookedBytes){raw[i].data,raw[i].size-1}));
  ((uint8_t*)raw[i].data)[raw[i].size]=0;assert(!marvel_renderer_pixel_source_verify(i,(MarvelCookedBytes){raw[i].data,raw[i].size+1}));
  ((uint8_t*)raw[i].data)[3]^=1;assert(!marvel_renderer_pixel_source_verify(i,raw[i]));((uint8_t*)raw[i].data)[3]^=1;
  /* Only a test-only distinct source cache projection; no native physical
     pixels/lease or fake previous source root. */
  assert(marvel_source_object_cache_begin(&c,p->key,p->basename,1+i*2,&item[i]));
  assert(item[i]->parent==(i?item[i-1]:NULL));
  assert(marvel_source_object_cache_publish(&c,item[i],&genuine_source_projection[i],21+i,2+i*2));
 }
 assert(!marvel_renderer_pixel_source(2)&&!marvel_renderer_pixel_source_verify(2,raw[0]));
 assert(c.loaded.count==2&&c.stack.count==2&&item[0]->children.count==1&&item[0]->children.rows[0]==item[1]&&item[0]->object!=item[1]->object);
 puts("HOST actual original #15562 pixel72->89 1x1 RGBA white, Circle138->2585 25x25 RGBA; exact SHA/clean EOF, nine wrong key/mutation/truncation/trailing negatives and test-only distinct typed cache parent chain PASS");
 for(unsigned i=0;i<2;i++){free(item[i]->children.rows);free(item[i]);free((void*)raw[i].data);}free(c.loaded.rows);free(c.stack.rows);
}
