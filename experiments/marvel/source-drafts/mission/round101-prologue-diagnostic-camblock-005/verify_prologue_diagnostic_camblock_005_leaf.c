/* Host-only exact original rows3/5/6/7/8/9 source allocator/Read setter leaf fixture.
   Explicit callback fixture, not genuine R57 retained root or complete prefix. */
#include "marvel_product_prologue_camblock.h"
#include "marvel_prologue_diagnostic_camblock_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct {
 MarvelProloguePhysicalCamBlock*b;
 unsigned ctor,base,read,cameo,waves[9],faults,serializing,active,query,resolution;
 bool missing_source;MarvelProloguePathActor*path;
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
 Fixture*f=u;assert(b==f->b&&f->cameo==1&&b->diagnostic_path_complete&&f->resolution==3&&at<f->profile->wave_count&&b->source_waves.count==at&&w==b->source_wave_objects[at]&&k==f->waves[at]+1);
 if(at)assert(f->waves[at-1]==MPBW_ADD&&w!=b->source_wave_objects[at-1]);
 if(k==MPBW_GROUP_CTOR)assert(!r&&!w->wave.difficulty&&!w->ctor_group.id.size&&!w->ctor_group.actual_group&&!w->ctor_group.typed_group);
 if(k==MPBW_BASE_READ)assert(!r&&w->wave.difficulty==7);
 if(k==MPBW_GROUP_READ){assert(r==b->layer->catalog->fields+b->typed->first_field+18+5*at&&w->wave.difficulty==7&&w->wave.delay==f->profile->delays[at]&&w->wave.threshold==f->profile->thresholds[at]);w->read_group.id=r->value.text[0];}
 if(k==MPBW_ADD)assert(!r&& &w->ctor_group!=&w->read_group&&w->wave.group.id.data==w->read_group.id.data&&!w->wave.group.actual_group&&!w->wave.start_active&&!w->wave.disabled);
 ++f->waves[at];return true;
}
typedef struct PathFixture {MarvelProloguePathActor*p;unsigned lists,base,reads,points,adds,faults;const MarvelPrologueWaypointInfo*items[2];} PathFixture;
static bool path_source(void*u,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){
 PathFixture*f=u;return p==f->p&&p->layer->diagnostic&&(v==MARVEL_PROLOGUE_PATH_CTOR||v==MARVEL_PROLOGUE_PATH_APPEND);
}
static bool path_list(void*u,MarvelProloguePathActor*p,MarvelProloguePathCtorPart k,const MarvelProloguePathSourceList*l){
 PathFixture*f=u;assert(p==f->p&&k==++f->lists&&l==(k==MPPC_PATH_SEGMENT_LIST?&p->source_segments:&p->source_waypoints));
 assert(!p->native.active&&!p->native.disposed&&!p->native.name&&!p->allow_go&&!l->items&&!l->count&&!l->capacity);return true;
}
static bool path_ctor(void*u,MarvelProloguePathActor*p){
 PathFixture*f=u;assert(f->lists==2&&!f->base&&!p->native.active&&!p->native.disposed&&p->allow_go);
 p->native.active=p->native.startActive=true;p->native.name="";p->native.disposed=true;++f->base;return true;
}
static bool path_prefix(void*u,MarvelProloguePathActor*p){
 PathFixture*f=u;assert(f->base==1&&!f->reads&&p->native.disposed);
 p->native.name=p->name;p->native.pos=p->native.initialPos=(Vec3){p->typed->common.x,p->typed->common.y,p->typed->common.z};++f->reads;return true;
}
static bool path_point(void*u,MarvelProloguePathActor*p,size_t i,MarvelPrologueWaypointInfo*w,const MarvelCookedRoleField*xy,const MarvelCookedRoleField*t){
 PathFixture*f=u;assert(p==f->p&&f->reads==1&&i==f->points&&i==f->adds&&i<2&&!w->x&&!w->y&&!w->tolerance&&p->source_waypoints.count==i);
 assert(xy->value.floatv[0]==(i?2560.f:250.f)&&xy->value.floatv[1]==144.f&&!t->value.floatv[0]);
 f->items[i]=w;++f->points;return true;
}
static bool path_add(void*u,MarvelProloguePathActor*p,size_t i,MarvelPrologueWaypointInfo*w,MarvelProloguePathSourceList*l){
 PathFixture*f=u;assert(p==f->p&&f->points==i+1&&f->adds==i&&l==&p->source_waypoints&&l->count==i&&f->items[i]==w);
 assert(w->x==(i?2560.f:250.f)&&w->y==144&&!w->tolerance);++f->adds;return true;
}
static void path_fault(void*u,MarvelProloguePathActor*p){PathFixture*f=u;assert(p==f->p);++f->faults;}

