/* Host-only exact original row5 allocator/Read/append fixture.
   Explicit callback fixture, not genuine R57 retained root or complete prefix. */
#include "marvel_product_prologue_camblock.h"
#include "marvel_prologue_diagnostic_camblock_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
 MarvelProloguePhysicalCamBlock*b;
 unsigned ctor,base,read,cameo,waves[2],faults;
 const void*parts[MPBC_CAMEO+1];
} Fixture;
static bool owns(void*u,const MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,unsigned round){
 Fixture*f=u;assert(b&&b==f->b&&b->layer->diagnostic&&!b->layer->stage_owner&&!b->layer->scene_id&&!b->layer->stage_ticket);
 return !round&&(v==MARVEL_PROLOGUE_BLOCK_CTOR||v==MARVEL_PROLOGUE_BLOCK_APPEND)&&
  b->typed==b->layer->constructing_row&&marvel_prologue_diagnostic_camblock_row(b->layer->catalog,b->typed);
}
static bool part(void*u,MarvelProloguePhysicalCamBlock*b,MarvelPrologueBlockCtorPart k,const void*p){
 Fixture*f=u;assert(b==f->b&&k==f->ctor+1&&!f->base&&!b->native.obj.active&&!b->native.obj.disposed&&!b->native.obj.name&&p);
 for(unsigned j=1;j<k;++j)assert(p!=f->parts[j]);f->parts[k]=p;
 if(k==MPBC_FSM){assert(p==&b->source_fsm&&!b->source_fsm.current&&!b->source_fsm.next&&!b->source_fsm.previous);}
 if(k==MPBC_FSM_STATES){assert(p==&b->source_fsm.states&&b->source_fsm.current==255&&b->source_fsm.next==255&&b->source_fsm.previous==255&&b->native.state==255);}
 if(k==MPBC_FLIGHT)assert(!b->path_position.x&&!b->path_position.y&&!b->path_position.z);
 ++f->ctor;return true;
}
static bool base(void*u,MarvelProloguePhysicalCamBlock*b){
 Fixture*f=u;assert(b==f->b&&f->ctor==MPBC_CAMEO&&!f->base&&!b->native.obj.active&&!b->native.obj.disposed&&!b->native.obj.initialized);
 b->native.obj.active=b->native.obj.startActive=true;b->native.obj.name="";b->native.obj.disposed=true;++f->base;return true;
}
static bool read_base(void*u,MarvelProloguePhysicalCamBlock*b){
 Fixture*f=u;assert(b==f->b&&f->base==1&&!f->read&&b->native.obj.disposed&&!b->native.obj.initialized);
 const MarvelCookedObjectPrefix*a=&b->typed->common;b->native.obj.name=b->name;b->native.obj.pos=b->native.obj.initialPos=(Vec3){a->x,a->y,a->z};b->native.obj.startActive=a->starts_active;++f->read;return true;
}
static bool cameo(void*u,MarvelProloguePhysicalCamBlock*b,MarvelCookedGuid*p,const MarvelCookedRoleField*r){
 Fixture*f=u;assert(b==f->b&&f->read==1&&!f->cameo&&p==&b->source_read_cameo&&p!=&b->source_ctor_cameo&&r==b->layer->catalog->fields+b->typed->first_field);
 *p=r->value.guid[0];++f->cameo;return true;
}
static bool wave(void*u,MarvelProloguePhysicalCamBlock*b,size_t at,MarvelPrologueDiagnosticWave*w,MarvelPrologueBlockWavePart k,const MarvelCookedRoleField*r){
 Fixture*f=u;assert(b==f->b&&f->cameo==1&&at<2&&b->source_waves.count==at&&w==b->source_wave_objects[at]&&k==f->waves[at]+1);
 if(at)assert(f->waves[0]==MPBW_ADD&&w!=b->source_wave_objects[0]);
 if(k==MPBW_GROUP_CTOR)assert(!r&&!w->wave.difficulty&&!w->ctor_group.id.size&&!w->ctor_group.actual_group&&!w->ctor_group.typed_group);
 if(k==MPBW_BASE_READ)assert(!r&&w->wave.difficulty==7);
 if(k==MPBW_GROUP_READ){assert(r==b->layer->catalog->fields+b->typed->first_field+18+5*at&&w->wave.difficulty==7&&w->wave.delay==(at?0.f:1.f)&&!w->wave.threshold);w->read_group.id=r->value.text[0];}
 if(k==MPBW_ADD)assert(!r&& &w->ctor_group!=&w->read_group&&w->wave.group.id.data==w->read_group.id.data&&!w->wave.group.actual_group&&!w->wave.start_active&&!w->wave.disabled);
 ++f->waves[at];return true;
}
static void fault(void*u,MarvelProloguePhysicalCamBlock*b){Fixture*f=u;assert(b==f->b);++f->faults;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*bytes=malloc(n);assert(bytes&&fread(bytes,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){bytes,(size_t)n},&s)&&c.object_count==67);
 for(size_t i=0;i<c.object_count;++i)assert(marvel_prologue_diagnostic_camblock_row(&c,c.objects+i)==(i==5));
 MarvelStage01TypedActor*a=c.objects+5,save=*a;assert(!marvel_prologue_diagnostic_camblock_row(&c,&save));
 a->common.x=0;assert(!marvel_prologue_diagnostic_camblock_row(&c,a));*a=save;
 for(size_t i=0;i<25;++i){MarvelCookedRoleField*r=c.fields+a->first_field+i,old=*r;r->width^=1;assert(!marvel_prologue_diagnostic_camblock_row(&c,a));*r=old;}
 assert(marvel_prologue_diagnostic_camblock_row(&c,a));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=a,.emitted=5};
 MarvelProloguePhysicalData d={.typed=a,.game_object_template="",.scene_owner="",.member=6,.incarnation=9,.saveable=true};
 Fixture fit={0};MarvelPrologueCamBlockOps o={.ctx=&fit,.owns_source=owns,.read_base_source=read_base,.fault=fault,
  .diagnostic_ctor_part=part,.diagnostic_construct_base=base,.diagnostic_read_cameo=cameo,.diagnostic_wave_part=wave};
 MarvelPrologueLayerItem i={0};
 assert(marvel_product_prologue_camblock_construct(&fit.b,&l,&d,&o,&i));
 MarvelProloguePhysicalCamBlock*b=fit.b;
 assert(fit.ctor==MPBC_CAMEO&&fit.base==1&&fit.read==1&&fit.cameo==1&&fit.waves[0]==MPBW_ADD&&fit.waves[1]==MPBW_ADD);
 assert(b->native.obj.kind==OBJ_CAMBLOCK&&b->native.obj.active&&b->native.obj.startActive&&b->native.obj.disposed&&!b->native.obj.initialized&&b->native.obj.pos.x==2280&&b->native.obj.pos.y==8&&b->native.obj.initialPos.x==2280&&b->native.obj.initialPos.y==8);
 assert(b->never_unlock&&b->wave_count==2&&b->source_waves.count==2&&b->source_waves.capacity==4&&!b->state_count&&!b->initialized&&!b->resets&&!b->post_resets&&!b->waypoint&&!b->native.data&&!b->native.waves&&!b->native.endBlocks&&!b->native.groups&&!b->native.contentCount&&!b->wave_content.count&&!b->source_single.count&&!b->source_ends.count&&b->native.state==255);
 for(size_t j=0;j<2;++j){const MarvelPrologueDiagnosticWave*q=b->source_wave_objects[j];assert(q&&b->source_waves.items[j]==q&&q->wave.difficulty==7&&q->wave.delay==(j?0.f:1.f)&&!q->wave.group.actual_group&&!q->wave.group.typed_group&&b->waves[j].group.id.data==q->read_group.id.data);}
 assert(marvel_product_prologue_camblock_set_game_object(b)&&marvel_product_prologue_camblock_set_empty_template(b)&&marvel_product_prologue_camblock_append(b)&&marvel_product_prologue_camblock_owns(b,&i));
 assert(scene->objectCount==1&&scene->levelCount==1&&scene->objects[0]==&b->native.obj&&!scene->camera&&!scene->map&&!scene->playerCount);
 float r;assert(!marvel_product_prologue_camblock_read_ratio(b,&r));assert(!marvel_product_prologue_camblock_init(b)&&fit.faults==1&&b->failed&&!b->initialized&&b->native.state==255);
 puts("actual typed row5, 66 other rows + 27 mutation/identity refusals; source #663/#9747 ctor order, base read, 2 independent WaveInfo / 4 GroupID identities, actual native append, Init/path refused; no wave/camera activation");
 for(size_t j=0;j<2;++j)free(b->source_wave_objects[j]);free(b->source_waves.items);free(b->waves);free(b->name);free(b);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(bytes);
}
