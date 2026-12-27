/* Exact authorized source raw file/DEFLATE/XNB check plus isolated
 * actual typed source cache stack parent behavior. No actual global
 * ContentManager, MenuContext/Scene source root or native texture. */
#include "marvel_boot_global_texture2d.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
 assert(argc==2);
 FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
 uint8_t*b=malloc((size_t)n+1);assert(n==71&&b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 assert(exact_pixel((MarvelCookedBytes){b,(size_t)n}));
 uint8_t before=b[17];b[17]^=1;assert(!exact_pixel((MarvelCookedBytes){b,(size_t)n}));b[17]=before;
 b[n]=0;assert(!exact_pixel((MarvelCookedBytes){b,(size_t)n+1})&&!exact_pixel((MarvelCookedBytes){b,(size_t)n-1}));
 assert(same_key((MarvelCookedBytes){(const uint8_t*)"Global\\transparentpixel",23}));
 assert(!same_key((MarvelCookedBytes){(const uint8_t*)"global/transparentpixel",23}));
 /* Synthetic source owner fixture only: exact current native stack
    parent, no fabricated original process or Texture2D publication. */
 MarvelSourceObjectCache cache={0};MarvelSourceObjectCacheItem *prior=NULL,*next=NULL;
 int fixture_value=0;
 assert(marvel_source_object_cache_construct(&cache,1,2)&&marvel_source_object_cache_begin(&cache,"menu/project/popup","Popup",1,&prior)&&
 marvel_source_object_cache_publish(&cache,prior,&fixture_value,3,2)&&marvel_source_object_cache_begin(&cache,key,"transparentpixel",3,&next));
 assert(cache.stack.count==2&&cache.loaded.count==1&&next->parent==prior&&prior->children.rows[0]==next&&!next->object&&!next->object_identity);
 const MarvelSourceObjectCacheItem*hit=NULL;assert(marvel_source_object_cache_lookup(&cache,key,&hit)&&!hit);
 char wrapped[192];assert(marvel_source_object_cache_reloadable_key(key,wrapped)&&strcmp(wrapped,key)&&!strcmp(wrapped,"global/transparentpixelReloadable"));
 assert(marvel_source_object_cache_lookup(&cache,wrapped,&hit)&&!hit);
 free(prior->children.rows);free(cache.stack.rows);free(cache.loaded.rows);free(prior);free(next);free(b);
 printf("Actual known source raw71 / strict original DEFLATE89 / XNB Texture2D logical1x1 RGBA all zero verified, mutated/trailing/truncated reject; isolated typed global cache fixture actual prior parent and plain key separate from Reloadable suffix. No physical native Texture2D or source root.\n");
 return 0;
}
