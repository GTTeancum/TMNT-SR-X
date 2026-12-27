/* Isolated host leaf fixture: authentic original typed row3, actual C
 * allocator and append, mocked original source authority/callbacks.
 * Not an actual R57 source scope, no prior rows/real Scene source root. */
#include "marvel_prologue_diagnostic_reader.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Fixture {MarvelProloguePathActor*p;unsigned lists,base,reads,points,adds,faults;const MarvelPrologueWaypointInfo*items[2];} Fixture;
static bool source(void*u,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){
 Fixture*f=u;return p==f->p&&p->layer->diagnostic&&(v==MARVEL_PROLOGUE_PATH_CTOR||v==MARVEL_PROLOGUE_PATH_APPEND);
}
static bool ctor_list(void*u,MarvelProloguePathActor*p,MarvelProloguePathCtorPart k,const MarvelProloguePathSourceList*l){
 Fixture*f=u;assert(p==f->p&&k==++f->lists&&l==(k==MPPC_PATH_SEGMENT_LIST?&p->source_segments:&p->source_waypoints));
 assert(!p->native.active&&!p->native.disposed&&!p->native.name&&!p->allow_go&&!l->items&&!l->count&&!l->capacity);return true;
}
static bool ctor(void*u,MarvelProloguePathActor*p){
 Fixture*f=u;assert(f->lists==2&&!f->base&&!p->native.active&&!p->native.disposed&&p->allow_go);
 p->native.active=p->native.startActive=true;p->native.name="";p->native.disposed=true;++f->base;return true;
}
static bool prefix(void*u,MarvelProloguePathActor*p){
 Fixture*f=u;assert(f->base==1&&!f->reads&&p->native.disposed);
 p->native.name=p->name;p->native.pos=p->native.initialPos=(Vec3){p->typed->common.x,p->typed->common.y,p->typed->common.z};++f->reads;return true;
}
static bool point(void*u,MarvelProloguePathActor*p,size_t i,MarvelPrologueWaypointInfo*w,const MarvelCookedRoleField*xy,const MarvelCookedRoleField*t){
 Fixture*f=u;assert(p==f->p&&f->reads==1&&i==f->points&&i==f->adds&&i<2&&!w->x&&!w->y&&!w->tolerance&&p->source_waypoints.count==i);
 assert(xy->value.floatv[0]==(i?2560.f:250.f)&&xy->value.floatv[1]==144.f&&!t->value.floatv[0]);
 f->items[i]=w;++f->points;return true;
}
static bool add(void*u,MarvelProloguePathActor*p,size_t i,MarvelPrologueWaypointInfo*w,MarvelProloguePathSourceList*l){
 Fixture*f=u;assert(p==f->p&&f->points==i+1&&f->adds==i&&l==&p->source_waypoints&&l->count==i&&f->items[i]==w);
 assert(w->x==(i?2560.f:250.f)&&w->y==144&&!w->tolerance);++f->adds;return true;
}
static void fault(void*u,MarvelProloguePathActor*p){Fixture*f=u;assert(p==f->p);++f->faults;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 const MarvelStage01TypedActor*a=c.objects+3;
 MarvelPrologueDiagnosticReader r={.catalog=&c};size_t index;
 assert(exact_path_row(&r,a,&index)&&index==0&&!exact_path_row(&r,c.objects+4,NULL));
 for(size_t j=0;j<67;++j)if(j!=3)assert(!exact_path_row(&r,c.objects+j,NULL));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);MarvelPrologueSceneOwner o={.scene=scene};r.scene=&o;
 /* Exact prior native prefix relation tests only; no source authority
    or fabricated actor rows are passed to the actual class leaf. */
 r.layer.emitted=2;scene->objectCount=scene->levelCount=2;r.layer.constructing_row=c.objects+2;
 assert(diagnostic_native_prefix_count(&r));scene->objectCount=scene->levelCount=3;assert(diagnostic_native_prefix_count(&r));
 ++r.layer.emitted;r.layer.constructing_row=c.objects+3;assert(diagnostic_native_prefix_count(&r));scene->objectCount=scene->levelCount=4;assert(diagnostic_native_prefix_count(&r));
 r.layer.emitted=4;r.layer.constructing_row=c.objects+4;assert(diagnostic_native_prefix_count(&r));scene->objectCount=scene->levelCount=5;assert(!diagnostic_native_prefix_count(&r));
 scene->objectCount=scene->levelCount=0;
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=a};
 MarvelProloguePhysicalData d={.typed=a,.game_object_template="",.scene_owner="",.member=4,.incarnation=1,.saveable=true};
 Fixture g={0};MarvelProloguePathOps ops={.ctx=&g,.owns_source=source,.read_base_source=prefix,.fault=fault,
 .diagnostic_ctor_list=ctor_list,.diagnostic_construct_base=ctor,.diagnostic_read_waypoint=point,.diagnostic_add_waypoint=add};
 MarvelPrologueLayerItem item={0};
 assert(marvel_product_prologue_path_construct(&g.p,&l,&d,&ops,&item)&&g.lists==2&&g.base==1&&g.reads==1&&g.points==2&&g.adds==2&&!g.faults);
 MarvelProloguePathActor*p=g.p;
 assert(p->native.kind==OBJ_MARVEL_WAYPOINT_CONTAINER&&p->native.pos.y==208&&p->native.initialPos.y==208&&p->native.disposed&&!p->native.initialized&&p->allow_go);
 assert(!p->source_segments.items&&!p->source_segments.count&&!p->segments&&!p->length&&!p->segment_count);
 assert(p->source_waypoints.count==2&&p->count==2&&g.items[0]!=g.items[1]&&p->source_waypoints.items[0]==g.items[0]&&p->source_waypoints.items[1]==g.items[1]&&p->points!=(const void*)g.items[0]);
 assert(marvel_product_prologue_path_set_game_object(p)&&marvel_product_prologue_path_set_empty_template(p)&&marvel_product_prologue_path_append(p)&&marvel_product_prologue_path_owns(p,&item));
 assert(scene->objectCount==1&&scene->levelCount==1&&scene->objects[0]==&p->native&&!scene->camera&&!scene->map);
 assert(!marvel_product_prologue_path_visit(p,MARVEL_PROLOGUE_PATH_INIT,0,NULL,0,NULL)&&g.faults==1&&!p->native.initialized&&!p->segments&&!p->length);
 printf("Actual row3 WaypointContainer (0,208,0), two source ctor lists, ordered distinct source WaypointInfo (250,144) and (2560,144), actual separate source list/Add and C value mirror. Host leaf allocate/read/append; exact native prefix relation; Init refused; no actual source root/guest.\n");
 free(p->source_waypoints.items[0]);free(p->source_waypoints.items[1]);free(p->source_waypoints.items);free(p->points);free(p->name);free(p);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
