#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&n<16*1024*1024);assert(!fseek(f,0,SEEK_SET));uint8_t *buf=malloc((size_t)n);assert(buf&&fread(buf,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF);assert(!fclose(f));
 MarvelStage01TypedCatalog c={0};
 c.object_capacity=512;c.field_capacity=350000;c.group_capacity=256;c.member_capacity=2048;
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
 assert(c.objects&&c.fields&&c.groups&&c.members);
 MarvelCookedSceneData scene={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){buf,(size_t)n},&scene));assert(c.object_count==417&&c.group_count==185&&c.member_count==255);
 printf("CATALOG=%zu/%zu/%zu fields=%zu\n",c.object_count,c.group_count,c.member_count,c.field_count);
 const MarvelStage01TypedActor*a=c.objects+74; assert(a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER&&marvel_cooked_string_equals(a->common.name,"IntroCutscene"));printf("Intro ordinal=74 StartsActive=%d fields=%zu\n",a->common.starts_active,a->field_count);for(size_t i=0;i<a->field_count;i++){const MarvelCookedRoleField*f=c.fields+a->first_field+i;if(!strcmp(f->name,"CutscenePath"))printf("%s=%.*s\n",f->name,(int)f->value.text[0].size,f->value.text[0].data);else printf("%s=%d\n",f->name,f->value.flag);}
 free(c.members);free(c.groups);free(c.fields);free(c.objects);free(buf);return 0;
}
