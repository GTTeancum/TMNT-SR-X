#include "marvel_prologue_raw_texture_file.h"
#include <assert.h>
#include <stdio.h>
static const char *actual_files[2];
static unsigned mutation;
static unsigned opened;
/* Host-only exact physical source path shim. No ContentManager, native
   resource, logical source cache or product provider is constructed. */
FILE *tmnx_fopen(const char*path,const char*mode){
 if(strcmp(mode,"rb"))return NULL;
 for(unsigned row=0;row<2;row++)if(!strcmp(path,marvel_prologue_raw_specs[row].path)){
  opened++;FILE*f=fopen(actual_files[row],"rb");if(!f||!mutation)return f;
  size_t n=marvel_prologue_raw_specs[row].extent;uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==n&&!ferror(f)&&fclose(f)==0);
  FILE*t=tmpfile();assert(t);
  if(mutation==2)b[n/2]^=1;
  assert(fwrite(b,1,mutation==1?n-1:n,t)==(mutation==1?n-1:n));
  if(mutation==3)assert(fputc(0,t)!=EOF);
  free(b);rewind(t);return t;
 }
 return NULL;
}
int main(int argc,char**argv){
 assert(argc==3);actual_files[0]=argv[1];actual_files[1]=argv[2];
 for(unsigned row=0;row<2;row++){
  const char*k=marvel_prologue_raw_specs[row].key;
  MarvelCookedBytes key={(const uint8_t*)k,strlen(k)},out={0};
  mutation=0;assert(marvel_prologue_raw_file_read(row,key,&out)&&out.size==marvel_prologue_raw_specs[row].extent);
  free((void*)out.data);out=(MarvelCookedBytes){0};
  for(mutation=1;mutation<=3;mutation++)assert(!marvel_prologue_raw_file_read(row,key,&out)&&!out.data&&!out.size);
  mutation=0;unsigned old=opened;
  assert(!marvel_prologue_raw_file_read(1-row,key,&out)&&!out.data&&opened==old);
  assert(!marvel_prologue_raw_file_read(2,key,&out)&&!out.data&&opened==old);
 }
 assert(opened==8);
 puts("PASS named raw actual original two files, exact extent/hash/EOF, truncated/mutated/trailing and wrong path denied; no native source activation");
}
