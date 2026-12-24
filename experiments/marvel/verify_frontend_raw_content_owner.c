/* Host actual authenticated raw original source readback, no GPU
 * residency, controller attached status, input or menu lifecycle. */
#include "marvel_frontend_raw_content_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
 printf("Original raw source stable visits=%zu, native controller source unique=%zu +4 actual Menu raw keys, source bytes=%zu; no GPU/live native Init\n",owner.visits,unique,owner.source_bytes);
 assert(marvel_native_controller_release_unloaded(&controller)&&marvel_native_menu_texture_release_unloaded(&menu));
 assert(!marvel_frontend_raw_content_read(&owner,"Global\\Controller\\Windows\\ButtonA",&a,&g));
 assert(marvel_frontend_raw_content_release(&owner));
 free((void*)mc.data);free((void*)mm.data);return 0;
}
