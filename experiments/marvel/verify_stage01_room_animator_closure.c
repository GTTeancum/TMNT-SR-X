/* Strict typed Scene all authored Actor2d/Basic Animator key census.
 * Source actor occurrence, key and class are not live source membership. */
#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData scene;assert(c.objects&&c.fields&&c.groups&&c.members&&marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&scene));
 size_t occurrences=0,empty=0;MarvelCookedBytes unique[1024];size_t count[1024]={0},keys=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  const MarvelCookedRoleField*f1=marvel_stage01_typed_scalar(&c,a,"AnimatedGameObject","AnimationSet");
  const MarvelCookedRoleField*f2=marvel_stage01_typed_scalar(&c,a,"BasicAnimatedGameObject","AnimationSet");
  assert(!f1||!f2);const MarvelCookedRoleField*f=f1?f1:f2;
  if(!f)continue;
  assert(f->kind==MARVEL_ROLE_STRING&&f->width==1);
  const MarvelCookedBytes k=f->value.text[0];
  if(!k.size){++empty;printf("EMPTY %zu TYPE %d\n",i,a->type);continue;}
  assert(k.data&&!memchr(k.data,'\0',k.size));size_t j=0;
  for(;j<keys;j++)if(unique[j].size==k.size&&!memcmp(unique[j].data,k.data,k.size))break;
  if(j==keys){assert(keys<1024);unique[keys++]=k;}
  ++count[j];++occurrences;
  printf("ACTOR %zu TYPE %d KEY %.*s\n",i,a->type,(int)k.size,k.data);
 }
 for(size_t j=0;j<keys;j++)printf("KEY %zu %.*s\n",count[j],(int)unique[j].size,unique[j].data);
 printf("TOTAL ROWS %zu ACTOR_ANIMATORS %zu EMPTY %zu UNIQUE_KEYS %zu\n",c.object_count,occurrences,empty,keys);
 assert(c.object_count==417);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
