#include "marvel_stage01_native_common_character.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
static const MarvelCookedRoleField*read_field(const void*x,size_t i){return ((const MarvelCookedRoleField*)x)+i;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 size_t rows=0,accepted=0;
 for(size_t k=0;k<c.object_count;++k){const MarvelStage01TypedActor*a=c.objects+k;
  switch(a->type){case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_ENEMY_GRABBER:case MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:break;default:continue;}
  ++rows;MarvelStage01CommonCharacterFields input={c.fields+a->first_field,read_field,a->field_count};MarvelStage01WireCharClass w={0};
  bool ok=marvel_stage01_project_wire_charclass(&input,&w);accepted+=ok;
  printf("row%zu %.*s wire=%d",k,(int)a->common.reader_name.size,a->common.reader_name.data,ok);
  for(size_t j=0;j<a->field_count;++j){const MarvelCookedRoleField*r=c.fields+a->first_field+j;
   if(!r->depth&&r->kind==MARVEL_ROLE_STRING&&(!strcmp(r->name,"AnimationSet")||!strcmp(r->name,"EquipmentAnimationSet"))&&r->value.text[0].size)
    printf(" %s=%.*s",r->name,(int)r->value.text[0].size,r->value.text[0].data);}
  puts("");
 }
 printf("character family typed=%zu wire accepted=%zu\n",rows,accepted);
 assert(rows==37&&accepted==rows);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