/* Explicit host source callback fixture. These are not claimed as
   live retained R57 root getters or actual source type cache. */
static bool serializing(void*u,const MarvelProloguePhysicalCamBlock*b,bool*out){
 Fixture*f=u;assert(b==f->b&&b->diagnostic_path_attempted&&b->diagnostic_path_inflight&&!b->wave_count&&f->cameo==1&&b->trigger_point==f->profile->trigger_point&&!f->serializing++);
 if(f->missing_source)return false;*out=false;return true;
}
static bool active(void*u,const MarvelProloguePhysicalCamBlock*b,bool*out){
 Fixture*f=u;assert(b==f->b&&b->diagnostic_path_inflight&&f->serializing==1&&!f->active++&&f->path&&f->path->appended&&f->path->layer==b->layer);
 *out=true;return true;
}
static bool first(void*u,const MarvelProloguePhysicalCamBlock*b,MarvelProloguePathActor**out){
 Fixture*f=u;assert(b==f->b&&b->diagnostic_path_inflight&&f->active==1&&!f->query++&&!*out&&f->path&&f->path->appended&&!f->path->native.initialized&&!f->path->length&&!f->path->segments);
 *out=f->path;return true;
}
static bool resolution(void*u,const MarvelProloguePhysicalCamBlock*b,float*w,float*h){
 Fixture*f=u;assert(b==f->b&&b->diagnostic_path_inflight&&f->query==1&&f->resolution<3&&b->waypoint==f->path&&!b->wave_count);
 if(f->resolution==0)assert(b->midpoint_ratio==0.f);
 if(f->resolution==1)assert(b->path_min==1.f&&b->path_max==-1.f);
 ++f->resolution;*w=480;*h=270;return true;
}
static void fault(void*u,MarvelProloguePhysicalCamBlock*b){Fixture*f=u;assert(b==f->b);++f->faults;}

