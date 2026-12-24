/* Host fixture over actual original-source MPRF output. No native game
 * ContextManager or real worker source authority claimed by this test. */
#include "marvel_product_source_reflection_cache.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool owns(void*u,MarvelCookedBytes b,uint64_t gen){MarvelCookedBytes*x=u;return gen==7&&b.data==x->data&&b.size==x->size;}
int main(int argc,char**argv){
 const uint8_t sha[32]={0x23,0xe9,0xdc,0xc8,0xbe,0x47,0x3d,0x75,0xd8,0x71,0x0f,0xbc,0x5f,0x4a,0xdd,0x1f,0xbf,0xe3,0x6b,0x87,0x47,0x24,0xcb,0x50,0x7b,0x6b,0x86,0x80,0x83,0x17,0x5b,0x00};
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n==7002);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 MarvelCookedBytes raw={b,(size_t)n};MarvelProductSourceReflectionCache r={0};
 assert(marvel_product_source_reflection_prepare(&r,raw,sha,7,8,&raw,owns));
 for(size_t i=0;i<168;++i){uint64_t id=0;
   assert(marvel_product_source_reflection_visit(&r,i,&id)&&
       marvel_product_source_reflection_owns(&r,i,false,id)&&!r.dictionary_count);}
 uint64_t done=0;assert(marvel_product_source_reflection_finish(&r,&done)&&done==8&&marvel_product_source_reflection_owns(&r,168,true,8));
 assert(!marvel_product_source_reflection_visit(&r,168,&done)&&r.failed);
 MarvelProductSourceReflectionCache z={0};raw.size--;uint8_t truncated[32];marvel_source_sha256(raw.data,raw.size,truncated);
 assert(!marvel_product_source_reflection_prepare(&z,raw,truncated,7,8,&raw,owns));
 free(b);puts("MPRF 52 Engine +116 Game source rows, release reflection dictionary unchanged; host source inventory PASS");return 0;
}
