#include "marvel_retained_anim_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc((size_t)n);
 assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelRetainedAnimOwner o={0};assert(marvel_retained_anim_manifest_read(&o,(MarvelCookedBytes){b,(size_t)n})&&o.count==14);
 size_t sheets=0;
 for(size_t i=0;i<o.count;i++){
   const MarvelRetainedAnimAsset*a=o.assets+i;sheets+=a->sheet_count;
   assert(!a->live);
   if(strstr(a->source_key,"Players/Nova/Nova")){
     assert(a->source_palette_rows==9&&a->source_palette_name_count==10&&!strcmp(a->source_palette_names[9],"Silhouette"));
   }
   if(strstr(a->source_key,"Players/Spiderman/Spiderman")){
     assert(a->source_palette_rows==10&&a->source_palette_name_count==10&&!strcmp(a->source_palette_names[9],"Silhouette"));
   }
 }
 printf("Actual private MANB %zu source-native assets, %zu sheets, exact original palette names/physical rows; no live native owner on host\n",o.count,sheets);
 assert(marvel_retained_anim_release_unloaded(&o));
 assert(!marvel_retained_anim_manifest_read(&o,(MarvelCookedBytes){b,(size_t)n-1}));
 free(b);return 0;
}
