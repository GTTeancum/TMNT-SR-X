/* Isolated host C fixture, actual original typed data and real native
   sceneObjectsAlloc/sceneAdd only. Mock source scope/base callbacks are
   explicitly test-only; not a mounted Prologue scene or gameplay. */
#include "marvel_product_prologue_camera_cinematic.h"
#include "marvel_prologue_cinematic_identity.h"
/* Reuse source-only R94 host fixture callbacks, not live native providers. */
#define main prior_tutorial_fixture_main
#define Fixture TutorialFixture
#include "verify_prologue_tutorial01.c"
#undef Fixture
#undef main
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
typedef struct Fixture { MarvelProloguePathActor *spawn,*waypoint; MarvelProloguePhysicalCamera *camera; unsigned resolution_reads; } Fixture;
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
static bool camera_size(void*x,const MarvelProloguePhysicalCamera*c,float*w,float*h){Fixture*f=x;(void)c;++f->resolution_reads;*w=480;*h=270;return true;}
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

typedef struct CameraTutorialFixture { TutorialFixture tutorial; Fixture*camera; unsigned getters; bool released; } CameraTutorialFixture;
static bool registered_in_scene(void*u,const MarvelPrologueTutorial01*t,Scene*s,const SceneObject*b,uint64_t id){
 TutorialFixture*f=u;return t==&f->owner&&s==f->scene&&b==&t->actor->native.proxy.obj&&id==7&&b->index>=0&&b->index<s->objectCount&&s->objects[b->index]==b;
}
static bool release_owns_fixture(void*u,const MarvelProloguePhysicalCamera*c){
 CameraTutorialFixture*f=u;MarvelPrologueTutorial01*t=&f->tutorial.owner;
 return f->camera->camera==c&&t->phase==MPT_UNLOCK16&&t->actor&&c->native.cutscene==&t->actor->native.proxy.obj&&t->actor->authored.takeover&&
    marvel_prologue_tutorial01_owns_message(t,16,NULL,false,0,t->message_occurrence);
}
static bool release_getter_fixture(void*u,const MarvelProloguePhysicalCamera*c,unsigned n,MarvelPrologueCameraGetter g){
 CameraTutorialFixture*f=u;assert(release_owns_fixture(u,c));assert(n==f->getters/4&&g==1+f->getters%4);++f->getters;return true;
}
static bool camera_fixture_message(void*u,const MarvelPrologueTutorial01*t,unsigned id,SceneObject*sender,bool has,int32_t value){
 CameraTutorialFixture*f=u;assert(send_msg(&f->tutorial,t,id,sender,has,value));
 MarvelProloguePhysicalCamera*c=f->camera->camera;
 if(id==15){/* Test-only delivery binding, not actual global message receiver. */assert(sender);c->native.cutscene=sender;c->motion_native.takenOver=true;return true;}
 assert(id==16&&c->native.cutscene==&t->actor->native.proxy.obj);
 MarvelPrologueCameraReleaseOps ops={u,release_owns_fixture,release_getter_fixture};unsigned prior=f->camera->resolution_reads;
 assert(marvel_prologue_cinematic_camera_release(c,&ops)&&f->getters==8&&f->camera->resolution_reads==prior+1);
 assert(c->line_drag_ratio==-1&&c->motion_native.dragRatio==-1&&c->motion_native.dragSegment==3&&c->line_drag_segment==3);
 assert(c->path_pos[0]==1405&&c->path_pos[1]==144&&c->previous_on_path[0]==1405&&c->previous_on_path[1]==144&&c->motion_native.pathRatio==.5f&&c->motion_native.pathSpeed==0&&c->motion.horizontal_direction==1);
 /* Test-only caller mirrors remaining exact source pointer clear. */
 c->native.cutscene=NULL;c->motion_native.takenOver=false;f->released=true;return true;
}
static bool actual_controller_lifetime(void*u,const Scene*s,const SceneObject*b,uint64_t*out){
 CameraTutorialFixture*f=u;MarvelPrologueRoomCutscene*p=f->tutorial.owner.actor;
 if(!p||s!=f->tutorial.scene||b!=&p->native.proxy.obj||b->index<0||b->index>=s->objectCount||s->objects[b->index]!=b)return false;
 *out=p->incarnation;return true;
}
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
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

 /* Actual row24 CP constructor/source parser and native driver as R94.
    Same real host native Scene as row2 camera and real row3 waypoint. */
 CameraTutorialFixture f2={.tutorial={.decoded=bytes(argv[2]),.scene=scene},.camera=&fixture};
 l.phase=MARVEL_PROLOGUE_LAYER_EMIT;l.constructing_row=c.objects+24;
 MarvelPrologueTutorial01Ops to={.ctx=&f2,.owns_visit=owns,.owns_content=content,.read_actual_active=active,.owns_registered_actor=registered_in_scene,.read_authority=yes,.read_editor=no,.read_audio_initialized=yes,.read_source_start_log=source_log,.write_force_network_sync=sync,.send_actual_message=camera_fixture_message,.owns_audio_action=audio_owns,.sound_is_looped=loop,.sound_index=index_ref,.sound_play=play,.sound_playing=playing,.sound_stop=stop,.base_render=render,.render_fade=fade_render,.base_uninit=render};
 MarvelPrologueRoomCutsceneOps co={.ctx=&f2,.owns=cp_gate,.read_base=cp_read,.base_ctor=cp_ctor,.construct_fsm=cp_fsm,.construct_fade=cp_fade,.construct_error_delegate=cp_ctor,.load_cutscene=cp_load,.set_cutscene_player=cp_link,.base_visit=cp_visit,.fsm_init=cp_initfsm,.add_state=cp_state,.cutscene_init=cp_init,.cutscene_lock=cp_lock,.cutscene_reset=cp_reset,.fade_reset=cp_fade_reset,.editor=cp_no,.active_scene=cp_active,.forced_position=cp_forced,.request_spawner_disabled=cp_spawner,.debug_disable_start=cp_no,.set_active=cp_setactive,.authority=cp_yes,.start=cp_start,.set_state=cp_setstate,.fsm_tick=cp_tick,.fade_tick=cp_fade_tick,.render=cp_render,.uninit=cp_uninit};
 assert(marvel_prologue_tutorial01_prepare(&f2.tutorial.owner,&l,c.objects+24,&to));
 MarvelPrologueLayerItem cpitem={0};assert(marvel_prologue_room_cutscene_read(&l,c.objects+24,c.objects+24,25,7,&co,&cpitem));
 MarvelPrologueRoomCutscene*cp=(void*)cpitem.body;assert(marvel_prologue_tutorial01_bind_native_driver(&f2.tutorial.owner)&&marvel_prologue_room_cutscene_append(cp));
 assert(scene->objectCount==4&&scene->levelCount==4);
 MarvelSceneIdentitySlot slots[4]={0};uint64_t serial=0;MarvelSceneIdentityOwner ids={.ctx=&f2,.scene=scene,.slots=slots,.capacity=4,.serial=&serial,.read_lifetime=actual_controller_lifetime};
 MarvelSceneIdentity actual_id=0,verified=0;assert(marvel_scene_identity_bind(&ids,cpitem.body,&actual_id)&&actual_id&&marvel_prologue_cinematic_controller_identity(&ids,cpitem.body,cp->incarnation,&verified)&&verified==actual_id);
 assert(!marvel_prologue_cinematic_controller_identity(&ids,cpitem.body,cp->incarnation+1,&verified)&&!marvel_prologue_cinematic_controller_identity(&ids,&fixture.waypoint->native,cp->incarnation,&verified));

 l.phase=MARVEL_PROLOGUE_LAYER_INIT;assert(marvel_prologue_room_cutscene_init(cp));l.phase=MARVEL_PROLOGUE_LAYER_RESET;assert(marvel_prologue_room_cutscene_reset(cp));
 assert(marvel_product_prologue_camera_set_position(fixture.camera,(Vec3){1165,9,0}));
 fixture.camera->motion_native.pathSpeed=10;fixture.camera->motion_native.pathRatio=.2f;fixture.camera->line_drag_ratio=fixture.camera->motion_native.dragRatio=.2f;
 fixture.camera->motion_native.dragSegment=fixture.camera->line_drag_segment=3;
 const MarvelPrologueCameraReleaseOps bad={&f2,release_owns_fixture,release_getter_fixture};assert(!marvel_prologue_cinematic_camera_release(fixture.camera,&bad)&&fixture.camera->line_drag_ratio==.2f&&f2.getters==0);
 cpitem.body->vt->tick(cpitem.body,scene,1.f/60);assert(!cp->failed&&f2.released&&f2.getters==8&&!fixture.camera->native.cutscene&&f2.tutorial.count==4&&f2.tutorial.audio_playing);
 cpitem.body->vt->tick(cpitem.body,scene,1.f/60);assert(cp->native.state==2&&marvel_prologue_room_cutscene_uninit(cp));
 assert(!marvel_prologue_cinematic_camera_release(fixture.camera,&bad));
 assert(marvel_scene_identity_retire(&ids,cpitem.body,cp->incarnation)&&!marvel_prologue_cinematic_controller_identity(&ids,cpitem.body,cp->incarnation,&verified));
 puts("Actual CP native scene handle/lifetime lookup positive; wrong lifetime, wrong native actor and retired handle refused; no new fabricated Player.");

 puts("Actual original row2/3 + row24 program native fixture: source unlock release ordered 2x CenterPos=8 reads, GameResolution once, flat path(1405,144)/.5, old dragSegment unchanged; two unauthorized release calls refused. Callback fixture only, no actual source message bus/player.");
 free(cp->name);free(cp);free((void*)f2.tutorial.decoded.data);
 free(fixture.camera->group_positions);free(fixture.camera->group_far);free(fixture.camera->group_near);free(fixture.camera->debug_weighted);free(fixture.camera->name);free(fixture.camera);free(fixture.waypoint->segments);free(fixture.waypoint->points);free(fixture.waypoint->name);free(fixture.spawn->name);free(fixture.waypoint);free(fixture.spawn);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
