/* Strict actual original source census. Source row ordinals are not
 * native emitted indexes or a live room selection/membership. */
#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool zero_guid(const MarvelCookedRoleField*f){
 static const uint8_t zero[16]={0};
 return f&&f->kind==MARVEL_ROLE_GUID&&f->width==1&&!memcmp(f->value.guid[0].identity,zero,16);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData scene;assert(c.objects&&c.fields&&c.groups&&c.members&&marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&scene));
 size_t total=0,old=0,flying=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  if(a->type!=MARVEL_COOKED_STAGE_ENEMY&&a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER&&a->type!=MARVEL_COOKED_STAGE_TROOPER_SHIELD)continue;
  const MarvelCookedRoleField*sp=marvel_stage01_typed_scalar(&c,a,"Enemy","SpawnerHandle"),
   *pu=marvel_stage01_typed_scalar(&c,a,"NonPlayerCharacter","PickupToDropHandle"),
   *tr=marvel_stage01_typed_scalar(&c,a,"NonPlayerCharacter","TriggerHandle"),
   *fly=marvel_stage01_typed_scalar(&c,a,"Enemy","IsFlyingType"),
   *ani=marvel_stage01_typed_scalar(&c,a,"AnimatedGameObject","AnimationSet");
  assert(sp&&pu&&tr&&fly&&fly->kind==MARVEL_ROLE_BOOL&&ani&&ani->kind==MARVEL_ROLE_STRING&&ani->value.text[0].size);
  if(!zero_guid(sp)||!zero_guid(pu)||!zero_guid(tr))continue;
  bool was=a->type==MARVEL_COOKED_STAGE_ENEMY&&!fly->value.flag&&marvel_cooked_string_equals(ani->value.text[0],"Animations\\Enemies\\Bug\\BugRank01");
  ++total;if(was)++old;if(fly->value.flag)++flying;
  printf("ROW %zu TYPE %d FLY %d OLD %d KEY %.*s\n",i,a->type,fly->value.flag,was,(int)ani->value.text[0].size,ani->value.text[0].data);
 }
 printf("TOTAL %zu OLD %zu FLYING %zu\n",total,old,flying);
 assert(old==56);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
