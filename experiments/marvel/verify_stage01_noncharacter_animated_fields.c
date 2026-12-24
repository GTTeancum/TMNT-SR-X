/* Pure actual source typed field test. Supply original decoded Scene2d
 * path; no native materialization, no class Init/Reset authority. */
#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static const MarvelCookedRoleField*scalar(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,const char*n,MarvelCookedRoleValueKind k){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject",n);assert(f&&f->kind==k);return f;
}
int main(int argc,char**argv){
 if(argc!=2){fprintf(stderr,"usage: %s ORIGINAL_DECODED_SCENE\n",argv[0]);return 2;}
 FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*p=malloc((size_t)n);assert(p&&fread(p,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);assert(c.objects&&c.fields&&c.groups&&c.members);
 MarvelCookedSceneData scene;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){p,(size_t)n},&scene)&&c.object_count==417);
 size_t picks=0,spawns=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  if(a->type==MARVEL_COOKED_STAGE_HEALTH_PICKUP||a->type==MARVEL_COOKED_STAGE_ENERGY_PICKUP||a->type==MARVEL_COOKED_STAGE_CUBE_PICKUP)picks++;
  else if(a->type==MARVEL_COOKED_STAGE_ANIMATED_SPAWNER)spawns++;
  else continue;
  const MarvelCookedRoleField*key=scalar(&c,a,"AnimationSet",MARVEL_ROLE_STRING);
  assert(key->width==1&&key->value.text[0].size&&a->common.name.size);
  (void)scalar(&c,a,"AnimationColor",MARVEL_ROLE_RGBA);
  assert(scalar(&c,a,"AnimatorOrientation",MARVEL_ROLE_I32)->width==1);
  assert(scalar(&c,a,"AudibilityZone",MARVEL_ROLE_I32)->width==4);
  assert(scalar(&c,a,"EnableAnimationMessagesOnStart",MARVEL_ROLE_BOOL)->width==1);
  assert(scalar(&c,a,"ReenableAnimationMessagesOnPlayAnimation",MARVEL_ROLE_BOOL)->width==1);
  assert(scalar(&c,a,"FaceRightOnStart",MARVEL_ROLE_BOOL)->width==1);
 }
 assert(picks==9&&spawns==11);printf("actual original typed AnimatedGameObject input: %zu pickups + %zu enemy spawners PASS (no native lifecycle)\n",picks,spawns);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(p);return 0;
}
