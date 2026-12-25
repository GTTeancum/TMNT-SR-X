/* Host actual authenticated raw original source readback, no GPU
 * residency, controller attached status, input or menu lifecycle. */
#include "marvel_frontend_raw_content_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
FILE *tmnx_fopen(const char*p,const char*m){return fopen(p,m);}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
static bool visit(void*u,const char*k,bool normal){
 (void)normal;MarvelFrontendRawContentOwner*o=u;MarvelCookedBytes a,b;uint64_t g,h;
 return marvel_frontend_raw_content_read(o,k,&a,&g)&&marvel_frontend_raw_content_owns(o,k,a,g)&&
    !marvel_frontend_raw_content_owns(o,k,a,g+1)&&marvel_frontend_raw_content_read(o,k,&b,&h)&&
    a.data==b.data&&a.size==b.size&&g==h;
}
int main(int argc,char**argv){
 assert(argc==4);MarvelCookedBytes mc=file(argv[2]),mm=file(argv[3]);
 MarvelNativeControllerOwner controller={0};MarvelNativeMenuTextureOwner menu={0};MarvelFrontendRawContentOwner owner={0};
 assert(marvel_native_controller_prepare(&controller,mc,1)&&marvel_native_menu_texture_prepare(&menu,mm,1));
 size_t visits,unique;assert(marvel_native_controller_manifest_closure(&controller,&visits,&unique));
 assert(marvel_frontend_raw_content_prepare(&owner,&controller,&menu,argv[1],1));
 assert(marvel_controller_source_init_visit(visit,&owner));
 assert(owner.loaded==unique&&owner.visits==2*visits);
 for(size_t i=0;i<4;i++)assert(visit(&owner,menu.entries[i].source_key,true));
 assert(owner.loaded==unique+4&&owner.visits==2*(visits+4));
 MarvelCookedBytes a={0};uint64_t g=0;
 assert(!marvel_frontend_raw_content_read(&owner,"Global\\Controller\\Windows\\NotARealSource",&a,&g));
 /* All actual unique loaded raw source rows remain independent, not
  * just the known controller slots. Exact mismatch variants fail. */
 size_t loaded=0;const MarvelFrontendRawContentRow*first=NULL;
 for(size_t i=0;i<owner.count;i++){
   const MarvelFrontendRawContentRow*r=owner.rows+i;
   if(!r->loaded){assert(!marvel_frontend_raw_content_owns(&owner,r->key,r->bytes,1));continue;}
   assert(r->bytes.data&&r->bytes.size);if(!first)first=r;
   char *copy=malloc(strlen(r->key)+1);assert(copy);strcpy(copy,r->key);
   assert(marvel_frontend_raw_content_owns(&owner,copy,r->bytes,1));
   assert(!marvel_frontend_raw_content_owns(&owner,copy,(MarvelCookedBytes){r->bytes.data,r->bytes.size+1},1));
   assert(!marvel_frontend_raw_content_owns(&owner,copy,r->bytes,2));
   if(r!=first)assert(!marvel_frontend_raw_content_owns(&owner,copy,first->bytes,1));
   free(copy);loaded++;
 }
 assert(loaded==unique+4&&loaded==264);
 assert(!marvel_frontend_raw_content_owns(&owner,"Global/Controller/Windows/ButtonA",first->bytes,1));
 assert(!marvel_frontend_raw_content_owns(&owner,"Global\\Controller\\..\\ButtonA",first->bytes,1));
#ifdef INDEXED_OWNER
 assert(owner.key_index&&owner.key_index_capacity==1024);
 /* A deliberately invalid private test slot must never substitute a
  * different existing source row or assert an unobserved ownership. */
 size_t slot=SIZE_MAX;for(size_t i=0;i<owner.key_index_capacity;i++)if(owner.key_index[i]==(uint16_t)(first-owner.rows+1))slot=i;
 assert(slot!=SIZE_MAX);uint16_t old=owner.key_index[slot];owner.key_index[slot]=UINT16_MAX;
 assert(!marvel_frontend_raw_content_owns(&owner,first->key,first->bytes,1));owner.key_index[slot]=old;
 assert(marvel_frontend_raw_content_owns(&owner,first->key,first->bytes,1));
#endif
 clock_t begin=clock();size_t proved=0;
 for(size_t i=0;i<1000;i++)for(size_t j=0;j<owner.count;j++)if(owner.rows[j].loaded){
   assert(marvel_frontend_raw_content_owns(&owner,owner.rows[j].key,owner.rows[j].bytes,1));proved++;
 }
 assert(proved==loaded*1000);printf("Repeated exact actual retained raw source key/pointer/extent/generation proofs %zu CPU %.6f seconds\n",proved,(double)(clock()-begin)/CLOCKS_PER_SEC);
 printf("Original raw source stable visits=%zu, native controller source unique=%zu +4 actual Menu raw keys, source bytes=%zu; no GPU/live native Init\n",owner.visits,unique,owner.source_bytes);
 assert(marvel_native_controller_release_unloaded(&controller)&&marvel_native_menu_texture_release_unloaded(&menu));
 assert(!marvel_frontend_raw_content_read(&owner,"Global\\Controller\\Windows\\ButtonA",&a,&g));
 assert(marvel_frontend_raw_content_release(&owner));
 free((void*)mc.data);free((void*)mm.data);return 0;
}
