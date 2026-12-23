/* Host integrity regression on actual private converted artifact inventory.
 * The command-line manifest is a test fixture, not a product launch token. */
#include "marvel_native_artifact_manifest.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void *readfile(const char *p,size_t*n){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));void*b=malloc((size_t)z);assert(b&&fread(b,1,(size_t)z,f)==(size_t)z&&!fclose(f));*n=(size_t)z;return b;
}
typedef struct {const void*p;size_t n;} Fixture;
static bool fixture(void*ctx,uint64_t tx,const void*p,size_t n){Fixture*f=ctx;return tx==1&&p==f->p&&n==f->n;}
int main(int argc,char**argv){
 if(argc!=3)return 2;
 size_t bytes=0;uint8_t*p=readfile(argv[1],&bytes);
 Fixture f={p,bytes};MarvelNativeArtifactManifest m={0};
 assert(marvel_native_artifact_admit(&m,p,bytes,1,fixture,&f));
 size_t at=12;unsigned count=0;
 for(uint32_t i=0;i<m.count;i++){
  unsigned kind=p[at];size_t n=p[at+2]|(p[at+3]<<8);char path[512],key[160];
  assert(n<sizeof key);memcpy(key,p+at+40,n);key[n]=0;at+=40+n;
  int length=snprintf(path,sizeof path,"%s/%s",argv[2],key);assert(length>0&&(size_t)length<sizeof path);
  size_t size=0;uint8_t*d=readfile(path,&size);assert(marvel_native_artifact_verify(&m,key,kind,d,size));
  d[size/2]^=1;assert(!marvel_native_artifact_verify(&m,key,kind,d,size));free(d);count++;
 }
 assert(at==bytes&&!marvel_native_artifact_has(&m,"anim/level/alias/Animations/fake.anm",0));
 printf("Actual native artifact manifest files %u, content mutation rejected for each.\n",count);free(p);return 0;
}