static bool construct_one(Fixture*f,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,MarvelPrologueCamBlockOps*o,MarvelPrologueLayerItem*i,const MarvelStage01TypedActor*a){
 f->profile=marvel_prologue_diagnostic_camblock_profile(l->catalog,a);assert(f->profile);
 l->constructing_row=a;l->emitted=f->profile->ordinal;
 *d=(MarvelProloguePhysicalData){.typed=a,.game_object_template="",.scene_owner="",.member=f->profile->ordinal+1,.incarnation=f->profile->ordinal+4,.saveable=true};
 *o=(MarvelPrologueCamBlockOps){.ctx=f,.owns_source=owns,.read_base_source=read_base,.fault=fault,
   .diagnostic_ctor_part=part,.diagnostic_construct_base=base,.diagnostic_read_cameo=cameo,.diagnostic_wave_part=wave,
   .read_serializing=serializing,.read_active_scene=active,.first_waypoint=first,.read_resolution=resolution};
 bool ok=marvel_product_prologue_camblock_construct(&f->b,l,d,o,i);MarvelProloguePhysicalCamBlock*b=f->b;
 if(f->missing_source){
  assert(!ok&&b&&b->failed&&b->diagnostic_path_attempted&&!b->diagnostic_path_complete&&!b->diagnostic_path_inflight&&
    f->serializing==1&&!f->active&&!f->query&&!f->resolution&&!b->wave_count&&!b->appended&&f->faults==1);
  return false;
 }
 assert(ok&&b->diagnostic_path_attempted&&b->diagnostic_path_complete&&!b->diagnostic_path_inflight&&f->serializing==1&&f->active==1&&f->query==1&&f->resolution==3&&b->waypoint==f->path);
 /* With explicit fixture source resolution480x270 and genuine raw row3
    points, positive walked distance divided by uninitialized Length=0.
    Source path ratios INF, #735 Min(1,+INF)=1 / Max(-1,+INF)=+INF. */
 assert(isinf(b->path_ratio)&&b->path_ratio>0&&isinf(b->midpoint_ratio)&&b->midpoint_ratio>0&&b->path_min==1.f&&isinf(b->path_max)&&b->path_max>0);
 /* Reproduce source IEEE single dot/div/multiply/add, not an exact
    integer center assertion (row8 projection legitimately rounds). */
 volatile float numerator=(f->profile->x+240.f-250.f)*2310.f,denominator=2310.f*2310.f;
 volatile float fraction=numerator/denominator,offset=2310.f*fraction;
 const float expected=250.f+offset;
 assert(b->path_position.x==expected&&b->path_position.y==144&&b->trigger_point==f->profile->trigger_point);
 assert(f->ctor==MPBC_CAMEO&&f->base==1&&f->read==1&&f->cameo==1);
 assert(b->native.obj.kind==OBJ_CAMBLOCK&&b->native.obj.active&&b->native.obj.startActive&&b->native.obj.disposed&&!b->native.obj.initialized&&b->native.obj.pos.x==f->profile->x&&b->native.obj.pos.y==8&&b->native.obj.initialPos.x==f->profile->x&&b->native.obj.initialPos.y==8);
 size_t n=f->profile->wave_count;
 assert(b->never_unlock==f->profile->never_unlock&&b->wave_count==n&&b->source_waves.count==n&&b->source_waves.capacity==(n<=4?4:n<=8?8:16)&&
   !b->state_count&&!b->initialized&&!b->resets&&!b->post_resets&&b->waypoint==f->path&&!b->native.data&&!b->native.waves&&!b->native.endBlocks&&!b->native.groups&&!b->native.contentCount&&!b->wave_content.count&&!b->source_single.count&&!b->source_ends.count&&b->native.state==255);
 for(size_t j=0;j<n;++j){const MarvelPrologueDiagnosticWave*q=b->source_wave_objects[j];assert(f->waves[j]==MPBW_ADD&&q&&b->source_waves.items[j]==q&&q->wave.difficulty==7&&q->wave.delay==f->profile->delays[j]&&q->wave.threshold==f->profile->thresholds[j]&&!q->wave.group.actual_group&&!q->wave.group.typed_group&&b->waves[j].group.id.data==q->read_group.id.data&&marvel_cooked_string_equals(q->read_group.id,f->profile->groups[j]));}
 for(size_t j=n;j<b->source_waves.capacity;++j)assert(!b->source_waves.items[j]);
 assert(marvel_product_prologue_camblock_set_game_object(b)&&marvel_product_prologue_camblock_set_empty_template(b)&&marvel_product_prologue_camblock_append(b)&&marvel_product_prologue_camblock_owns(b,i));return true;
}

