/* Isolated host C fixture, actual original typed data and real native
   sceneObjectsAlloc/sceneAdd only. Mock source scope/base callbacks are
   explicitly test-only; not a mounted Prologue scene or gameplay. */
#include "marvel_product_prologue_camera.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
typedef struct Fixture { MarvelProloguePathActor *spawn,*waypoint; MarvelProloguePhysicalCamera *camera; } Fixture;
static bool gate(void*x,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){(void)x;return p&&v>0;}
static bool base(void*x,MarvelProloguePathActor*p,MarvelProloguePathVisit v,float dt,SceneObject*s,int m,const void*a){(void)x;(void)dt;(void)s;(void)m;(void)a;if(v==MARVEL_PROLOGUE_PATH_INIT){p->native.initialized=true;p->native.disposed=false;p->native.initialPos=p->native.pos;}return true;}
static bool prefix(void*x,MarvelProloguePathActor*p){(void)x;const MarvelCookedObjectPrefix*a=&p->typed->common;p->native.pos=(Vec3){a->x,a->y,a->z};p->native.startActive=a->starts_active;return true;}
static bool editor(void*x,const MarvelProloguePathActor*p,bool*out){(void)x;(void)p;*out=false;return true;}
static bool count(void*x,const MarvelProloguePathActor*p,size_t*out){Fixture*f=x;assert(p==f->spawn);*out=1;return true;}
static bool row(void*x,const MarvelProloguePathActor*p,size_t index,MarvelProloguePathActor**out){Fixture*f=x;assert(p==f->spawn&&index==0);*out=f->spawn;return true;}
static void fault(void*x,MarvelProloguePathActor*p){(void)x;(void)p;assert(!"unexpected fixture failure");}
/* Explicit host fixture authority: only ctor/append/Init, no Scene camera
 enabling, selection, source runtime frame, or camera block/spawn behavior. */
