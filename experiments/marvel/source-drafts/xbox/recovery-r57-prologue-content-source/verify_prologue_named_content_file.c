/* Host fixture only: physical source file backend mapped to authorized
 * original Content directory, same actual typed raw-DEFLATE reader. */
#include "marvel_prologue_named_content_file.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
static const char *content;
FILE *tmnx_fopen(const char *path,const char *mode){
 char full[1024];assert(!strcmp(mode,"rb"));
 assert(!strncmp(path,"D:/Marvel/",10));
 int n=snprintf(full,sizeof full,"%s/%s",content,path+10);assert(n>0&&(size_t)n<sizeof full);
 return fopen(full,mode);
}
int main(int argc,char**argv){
 assert(argc==2||argc==3);content=argv[1];MarvelPrologueNamedContentFile f={0};
 if(argc==3){assert(!strcmp(argv[2],"reject-scene"));assert(!marvel_prologue_named_content_open(&f,MARVEL_PROLOGUE_NAMED_SCENE)&&!f.accepted&&!f.decoded.data);puts("actual malformed named source rejected, no publication");return 0;}
 for(unsigned i=1;i<=2;i++){
  MarvelPrologueNamedContentKind k=(MarvelPrologueNamedContentKind)i;assert(marvel_prologue_named_content_open(&f,k));
  printf("actual %s raw=%zu decoded=%zu physical same-stream SHA/EOF accepted\n",marvel_prologue_named_content_key(k),f.raw_size,f.decoded.size);
  assert(marvel_prologue_named_content_owns(&f,k,f.decoded));
  assert(!marvel_prologue_named_content_open(&f,k));
  assert(!marvel_prologue_named_content_owns(&f,k,(MarvelCookedBytes){f.decoded.data,f.decoded.size-1}));
  assert(!marvel_prologue_named_content_owns(&f,(MarvelPrologueNamedContentKind)(3-i),f.decoded));
  f.raw_sha[0]^=1;assert(!marvel_prologue_named_content_owns(&f,k,f.decoded));f.raw_sha[0]^=1;
  marvel_prologue_named_content_release(&f);assert(!f.accepted&&!f.decoded.data);
 }
 assert(!marvel_prologue_named_content_open(&f,(MarvelPrologueNamedContentKind)0));puts("host original named read, exact two source digest/extent/EOF, eight scope rejects and released state; no native Scene or cache publication");
}
