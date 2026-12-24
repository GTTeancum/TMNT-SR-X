/* Actual original typed Level01 marker, Nova template and Pickup rows
 * plus exact native terrain; numerical source sweep branch tests only.
 * This is not a controller, native source actor or runtime movement. */
#include "cooked_stage01_catalog.h"
#include "marvel_source_axis_playfield.h"
#include "marvel_stage01_tstg_terrain_write.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t*readfile(const char*path,size_t*n){FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long l=ftell(f);assert(l>0);rewind(f);uint8_t*p=malloc((size_t)l);assert(p&&fread(p,1,(size_t)l,f)==(size_t)l);fclose(f);*n=(size_t)l;return p;}
typedef struct {BodyBox box;float walk;bool have_box,have_walk;} Hero;
static bool role(void*u,const MarvelCookedRoleField*f){
 Hero*h=u;
 if(!strcmp(f->owner,"Actor2d")&&!strcmp(f->name,"CollisionBox")){assert(f->kind==MARVEL_ROLE_I32&&f->width==4&&!h->have_box);h->box=(BodyBox){f->value.intv[0],f->value.intv[1],f->value.intv[2],f->value.intv[3]};h->have_box=true;}
 if(!strcmp(f->name,"WalkSpeed")){printf("source WalkSpeed owner=%s kind=%d width=%zu\n",f->owner,f->kind,f->width);assert(f->kind==MARVEL_ROLE_F32&&f->width==1&&!h->have_walk);h->walk=f->value.floatv[0];h->have_walk=true;}
 return true;
}
static bool eq(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
int main(int argc,char**argv){
 if(argc!=4){fprintf(stderr,"usage: %s ORIGINAL_DECODED_SCENE NATIVE_PRIVATE_TERRAIN ORIGINAL_NOVA_TEMPLATE\n",argv[0]);return 2;}
 size_t n,z,hn;uint8_t*p=readfile(argv[1],&n),*terrain=readfile(argv[2],&z),*hero=readfile(argv[3],&hn);
 MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);assert(c.objects&&c.fields&&c.groups&&c.members);
 MarvelCookedSceneData source;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){p,n},&source)&&c.object_count==417);
 MarvelTstgTerrainReceipt receipt;assert(marvel_tstg_terrain_receipt(terrain,z,702,102,8,&receipt));
 CollisionMap m;assert(physicsReadMap(&m,702,102,8,terrain)==terrain+z);
 MarvelTstgFloorView floor;assert(marvel_tstg_terrain_bind_floor(&receipt,&m,&floor));
 Hero h={0};MarvelCookedObjectPrefix prefix;assert(marvel_cooked_nova_template_read((MarvelCookedBytes){hero,hn},&prefix,role,&h));
 assert(h.have_box&&h.have_walk&&h.walk>0);
 const MarvelStage01TypedActor*marker=NULL;
 for(size_t i=0;i<c.object_count;i++)if(marvel_cooked_string_equals(c.objects[i].common.name,"Player0Spawn")){assert(!marker);marker=c.objects+i;}
 assert(marker);Vec3 pos={marker->common.x,marker->common.y,marker->common.z};assert(pos.x==272.f&&pos.y==744.f&&pos.z==0.f);
 const float dx=h.walk/60.f;
 const Vec3 moves[]={{dx,0,0},{-dx,0,0},{0,dx,0},{0,-dx,0},{dx,0,-.22f},{0,0,dx},{0,0,-.22f},{dx*12.f,0,0}};
 size_t accepted=0,guarded=0,landings=0;
 for(size_t i=0;i<sizeof moves/sizeof moves[0];i++){
  Vec3 q={pos.x+moves[i].x,pos.y+moves[i].y,pos.z+moves[i].z};Vec3 out={-199,-299,-399};
  CollisionResult r={0},old=r;MarvelSourceAxisReceipt s={0};
  MarvelSourceAxisResult v=marvel_source_axis_playfield_step(&floor,h.box,pos,q,moves[i].z*60.f,false,false,false,65533u,true,true,&out,&r,&s);
  printf("actual Marker + Nova typed box host delta %.3f/%.3f/%.3f result=%d axes=%zu samples=%zu steps=%zu landings=%zu",moves[i].x,moves[i].y,moves[i].z,v,s.axes,s.samples,s.steps,s.z_landings);
  if(v==MARVEL_SOURCE_AXIS_ACCEPTED){accepted++;landings+=s.z_landings;printf(" actual candidate %.3f/%.3f/%.3f colZ=%.3f mask=%u",out.x,out.y,out.z,r.correction.z,r.type);
    assert(out.z== (q.z<0.f?0.f:q.z));
  }else {guarded++;assert(eq(out,(Vec3){-199,-299,-399})&&!memcmp(&r,&old,sizeof(r)));printf(" guarded source axis/cell %d:%d,%d",s.blocked_axis,s.blocked_x,s.blocked_y);}
  puts("");
 }
 assert(accepted>0&&landings>0&&accepted+guarded==sizeof moves/sizeof moves[0]);
 size_t pickups=0,pa=0,pg=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;
  if(a->type!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&a->type!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&a->type!=MARVEL_COOKED_STAGE_CUBE_PICKUP)continue;
  const MarvelCookedRoleField*b=marvel_stage01_typed_scalar(&c,a,"Actor2d","CollisionBox"),*g=marvel_stage01_typed_scalar(&c,a,"Pickup","UseGravity");
  assert(b&&g&&b->kind==MARVEL_ROLE_I32&&b->width==4&&g->kind==MARVEL_ROLE_BOOL);if(!g->value.flag)continue;
  BodyBox box={b->value.intv[0],b->value.intv[1],b->value.intv[2],b->value.intv[3]};
  Vec3 p0={a->common.x,a->common.y,a->common.z},p1={p0.x,p0.y,p0.z-.22f},out={-199,-299,-399};CollisionResult col={0},old=col;MarvelSourceAxisReceipt s={0};
  MarvelSourceAxisResult v=marvel_source_axis_playfield_step(&floor,box,p0,p1,-13.2f,false,false,false,129u,true,true,&out,&col,&s);
  pickups++;if(v==MARVEL_SOURCE_AXIS_ACCEPTED)pa++;else{pg++;assert(eq(out,(Vec3){-199,-299,-399})&&!memcmp(&col,&old,sizeof(col)));}
  printf("actual gravity Pickup ordinal%zu host delta .22 down result=%d samples=%zu landings=%zu\n",i,v,s.samples,s.z_landings);
 }
 assert(pickups==6&&pa>0&&pa+pg==pickups);
 printf("source branch host receipt Nova cases %zu pass/%zu guarded; gravity Pickup %zu pass/%zu guarded. No gameplay input or body Tick.\n",accepted,guarded,pa,pg);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(p);free(terrain);free(hero);return 0;
}
