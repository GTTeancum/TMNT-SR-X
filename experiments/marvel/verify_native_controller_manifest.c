#include "marvel_native_controller_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelNativeControllerOwner owner={0};size_t v=0,u=0;
 assert(marvel_native_controller_prepare(&owner,(MarvelCookedBytes){b,(size_t)n},1));
 assert(owner.count==285&&marvel_native_controller_manifest_closure(&owner,&v,&u));
 assert(v==480&&u==260);
 const char*normal=marvel_controller_source_key(8,0,false),*flash=marvel_controller_source_key(8,0,true);
 assert(!strcmp(normal,"Global\\Controller\\Windows\\ButtonLT"));
 assert(!strcmp(flash,"Global\\Controller\\Windows\\ButtonLT_Selected"));
 assert(!*marvel_controller_source_key(12,0,false));
 assert(marvel_native_controller_find(&owner,normal)&&marvel_native_controller_find(&owner,flash));
 assert(!owner.initialized&&!owner.live_count);
 printf("Actual all 285 source/native controller manifest rows and original 480 ordered source loads / 260 distinct exact paths; no native Init or actual action state\n");
 assert(marvel_native_controller_release_unloaded(&owner));free(b);return 0;
}
