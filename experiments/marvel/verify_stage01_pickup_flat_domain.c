/* Actual host source terrain + authored Pickup shape reach. Not a body
 * lifecycle or movement test; never substitute terrain outside proven
 * normal-flat closure. Supply private decoded Scene and exact native
 * six-plane terrain section generated from actual user assets. */
#include "cooked_stage01_catalog.h"
#include "marvel_source_flat_playfield.h"
#include "marvel_stage01_tstg_terrain_write.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t*readfile(const char*path,size_t*n){FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long l=ftell(f);assert(l>0);rewind(f);uint8_t*p=malloc((size_t)l);assert(p&&fread(p,1,(size_t)l,f)==(size_t)l);fclose(f);*n=(size_t)l;return p;}
int main(int argc,char**argv){
 if(argc!=3){fprintf(stderr,"usage: %s ORIGINAL_DECODED_SCENE NATIVE_PRIVATE_TERRAIN\n",argv[0]);return 2;}
 size_t n,z;uint8_t*p=readfile(argv[1],&n),*terrain=readfile(argv[2],&z);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);assert(c.objects&&c.fields&&c.groups&&c.members);
 MarvelCookedSceneData source;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){p,n},&source)&&c.object_count==417);
 MarvelTstgTerrainReceipt receipt;assert(marvel_tstg_terrain_receipt(terrain,z,702,102,8,&receipt));
 CollisionMap m;assert(physicsReadMap(&m,702,102,8,terrain)==terrain+z);
 size_t count=0,flat=0,guarded=0,gravity=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  if(a->type!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&a->type!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&a->type!=MARVEL_COOKED_STAGE_CUBE_PICKUP)continue;
  const MarvelCookedRoleField*r=marvel_stage01_typed_scalar(&c,a,"Actor2d","CollisionBox"),*g=marvel_stage01_typed_scalar(&c,a,"Pickup","UseGravity");
  assert(r&&r->kind==MARVEL_ROLE_I32&&r->width==4&&g&&g->kind==MARVEL_ROLE_BOOL);
  BodyBox box={r->value.intv[0],r->value.intv[1],r->value.intv[2],r->value.intv[3]};assert(box.w>0&&box.h>0);
  Vec3 pos={a->common.x,a->common.y,a->common.z},out;CollisionResult col={0};
  bool safe=marvel_source_flat_playfield_step(&m,box,pos,pos,false,&out,&col);
  if(safe){assert(out.x==pos.x&&out.y==pos.y&&out.z==pos.z);flat++;}else guarded++;
  count++;gravity+=g->value.flag;
  printf("actual source Pickup ordinal%zu pos %.0f,%.0f,%.0f body %d,%d,%d,%d normal-flat-zero-step %s\n",i,pos.x,pos.y,pos.z,box.x,box.y,box.w,box.h,safe?"accepted":"guarded");
 }
 assert(count==9&&gravity==6&&flat+guarded==count&&guarded>0);printf("actual pickup typed boxes %zu, gravity %zu; verified normal-flat zero-step %zu, full source solver needed %zu\n",count,gravity,flat,guarded);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(p);free(terrain);return 0;
}
