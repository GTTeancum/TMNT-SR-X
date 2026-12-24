/* Actual source-only Beetle clone template and initial IgnoreWaypoints
 * CamBlock wave/group/resource census. No runtime group or actor identity. */
#include "marvel_stage01_camera_group_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void actor(const MarvelStage01TypedCatalog*c,size_t i){
 assert(i<c->object_count);
 const MarvelStage01TypedActor*a=c->objects+i;
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
 if(!f)f=marvel_stage01_typed_scalar(c,a,"BasicAnimatedGameObject","AnimationSet");
 MarvelCookedBytes k={0};if(f){assert(f->kind==MARVEL_ROLE_STRING);k=f->value.text[0];}
 printf("ACTOR %zu TYPE %d NAME %.*s KEY %.*s\n",i,a->type,(int)a->common.name.size,a->common.name.data,(int)k.size,k.data);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 unsigned char*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData scene;assert(c.objects&&c.fields&&c.groups&&c.members&&marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&scene));
 size_t members[4096],mn=0;assert(marvel_stage01_group_source_members(&c,members,4096,&mn));
 size_t boss=0,templates=0,initial=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  if(i==28||(i>=345&&i<=350)){actor(&c,i);if(i==28){assert(a->type==MARVEL_COOKED_STAGE_BEETLE);++boss;}else{assert(a->type==MARVEL_COOKED_STAGE_ENEMY);++templates;}}
  if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)continue;
  const MarvelCookedRoleField*t=marvel_stage01_typed_scalar(&c,a,"CameraBlockTrigger","TriggerPoint");
  assert(t&&t->kind==MARVEL_ROLE_I32&&t->width==1);
  if(t->value.intv[0]!=2)continue;
  MarvelStage01AuthoredWave waves[64];size_t count=0;assert(marvel_stage01_wave_source(&c,i,false,waves,64,&count)&&count);
  printf("IGNORE %zu %.*s count=%zu firstActive=%d\n",i,(int)a->common.name.size,a->common.name.data,count,waves[0].start_active);
  if(!waves[0].start_active)continue;
  ++initial;
  size_t g=waves[0].group_ordinal;assert(g<c.group_count);
  const MarvelStage01TypedGroup*group=c.groups+g;assert(group->first_member<=mn&&group->member_count<=mn-group->first_member);
  printf("INITIAL GROUP %zu %.*s members=%zu\n",g,(int)group->name.size,group->name.data,group->member_count);
  for(size_t j=0;j<group->member_count;j++)actor(&c,members[group->first_member+j]);
 }
 assert(boss==1&&templates==6&&initial);
 printf("TOTAL BOSS %zu CLONE_TEMPLATES %zu INITIAL_CONTROLLERS %zu\n",boss,templates,initial);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
