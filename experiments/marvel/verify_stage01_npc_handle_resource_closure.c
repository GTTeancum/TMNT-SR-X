/* Actual complete typed original Scene dependency audit: source handle
 * identity -> actual source occurrence, empty and positive miss explicit,
 * exact pickup/spawner AnimatorID keys. Not native recipient registration. */
#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool zero_guid(MarvelCookedGuid g){const uint8_t zero[16]={0};return !memcmp(g.identity,zero,16);}
static size_t handle(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,size_t source,const char*owner,const char*field){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,owner,field);
 assert(f&&f->kind==MARVEL_ROLE_GUID&&f->width==1);
 MarvelCookedGuid guid=f->value.guid[0];if(zero_guid(guid))return 0;
 const MarvelStage01TypedActor*target=marvel_stage01_typed_actor(c,guid);
 printf("HANDLE %zu TYPE %d NAME %.*s FIELD %s",source,a->type,(int)a->common.name.size,a->common.name.data,field);
 if(target){size_t i=(size_t)(target-c->objects);assert(i<c->object_count);printf(" TARGET %zu TYPE %d NAME %.*s\n",i,target->type,(int)target->common.name.size,target->common.name.data);return 1;}
 printf(" DANGLING ");for(size_t j=0;j<16;j++)printf("%02x",guid.identity[j]);puts("");return 2;
}
static void clip(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,const char*owner,const char*field){
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,owner,field);assert(f&&f->kind==MARVEL_ROLE_STRING&&f->width==1);
 MarvelCookedBytes k=f->value.text[0];printf(" %s=%.*s",field,(int)k.size,k.data);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData scene;assert(c.objects&&c.fields&&c.groups&&c.members&&marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&scene));
 size_t enemy=0,linked_enemy=0,br=0,linked_breakable=0,resolved=0,dangling=0,pickups=0,spawners=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  bool is_enemy=a->type==MARVEL_COOKED_STAGE_ENEMY||a->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER||a->type==MARVEL_COOKED_STAGE_TROOPER_SHIELD||a->type==MARVEL_COOKED_STAGE_BEETLE;
  bool is_breakable=a->type==MARVEL_COOKED_STAGE_BREAKABLE||a->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
  if(is_enemy||is_breakable){
   size_t results[]={handle(&c,a,i,is_enemy?"Enemy":"Breakable","SpawnerHandle"),handle(&c,a,i,"NonPlayerCharacter","PickupToDropHandle"),handle(&c,a,i,"NonPlayerCharacter","TriggerHandle")};
   bool linked=results[0]||results[1]||results[2];
   if(is_enemy){++enemy;if(linked)++linked_enemy;}else{++br;if(linked)++linked_breakable;}
   for(size_t j=0;j<3;j++){if(results[j]==1)++resolved;if(results[j]==2)++dangling;}
   if(is_breakable||a->type==MARVEL_COOKED_STAGE_BEETLE)printf("NPC %zu TYPE %d NAME %.*s HANDLE_COUNT %zu\n",i,a->type,(int)a->common.name.size,a->common.name.data,(size_t)(!!results[0]+!!results[1]+!!results[2]));
   if(is_breakable){
    const MarvelCookedRoleField*ani=marvel_stage01_typed_scalar(&c,a,"AnimatedGameObject","AnimationSet");
    assert(ani&&ani->kind==MARVEL_ROLE_STRING&&ani->width==1);
    MarvelCookedBytes k=ani->value.text[0];printf("BREAKANIM %zu TYPE %d NAME %.*s KEY %.*s",i,a->type,(int)a->common.name.size,a->common.name.data,(int)k.size,k.data);
    clip(&c,a,"Character","IdleAnim");puts("");
   }
  }
  if(a->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER){
   const MarvelCookedRoleField*path=marvel_stage01_typed_scalar(&c,a,"EnemyRusher","RiderPath");
   const MarvelCookedRoleField*drop=marvel_stage01_typed_scalar(&c,a,"EnemyRusher","RiderDropMaxCount");
   const MarvelCookedRoleField*moving=marvel_stage01_typed_scalar(&c,a,"EnemyRusher","RiderDropsWhileMoving");
   assert(path&&path->kind==MARVEL_ROLE_STRING&&path->width==1&&drop&&drop->kind==MARVEL_ROLE_I32&&drop->width==1&&moving&&moving->kind==MARVEL_ROLE_BOOL);
   MarvelCookedBytes k=path->value.text[0];printf("RIDER %zu NAME %.*s PATH %.*s DROP_MAX %d MOVING %d\n",i,(int)a->common.name.size,a->common.name.data,(int)k.size,k.data,drop->value.intv[0],moving->value.flag);
  }
  bool pickup=a->type==MARVEL_COOKED_STAGE_HEALTH_PICKUP||a->type==MARVEL_COOKED_STAGE_ENERGY_PICKUP||a->type==MARVEL_COOKED_STAGE_CUBE_PICKUP;
  bool spawner=a->type==MARVEL_COOKED_STAGE_ANIMATED_SPAWNER;
  if(pickup||spawner){
   const MarvelCookedRoleField*anim=marvel_stage01_typed_scalar(&c,a,"AnimatedGameObject","AnimationSet");
   assert(anim&&anim->kind==MARVEL_ROLE_STRING&&anim->width==1);
   MarvelCookedBytes key=anim->value.text[0];printf("ANIM %zu TYPE %d NAME %.*s KEY %.*s",i,a->type,(int)a->common.name.size,a->common.name.data,(int)key.size,key.data);
   const char *owner=pickup?"Pickup":"AnimatedEnemySpawner";
   clip(&c,a,owner,"IdleAnim");
   if(pickup){clip(&c,a,owner,"CollectAnim");clip(&c,a,owner,"BlobAnimation");++pickups;}
   else{
    clip(&c,a,owner,"SpawnAnim");clip(&c,a,owner,"PostSpawnAnim");clip(&c,a,owner,"PostSpawnOverlayAnim");
    const MarvelCookedRoleField*frame=marvel_stage01_typed_scalar(&c,a,owner,"IdleStartingFrame");
    assert(frame&&frame->kind==MARVEL_ROLE_I32&&frame->width==1);printf(" IdleStartingFrame=%d",frame->value.intv[0]);++spawners;
   }
   puts("");
  }
 }
 printf("TOTAL ENEMY %zu LINKED %zu BREAKABLE %zu LINKED %zu RESOLVED %zu DANGLING %zu PICKUPS %zu SPAWNERS %zu\n",enemy,linked_enemy,br,linked_breakable,resolved,dangling,pickups,spawners);
 assert(enemy==211&&br==13&&pickups==9&&spawners==11);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
