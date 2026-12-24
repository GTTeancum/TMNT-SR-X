#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){
 uint8_t bytes[4096],whole[32],chunked[32];
 for(size_t i=0;i<sizeof bytes;++i)bytes[i]=(uint8_t)(i*67u+11u);
 for(size_t n=0;n<=sizeof bytes;++n){
  MarvelSourceSHA256 s={0};marvel_source_sha256(bytes,n,whole);assert(marvel_source_sha256_begin(&s));
  for(size_t off=0;off<n;){size_t m=(off%127)+1;if(m>n-off)m=n-off;assert(marvel_source_sha256_append(&s,bytes+off,m));off+=m;}
  assert(marvel_source_sha256_end(&s,chunked)&&!memcmp(whole,chunked,32));assert(!marvel_source_sha256_end(&s,chunked));
 }
 if(argc==2){
  FILE*f=fopen(argv[1],"rb");assert(f);
  MarvelSourceSHA256 s={0};assert(marvel_source_sha256_begin(&s));
  size_t n;while((n=fread(bytes,1,sizeof bytes,f))!=0)assert(marvel_source_sha256_append(&s,bytes,n));
  assert(feof(f)&&!ferror(f)&&!fclose(f)&&marvel_source_sha256_end(&s,chunked));
  for(unsigned i=0;i<32;++i){printf("%02x",chunked[i]);}printf(" %llu bytes\n",(unsigned long long)s.bytes);
 }
 return 0;
}
