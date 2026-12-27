#include "marvel_tribute_animator_file_source.h"
#include "marvel_original_tribute_animator_source.h"
#include <assert.h>
#include <stdio.h>
static bool next(void*u,uint64_t*out){uint64_t*n=u;if(*out)return false;*out=++*n;return true;}
int main(int argc,char**argv){
 assert(argc==2);uint8_t b[274],d[1062];FILE*f=fopen(argv[1],"rb");assert(f&&fread(b,1,274,f)==274&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 MarvelCookedBytes decoded={0};assert(marvel_tribute_animator_file_decode((MarvelCookedBytes){b,sizeof b},d,sizeof d,&decoded)&&decoded.data==d&&decoded.size==1061);
 MarvelTributeSourceAnimator a={0};uint64_t serial=0;assert(marvel_tribute_source_animator_read_fields(&a,decoded,&serial,next));
 assert(serial==176&&a.frame_count==21&&a.read&&!a.texture_count&&!a.initialized);
 for(unsigned i=0;i<274;i++){MarvelCookedBytes x={0};assert(!marvel_tribute_animator_file_decode((MarvelCookedBytes){b,i},d,sizeof d,&x)&&!x.data);}
 b[100]^=1;MarvelCookedBytes bad={0};assert(!marvel_tribute_animator_file_decode((MarvelCookedBytes){b,274},d,sizeof d,&bad)&&!bad.data);
 puts("PASS actual first Tribute raw source 274→1061 EOF, typed 21 frames/176 identities, 274 truncations+mutation refused; no texture/Init/runtime");
}
