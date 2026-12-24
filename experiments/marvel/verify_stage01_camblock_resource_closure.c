/* Host exact original typed Scene CamBlock wave/end group closure.
 * The source catalog, not generated native indexes or recommendation,
 * supplies exact actor rows. No Scene membership/runtime state claimed. */
#include "marvel_stage01_camera_group_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"AnimatedGameObject","AnimationSet");
 if(!f)f=marvel_stage01_typed_scalar(c,a,"BasicAnimatedGameObject","AnimationSet");
 return f&&f->kind==MARVEL_ROLE_STRING?f->value.text[0]:(MarvelCookedBytes){0};
}
static void actor(const MarvelStage01TypedCatalog*c,size_t i){
 const MarvelStage01TypedActor*a=c->objects+i;MarvelCookedBytes k=key(c,a);
 printf("ACTOR %zu TYPE %d NAME %.*s KEY %.*s\n",i,a->type,(int)a->common.name.size,a->common.name.data,(int)k.size,k.data);
}
int main(int argc,char**argv){
 assert(argc==2||argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 unsigned char*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData scene;assert(c.objects&&c.fields&&c.groups&&c.members&&marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&scene));
 size_t members[4096],mn=0;assert(marvel_stage01_group_source_members(&c,members,4096,&mn));
 const size_t requested=argc==3?(size_t)strtoul(argv[2],NULL,10):SIZE_MAX;
 bool all[1024]={0};size_t bc=0,normal=0,ends=0;
 for(size_t i=0;i<c.object_count;i++){
  if(c.objects[i].type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||(requested!=SIZE_MAX&&requested!=i))continue;
  bool used[1024]={0};size_t refs=0;printf("BLOCK %zu %.*s\n",i,(int)c.objects[i].common.name.size,c.objects[i].common.name.data);++bc;
  for(int end=0;end<2;end++){
   MarvelStage01AuthoredWave w[64];size_t k;assert(marvel_stage01_wave_source(&c,i,end,w,64,&k));
   if(end)ends+=k;else normal+=k;
   for(size_t j=0;j<k;j++){
    assert(w[j].group_ordinal<c.group_count);
    const MarvelStage01TypedGroup*g=c.groups+w[j].group_ordinal;
    assert(g->member_count<=mn&&g->first_member<=mn-g->member_count);refs+=g->member_count;
    printf(" %s %zu GROUP %zu COUNT %zu ACTIVE %d DIFF %d\n",end?"END":"WAVE",j,w[j].group_ordinal,g->member_count,w[j].start_active,w[j].difficulty);
    for(size_t m=0;m<g->member_count;m++){
     size_t ord=members[g->first_member+m];assert(ord<c.object_count);used[ord]=all[ord]=true;
    }
   }
  }
  size_t count=0;for(size_t j=0;j<c.object_count;j++)if(used[j]){++count;actor(&c,j);}
  printf("BLOCK %zu UNIQUE %zu REFERENCES %zu\n",i,count,refs);
 }
 assert(bc);
 size_t unique=0;size_t types[MARVEL_COOKED_STAGE_ROOM_EXIT+1]={0};
 for(size_t i=0;i<c.object_count;i++)if(all[i]){++unique;assert(c.objects[i].type<=MARVEL_COOKED_STAGE_ROOM_EXIT);++types[c.objects[i].type];}
 printf("ALL BLOCKS %zu NORMAL %zu END %zu UNIQUE %zu SOURCE_FIELD_COUNT %zu\n",bc,normal,ends,unique,c.field_count);
 for(size_t i=0;i<=MARVEL_COOKED_STAGE_ROOM_EXIT;i++)if(types[i])printf("TYPECOUNT %zu %zu\n",i,types[i]);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
