/* Real shared owner manifest structural parser only; no host fake native
 * texture surfaces, live allocation, source actor, or renderer. */
#include "marvel_retained_anim_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==3);size_t want=(size_t)strtoul(argv[2],NULL,10);assert(want);
 FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelRetainedAnimOwner o={0};
 assert(marvel_retained_anim_manifest_read(&o,(MarvelCookedBytes){b,(size_t)n})&&o.count==want);
 size_t sheets=0,blob=0,tex=0;size_t first_len=strlen(o.assets[0].sheet[0].key);char*first_sheet=malloc(first_len+1);assert(first_sheet);memcpy(first_sheet,o.assets[0].sheet[0].key,first_len+1);
 for(size_t i=0;i<o.count;i++){
  const MarvelRetainedAnimAsset*a=o.assets+i;assert(!a->live);
  for(size_t j=0;j<a->sheet_count;j++){++sheets;tex+=a->sheet[j].expected.decoded_bytes;}
  blob+=a->backing.blob_bytes;
 }
 printf("Actual owner MANB %zu assets, %zu sheets, %zu exact blob bytes, %zu native logical texture bytes; no host residency\n",o.count,sheets,blob,tex);
 assert(marvel_retained_anim_release_unloaded(&o));
 assert(!marvel_retained_anim_manifest_read(&o,(MarvelCookedBytes){b,(size_t)n-1}));
 size_t len=strlen(first_sheet);assert(len>7&&!strcmp(first_sheet+len-6,"_0.t3x"));
 uint8_t*found=NULL;
 for(size_t i=0;i+len<=(size_t)n;i++)if(!memcmp(b+i,first_sheet,len)){assert(!found);found=b+i;}
 assert(found);found[len-5]='9';
 assert(!marvel_retained_anim_manifest_read(&o,(MarvelCookedBytes){b,(size_t)n}));
 free(first_sheet);free(b);return 0;
}
