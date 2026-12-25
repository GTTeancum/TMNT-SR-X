/* Host actual original raw source decoder/cache lookup regression.
 * Host-only read path maps authorized native disc root to supplied private
 * original tree. Uses actual source reader, owned-file EOF and SDL mutex.
 * Runtime source owner callbacks are test-only; never product readiness. */
#include "marvel_stage01_product_global_data.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static const char*root;static size_t opened;static bool epoch=true,allow=true;
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
FILE *tmnx_fopen(const char*p,const char*m){
 const char prefix[]="D:/Marvel/";char path[1024];
 if(strncmp(p,prefix,sizeof prefix-1)||strcmp(m,"rb"))return NULL;
 int n=snprintf(path,sizeof path,"%s/%s",root,p+sizeof prefix-1);if(n<0||(size_t)n>=sizeof path)return NULL;
 FILE*f=fopen(path,m);if(f)opened++;return f;
}
static bool owns_epoch(void*u,uint64_t g){(void)u;return epoch&&g==19;}
static bool owns_load(void*u,uint64_t g,MarvelCookedBytes k){(void)u;return allow&&owns_epoch(NULL,g)&&k.data&&k.size;}
static bool retire(void*u,const MarvelStage01ProductGlobalContent*c){(void)u;return c&&c->prepared&&c->generation==19;}
int main(int argc,char**argv){
 assert(argc>=22&&argc<=162);root=argv[1];MarvelStage01ProductGlobalContent*c=calloc(1,sizeof *c);assert(c);
 MarvelStage01ProductGlobalContentOps ops={NULL,owns_epoch,owns_load};assert(marvel_stage01_product_global_content_prepare(c,&ops,19));
 MarvelCookedBytes spans[160]={0};size_t n=(size_t)argc-2;
 for(size_t i=0;i<n;i++){
   const char*k=argv[i+2];assert(marvel_stage01_product_global_content_read(c,key(k),4*1024*1024,&spans[i]));
   assert(c->count==i+1&&spans[i].data&&spans[i].size&&marvel_stage01_product_global_content_owns(c,key(k),spans[i],19));
   uint8_t h[32];marvel_source_sha256(spans[i].data,spans[i].size,h);assert(!strcmp(c->files[i].key,k)&&!memcmp(h,c->files[i].sha256,32));
   char alias[192];assert(strlen(k)<sizeof alias);strcpy(alias,k);for(char*p=alias;*p;p++)if(*p=='/')*p='\\';
   MarvelCookedBytes again={0};assert(marvel_stage01_product_global_content_read(c,key(alias),4*1024*1024,&again));
   assert(again.data==spans[i].data&&again.size==spans[i].size&&c->count==i+1&&opened==i+1);
   assert(marvel_stage01_product_global_content_owns(c,key(alias),again,19));
   assert(!marvel_stage01_product_global_content_owns(c,key(k),again,20));
   assert(!marvel_stage01_product_global_content_owns(c,key(k),(MarvelCookedBytes){again.data,again.size+1},19));
   if(i)assert(!marvel_stage01_product_global_content_owns(c,key(k),spans[0],19));
   if(again.size>1)assert(!marvel_stage01_product_global_content_read(c,key(k),again.size-1,&again));
 }
 MarvelCookedBytes bad={0};size_t before=opened;assert(!marvel_stage01_product_global_content_read(c,key("Global/../EngineSettings"),65536,&bad));
 assert(!marvel_stage01_product_global_content_read(c,key("/Global/EngineSettings"),65536,&bad));
 assert(!marvel_stage01_product_global_content_read(c,key("Global//EngineSettings"),65536,&bad));
 assert(!marvel_stage01_product_global_content_read(c,key("Global/:EngineSettings"),65536,&bad));assert(opened==before&&c->count==n);
 allow=false;assert(!marvel_stage01_product_global_content_read(c,key(argv[2]),4*1024*1024,&bad));allow=true;
 epoch=false;assert(!marvel_stage01_product_global_content_owns(c,key(argv[2]),spans[0],19));epoch=true;
#ifdef INDEXED_OWNER
 size_t slot=512;for(size_t j=0;j<512;j++)if(c->key_index[j]==1)slot=j;assert(slot<512);c->key_index[slot]=UINT16_MAX;
 assert(!marvel_stage01_product_global_content_owns(c,key(argv[2]),spans[0],19));
 assert(!marvel_stage01_product_global_content_read(c,key(argv[2]),4*1024*1024,&bad));assert(opened==before&&c->count==n);c->key_index[slot]=1;
 assert(marvel_stage01_product_global_content_owns(c,key(argv[2]),spans[0],19));
#endif
 clock_t t=clock();size_t proved=0;for(size_t r=0;r<1000;r++)for(size_t i=0;i<n;i++){
  assert(marvel_stage01_product_global_content_owns(c,key(argv[i+2]),spans[i],19));proved++;
 }
 printf("Actual original typed source cache rows=%zu readback=%zu bytes=%zu repeated owns=%zu CPU=%.6fs\n",c->count,opened,c->source_bytes,proved,(double)(clock()-t)/CLOCKS_PER_SEC);
 assert(marvel_stage01_product_global_content_retire(c,NULL,retire));assert(!c->prepared&&!c->count);free(c);
}
