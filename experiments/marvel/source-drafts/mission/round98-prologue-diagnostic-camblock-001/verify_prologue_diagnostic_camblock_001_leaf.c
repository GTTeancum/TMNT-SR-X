/* Host-only exact original rows5/6 allocator/Read/append leaf fixture.
   Explicit callback fixture, not genuine R57 retained root or complete prefix. */
#include "marvel_product_prologue_camblock.h"
#include "marvel_prologue_diagnostic_camblock_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
 MarvelProloguePhysicalCamBlock*b;
 unsigned ctor,base,read,cameo,waves[6],faults;
 const MarvelPrologueDiagnosticBlockProfile*profile;
 const void*parts[MPBC_CAMEO+1];
} Fixture;
static bool owns(void*u,const MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,unsigned round){
 Fixture*f=u;assert(b&&b==f->b&&b->layer->diagnostic&&!b->layer->stage_owner&&!b->layer->scene_id&&!b->layer->stage_ticket);
 return !round&&(v==MARVEL_PROLOGUE_BLOCK_CTOR||v==MARVEL_PROLOGUE_BLOCK_APPEND)&&
  b->typed==b->layer->constructing_row&&marvel_prologue_diagnostic_camblock_profile(b->layer->catalog,b->typed)==f->profile;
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
 Fixture*f=u;assert(b==f->b&&f->cameo==1&&at<f->profile->wave_count&&b->source_waves.count==at&&w==b->source_wave_objects[at]&&k==f->waves[at]+1);
 if(at)assert(f->waves[at-1]==MPBW_ADD&&w!=b->source_wave_objects[at-1]);
 if(k==MPBW_GROUP_CTOR)assert(!r&&!w->wave.difficulty&&!w->ctor_group.id.size&&!w->ctor_group.actual_group&&!w->ctor_group.typed_group);
 if(k==MPBW_BASE_READ)assert(!r&&w->wave.difficulty==7);
 if(k==MPBW_GROUP_READ){assert(r==b->layer->catalog->fields+b->typed->first_field+18+5*at&&w->wave.difficulty==7&&w->wave.delay==f->profile->delays[at]&&!w->wave.threshold);w->read_group.id=r->value.text[0];}
 if(k==MPBW_ADD)assert(!r&& &w->ctor_group!=&w->read_group&&w->wave.group.id.data==w->read_group.id.data&&!w->wave.group.actual_group&&!w->wave.start_active&&!w->wave.disabled);
 ++f->waves[at];return true;
}
static void fault(void*u,MarvelProloguePhysicalCamBlock*b){Fixture*f=u;assert(b==f->b);++f->faults;}

