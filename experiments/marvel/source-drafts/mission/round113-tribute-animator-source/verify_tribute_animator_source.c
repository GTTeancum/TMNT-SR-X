#include "marvel_original_tribute_animator_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool next(void*u,uint64_t*out){uint64_t*n=u;if(*out)return false;*out=++*n;return true;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*raw=malloc(1061);assert(raw&&fread(raw,1,1061,f)==1061&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 MarvelTributeSourceAnimator a={0};uint64_t serial=42;assert(marvel_tribute_source_animator_read_fields(&a,(MarvelCookedBytes){raw,1061},&serial,next));
 assert(a.read&&a.frame_ctor==21&&a.frame_count==21&&a.clip.frame_count==21&&a.meta.texture_count==1&&a.shader_palette_enabled&&!a.texture_count&&!a.initialized&&serial==42+6+2+21*8);
 assert(marvel_cooked_string_equals(a.filename,"TributeTexture"));for(unsigned i=0;i<21;i++)assert(a.frames[i].read&&a.frames[i].identity);
 MarvelTributeSourceAnimator bad={0};uint64_t s=0;
 for(size_t n=0;n<1061;n++)assert(!marvel_tribute_source_animator_read_fields(&bad,(MarvelCookedBytes){raw,n},&s,next)&&!s);
 raw[100]^=1;assert(!marvel_tribute_source_animator_read_fields(&bad,(MarvelCookedBytes){raw,1061},&s,next)&&!s);raw[100]^=1;
 assert(!marvel_tribute_source_animator_read_fields(&a,(MarvelCookedBytes){raw,1061},&serial,next));
 printf("PASS actual Tribute typed AnimatorData 21 frames 1 clip 1 filename, source identities %llu, 1061 truncations and mutation refused; loop=%d, cycle=%d, freeze=%d; no texture/Init\n",(unsigned long long)(serial-42),a.clip.loop_frame,a.clip.cycle_last,a.clip.freeze_allowed_only);free(raw);
}