static bool camera_gate(void*x,const MarvelProloguePhysicalCamera*c,MarvelPrologueCameraVisit v,unsigned r){Fixture*f=x;return c==f->camera&&!r&&(v==MARVEL_PROLOGUE_CAMERA_CTOR||v==MARVEL_PROLOGUE_CAMERA_APPEND||v==MARVEL_PROLOGUE_CAMERA_INIT);}
static bool camera_base(void*x,MarvelProloguePhysicalCamera*c,MarvelPrologueCameraVisit v,float dt,SceneObject*s,int m,const void*p){(void)x;(void)dt;(void)s;(void)m;(void)p;if(v==MARVEL_PROLOGUE_CAMERA_INIT){assert(c->waypoint&&!c->waypoint->native.initialized);c->native.obj.initialized=true;c->native.obj.disposed=false;}return true;}
static bool camera_prefix(void*x,MarvelProloguePhysicalCamera*c){(void)x;const MarvelCookedObjectPrefix*a=&c->typed->common;c->native.obj.startActive=a->starts_active;return marvel_product_prologue_camera_set_position(c,(Vec3){a->x,a->y,a->z});}
static bool camera_editor(void*x,const MarvelProloguePhysicalCamera*c,bool*out){(void)x;(void)c;*out=false;return true;}
static bool camera_size(void*x,const MarvelProloguePhysicalCamera*c,float*w,float*h){(void)x;(void)c;*w=480;*h=270;return true;}
static bool camera_cheat(void*x,const MarvelProloguePhysicalCamera*c,int*out){(void)x;(void)c;*out=0;return true;}
static bool camera_speed(void*x,const MarvelProloguePhysicalCamera*c,float*out){(void)x;(void)c;*out=1;return true;}
static bool query_count(void*x,const MarvelProloguePhysicalCamera*c,MarvelPrologueCameraQuery q,size_t*out){Fixture*f=x;assert(c==f->camera);if(q!=MARVEL_PROLOGUE_QUERY_WAYPOINT)return false;*out=1;return true;}
static bool query_item(void*x,const MarvelProloguePhysicalCamera*c,MarvelPrologueCameraQuery q,size_t k,SceneObject**out){Fixture*f=x;assert(c==f->camera&&q==MARVEL_PROLOGUE_QUERY_WAYPOINT&&!k);*out=&f->waypoint->native;return true;}
static bool path_actor(void*x,const MarvelProloguePhysicalCamera*c,SceneObject*o,MarvelProloguePathActor**out){Fixture*f=x;assert(c==f->camera&&o==&f->waypoint->native);*out=f->waypoint;return true;}
static bool no_cut(void*x,const MarvelProloguePhysicalCamera*c,SceneObject*o,bool*out){(void)x;(void)c;(void)o;(void)out;return false;}
static bool no_trigger(void*x,const MarvelProloguePhysicalCamera*c,CamBlock*b,int*i){(void)x;(void)c;(void)b;(void)i;return false;}
static bool no_wave(void*x,const MarvelProloguePhysicalCamera*c,CamBlock*b,size_t*n){(void)x;(void)c;(void)b;(void)n;return false;}
static bool no_wave0(void*x,const MarvelProloguePhysicalCamera*c,CamBlock*b,bool*v){(void)x;(void)c;(void)b;(void)v;return false;}
static bool no_setup(void*x,MarvelProloguePhysicalCamera*c,CamBlock*b){(void)x;(void)c;(void)b;return false;}
static bool no_ratio(void*x,const MarvelProloguePhysicalCamera*c,CamBlock*b,float*v){(void)x;(void)c;(void)b;(void)v;return false;}
static bool bounds(void*x,const MarvelProloguePhysicalCamera*c,MarvelOriginalGameCameraBoundaries*out){(void)x;(void)c;*out=(MarvelOriginalGameCameraBoundaries){0};return true;}
static bool pos(void*x,MarvelProloguePhysicalCamera*c,Vec3 p,bool dirty){(void)x;(void)dirty;c->native.obj.pos=p;return true;}
static bool no_forced(void*x,const MarvelProloguePhysicalCamera*c,Vec3*v){(void)x;(void)c;(void)v;return false;}
static bool no_scene(void*x,const MarvelProloguePhysicalCamera*c,unsigned*v){(void)x;(void)c;(void)v;return false;}
static bool no_tail(void*x,MarvelProloguePhysicalCamera*c,Vec3 p,unsigned i){(void)x;(void)c;(void)p;(void)i;return false;}
static bool no_seq(void*x,MarvelProloguePhysicalCamera*c,SceneObject*s,CamBlock**b){(void)x;(void)c;(void)s;(void)b;return false;}
static bool no_fader(void*x,MarvelProloguePhysicalCamera*c,bool v){(void)x;(void)c;(void)v;return false;}
static bool no_list(void*x,MarvelProloguePhysicalCamera*c,MarvelPrologueCameraList*l){(void)x;(void)c;(void)l;return false;}
static bool no_camera(void*x,MarvelProloguePhysicalCamera*c){(void)x;(void)c;return false;}
static bool no_link(void*x,MarvelProloguePhysicalCamera*c,int i){(void)x;(void)c;(void)i;return false;}
static bool no_update(void*x,MarvelProloguePhysicalCamera*c,float dt){(void)x;(void)c;(void)dt;return false;}
static bool no_target(void*x,const MarvelProloguePhysicalCamera*c,SceneObject*s){(void)x;(void)c;(void)s;return false;}
static void camera_fault(void*x,MarvelProloguePhysicalCamera*c){(void)x;(void)c;assert(!"unexpected camera fixture failure");}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 const MarvelStage01TypedActor*camera=c.objects+2;assert(camera->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&camera->common.starts_active);
 const MarvelCookedRoleField*q=marvel_stage01_typed_scalar(&c,camera,"BeatEmUpCamera","PermitCameraBoundCollisions"),*r=marvel_stage01_typed_scalar(&c,camera,"BeatEmUpCamera","ScreenYNavigatableEstateFromBottom");
 assert(q&&q->kind==MARVEL_ROLE_BOOL&&q->value.flag&&r&&r->kind==MARVEL_ROLE_F32&&r->value.floatv[0]==.6f);
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT};
 Fixture fixture={0};MarvelProloguePathOps ops={.ctx=&fixture,.owns_source=gate,.base_visit=base,.read_base_source=prefix,.read_editor=editor,.read_spawn_count=count,.read_spawn=row,.fault=fault};
 MarvelPrologueCameraOps camera_ops={.ctx=&fixture,.owns_source=camera_gate,.base_visit=camera_base,.read_base_source=camera_prefix,.read_editor=camera_editor,.read_render_size=camera_size,.read_game_resolution=camera_size,.read_cheat7=camera_cheat,.read_speed_ratio=camera_speed,.query_count=query_count,.query_item=query_item,.path_actor=path_actor,.read_cutscene_start_active=no_cut,.read_cutscene_takeover=no_cut,.read_cutscene_moves_on_start=no_cut,.read_block_trigger=no_trigger,.read_block_wave_count=no_wave,.read_block_wave0_active=no_wave0,.setup_starting_cutscene=no_setup,.read_block_ratio=no_ratio,.position_boundaries=bounds,.store_position_dirty=pos,.read_scene_offset=camera_size,.read_forced_spawn=no_forced,.read_scene_id=no_scene,.forced_spawn_tail=no_tail,.sequencer_first_block=no_seq,.fader_write=no_fader,.clear_target_refs=no_list,.release_private_list=no_list,.invalidate=no_camera,.camera_list_contains=camera_editor,.camera_list_add=no_camera,.camera_list_remove=no_camera,.read_actual_active_scene=camera_editor,.link_message=no_link,.virtual_tail=camera_base,.update_position_follow=no_update,.owns_target=no_target,.read_force_reset_single_target=camera_editor,.fault=camera_fault};
 MarvelProloguePhysicalData camdata={.typed=c.objects+2,.game_object_template="",.scene_owner="",.member=3,.incarnation=1,.saveable=true};
 MarvelPrologueLayerItem ci={0};l.constructing_row=camdata.typed;
 assert(marvel_product_prologue_camera_construct(&fixture.camera,&l,&camdata,&camera_ops,&ci)&&marvel_product_prologue_camera_set_game_object(fixture.camera)&&marvel_product_prologue_camera_set_empty_template(fixture.camera)&&marvel_product_prologue_camera_append(fixture.camera)&&marvel_product_prologue_camera_owns(fixture.camera,&ci));
 assert(fixture.camera->screen_bottom==.6f&&fixture.camera->permit_bound_collisions&&fixture.camera->start_faded_out&&fixture.camera->motion.force_reset&&fixture.camera->motion.zoom==1&&fixture.camera->targets.count==0&&scene->camera==NULL);
 MarvelProloguePhysicalData d[2]={{.typed=c.objects+3,.game_object_template="",.scene_owner="",.member=4,.incarnation=1,.saveable=true},{.typed=c.objects+4,.game_object_template="",.scene_owner="",.member=5,.incarnation=1,.saveable=true}};
 MarvelPrologueLayerItem i={0};l.constructing_row=d[0].typed;
 assert(marvel_product_prologue_path_construct(&fixture.waypoint,&l,&d[0],&ops,&i));
 assert(marvel_product_prologue_path_set_game_object(fixture.waypoint)&&marvel_product_prologue_path_set_empty_template(fixture.waypoint)&&marvel_product_prologue_path_append(fixture.waypoint)&&marvel_product_prologue_path_owns(fixture.waypoint,&i));
 l.constructing_row=d[1].typed;assert(marvel_product_prologue_path_construct(&fixture.spawn,&l,&d[1],&ops,&i));assert(marvel_product_prologue_path_set_game_object(fixture.spawn)&&marvel_product_prologue_path_set_empty_template(fixture.spawn)&&marvel_product_prologue_path_append(fixture.spawn)&&marvel_product_prologue_path_owns(fixture.spawn,&i));
 assert(scene->objectCount==3&&scene->levelCount==3&&fixture.spawn->player_index==-1&&fixture.waypoint->count==2);
 l.phase=MARVEL_PROLOGUE_LAYER_INIT;
 assert(marvel_product_prologue_camera_init(fixture.camera)&&fixture.camera->waypoint==fixture.waypoint&&scene->camera==NULL);
 assert(marvel_product_prologue_path_visit(fixture.waypoint,MARVEL_PROLOGUE_PATH_INIT,0,NULL,0,NULL)&&marvel_product_prologue_path_visit(fixture.spawn,MARVEL_PROLOGUE_PATH_INIT,0,NULL,0,NULL));
 assert(fixture.waypoint->allow_go&&fixture.waypoint->length==2310.f&&fixture.waypoint->segment_count==1&&fixture.waypoint->segments[0].startRatio==0.f&&fixture.waypoint->segments[0].endRatio==1.f&&fixture.waypoint->segments[0].dirX==1.f&&fixture.waypoint->segments[0].dirY==0.f);
 assert(fixture.spawn->player_index==0&&fixture.spawn->native.pos.x==56&&fixture.spawn->native.pos.y==216);
 float x,y,ratio;int dir;
 assert(marvel_product_prologue_camera_flat_point(fixture.waypoint,56,216,&x,&y,&ratio,&dir)&&x==250&&y==144&&ratio==0&&dir==1);
 assert(marvel_product_prologue_camera_flat_point(fixture.waypoint,1405,128,&x,&y,&ratio,&dir)&&x==1405&&y==144&&ratio==.5f&&dir==1);
 assert(marvel_product_prologue_camera_flat_point(fixture.waypoint,3000,200,&x,&y,&ratio,&dir)&&x==2560&&y==144&&ratio==1&&dir==1);
 printf("Actual row2 camera permit=1 bottom=%g; isolated actual rows3/4 source points/path length=%.0f and source Init PlayerIndex0; physical host sceneAdd3/camera ctor+Init; flat mode1 actual source endpoint/middle PASS\n",r->value.floatv[0],fixture.waypoint->length);
 free(fixture.camera->group_positions);free(fixture.camera->group_far);free(fixture.camera->group_near);free(fixture.camera->debug_weighted);free(fixture.camera->name);free(fixture.camera);free(fixture.waypoint->segments);free(fixture.waypoint->points);free(fixture.waypoint->name);free(fixture.spawn->name);free(fixture.waypoint);free(fixture.spawn);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
