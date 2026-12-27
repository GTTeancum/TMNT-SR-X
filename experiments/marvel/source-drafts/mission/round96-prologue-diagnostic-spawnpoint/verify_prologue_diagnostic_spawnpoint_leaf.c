/* Host-only isolated actual typed row4 plus real native allocator/list.
   Base/source callbacks below are explicit fixture authority, not R57
   actual retained ContentManager reader or complete ordered prefix. */
#include "marvel_product_prologue_waypoint_spawn.h"
#include "marvel_prologue_diagnostic_spawnpoint_source.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
typedef struct {
 MarvelProloguePathActor*p;
 unsigned ctor,read,faults;
} Fixture;
static bool owns(void*u,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){
 Fixture*f=u;assert(p&&p->layer&&p->layer->diagnostic&&!p->layer->stage_owner&&!p->layer->scene_id&&!p->layer->stage_ticket);
 return (v==MARVEL_PROLOGUE_PATH_CTOR||v==MARVEL_PROLOGUE_PATH_APPEND)&&p==f->p&&p->layer->constructing_row==p->typed&&marvel_prologue_diagnostic_spawnpoint_row(p->layer->catalog,p->typed);
}
static bool ctor(void*u,MarvelProloguePathActor*p){
 Fixture*f=u;assert(f->p==p&&!f->ctor&&p->player_index==-1&&!p->native.disposed&&!p->native.initialized&&p->native.kind==OBJ_MARVEL_PLAYER_SPAWN_POINT&&!p->points&&!p->source_segments.count&&!p->source_waypoints.count);
 /* Explicit fixture base source owner: source active/startActive=true,
    actual Disposed setter reached after source ctor. No list/actor fake. */
 p->native.active=true;p->native.startActive=true;p->native.name="";p->native.disposed=true;++f->ctor;return true;
}
static bool read_base(void*u,MarvelProloguePathActor*p){
 Fixture*f=u;assert(f->ctor==1&&!f->read&&p->player_index==-1&&p->native.disposed&&!p->native.initialized);
 const MarvelCookedObjectPrefix*a=&p->typed->common;
 p->native.name=p->name;p->native.pos=p->native.initialPos=(Vec3){a->x,a->y,a->z};p->native.startActive=a->starts_active;
 ++f->read;return true;
}
static void fault(void*u,MarvelProloguePathActor*p){Fixture*f=u;assert(p==f->p);++f->faults;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=c.objects+4,.emitted=4};
 MarvelProloguePhysicalData d={.typed=c.objects+4,.game_object_template="",.scene_owner="",.member=5,.incarnation=7,.saveable=true};
 Fixture fixture={0};MarvelProloguePathOps o={.ctx=&fixture,.owns_source=owns,.read_base_source=read_base,.fault=fault,.diagnostic_construct_base=ctor};
 MarvelPrologueLayerItem i={0};
 /* No Waypoint ctor lists/nested Read/Add or any Init/spawn callbacks
    are supplied: original row4 never reaches them. */
 assert(marvel_product_prologue_path_construct(&fixture.p,&l,&d,&o,&i));
 MarvelProloguePathActor*p=fixture.p;assert(fixture.ctor==1&&fixture.read==1&&p->constructed&&!p->appended&&p->player_index==-1);
 assert(p->native.kind==OBJ_MARVEL_PLAYER_SPAWN_POINT&&p->native.active&&p->native.startActive&&p->native.disposed&&!p->native.initialized&&p->native.pos.x==56&&p->native.pos.y==216&&p->native.initialPos.x==56&&p->native.initialPos.y==216);
 assert(!p->count&&!p->points&&!p->segments&&!p->segment_count&&!p->length&&!p->source_segments.items&&!p->source_waypoints.items&&!p->source_segments.count&&!p->source_waypoints.count);
 assert(marvel_product_prologue_path_set_game_object(p)&&marvel_product_prologue_path_set_empty_template(p)&&marvel_product_prologue_path_append(p)&&marvel_product_prologue_path_owns(p,&i));
 assert(scene->objectCount==1&&scene->levelCount==1&&scene->objects[0]==&p->native&&scene->playerCount==0&&scene->spawnPointCount==0&&!scene->camera&&!scene->map);
 assert(!marvel_product_prologue_path_visit(p,MARVEL_PROLOGUE_PATH_INIT,0,NULL,0,NULL)&&fixture.faults==1&&p->failed&&p->player_index==-1&&!p->native.initialized);
 puts("actual row4 original PlayerSpawnPoint native allocator/append leaf, exact base callback order, no waypoint lists, index -1; unauthorized diagnostic Init refused; no player/registry/camera");
 free(p->name);free(p);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);
}