int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long size=ftell(f);rewind(f);void*bytes=malloc(size);assert(bytes&&fread(bytes,1,size,f)==(size_t)size&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){bytes,(size_t)size},&s)&&c.object_count==67);
 for(size_t i=0;i<c.object_count;++i){
  assert(marvel_prologue_diagnostic_camblock_row(&c,c.objects+i)==(i==5));
  assert(marvel_prologue_diagnostic_camblock_row6(&c,c.objects+i)==(i==6));
  assert(marvel_prologue_diagnostic_camblock_row7(&c,c.objects+i)==(i==7));
  assert(marvel_prologue_diagnostic_camblock_row8(&c,c.objects+i)==(i==8));
  assert(marvel_prologue_diagnostic_camblock_row9(&c,c.objects+i)==(i==9));
  assert((marvel_prologue_diagnostic_camblock_profile(&c,c.objects+i)!=NULL)==(i==5||i==6||i==7||i==8||i==9));
 }
 MarvelStage01TypedActor*a=c.objects+9,save=*a;assert(!marvel_prologue_diagnostic_camblock_row9(&c,&save));
 a->common.x=1272;assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*a=save;
 a->common.id.identity[0]^=1;assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*a=save;
 a->common.name=(MarvelCookedBytes){(const uint8_t*)"CameraBlockTrigger_004",22};assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*a=save;
 for(size_t i=0;i<30;++i){MarvelCookedRoleField*r=c.fields+a->first_field+i,old=*r;r->width^=1;assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*r=old;}
 MarvelCookedRoleField*g=c.fields+a->first_field+18,original=*g;g->value.text[0]=(g+5)->value.text[0];assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*g=original;
 MarvelCookedRoleField*dly=c.fields+a->first_field+21,old=*dly;uint32_t bits;memcpy(&bits,&dly->value.floatv[0],sizeof bits);assert(bits==0x40400000U);
 dly->value.floatv[0]=.5f;assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*dly=old;
 MarvelCookedRoleField*trigger=c.fields+a->first_field+10,prior=*trigger;trigger->value.intv[0]=1;assert(!marvel_prologue_diagnostic_camblock_row9(&c,a));*trigger=prior;
 assert(marvel_prologue_diagnostic_camblock_row9(&c,a));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 /* Actual isolated native source Waypoint constructor/read, not a
    complete R57 prefix. No initialized segment or fabricated length. */
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=c.objects+3,.emitted=3};
 MarvelProloguePhysicalData pd={.typed=c.objects+3,.game_object_template="",.scene_owner="",.member=4,.incarnation=1,.saveable=true};
 PathFixture path={0};MarvelProloguePathOps po={.ctx=&path,.owns_source=path_source,.read_base_source=path_prefix,.fault=path_fault,
  .diagnostic_ctor_list=path_list,.diagnostic_construct_base=path_ctor,.diagnostic_read_waypoint=path_point,.diagnostic_add_waypoint=path_add};MarvelPrologueLayerItem pi={0};
 assert(marvel_product_prologue_path_construct(&path.p,&l,&pd,&po,&pi)&&marvel_product_prologue_path_set_game_object(path.p)&&marvel_product_prologue_path_set_empty_template(path.p)&&marvel_product_prologue_path_append(path.p));
 assert(path.p->count==2&&!path.p->length&&!path.p->segments&&!path.p->native.initialized);
 /* Actual missing getter at setter: no waves or native append. */
 Fixture miss={.path=path.p,.missing_source=true};MarvelProloguePhysicalData md={0};MarvelPrologueCamBlockOps mo={0};MarvelPrologueLayerItem mi={0};
 assert(!construct_one(&miss,&l,&md,&mo,&mi,c.objects+5)&&scene->objectCount==1);
 free(miss.b->name);free(miss.b);
 Fixture fits[5]={0};MarvelProloguePhysicalData data[5]={0};MarvelPrologueCamBlockOps ops[5]={0};MarvelPrologueLayerItem items[5]={0};
 for(size_t j=0;j<5;++j){fits[j].path=path.p;assert(construct_one(fits+j,&l,data+j,ops+j,items+j,c.objects+5+j));}
 for(size_t i=0;i<5;++i)for(size_t j=i+1;j<5;++j){
  MarvelProloguePhysicalCamBlock*b=fits[i].b,*q=fits[j].b;assert(b!=q&&b->data!=q->data&&b->data->member!=q->data->member);
  assert(&b->source_fsm!=&q->source_fsm&&b->source_waves.items!=q->source_waves.items&&b->waves!=q->waves);
  for(size_t k=0;k<b->wave_count;++k)for(size_t m=0;m<q->wave_count;++m)assert(b->source_wave_objects[k]!=q->source_wave_objects[m]);
 }
 assert(scene->objectCount==6&&scene->levelCount==6&&scene->objects[0]==&path.p->native&&!scene->camera&&!scene->map&&!scene->playerCount);
 for(size_t j=0;j<5;++j){MarvelProloguePhysicalCamBlock*x=fits[j].b;float r;assert(scene->objects[j+1]==&x->native.obj);assert(!marvel_product_prologue_camblock_read_ratio(x,&r));assert(!marvel_product_prologue_camblock_init(x)&&fits[j].faults==1&&x->failed&&!x->initialized&&x->native.state==255);}
 puts("actual raw Waypoint + 5 authored blocks, row9 66 other rows +37 mutation/identity refusals (including false _004), #693 setter all five including authored zeros, fixture raw Length0 IEEE +INF, missing getter stops BEFORE Wave Read/append, 24 WaveInfo/48 GroupID actual source objects, native append6 no Init/registry/activation");
 for(size_t j=0;j<5;++j){MarvelProloguePhysicalCamBlock*x=fits[j].b;for(size_t k=0;k<x->wave_count;++k)free(x->source_wave_objects[k]);free(x->source_waves.items);free(x->waves);free(x->name);free(x);}
 for(size_t j=0;j<2;++j)free(path.p->source_waypoints.items[j]);free(path.p->source_waypoints.items);free(path.p->points);free(path.p->name);free(path.p);
 free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(bytes);
}
