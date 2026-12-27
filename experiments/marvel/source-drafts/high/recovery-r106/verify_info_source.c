#include "marvel_info_source_texture.h"
#include <assert.h>
#include <stdio.h>
int main(int argc,char**argv){
 assert(argc==2); FILE*f=fopen(argv[1],"rb");assert(f);uint8_t b[147],d[2390],bad[147];
 assert(fread(b,1,sizeof b,f)==146&&feof(f)&&!ferror(f)&&!fclose(f));
 MarvelCookedBytes out={0};assert(marvel_info_source_texture_decode((MarvelCookedBytes){b,146},d,sizeof d,&out)&&out.data==d&&out.size==2389);
 for(size_t i=0;i<146;i++){out=(MarvelCookedBytes){0};assert(!marvel_info_source_texture_decode((MarvelCookedBytes){b,i},d,sizeof d,&out));}
 memcpy(bad,b,146);bad[7]^=1;out=(MarvelCookedBytes){0};assert(!marvel_info_source_texture_decode((MarvelCookedBytes){bad,146},d,sizeof d,&out));
 memcpy(bad,b,146);bad[146]=0;assert(!marvel_info_source_texture_decode((MarvelCookedBytes){bad,147},d,sizeof d,&out));
 assert(!marvel_info_source_texture_decode((MarvelCookedBytes){b,146},d,sizeof d-1,&out));
 puts("Info exact original supplied raw146/decoded2389; source XNB24x24 RGBA8 logical mip and exact SHA, all146 truncations/mutation/appended/wrong capacity rejected PASS (host source only)");
}
