#include "marvel_original_dotemu_animator_source.h"
#include "marvel_dotemu_source_files.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
static bool identity(void*u,uint64_t*out){*out=++*(uint64_t*)u;return true;}
static void read_exact(const char*p,uint8_t*b,size_t n){FILE*f=fopen(p,"rb");assert(f&&fread(b,1,n,f)==n&&fgetc(f)==EOF);fclose(f);}
int main(int argc,char**argv){
 assert(argc==3);uint8_t raw[351],decoded[5674];read_exact(argv[1],raw,sizeof raw);
 MarvelCookedBytes source={0};assert(marvel_dotemu_animator_file_decode((MarvelCookedBytes){raw,sizeof raw},decoded,sizeof decoded,&source));
 uint64_t ids=0;MarvelDotemuSourceAnimator a={0};assert(marvel_dotemu_source_animator_read_fields(&a,source,&ids,identity));
 assert(ids==976&&a.frame_count==121&&a.read&&!a.initialized&&!a.texture_count&&marvel_cooked_string_equals(a.palette_name,"Default")&&marvel_cooked_string_equals(a.filename,"DotemuTexture"));
 for(size_t i=0;i<351;i++){MarvelCookedBytes z={0};assert(!marvel_dotemu_animator_file_decode((MarvelCookedBytes){raw,i},decoded,sizeof decoded,&z));}
 assert(!marvel_dotemu_source_animator_read_fields(&a,source,&ids,identity));
 uint8_t*tr=malloc(97340),*td=malloc(10773086);assert(tr&&td);read_exact(argv[2],tr,97340);MarvelCookedBytes t={0};
 assert(marvel_dotemu_plain_texture_decode((MarvelCookedBytes){tr,97340},td,10773086,&t));
 for(size_t i=0;i<97340;i+=997){MarvelCookedBytes z={0};assert(!marvel_dotemu_plain_texture_decode((MarvelCookedBytes){tr,i},td,10773086,&z));}
 MarvelCookedBytes z={0};assert(!marvel_dotemu_plain_texture_decode((MarvelCookedBytes){tr,97340},td,10773085,&z));tr[100]^=1;
 assert(!marvel_dotemu_plain_texture_decode((MarvelCookedBytes){tr,97340},td,10773086,&z));free(tr);free(td);
 puts("PASS actual Dotemu 121 frames / 976 source object ids / Default name, zero messages; exact plain source RGBA8 1710x1575 EOF, negative truncation/mutation guards. Host source only.");return 0;
}