static void construct_one(Fixture*f,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,MarvelPrologueCamBlockOps*o,MarvelPrologueLayerItem*i,const MarvelStage01TypedActor*a){
 f->profile=marvel_prologue_diagnostic_camblock_profile(l->catalog,a);assert(f->profile);
 l->constructing_row=a;l->emitted=f->profile->ordinal;
 *d=(MarvelProloguePhysicalData){.typed=a,.game_object_template="",.scene_owner="",.member=f->profile->ordinal+1,.incarnation=f->profile->ordinal+4,.saveable=true};
 *o=(MarvelPrologueCamBlockOps){.ctx=f,.owns_source=owns,.read_base_source=read_base,.fault=fault,
   .diagnostic_ctor_part=part,.diagnostic_construct_base=base,.diagnostic_read_cameo=cameo,.diagnostic_wave_part=wave};
 assert(marvel_product_prologue_camblock_construct(&f->b,l,d,o,i));MarvelProloguePhysicalCamBlock*b=f->b;
 assert(f->ctor==MPBC_CAMEO&&f->base==1&&f->read==1&&f->cameo==1);
 assert(b->native.obj.kind==OBJ_CAMBLOCK&&b->native.obj.active&&b->native.obj.startActive&&b->native.obj.disposed&&!b->native.obj.initialized&&b->native.obj.pos.x==f->profile->x&&b->native.obj.pos.y==8&&b->native.obj.initialPos.x==f->profile->x&&b->native.obj.initialPos.y==8);
 size_t n=f->profile->wave_count;
 assert(b->never_unlock==f->profile->never_unlock&&b->wave_count==n&&b->source_waves.count==n&&b->source_waves.capacity==(n<=4?4:8)&&
   !b->state_count&&!b->initialized&&!b->resets&&!b->post_resets&&!b->waypoint&&!b->native.data&&!b->native.waves&&!b->native.endBlocks&&!b->native.groups&&!b->native.contentCount&&!b->wave_content.count&&!b->source_single.count&&!b->source_ends.count&&b->native.state==255);
 for(size_t j=0;j<n;++j){const MarvelPrologueDiagnosticWave*q=b->source_wave_objects[j];assert(f->waves[j]==MPBW_ADD&&q&&b->source_waves.items[j]==q&&q->wave.difficulty==7&&q->wave.delay==f->profile->delays[j]&&!q->wave.group.actual_group&&!q->wave.group.typed_group&&b->waves[j].group.id.data==q->read_group.id.data&&marvel_cooked_string_equals(q->read_group.id,f->profile->groups[j]));}
 for(size_t j=n;j<b->source_waves.capacity;++j)assert(!b->source_waves.items[j]);
 assert(marvel_product_prologue_camblock_set_game_object(b)&&marvel_product_prologue_camblock_set_empty_template(b)&&marvel_product_prologue_camblock_append(b)&&marvel_product_prologue_camblock_owns(b,i));
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long size=ftell(f);rewind(f);void*bytes=malloc(size);assert(bytes&&fread(bytes,1,size,f)==(size_t)size&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){bytes,(size_t)size},&s)&&c.object_count==67);
 for(size_t i=0;i<c.object_count;++i){
  assert(marvel_prologue_diagnostic_camblock_row(&c,c.objects+i)==(i==5));
  assert(marvel_prologue_diagnostic_camblock_row6(&c,c.objects+i)==(i==6));
  assert((marvel_prologue_diagnostic_camblock_profile(&c,c.objects+i)!=NULL)==(i==5||i==6));
 }
 MarvelStage01TypedActor*a=c.objects+6,save=*a;assert(!marvel_prologue_diagnostic_camblock_row6(&c,&save));
 a->common.x=2280;assert(!marvel_prologue_diagnostic_camblock_row6(&c,a));*a=save;
 for(size_t i=0;i<45;++i){MarvelCookedRoleField*r=c.fields+a->first_field+i,old=*r;r->width^=1;assert(!marvel_prologue_diagnostic_camblock_row6(&c,a));*r=old;}
 MarvelCookedRoleField*g=c.fields+a->first_field+18,original=*g;g->value.text[0]=(g+5)->value.text[0];assert(!marvel_prologue_diagnostic_camblock_row6(&c,a));*g=original;
 MarvelCookedRoleField*dly=c.fields+a->first_field+21,old=*dly;dly->value.floatv[0]=1;assert(!marvel_prologue_diagnostic_camblock_row6(&c,a));*dly=old;
 assert(marvel_prologue_diagnostic_camblock_row6(&c,a));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 /* Explicit isolated host callback fixture: only two actual typed class
    bodies allocated/appended, NOT diagnostic full source prefix or root. */
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT};
 Fixture fits[2]={0};MarvelProloguePhysicalData data[2]={0};MarvelPrologueCamBlockOps ops[2]={0};MarvelPrologueLayerItem items[2]={0};
 for(size_t j=0;j<2;++j)construct_one(fits+j,&l,data+j,ops+j,items+j,c.objects+5+j);
 MarvelProloguePhysicalCamBlock*b=fits[0].b,*q=fits[1].b;assert(b!=q&&b->data!=q->data&&b->data->member!=q->data->member&&b->data->incarnation!=q->data->incarnation);
 assert(&b->source_fsm!=&q->source_fsm&&b->source_waves.items!=q->source_waves.items&&b->waves!=q->waves);
 for(size_t i=0;i<2;++i)for(size_t j=0;j<6;++j){assert(b->source_wave_objects[i]!=q->source_wave_objects[j]);assert(&b->source_wave_objects[i]->ctor_group!=&q->source_wave_objects[j]->ctor_group);assert(&b->source_wave_objects[i]->read_group!=&q->source_wave_objects[j]->read_group);}
 assert(scene->objectCount==2&&scene->levelCount==2&&scene->objects[0]==&b->native.obj&&scene->objects[1]==&q->native.obj&&!scene->camera&&!scene->map&&!scene->playerCount);
 for(size_t j=0;j<2;++j){MarvelProloguePhysicalCamBlock*x=fits[j].b;float r;assert(!marvel_product_prologue_camblock_read_ratio(x,&r));assert(!marvel_product_prologue_camblock_init(x)&&fits[j].faults==1&&x->failed&&!x->initialized&&x->native.state==255);}
 puts("actual two distinct authored CameraBlocks, row6 66 other rows +49 mutation/identity refusals, 8 WaveInfo/16 GroupID source objects, row5 capacity4 and row6 capacity8, true native allocator/append2, no Init/path/group/camera");
 for(size_t j=0;j<2;++j){MarvelProloguePhysicalCamBlock*x=fits[j].b;for(size_t k=0;k<x->wave_count;++k)free(x->source_wave_objects[k]);free(x->source_waves.items);free(x->waves);free(x->name);free(x);}
 free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(bytes);
}
