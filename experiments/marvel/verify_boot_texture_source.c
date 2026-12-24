/* Actual private source/native file and structural manifest readback.
 * No native GPU allocation, original context or Renderer.Init asserted. */
#include "marvel_native_boot_texture_owner.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};
}
static void digest(MarvelCookedBytes b,const uint8_t want[32]){
 uint8_t h[32];marvel_source_sha256(b.data,b.size,h);assert(!memcmp(h,want,32));
}
int main(int argc,char**argv){
 assert(argc==4);MarvelCookedBytes m=file(argv[1]);uint8_t want[32],actual[32];
 marvel_source_sha256(m.data,m.size,actual);
 const char*hex="82539a693ba01d3bbd55103fe5067fa79d1a51cf4b70db28da9130024dc59167";
 for(unsigned i=0;i<32;i++){unsigned q;assert(sscanf(hex+2*i,"%2x",&q)==1);want[i]=(uint8_t)q;}
 size_t count=4;
 if(memcmp(actual,want,32)){hex="b152d947070b0480d107150996c7b0d1f30db658ef5c1c7192b04b84abae48fc";count=5;for(unsigned i=0;i<32;i++){unsigned q;assert(sscanf(hex+2*i,"%2x",&q)==1);want[i]=(uint8_t)q;}}
 assert(!memcmp(actual,want,32));
 MarvelNativeBootTextureOwner o={0};assert(!marvel_native_boot_texture_prepare(&o,(MarvelCookedBytes){m.data,m.size-1},want));
 assert(marvel_native_boot_texture_prepare(&o,m,want)&&o.count==count);
 const unsigned w[]={1,25,6,6,1},h[]={1,25,9,9,1};size_t phys=0;
 for(unsigned i=0;i<count;i++){
  const MarvelNativeBootTexture*t=&o.entries[i];assert(t->width==w[i]&&t->height==h[i]);assert(!t->live&&!t->texture.data);
  char path[1024];int n=snprintf(path,sizeof path,"%s/%s.zxnb",argv[2],marvel_native_boot_texture_source_key(i));
  assert(n>0&&(size_t)n<sizeof path);for(char*p=path+strlen(argv[2]);*p;p++)if(*p=='\\')*p='/';
  MarvelCookedBytes raw=file(path);digest(raw,t->source_sha);free((void*)raw.data);
  n=snprintf(path,sizeof path,"%s/%s",argv[3],marvel_native_boot_texture_native_key(i));assert(n>0&&(size_t)n<sizeof path);
  MarvelCookedBytes native=file(path);assert(native.size==t->file_bytes);digest(native,t->native_sha);free((void*)native.data);phys+=t->decoded_bytes;
 }
 assert(phys==(count==5?5632:5376)&&marvel_native_boot_texture_release_unloaded(&o));free((void*)m.data);
 printf("Actual original and native static texture metadata PASS: %zu source keys, exact geometry and hashes, %zu logical native texture bytes, no GPU/Renderer.Init claim\n",count,phys);return 0;
}
