#include "marvel_prologue_diagnostic_reader.h"
#include "marvel_prologue_diagnostic_spawnpoint_source.h"
#include "marvel_prologue_diagnostic_camblock_source.h"
#include "marvel_product_source_singletons.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool fail(MarvelPrologueDiagnosticReader*r){if(r&&!r->failed){if(!r->failure)r->failure=MDR_SOURCE_OCCURRENCE;r->failed=true;r->ops->fault(r->ops->ctx,r);}return false;}
static bool live(const MarvelPrologueDiagnosticReader*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->scene&&r->scene->diagnostic&&r->scene->diagnostic_prefix_read&&r->content==r->scene->diagnostic_content&&r->catalog&&
   marvel_prologue_scene_content_owns_read(r->content,r->scene,r->catalog->accepted_scene)&&r->ops->owns_reader(r->ops->ctx,r);
}
static bool exact_row(const MarvelPrologueDiagnosticReader*r,const MarvelStage01TypedActor*a,size_t*index){
 if(!r||!a)return false;
 size_t i=0;for(;i<2;i++)if(a==r->catalog->objects+i)break;if(i==2)return false;
 const char*name=i?"Main00":"Main01",*key=i?"BG\\Prologue\\Main00":"BG\\Prologue\\Main01",*pri=i?"BG/Main Ground":"BG/Pit Ground";
 if(!a->is_texture||!a->common.starts_active||!marvel_cooked_string_equals(a->common.name,name)||!marvel_cooked_string_equals(a->common.render_priority,pri)||
    !marvel_cooked_string_equals(a->texture.texture_asset_path,key)||!marvel_cooked_string_equals(a->common.instance_properties,"Position,Name,RenderPriority,TexturePath,InstanceProperties"))return false;
 if(index)*index=i;return true;
}
static MarvelDiagnosticTextureSource*entry(MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalTexture*t,size_t*out){
 size_t i;if(!live(r)||!t||!exact_row(r,t->typed,&i)||t->layer!=&r->layer||r->textures[i].texture!=t||r->textures[i].data!=t->data)return NULL;
 if(out)*out=i;return r->textures+i;
}
static bool same_guid(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool new_component(MarvelPrologueDiagnosticReader*r,MarvelDiagnosticTextureSource*s,MarvelDiagnosticTextureSourceAllocation k,const void*p,uint64_t*out){
 return p&&out&&!*out&&r->ops->retain_source_component(r->ops->ctx,r,s,k,p,out)&&*out&&r->ops->owns_source_component(r->ops->ctx,r,s,k,p,*out);
}
static bool owns_source(void*u,const MarvelProloguePhysicalTexture*t,MarvelPrologueTextureVisit v){
 MarvelPrologueDiagnosticReader*r=u;size_t i;MarvelDiagnosticTextureSource*s=entry(r,t,&i);
 if(!s||(v!=MARVEL_PROLOGUE_TEXTURE_CTOR&&v!=MARVEL_PROLOGUE_TEXTURE_APPEND)||r->layer.phase!=MARVEL_PROLOGUE_LAYER_EMIT||r->layer.constructing_row!=t->typed||r->layer.emitted!=i||
    !r->ops->owns_gameobjectdata(r->ops->ctx,r,s->data))return false;
 return !s->actor_registered||r->ops->owns_native_texture_actor(r->ops->ctx,r,t,s->data->incarnation);
}
static bool construct_base(void*u,MarvelProloguePhysicalTexture*t){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=entry(r,t,NULL);
 if(!s||s->base_constructed||s->actor_registered||t->native.obj.disposed||!r->ops->retain_native_texture_actor(r->ops->ctx,r,t,s->data->incarnation)||
    !r->ops->owns_native_texture_actor(r->ops->ctx,r,t,s->data->incarnation))return false;
 s->actor_registered=true;
 /* #9330 actual GameObject2d ctor: HitsProcessed collection before
    Guid.NewGuid, first DateTime.Now then source RenderPriority and
    override RenderPriority allocations, ParisObject base #9685. */
 static const uint8_t empty[]="";
 s->texture_path=(MarvelCookedBytes){empty,0};memset(s->texture_color,255,4);memset(s->triggered_color,255,4);
 if(!new_component(r,s,MDTS_HITS,&s->hits,&s->hits.identity)||
    !r->ops->owns_guid_owner(r->ops->ctx,r,r->guid)||!marvel_source_new_guid(r->guid,&s->ctor_guid))return false;
 s->id=s->ctor_guid;
 if(!marvel_source_local_datetime_ticks(NULL,&s->ctor_disposed_time)||
    !new_component(r,s,MDTS_PRIORITY_CTOR,&s->ctor_priority,&s->ctor_priority.identity)||
    !new_component(r,s,MDTS_OVERRIDE_PRIORITY,&s->override_priority,&s->override_priority.identity))return false;
 s->saved_scope=3;s->source_focus=true;
 if(!new_component(r,s,MDTS_PROPERTIES_CTOR,&s->ctor_properties,&s->ctor_properties.identity)||
    !new_component(r,s,MDTS_CHILDREN,&s->children,&s->children.identity))return false;
 s->dirty=false;s->force_network_sync=true;s->send_reliable=false;
 /* #9358 actual Disposed=true, UnlinkAllMessages, Scene=null,
    Creator=null, DateTime.Now. Source _active remains true. */
 t->native.obj.disposed=true;
 if(!r->ops->unlink_original(r->ops->ctx,r,t,s->data->incarnation))return false;
 ++s->ctor_unlinks;s->source_scene=NULL;s->creator=NULL;
 if(!marvel_source_local_datetime_ticks(NULL,&s->set_disposed_time))return false;
 static const uint8_t background[]="Background";
 s->ctor_priority.id=(MarvelCookedBytes){background,sizeof background-1}; /* #17671 after base */
 s->base_constructed=true;return true;
}
static bool properties_count(MarvelDiagnosticSourceCollection*p,MarvelCookedBytes x,size_t expected){
 size_t start=0;for(size_t i=0;i<=x.size;i++)if(i==x.size||x.data[i]==','){
  if(p->count>=expected||expected>5||i==start)return false;
  p->values[p->count++]=(MarvelCookedBytes){x.data+start,i-start};start=i+1;
 }return p->count==expected;
}
static bool properties(MarvelDiagnosticSourceCollection*p,MarvelCookedBytes x){return properties_count(p,x,5);}
static bool read_base(void*u,MarvelProloguePhysicalTexture*t){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=entry(r,t,NULL);
 if(!s||!s->base_constructed||s->base_read||!t->native.obj.disposed||s->source_scene||
    !r->ops->read_original_object_base(r->ops->ctx,r,t,t->typed)||
    !new_component(r,s,MDTS_PROPERTIES_READ,&s->read_properties,&s->read_properties.identity)||!properties(&s->read_properties,t->typed->common.instance_properties))return false;
 /* #2285 InstanceProperties Split(',')/set; #1961 flat children
    count0 from strict accepted source, Id setter unregister(true)
    with Scene=null then authored Id, Name, Position (dirty/initial),
    actual RenderPriority source object Read, StartActive setter only. */
 s->id=(MarvelCookedGuid){0};s->id=t->typed->common.id;
 t->native.obj.name=t->name;
 Vec3 p={t->typed->common.x,t->typed->common.y,t->typed->common.z};
 if(p.x||p.y||p.z){t->native.obj.pos=p;t->native.obj.initialPos=p;s->dirty=true;}
 if(!new_component(r,s,MDTS_PRIORITY_READ,&s->read_priority,&s->read_priority.identity)||
    !r->ops->read_original_priority(r->ops->ctx,r,t,&s->read_priority,t->typed->common.render_priority))return false;
 s->read_priority.id=t->typed->common.render_priority;t->native.obj.startActive=t->typed->common.starts_active;
 s->base_read=true;return true;
}
static bool texture_load(void*u,MarvelProloguePhysicalTexture*t,MarvelCookedBytes key,MarvelPrologueTextureLease*out){
 MarvelPrologueDiagnosticReader*r=u;size_t i;MarvelDiagnosticTextureSource*s=entry(r,t,&i);
 if(!s||!s->base_read||s->path_loaded||!out||key.data!=t->typed->texture.texture_asset_path.data||key.size!=t->typed->texture.texture_asset_path.size)return false;
 /* Exact #1775 field setter order; source #17689 etc are literal
    backing stores. Actual TexturePath setter #17677 stores path
    BEFORE ShouldLoadFile and nested original source ContentManager. */
 const MarvelCookedTextureActor*x=&t->typed->texture;
 s->crop_pos[0]=x->crop_x;s->crop_pos[1]=x->crop_y;s->crop_size[0]=x->crop_w;s->crop_size[1]=x->crop_h;
 s->horizontal_flip=x->hflip;s->origin[0]=x->origin_x;s->origin[1]=x->origin_y;s->parallax[0]=x->parallax_x;s->parallax[1]=x->parallax_y;s->rotation=x->rotation;
 memcpy(s->texture_color,x->rgba,4);s->texture_path=key;
 if(!r->ops->load_original_texture(r->ops->ctx,r,t,key,out)||!out->source_texture||!out->native_texture||!out->lease||!out->source_generation||
    out->width!=(i?407u:2565u)||out->height!=288u||!r->ops->owns_original_texture(r->ops->ctx,r,t,out)){
  r->failure=MDR_TEXTURE_RESOURCE;r->blocked_ordinal=i;r->blocked_type=t->typed->type;return false;
 }
 s->path_loaded=true;
 /* Remaining source setters only AFTER TexturePath succeeded. */
 s->translucent=x->translucent;memcpy(s->triggered_color,x->triggered_rgba,4);s->vertical_flip=x->vflip;return true;
}
static bool texture_owns(void*u,const MarvelProloguePhysicalTexture*t,const MarvelPrologueTextureLease*l){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=entry(r,t,NULL);
 return s&&s->path_loaded&&l&&r->ops->owns_native_texture_actor(r->ops->ctx,r,t,s->data->incarnation)&&r->ops->owns_original_texture(r->ops->ctx,r,t,l);
}
/* Original source row2 BeatEmUpCamera. Only distinct diagnostic R57
 * concrete #839 reader, with actual same first two source predecessors. */
static bool exact_camera_row(const MarvelPrologueDiagnosticReader*r,const MarvelStage01TypedActor*a){
 if(!r||!r->catalog||a!=r->catalog->objects+2||a->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
 !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter")||
 !marvel_cooked_string_equals(a->common.name,"BeatEmUpCamera")||a->common.render_priority.size||
 !marvel_cooked_string_equals(a->common.instance_properties,"Name,InstanceProperties")||
 a->common.x||a->common.y||a->common.z||!a->common.starts_active)return false;
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(r->catalog,a,"BeatEmUpCamera","PermitCameraBoundCollisions"),
 *b=marvel_stage01_typed_scalar(r->catalog,a,"BeatEmUpCamera","ScreenYNavigatableEstateFromBottom");
 return f&&f->kind==MARVEL_ROLE_BOOL&&f->value.flag&&b&&b->kind==MARVEL_ROLE_F32&&b->width==1&&b->value.floatv[0]==.6f;
}
/* At each original layer emission the only possible native count is
 * the exact prior prefix, or one current physical append before the
 * original GameObjectData list Add. All earlier rows remain retained. */
static bool diagnostic_native_prefix_count(const MarvelPrologueDiagnosticReader*r){
 if(!r||!r->scene||!r->scene->scene)return false;
 const size_t limit=r->camblock_002_enabled?8:(r->camblock_001_enabled?7:(r->block_root?6:(r->spawnpoint_enabled?5:4)));
 if(r->layer.emitted>limit)return false;
 const Scene*s=r->scene->scene;size_t n=(size_t)s->objectCount;
 return s->objectCount>=0&&s->levelCount==s->objectCount&&n<=limit&&
 (n==r->layer.emitted||(r->layer.constructing_row==r->catalog->objects+r->layer.emitted&&n==r->layer.emitted+1));
}
static bool camera_retained(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamera*c){
 if(!live(r)||!r->camera_root||!c||r->camera.camera!=c||r->camera.data!=c->data||c->layer!=&r->layer||
 !exact_camera_row(r,c->typed)||r->texture_count!=2||!r->textures[0].texture||!r->textures[0].texture->appended||
 !r->textures[1].texture||!r->textures[1].texture->appended||!r->textures[0].path_loaded||!r->textures[1].path_loaded||
 r->wrappers[2]!=c->data||!r->ops->owns_gameobjectdata(r->ops->ctx,r,c->data))return false;
 if(!diagnostic_native_prefix_count(r)||r->scene->scene->camera||r->scene->scene->map||r->scene->collections[MPS_GAME_CAMERAS].count||
    (c->appended?(r->scene->scene->objectCount<3||r->scene->scene->levelCount<3||c->native.obj.index!=2||
      r->scene->scene->objects[2]!=&c->native.obj||r->scene->scene->level[2]!=&c->native.obj):
     (r->scene->scene->objectCount!=2||r->scene->scene->levelCount!=2))||
    (r->camera.actor_registered&&!r->camera_root->owns_native_camera(r->camera_root->ctx,r,c,c->data->incarnation)))return false;
 for(unsigned j=0;j<2;++j){
  const MarvelDiagnosticTextureSource*t=r->textures+j;
  if(!r->ops->owns_native_texture_actor(r->ops->ctx,r,t->texture,t->data->incarnation)||
     !r->ops->owns_original_texture(r->ops->ctx,r,t->texture,&t->texture->lease)||
     t->texture->native.obj.index!=(int)j||r->scene->scene->objects[j]!=&t->texture->native.obj)return false;
 }
 for(unsigned j=1;j<sizeof r->camera.components/sizeof r->camera.components[0];++j)
  if(r->camera.components[j]&&(!r->camera.component_ptr[j]||
     !r->camera_root->owns_component(r->camera_root->ctx,r,&r->camera,j,r->camera.component_ptr[j],r->camera.components[j])))return false;
 return true;
}
static bool camera_source(void*u,const MarvelProloguePhysicalCamera*c,MarvelPrologueCameraVisit v,unsigned round){
 MarvelPrologueDiagnosticReader*r=u;
 return camera_retained(r,c)&&!round&&!c->initialized&&!r->scene->scene->camera&&
 r->scene->scene->objectCount==2&&r->scene->scene->levelCount==2&&
 r->layer.phase==MARVEL_PROLOGUE_LAYER_EMIT&&r->layer.constructing_row==c->typed&&r->layer.emitted==2&&
 (v==MARVEL_PROLOGUE_CAMERA_CTOR||v==MARVEL_PROLOGUE_CAMERA_APPEND);
}
static bool camera_component(MarvelPrologueDiagnosticReader*r,unsigned k,const void*p,uint64_t*out){
 MarvelDiagnosticCameraSource*s=&r->camera;const MarvelDiagnosticCameraRootOps*o=r->camera_root;
 if(!p||!out||!k||k>MDTS_PRIORITY_READ+MPCC_FADER||s->components[k]||
 !o->retain_component(o->ctx,r,s,k,p,&s->components[k])||!s->components[k]||
 !o->owns_component(o->ctx,r,s,k,p,s->components[k]))return false;
 for(unsigned j=1;j<sizeof s->components/sizeof s->components[0];++j)
  if(j!=k&&(s->components[j]==s->components[k]||s->component_ptr[j]==p))return false;
 s->component_ptr[k]=p;*out=s->components[k];return true;
}
static bool camera_part(void*u,MarvelProloguePhysicalCamera*c,MarvelPrologueCameraCtorPart k,const void*p){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;const MarvelDiagnosticCameraRootOps*o=r->camera_root;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||k!=s->ctor_parts+1||k>MPCC_FADER)return false;
 if(k==MPCC_DEBUG){
  if(s->actor_registered||c->native.obj.disposed||!o->retain_native_camera(o->ctx,r,c,c->data->incarnation)||
     !o->owns_native_camera(o->ctx,r,c,c->data->incarnation))return false;
  s->actor_registered=true;
 }
 if(k==MPCC_FADER&&(!s->base_constructed||s->editor_reads!=1))return false;
 if(k!=MPCC_FADER){
  const MarvelPrologueCameraList*l=p;
  const void*expected[]={NULL,&c->debug,c->debug_weighted,c->group_positions,c->group_far,c->group_near,&c->targets};
  if(!l||p!=expected[k]||l->count||l->capacity||l->items)return false;
 }else if(p!=&c->fader||c->fader.state||c->fader.color[0]||c->fader.color[1]||c->fader.color[2]||c->fader.color[3]!=255)return false;
 uint64_t identity;
 if(!camera_component(r,MDTS_PRIORITY_READ+k,p,&identity))return false;
 ++s->ctor_parts;return true;
}
static bool camera_base_ctor(void*u,MarvelProloguePhysicalCamera*c){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;const MarvelDiagnosticCameraRootOps*o=r->camera_root;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!s->actor_registered||s->ctor_parts!=MPCC_TARGETS||s->base_constructed||c->native.obj.disposed)return false;
 c->native.obj.active=true;c->native.obj.startActive=true;
 if(!camera_component(r,MDTS_HITS,&s->hits,&s->hits.identity)||
 !r->ops->owns_guid_owner(r->ops->ctx,r,r->guid)||!marvel_source_new_guid(r->guid,&s->ctor_guid))return false;
 s->id=s->ctor_guid;
 if(!marvel_source_local_datetime_ticks(NULL,&s->ctor_disposed_time)||
 !camera_component(r,MDTS_PRIORITY_CTOR,&s->ctor_priority,&s->ctor_priority.identity)||
 !camera_component(r,MDTS_OVERRIDE_PRIORITY,&s->override_priority,&s->override_priority.identity))return false;
 s->saved_scope=3;s->source_focus=true;
 if(!camera_component(r,MDTS_PROPERTIES_CTOR,&s->ctor_properties,&s->ctor_properties.identity)||
 !camera_component(r,MDTS_CHILDREN,&s->children,&s->children.identity))return false;
 /* Base GameObject2d before actual virtual Disposed; original camera
    does NOT write a Background priority like TextureGameObject. */
 c->native.obj.name="";s->force_network_sync=true;
 c->native.obj.disposed=true;
 if(!o->unlink_original(o->ctx,r,c,c->data->incarnation))return false;
 ++s->ctor_unlinks;s->source_scene=NULL;s->creator=NULL;
 if(!marvel_source_local_datetime_ticks(NULL,&s->set_disposed_time))return false;
 s->base_constructed=true;return true;
}
static bool camera_editor(void*u,const MarvelProloguePhysicalCamera*c,bool*out){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!s->base_constructed||s->editor_reads>=2||!out||
 ((s->editor_reads==0&&s->ctor_parts!=MPCC_TARGETS)||(s->editor_reads==1&&s->ctor_parts!=MPCC_FADER)))return false;
 MarvelDiagnosticCameraGetter k=s->editor_reads?MDC_EDITOR_FADE:MDC_EDITOR_ZOOM;
 if(!r->camera_root->read_editor(r->camera_root->ctx,r,c,k,out)||*out)return false;
 ++s->editor_reads;return true;
}
static bool camera_renderer_present(void*u,const MarvelProloguePhysicalCamera*c,bool*out){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||s->editor_reads!=2||s->renderer_reads||!out||
 !r->camera_root->read_renderer(r->camera_root->ctx,r,c,MDC_RENDERER_TEST,out,NULL,NULL)||!*out)return false;
 ++s->renderer_reads;return true;
}
static bool camera_render_size(void*u,const MarvelProloguePhysicalCamera*c,float*w,float*h){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;bool present;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||s->renderer_reads!=1||!w||!h||
 !r->camera_root->read_renderer(r->camera_root->ctx,r,c,MDC_RENDERER_SIZE,&present,w,h)||!present)return false;
 ++s->renderer_reads;return true;
}
static bool camera_resolution(void*u,const MarvelProloguePhysicalCamera*c,float*w,float*h){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!s->base_constructed||s->base_read||s->renderer_reads!=2||
 s->resolution_reads>=2||!w||!h||!r->camera_root->read_resolution(r->camera_root->ctx,r,c,s->resolution_reads?MDC_RESOLUTION_Y:MDC_RESOLUTION_X,w,h))return false;
 ++s->resolution_reads;return true;
}
static bool camera_boundaries(void*u,const MarvelProloguePhysicalCamera*c,MarvelOriginalGameCameraBoundaries*out){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;const Scene*active=NULL;
 int cheat;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!out||s->resolution_reads!=2||s->boundary_reads||
 c->native.blockCount||r->scene->playfield||r->scene->scene->map||!c->motion.force_reset||
 !r->camera_root->read_cheat7(r->camera_root->ctx,r,c,MDC_CHEAT7,&cheat)||cheat!=0||
 !r->camera_root->read_active(r->camera_root->ctx,r,c,MDC_ACTIVE_TEST,&active)||active!=r->scene->scene||
 !r->camera_root->read_active(r->camera_root->ctx,r,c,MDC_ACTIVE_LOCK,&active)||active!=r->scene->scene)return false;
 /* #4126 actual camera block null -> base Clamp #12943. Read actual
    active scene EditorLockCamera. If true, actual third Active getter
    and actual Playfield null branch: no Offset/terrain lookup. */
 if(r->scene->editor_lock_camera&&
 (!r->camera_root->read_active(r->camera_root->ctx,r,c,MDC_ACTIVE_PLAYFIELD,&active)||active!=r->scene->scene))return false;
 *out=(MarvelOriginalGameCameraBoundaries){.editor_lock_camera=r->scene->editor_lock_camera};++s->boundary_reads;return true;
}
static bool camera_position(void*u,MarvelProloguePhysicalCamera*c,Vec3 p,bool dirty){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!s->boundary_reads||s->base_read||
 c->native.obj.pos.x||c->native.obj.pos.y||c->native.obj.pos.z||p.x||p.y||p.z||dirty)return false;
 /* Original #9385 sees exact same zero Position; no Dirty or InitialPosition write. */
 return true;
}
static bool camera_read_base(void*u,MarvelProloguePhysicalCamera*c){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticCameraSource*s=&r->camera;const MarvelDiagnosticCameraRootOps*o=r->camera_root;
 if(!camera_source(u,c,MARVEL_PROLOGUE_CAMERA_CTOR,0)||!s->base_constructed||s->base_read||
 s->ctor_parts!=MPCC_FADER||s->renderer_reads!=2||!c->native.obj.disposed||s->source_scene||
 !o->read_object_base(o->ctx,r,c,c->typed)||
 !camera_component(r,MDTS_PROPERTIES_READ,&s->read_properties,&s->read_properties.identity)||
 !properties_count(&s->read_properties,c->typed->common.instance_properties,2))return false;
 s->id=c->typed->common.id; /* #9345 actual old Scene null, no unregister */
 c->native.obj.name=c->name;
 if(!marvel_product_prologue_camera_set_position(c,(Vec3){0,0,0})||
 !camera_component(r,MDTS_PRIORITY_READ,&s->read_priority,&s->read_priority.identity)||
 !o->read_priority(o->ctx,r,c,&s->read_priority,c->typed->common.render_priority))return false;
 s->read_priority.id=c->typed->common.render_priority;
 c->native.obj.startActive=c->typed->common.starts_active;s->base_read=true;return true;
}
static void camera_fault(void*u,MarvelProloguePhysicalCamera*c){(void)c;(void)fail(u);}
/* Original row3 WaypointContainer source class. Shared path sidecar
 * layout reserved for later distinct row4 PlayerSpawnPoint admission. */
static bool exact_path_row(const MarvelPrologueDiagnosticReader*r,const MarvelStage01TypedActor*a,size_t*index){
 if(r&&r->spawnpoint_enabled&&marvel_prologue_diagnostic_spawnpoint_row(r->catalog,a)){if(index)*index=1;return true;}
 if(!r||!r->catalog||a!=r->catalog->objects+3||a->type!=MARVEL_COOKED_STAGE_WAYPOINTS||
 !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.WaypointContainerReadWriter")||
 !marvel_cooked_string_equals(a->common.name,"WaypointContainer")||a->common.render_priority.size||
 !marvel_cooked_string_equals(a->common.instance_properties,"Position,Name,Waypoints,InstanceProperties")||
 a->common.x||a->common.y!=208.f||a->common.z||!a->common.starts_active||a->field_count!=6)return false;
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(r->catalog,a,"WaypointContainer","AllowGoIndicator"),
 *n=marvel_stage01_typed_scalar(r->catalog,a,"WaypointContainer","Waypoints");
 if(!f||f->kind!=MARVEL_ROLE_BOOL||!f->value.flag||!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count!=2)return false;
 const MarvelCookedRoleField*b=r->catalog->fields+a->first_field;
 for(size_t i=0;i<2;++i){
  const MarvelCookedRoleField*xy=b+2+i*2,*t=xy+1;
  if(xy->depth!=1||t->depth!=1||strcmp(xy->owner,"WaypointInfo")||strcmp(t->owner,"WaypointInfo")||
   strcmp(xy->name,"Position")||strcmp(t->name,"Tolerance")||xy->kind!=MARVEL_ROLE_F32||t->kind!=MARVEL_ROLE_F32||xy->width!=2||t->width!=1||
   !xy->list[0]||!t->list[0]||strcmp(xy->list[0],"Waypoints")||strcmp(t->list[0],"Waypoints")||xy->index[0]!=i||t->index[0]!=i||
   xy->value.floatv[0]!=(i?2560.f:250.f)||xy->value.floatv[1]!=144.f||t->value.floatv[0])return false;
 }
 if(index)*index=0;return true;
}
static bool path_complete(const MarvelDiagnosticPathSource*s,const MarvelProloguePathActor*p,size_t k){
 if(!s||!p||!s->base_read||!s->actor_registered||!s->base_constructed||s->ctor_unlinks!=1||
    !p->native.disposed||p->native.initialized||s->source_scene||s->creator||!s->dirty||
    !same_guid(s->id,p->typed->common.id)||p->player_index!=-1||
    p->segments||p->segment_count||p->length)return false;
 if(k==1)return p->native.kind==OBJ_MARVEL_PLAYER_SPAWN_POINT&&!p->allow_go&&!s->ctor_lists&&
    !s->waypoint_reads&&!s->waypoint_adds&&!s->waypoint_objects[0]&&!s->waypoint_objects[1]&&
    !p->points&&!p->count&&!p->source_segments.items&&!p->source_segments.count&&!p->source_segments.capacity&&
    !p->source_waypoints.items&&!p->source_waypoints.count&&!p->source_waypoints.capacity&&
    !s->components[MDP_SEGMENT_LIST]&&!s->components[MDP_WAYPOINT_LIST]&&!s->components[MDP_WAYPOINT0]&&!s->components[MDP_WAYPOINT1]&&
    p->native.pos.x==56.f&&p->native.pos.y==216.f&&!p->native.pos.z&&
    p->native.initialPos.x==56.f&&p->native.initialPos.y==216.f&&!p->native.initialPos.z&&
    p->native.active&&p->native.startActive&&marvel_cooked_string_equals(s->read_priority.id,"Default");
 if(k||p->native.kind!=OBJ_MARVEL_WAYPOINT_CONTAINER||s->ctor_lists!=MPPC_PATH_WAYPOINT_LIST||
    s->waypoint_reads!=2||s->waypoint_adds!=2||!p->points||p->count!=2||
    p->source_waypoints.count!=2||!p->source_waypoints.items)return false;
 for(size_t j=0;j<2;++j){
  const MarvelPrologueWaypointInfo*w=s->waypoint_objects[j];
  if(!w||p->source_waypoints.items[j]!=w||w->x!=(j?2560.f:250.f)||w->y!=144.f||w->tolerance||
     p->points[j].x!=w->x||p->points[j].y!=w->y||p->points[j].tolerance!=w->tolerance)return false;
 }
 return true;
}
static const MarvelDiagnosticPathSource*path_retained(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePathActor*p,size_t*out){
 size_t k;
 if(!live(r)||!r->path_root||!p||!exact_path_row(r,p->typed,&k)||p->layer!=&r->layer||
 r->camera_count!=1||!r->camera.camera||!r->camera.camera->appended||!r->camera.base_read||
 !camera_retained(r,r->camera.camera)||!r->camera.actor_registered)return NULL;
 if(k==1&&(!r->paths[0].path||!r->paths[0].path->appended||
    !path_retained(r,r->paths[0].path,NULL)||!path_complete(r->paths,r->paths[0].path,0)))return NULL;
 const MarvelDiagnosticPathSource*s=r->paths+k;size_t ordinal=k+3;const Scene*native=r->scene->scene;
 if(s->path!=p||s->data!=p->data||r->wrappers[ordinal]!=p->data||!r->ops->owns_gameobjectdata(r->ops->ctx,r,p->data)||
 (p->appended?(native->objectCount<=(int)ordinal||native->levelCount<=(int)ordinal||p->native.index!=(int)ordinal||
 native->objects[ordinal]!=&p->native||native->level[ordinal]!=&p->native):(native->objectCount!=(int)ordinal||native->levelCount!=(int)ordinal))||
 (s->actor_registered&&!r->path_root->owns_native_path(r->path_root->ctx,r,p,p->data->incarnation)))return NULL;
 for(unsigned j=1;j<sizeof s->components/sizeof s->components[0];++j)
  if(s->components[j]&&(!s->component_ptr[j]||!r->path_root->owns_component(r->path_root->ctx,r,s,j,s->component_ptr[j],s->components[j])))return NULL;
 if(out)*out=k;return s;
}
static bool path_source(void*u,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){
 MarvelPrologueDiagnosticReader*r=u;size_t k;return path_retained(r,p,&k)&&!p->native.initialized&&!p->appended&&
 r->layer.phase==MARVEL_PROLOGUE_LAYER_EMIT&&r->layer.constructing_row==p->typed&&r->layer.emitted==k+3&&
 (v==MARVEL_PROLOGUE_PATH_CTOR||v==MARVEL_PROLOGUE_PATH_APPEND);
}
static bool path_component(MarvelPrologueDiagnosticReader*r,MarvelDiagnosticPathSource*s,unsigned k,const void*p,uint64_t*out){
 const MarvelDiagnosticPathRootOps*o=r->path_root;
 if(!p||!out||!k||k>MDP_WAYPOINT1||s->components[k]||!o->retain_component(o->ctx,r,s,k,p,&s->components[k])||!s->components[k]||
 !o->owns_component(o->ctx,r,s,k,p,s->components[k]))return false;
 for(unsigned j=1;j<sizeof s->components/sizeof s->components[0];++j)
  if(j!=k&&(s->components[j]==s->components[k]||s->component_ptr[j]==p))return false;
 if(s==r->paths+1)for(unsigned j=1;j<sizeof s->components/sizeof s->components[0];++j)
  if(r->paths[0].components[j]==s->components[k]||r->paths[0].component_ptr[j]==p)return false;
 s->component_ptr[k]=p;*out=s->components[k];return true;
}
static bool path_ctor_list(void*u,MarvelProloguePathActor*p,MarvelProloguePathCtorPart k,const MarvelProloguePathSourceList*l){
 MarvelPrologueDiagnosticReader*r=u;size_t i;
 if(!path_source(u,p,MARVEL_PROLOGUE_PATH_CTOR)||!exact_path_row(r,p->typed,&i)||!l||l->items||l->count||l->capacity)return false;
 MarvelDiagnosticPathSource*s=r->paths+i;const MarvelDiagnosticPathRootOps*o=r->path_root;
 if(p->typed->type!=MARVEL_COOKED_STAGE_WAYPOINTS||k!=s->ctor_lists+1||k>MPPC_PATH_WAYPOINT_LIST||
 l!=(k==MPPC_PATH_SEGMENT_LIST?&p->source_segments:&p->source_waypoints))return false;
 if(k==MPPC_PATH_SEGMENT_LIST){
  if(s->actor_registered||p->native.active||p->native.disposed||p->native.name||
     !o->retain_native_path(o->ctx,r,p,p->data->incarnation)||!o->owns_native_path(o->ctx,r,p,p->data->incarnation))return false;
  s->actor_registered=true;
 }
 uint64_t id;if(!path_component(r,s,MDTS_PRIORITY_READ+k,l,&id))return false;
 ++s->ctor_lists;return true;
}
static bool path_ctor_base(void*u,MarvelProloguePathActor*p){
 MarvelPrologueDiagnosticReader*r=u;size_t i;
 if(!path_source(u,p,MARVEL_PROLOGUE_PATH_CTOR)||!exact_path_row(r,p->typed,&i))return false;
 MarvelDiagnosticPathSource*s=r->paths+i;const MarvelDiagnosticPathRootOps*o=r->path_root;
 if(s->base_constructed||p->native.active||p->native.disposed||p->native.name||p->player_index!=-1)return false;
 if(i==0){
  if(!s->actor_registered||s->ctor_lists!=MPPC_PATH_WAYPOINT_LIST||!p->allow_go)return false;
 }else{
  if(s->actor_registered||s->ctor_lists||p->allow_go||p->native.kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT||
     !o->retain_native_path(o->ctx,r,p,p->data->incarnation)||!o->owns_native_path(o->ctx,r,p,p->data->incarnation))return false;
  s->actor_registered=true;
 }
 p->native.active=p->native.startActive=true;
 if(!path_component(r,s,MDTS_HITS,&s->hits,&s->hits.identity)||!r->ops->owns_guid_owner(r->ops->ctx,r,r->guid)||
 !marvel_source_new_guid(r->guid,&s->ctor_guid))return false;
 s->id=s->ctor_guid;
 if(!marvel_source_local_datetime_ticks(NULL,&s->ctor_disposed_time)||
 !path_component(r,s,MDTS_PRIORITY_CTOR,&s->ctor_priority,&s->ctor_priority.identity)||
 !path_component(r,s,MDTS_OVERRIDE_PRIORITY,&s->override_priority,&s->override_priority.identity))return false;
 s->saved_scope=3;s->source_focus=true;
 if(!path_component(r,s,MDTS_PROPERTIES_CTOR,&s->ctor_properties,&s->ctor_properties.identity)||
 !path_component(r,s,MDTS_CHILDREN,&s->children,&s->children.identity))return false;
 p->native.name="";s->force_network_sync=true;p->native.disposed=true;
 if(!o->unlink_original(o->ctx,r,p,p->data->incarnation))return false;
 ++s->ctor_unlinks;s->source_scene=NULL;s->creator=NULL;
 if(!marvel_source_local_datetime_ticks(NULL,&s->set_disposed_time))return false;
 s->base_constructed=true;return true;
}
static bool path_read_base(void*u,MarvelProloguePathActor*p){
 MarvelPrologueDiagnosticReader*r=u;size_t i;
 if(!path_source(u,p,MARVEL_PROLOGUE_PATH_CTOR)||!exact_path_row(r,p->typed,&i))return false;
 MarvelDiagnosticPathSource*s=r->paths+i;const MarvelDiagnosticPathRootOps*o=r->path_root;
 if(!s->base_constructed||s->base_read||!p->native.disposed||s->source_scene||
 !o->read_object_base(o->ctx,r,p,p->typed)||
 !path_component(r,s,MDTS_PROPERTIES_READ,&s->read_properties,&s->read_properties.identity)||
 !properties_count(&s->read_properties,p->typed->common.instance_properties,4))return false;
 s->id=p->typed->common.id;p->native.name=p->name;
 /* Actual #9385 original Position differs from zero, uninitialized:
    store Position, Dirty true, then actual InitialPosition. */
 Vec3 v={p->typed->common.x,p->typed->common.y,p->typed->common.z};
 if(v.x||v.y||v.z){p->native.pos=v;s->dirty=true;p->native.initialPos=v;}
 if(!path_component(r,s,MDTS_PRIORITY_READ,&s->read_priority,&s->read_priority.identity)||
 !o->read_priority(o->ctx,r,p,&s->read_priority,p->typed->common.render_priority))return false;
 s->read_priority.id=p->typed->common.render_priority;p->native.startActive=p->typed->common.starts_active;s->base_read=true;return true;
}
static bool path_read_waypoint(void*u,MarvelProloguePathActor*p,size_t at,MarvelPrologueWaypointInfo*w,const MarvelCookedRoleField*xy,const MarvelCookedRoleField*t){
 MarvelPrologueDiagnosticReader*r=u;size_t i;if(!path_source(u,p,MARVEL_PROLOGUE_PATH_CTOR)||!exact_path_row(r,p->typed,&i)||i!=0||at>=2||!w||w->x||w->y||w->tolerance)return false;
 MarvelDiagnosticPathSource*s=r->paths+i;
 if(!s->base_read||!p->allow_go||s->waypoint_reads!=at||s->waypoint_adds!=at||s->waypoint_objects[at]||
 xy!=r->catalog->fields+p->typed->first_field+2+at*2||t!=xy+1)return false;
 uint64_t id;
 if(!path_component(r,s,MDP_WAYPOINT0+at,w,&id)||
 !r->path_root->read_waypoint_base(r->path_root->ctx,r,p,at,w,xy,t))return false;
 s->waypoint_objects[at]=w;++s->waypoint_reads;return true;
}
static bool path_add_waypoint(void*u,MarvelProloguePathActor*p,size_t at,MarvelPrologueWaypointInfo*w,MarvelProloguePathSourceList*l){
 MarvelPrologueDiagnosticReader*r=u;size_t i;if(!path_source(u,p,MARVEL_PROLOGUE_PATH_CTOR)||!exact_path_row(r,p->typed,&i)||i!=0||at>=2||!w||l!=&p->source_waypoints)return false;
 MarvelDiagnosticPathSource*s=r->paths+i;
 if(s->waypoint_reads!=at+1||s->waypoint_adds!=at||s->waypoint_objects[at]!=w||l->count!=at||
 w->x!=(at?2560.f:250.f)||w->y!=144.f||w->tolerance||
 !r->path_root->read_waypoints(r->path_root->ctx,r,p,at,w,l))return false;
 ++s->waypoint_adds;return true;
}
static void path_fault(void*u,MarvelProloguePathActor*p){(void)p;(void)fail(u);}
static void texture_fault(void*u,MarvelProloguePhysicalTexture*t){(void)t;(void)fail(u);}
static bool layer_visit(void*u,const MarvelProductPrologueLayer*l,MarvelPrologueLayerVisit v,unsigned round){
 MarvelPrologueDiagnosticReader*r=u;return live(r)&&l==&r->layer&&v==MARVEL_PROLOGUE_LAYER_EMIT&&!round&&l->diagnostic&&!l->stage_owner&&!l->stage_ticket&&!l->scene_id;
}
static bool layer_count(void*u,const MarvelProductPrologueLayer*l,size_t*out){
 MarvelPrologueDiagnosticReader*r=u;return live(r)&&l==&r->layer&&marvel_prologue_scene_read_count(r->scene,l,out);
}
/* Row6 reuses the actual class, not row5's data or source object.
   All source reader proof remains current R57 diagnostic only. */
static const MarvelPrologueDiagnosticBlockProfile*block_profile(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b){
 if(!r||!r->block_root||!b)return NULL;
 const MarvelPrologueDiagnosticBlockProfile*p=marvel_prologue_diagnostic_camblock_profile(r->catalog,b->typed);
 return p&&(p->ordinal==5||(p->ordinal==6&&r->camblock_001_enabled)||(p->ordinal==7&&r->camblock_002_enabled))?p:NULL;
}
static const MarvelDiagnosticBlockSource*block_sidecar(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b){
 const MarvelPrologueDiagnosticBlockProfile*p=block_profile(r,b);
 return !p?NULL:(p->ordinal==5?&r->block:p->ordinal==6?&r->block_001:&r->block_002);
}
static bool block_complete(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b);
static bool block_retained(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b){
 const MarvelPrologueDiagnosticBlockProfile*p=block_profile(r,b);
 const MarvelDiagnosticBlockSource*s=block_sidecar(r,b);
 if(!live(r)||!r->spawnpoint_enabled||!p||!s||!b->data||!b->data->member||!b->data->incarnation||b->data->typed!=b->typed||
    s->block!=b||s->data!=b->data||b->layer!=&r->layer||b->ops!=&r->block_ops||
    r->path_count!=2||!r->paths[1].path||!r->paths[1].path->appended||
    !path_retained(r,r->paths[1].path,NULL)||!path_complete(r->paths+1,r->paths[1].path,1)||
    r->wrappers[p->ordinal]!=b->data||!r->ops->owns_gameobjectdata(r->ops->ctx,r,b->data))return false;
 /* Independent predecessor must still be complete and physically
    appended. No assumed row count, shared source identity or registry. */
 if(p->ordinal>5){
  const MarvelDiagnosticBlockSource*prior=p->ordinal==6?&r->block:&r->block_001;
  if(r->block_count<p->ordinal-5||!prior->block||!prior->block->appended||
     !block_complete(r,prior->block)||prior->data==s->data||prior->block==b||prior->data->member==s->data->member)return false;
 }
 const Scene*n=r->scene->scene;const int ordinal=(int)p->ordinal;
 if(b->appended?(n->objectCount<=ordinal||n->levelCount<=ordinal||b->native.obj.index!=ordinal||n->objects[ordinal]!=&b->native.obj||n->level[ordinal]!=&b->native.obj):
     (n->objectCount!=ordinal||n->levelCount!=ordinal))return false;
 if(s->actor_registered&&!r->block_root->owns_native_block(r->block_root->ctx,r,b,b->data->incarnation))return false;
 for(unsigned j=1;j<=MDB_WAVE5_GROUP_READ;++j)
  if(s->components[j]&&(!s->component_ptr[j]||!r->block_root->owns_component(r->block_root->ctx,r,s,j,s->component_ptr[j],s->components[j])))return false;
 return true;
}
static bool block_source(void*u,const MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,unsigned round){
 MarvelPrologueDiagnosticReader*r=u;const MarvelPrologueDiagnosticBlockProfile*p=block_profile(r,b);
 return !round&&p&&block_retained(r,b)&&!b->native.obj.initialized&&!b->appended&&
  r->layer.phase==MARVEL_PROLOGUE_LAYER_EMIT&&r->layer.constructing_row==b->typed&&r->layer.emitted==p->ordinal&&
  (v==MARVEL_PROLOGUE_BLOCK_CTOR||v==MARVEL_PROLOGUE_BLOCK_APPEND);
}
static bool block_component(MarvelPrologueDiagnosticReader*r,MarvelDiagnosticBlockSource*s,unsigned k,const void*p,uint64_t*out){
 const MarvelDiagnosticBlockRootOps*o=r->block_root;
 const MarvelPrologueDiagnosticBlockProfile*profile=block_profile(r,s->block);
 if(!profile||!p||!out||!k||k>=MDB_WAVE0+3*profile->wave_count||s->components[k]||
    !o->retain_component(o->ctx,r,s,k,p,&s->components[k])||!s->components[k]||
    !o->owns_component(o->ctx,r,s,k,p,s->components[k]))return false;
 for(unsigned j=1;j<=MDB_WAVE5_GROUP_READ;++j)
  if(j!=k&&(s->components[j]==s->components[k]||s->component_ptr[j]==p))return false;
 for(size_t i=0;i<2;++i)for(unsigned j=1;j<=MDP_WAYPOINT1;++j)
  if(r->paths[i].components[j]==s->components[k]||r->paths[i].component_ptr[j]==p)return false;
 if(s!=&r->block)for(unsigned j=1;j<=MDB_WAVE5_GROUP_READ;++j)
  if(r->block.components[j]==s->components[k]||r->block.component_ptr[j]==p)return false;
 if(s==&r->block_002)for(unsigned j=1;j<=MDB_WAVE5_GROUP_READ;++j)
  if(r->block_001.components[j]==s->components[k]||r->block_001.component_ptr[j]==p)return false;
 s->component_ptr[k]=p;*out=s->components[k];return true;
}
static bool block_ctor_part(void*u,MarvelProloguePhysicalCamBlock*b,MarvelPrologueBlockCtorPart k,const void*p){
 MarvelPrologueDiagnosticReader*r=u;if(!block_source(u,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 if(k!=s->ctor_parts+1||k>MPBC_CAMEO||b->native.obj.active||b->native.obj.disposed||b->native.obj.name)return false;
 const void*const parts[]={NULL,&b->source_fsm,&b->source_fsm.states,&b->wave_content,&b->post_reset_queue,&b->enemies_in_flight,&b->source_duplicates,&b->source_waves,&b->source_single,&b->source_ends,&b->source_ctor_cameo};
 if(p!=parts[k])return false;
 if(k==MPBC_FSM){
  if(s->actor_registered||b->source_fsm.current||b->source_fsm.next||b->source_fsm.previous||b->source_fsm.states.count||
    !o->retain_native_block(o->ctx,r,b,b->data->incarnation)||!o->owns_native_block(o->ctx,r,b,b->data->incarnation))return false;
  s->actor_registered=true;
 }else if(k==MPBC_FSM_STATES){
  if(p!=&b->source_fsm.states||b->source_fsm.states.entries||b->source_fsm.states.count||b->source_fsm.states.capacity)return false;
 }else if(k==MPBC_CAMEO){
  if(!same_guid(b->source_ctor_cameo,(MarvelCookedGuid){0}))return false;
 }else{
  const MarvelPrologueCameraList*l=p;if(l->items||l->count||l->capacity)return false;
 }
 if(k==MPBC_FSM_STATES&&(b->source_fsm.current!=255||b->source_fsm.next!=255||b->source_fsm.previous!=255||b->native.state!=255))return false;
 if(k==MPBC_FLIGHT&&(b->path_position.x||b->path_position.y||b->path_position.z))return false;
 uint64_t id;if(!block_component(r,s,MDTS_PRIORITY_READ+k,p,&id))return false;
 ++s->ctor_parts;return true;
}
/* #717 virtual Name setter (base ctor initial empty and cooked Read
   authored Name). #731 reads actual ContextManager.EditorMode; source
   noneditor literal return. Same real process singleton, no event. */
static bool block_name_editor(MarvelPrologueDiagnosticReader*r,MarvelProloguePhysicalCamBlock*b,unsigned occurrence){
 if(!block_source(r,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);
 const MarvelProductSourceSingletons*q=r->content->process->globals->source_singletons;
 bool editor=true;
 if(occurrence!=s->name_editor_reads+1||occurrence>2||
    !q||!q->prepared||q->failed||q->globals!=r->content->process->globals||q->generation!=r->content->generation||
    !q->ops||!q->context_manager||!q->ops->owns_actual_context_manager(q->ops->ctx,q->context_manager)||
    !q->ops->read_actual_editor_mode(q->ops->ctx,&editor)||editor)return false;
 ++s->name_editor_reads;return true;
}
static bool block_ctor_base(void*u,MarvelProloguePhysicalCamBlock*b){
 MarvelPrologueDiagnosticReader*r=u;if(!block_source(u,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 SceneObject*p=&b->native.obj;
 if(!s->actor_registered||s->ctor_parts!=MPBC_CAMEO||s->base_constructed||p->active||p->disposed||p->name)return false;
 p->active=p->startActive=true;
 if(!block_component(r,s,MDTS_HITS,&s->hits,&s->hits.identity)||!r->ops->owns_guid_owner(r->ops->ctx,r,r->guid)||!marvel_source_new_guid(r->guid,&s->ctor_guid))return false;
 s->id=s->ctor_guid;
 if(!marvel_source_local_datetime_ticks(NULL,&s->ctor_disposed_time)||
    !block_component(r,s,MDTS_PRIORITY_CTOR,&s->ctor_priority,&s->ctor_priority.identity)||
    !block_component(r,s,MDTS_OVERRIDE_PRIORITY,&s->override_priority,&s->override_priority.identity))return false;
 s->saved_scope=3;s->source_focus=true;
 if(!block_component(r,s,MDTS_PROPERTIES_CTOR,&s->ctor_properties,&s->ctor_properties.identity)||
    !block_component(r,s,MDTS_CHILDREN,&s->children,&s->children.identity))return false;
 p->name="";if(!block_name_editor(r,b,1))return false;
 s->force_network_sync=true;p->disposed=true;
 if(!o->unlink_original(o->ctx,r,b,b->data->incarnation))return false;
 ++s->ctor_unlinks;s->source_scene=NULL;s->creator=NULL;
 if(!marvel_source_local_datetime_ticks(NULL,&s->set_disposed_time))return false;
 s->base_constructed=true;return true;
}
static bool block_read_base(void*u,MarvelProloguePhysicalCamBlock*b){
 MarvelPrologueDiagnosticReader*r=u;if(!block_source(u,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;SceneObject*p=&b->native.obj;
 if(!s->base_constructed||s->base_read||!p->disposed||s->source_scene||
    !o->read_object_base(o->ctx,r,b,b->typed)||
    !block_component(r,s,MDTS_PROPERTIES_READ,&s->read_properties,&s->read_properties.identity)||
    !properties_count(&s->read_properties,b->typed->common.instance_properties,block_profile(r,b)->property_count))return false;
 s->id=b->typed->common.id;p->name=b->name;if(!block_name_editor(r,b,2))return false;
 Vec3 v={b->typed->common.x,b->typed->common.y,b->typed->common.z};
 p->pos=v;s->dirty=true;p->initialPos=v;
 if(!block_component(r,s,MDTS_PRIORITY_READ,&s->read_priority,&s->read_priority.identity)||
    !o->read_priority(o->ctx,r,b,&s->read_priority,b->typed->common.render_priority))return false;
 s->read_priority.id=b->typed->common.render_priority;p->startActive=b->typed->common.starts_active;s->base_read=true;return true;
}
static bool block_read_cameo(void*u,MarvelProloguePhysicalCamBlock*b,MarvelCookedGuid*p,const MarvelCookedRoleField*f){
 MarvelPrologueDiagnosticReader*r=u;if(!block_source(u,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);
 if(!s->base_read||s->cameo_read||p!=&b->source_read_cameo||f!=r->catalog->fields+b->typed->first_field)return false;
 uint64_t id;if(!block_component(r,s,MDB_CAMEO_READ,p,&id)||
    !r->block_root->read_cameo(r->block_root->ctx,r,b,p,f)||!same_guid(*p,f->value.guid[0]))return false;
 s->cameo_read=true;return true;
}
static bool block_wave_part(void*u,MarvelProloguePhysicalCamBlock*b,size_t at,MarvelPrologueDiagnosticWave*w,MarvelPrologueBlockWavePart k,const MarvelCookedRoleField*f){
 MarvelPrologueDiagnosticReader*r=u;
 if(!block_source(u,b,MARVEL_PROLOGUE_BLOCK_CTOR,0))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);
 const MarvelPrologueDiagnosticBlockProfile*p=block_profile(r,b);
 if(!s->cameo_read||at>=p->wave_count||!w||b->source_wave_objects[at]!=w||
    b->source_waves.count!=at||k!=s->wave_part[at]+1||k>MPBW_ADD||
    (at&&s->wave_part[at-1]!=MPBW_ADD))return false;
 unsigned part=MDB_WAVE0+3*at;uint64_t id;const MarvelDiagnosticBlockRootOps*o=r->block_root;
 if(k==MPBW_GROUP_CTOR){
  if(f||w->ctor_group.id.size||w->ctor_group.actual_group||w->ctor_group.typed_group||
     !block_component(r,s,part,w,&id)||!block_component(r,s,part+1,&w->ctor_group,&id))return false;
 }else if(k==MPBW_BASE_READ){
  if(f||w->wave.difficulty!=7||!o->read_wave_base(o->ctx,r,b,at,w))return false;
 }else if(k==MPBW_GROUP_READ){
  if(f!=r->catalog->fields+b->typed->first_field+18+at*5||
     w->wave.difficulty!=7||w->wave.delay!=p->delays[at]||w->wave.threshold!=p->thresholds[at]||
     !block_component(r,s,part+2,&w->read_group,&id)||!o->read_group(o->ctx,r,b,at,&w->read_group,f)||
     w->read_group.actual_group||w->read_group.typed_group||!marvel_cooked_string_equals(w->read_group.id,p->groups[at]))return false;
 }else{
  if(f||w->wave.start_active||w->wave.disabled||w->wave.group.id.data!=w->read_group.id.data||w->wave.group.id.size!=w->read_group.id.size||
    !o->add_wave(o->ctx,r,b,at,w,&b->source_waves))return false;
 }
 ++s->wave_part[at];return true;
}
/* Original #693 stores TriggerPoint, calls #734 during actual Read.
   Same R57 source ContextManager and actual Scene2d.Active backing.
   Missing actual root getter/cache is a reached source failure, never
   a fabricated serializing=true or null Active early return. */
static bool trigger_scope(MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b){
 return block_source(r,b,MARVEL_PROLOGUE_BLOCK_CTOR,0)&&b->diagnostic_path_inflight&&!b->diagnostic_path_complete&&
   !b->constructed&&!b->wave_count&&!b->source_waves.count&&block_sidecar(r,b)->cameo_read;
}
static bool block_trigger_serializing(void*u,const MarvelProloguePhysicalCamBlock*b,bool*out){
 MarvelPrologueDiagnosticReader*r=u;if(!out||!trigger_scope(r,b))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 MarvelProductContextSnapshot actual={0};
 if(s->trigger_serializing_reads||!o->read_trigger_serializing||
    !o->read_trigger_serializing(o->ctx,r,b,out)||*out||
    !marvel_product_context_state_read(&r->content->process->source_context_state,&actual)||
    actual.context!=r->content->current.context||actual.ticket!=r->content->current.ticket||
    actual.actual_source_object!=r->content->current.actual_source_object||actual.serializing)return false;
 ++s->trigger_serializing_reads;return true;
}
static bool block_trigger_active(void*u,const MarvelProloguePhysicalCamBlock*b,bool*out){
 MarvelPrologueDiagnosticReader*r=u;if(!out||!trigger_scope(r,b))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 const Scene*a=NULL;
 if(s->trigger_serializing_reads!=1||s->trigger_active_reads||!o->read_trigger_active||
    !o->read_trigger_active(o->ctx,r,b,1,&a)||a!=r->scene->scene||
    r->scene->constructor_active_writes!=1||r->scene->open->common->active!=a||
    !marvel_product_scene_open_contains(r->scene->open,&r->scene->open_ref))return false;
 s->trigger_scene=a;++s->trigger_active_reads;*out=true;return true;
}
static bool trigger_cache_owns(const MarvelPrologueDiagnosticReader*r,const MarvelDiagnosticBlockSource*s){
 const MarvelPrologueSceneTypeCache*c=s->trigger_cache;
 const MarvelPrologueSceneList*l=r->scene->collections+MPS_GET_OBJECT_CACHE;
 if(!c||!s->trigger_type||c->actual_type!=s->trigger_type||!c->updated||!c->objects.identity||c->objects.count!=1||
    c->objects.element_size!=sizeof(MarvelPrologueSceneObjectRef)||!c->objects.rows||!l->identity||!l->rows||l->count>l->capacity)return false;
 const MarvelPrologueSceneTypeCache*const*rows=l->rows;size_t matches=0;
 for(size_t i=0;i<l->count;++i)if(rows[i]==c)++matches;
 if(matches!=1||!r->paths[0].path||!path_retained(r,r->paths[0].path,NULL)||!path_complete(r->paths,r->paths[0].path,0))return false;
 const MarvelPrologueSceneObjectRef*x=c->objects.rows;
 return x->object==r->paths[0].path&&x->native==&r->paths[0].path->native&&x->incarnation==r->paths[0].data->incarnation;
}
static bool block_trigger_waypoint(void*u,const MarvelProloguePhysicalCamBlock*b,MarvelProloguePathActor**out){
 MarvelPrologueDiagnosticReader*r=u;if(!out||*out||!trigger_scope(r,b))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 const Scene*a=NULL;
 if(s->trigger_active_reads!=1||s->trigger_queries||!o->read_trigger_active||
    !o->read_trigger_active(o->ctx,r,b,2,&a)||a!=s->trigger_scene||a!=r->scene->scene||r->scene->open->common->active!=a)return false;
 ++s->trigger_active_reads;
 if(!o->query_trigger_waypoint||!o->query_trigger_waypoint(o->ctx,r,b,a,&s->trigger_type,&s->trigger_cache)||
    !trigger_cache_owns(r,s))return false;
 if(s!=&r->block&&(s->trigger_cache!=r->block.trigger_cache||s->trigger_type!=r->block.trigger_type))return false;
 ++s->trigger_queries;*out=r->paths[0].path;return true;
}
static bool block_trigger_resolution(void*u,const MarvelProloguePhysicalCamBlock*b,float*w,float*h){
 MarvelPrologueDiagnosticReader*r=u;if(!w||!h||!trigger_scope(r,b))return false;
 MarvelDiagnosticBlockSource*s=(MarvelDiagnosticBlockSource*)block_sidecar(r,b);const MarvelDiagnosticBlockRootOps*o=r->block_root;
 if(s->trigger_serializing_reads!=1||s->trigger_active_reads!=2||s->trigger_queries!=1||s->trigger_resolution_reads>=3||
   !trigger_cache_owns(r,s)||!o->read_trigger_resolution||!o->read_trigger_resolution(o->ctx,r,b,s->trigger_resolution_reads+1,w,h)||
   !isfinite(*w)||!isfinite(*h)||!(*w>0)||!(*h>0))return false;
 ++s->trigger_resolution_reads;return true;
}
static void block_fault(void*u,MarvelProloguePhysicalCamBlock*b){
 MarvelPrologueDiagnosticReader*r=u;
 if(r&&b&&b->diagnostic_path_attempted&&!b->diagnostic_path_complete&&!r->failure){
   r->failure=MDR_TRIGGER_SOURCE;r->blocked_ordinal=r->layer.emitted;r->blocked_type=b->typed->type;
 }
 (void)fail(r);
}
static bool block_complete(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamBlock*b){
 if(!block_retained(r,b))return false;const MarvelDiagnosticBlockSource*s=block_sidecar(r,b);
 const MarvelPrologueDiagnosticBlockProfile*p=block_profile(r,b);size_t capacity=p->wave_count<=4?4:8;
 if(!s->base_constructed||!s->base_read||!s->cameo_read||!s->actor_registered||s->ctor_parts!=MPBC_CAMEO||s->ctor_unlinks!=1||
   s->source_scene||s->creator||!s->dirty||!same_guid(s->id,b->typed->common.id)||
   b->native.obj.initialized||!b->native.obj.disposed||!b->native.obj.active||!b->native.obj.startActive||
   b->initialized||b->state_count||b->resets||b->post_resets||b->phase||
   !b->diagnostic_path_attempted||b->diagnostic_path_inflight||!b->diagnostic_path_complete||b->waypoint!=r->paths[0].path||
   s->name_editor_reads!=2||s->trigger_serializing_reads!=1||s->trigger_active_reads!=2||s->trigger_queries!=1||s->trigger_resolution_reads!=3||
   !trigger_cache_owns(r,s)||b->native.data||b->native.waves||b->native.endBlocks||b->native.groups||
   b->source_fsm.current!=255||b->source_fsm.next!=255||b->source_fsm.previous!=255||b->source_fsm.states.count||b->source_fsm.states.entries||b->source_fsm.states.capacity||b->native.state!=255||b->wave_content.count||b->post_reset_queue.count||b->enemies_in_flight.count||b->source_duplicates.count||
   b->source_single.count||b->source_ends.count||b->duplicate_count||b->single_count||b->end_count||
   b->source_waves.count!=p->wave_count||b->source_waves.capacity!=capacity||!b->source_waves.items||
   b->wave_count!=p->wave_count||!b->waves||b->never_unlock!=p->never_unlock||
   b->delay_start||b->instance_zone.x||b->instance_zone.y||b->instance_zone.w||b->instance_zone.h||
   b->has_survival_boss||b->is_managed_manually||b->native.managedManually||b->max_flight_delay||b->max_in_flight||
   b->min_flight_delay||b->trigger_point!=p->trigger_point||b->wander_bottom||b->wander_middle||b->wander_top||
   b->native.contentCount||
   !same_guid(b->source_ctor_cameo,(MarvelCookedGuid){0})||!same_guid(b->source_read_cameo,(MarvelCookedGuid){0})||
   !same_guid(b->cameo,(MarvelCookedGuid){0}))return false;
 for(unsigned j=1;j<=MDB_WAVE5_GROUP_READ;++j){
  bool used=j<MDB_WAVE0+3*p->wave_count;
  if((s->components[j]!=0)!=used||(s->component_ptr[j]!=NULL)!=used)return false;
 }
 for(size_t i=p->wave_count;i<capacity;++i)if(b->source_waves.items[i])return false;
 for(size_t i=p->wave_count;i<6;++i)if(s->wave_part[i]||b->source_wave_objects[i])return false;
 for(size_t i=0;i<p->wave_count;++i){
  const MarvelPrologueDiagnosticWave*w=b->source_wave_objects[i];const MarvelPrologueWave*m=b->waves+i;
  if(!w||s->wave_part[i]!=MPBW_ADD||b->source_waves.items[i]!=w||w->ctor_group.id.size||w->ctor_group.actual_group||w->ctor_group.typed_group||
     w->read_group.actual_group||w->read_group.typed_group||w->wave.group.actual_group||w->wave.group.typed_group||
     w->wave.group.id.data!=w->read_group.id.data||w->wave.group.id.size!=w->read_group.id.size||
     w->wave.difficulty!=7||w->wave.delay!=p->delays[i]||w->wave.threshold!=p->thresholds[i]||w->wave.start_active||w->wave.disabled||
     !marvel_cooked_string_equals(w->read_group.id,p->groups[i])||
     m->group.id.data!=w->read_group.id.data||
     m->group.id.size!=w->read_group.id.size||m->group.actual_group||m->group.typed_group||m->difficulty!=7||m->delay!=p->delays[i]||m->threshold!=p->thresholds[i]||m->start_active||m->disabled)return false;
 }
 return b->native.obj.pos.x==p->x&&b->native.obj.pos.y==8.f&&!b->native.obj.pos.z&&b->native.obj.initialPos.x==p->x&&b->native.obj.initialPos.y==8.f&&!b->native.obj.initialPos.z;
}
static bool block_prior_committed(const MarvelPrologueDiagnosticReader*r,size_t ordinal){
 /* Actual old source goList row must still match the same prior native
    append; no assumption from native count or source registry.
    Retained per-object incarnation validated as the existing pair,
    not assumed globally unique across distinct actual objects. */
 MarvelPrologueLayerItem i={0};if(ordinal!=6&&ordinal!=7)return false;
 const MarvelDiagnosticBlockSource*s=ordinal==6?&r->block:&r->block_001;
 return r->block_count==ordinal-5&&s->block&&s->block->appended&&block_complete(r,s->block)&&
    marvel_prologue_scene_read_item(r->scene,&r->layer,ordinal-1,&i)&&i.data==s->data&&
    i.body==&s->block->native.obj&&i.typed==s->block->typed&&i.member==s->data->member&&i.incarnation==s->data->incarnation&&
    marvel_product_prologue_camblock_owns(s->block,&i);
}
static bool layer_item(void*u,const MarvelProductPrologueLayer*l,size_t i,MarvelPrologueLayerItem*out){
 MarvelPrologueDiagnosticReader*r=u;return live(r)&&l==&r->layer&&marvel_prologue_scene_read_item(r->scene,l,i,out);
}
static bool construct_data(void*u,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void**out){
 MarvelPrologueDiagnosticReader*r=u;size_t k=l->emitted;
 if(!live(r)||l!=&r->layer||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||!out||k>=67||k!=r->wrapper_count||r->wrappers[k]||a!=l->constructing_row||a!=r->catalog->objects+k)return false;
 /* Original #2159 new GameObjectData before class read. Row2 wrapper
    ctor is real reached source even when concrete Camera reader absent. */
 MarvelProloguePhysicalData*d=calloc(1,sizeof *d);if(!d)return false;
 *d=(MarvelProloguePhysicalData){.typed=a,.game_object_template="",.scene_owner="",.saveable=true};
 r->wrappers[k]=d;
 if(!r->ops->retain_gameobjectdata(r->ops->ctx,r,a,d,&d->member,&d->incarnation)||!d->member||!d->incarnation||
    !r->ops->owns_gameobjectdata(r->ops->ctx,r,d)||!r->ops->read_gameobjectdata_base(r->ops->ctx,r,d))return false;
 ++r->wrapper_count;*out=d;return true;
}
static bool read_concrete(void*u,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*data,MarvelPrologueLayerItem*out){
 MarvelPrologueDiagnosticReader*r=u;size_t i;
 /* No skipped source order: row2 optional exact diagnostic camera;
    row3 optional exact Waypoint; row4 separately enabled exact PlayerSpawnPoint. */
 if(!live(r)||l!=&r->layer||!a)return false;
 if(!exact_row(r,a,&i)){
  if(r->camera_root&&exact_camera_row(r,a)&&l->emitted==2&&r->wrappers[2]==data&&!r->camera.data&&r->texture_count==2){
   r->camera.data=r->wrappers[2];
   if(!marvel_product_prologue_camera_construct(&r->camera.camera,l,r->camera.data,&r->camera_ops,out))return false;
   ++r->camera_count;return true;
  }
  size_t path_index;
  if(r->path_root&&exact_path_row(r,a,&path_index)&&l->emitted==path_index+3&&r->path_count==path_index&&r->wrappers[path_index+3]==data&&!r->paths[path_index].data&&
     r->camera_count==1&&r->camera.camera&&r->camera.camera->appended&&camera_retained(r,r->camera.camera)){
   MarvelDiagnosticPathSource*s=r->paths+path_index;s->data=r->wrappers[path_index+3];
   if(!marvel_product_prologue_path_construct(&s->path,l,s->data,&r->path_ops,out))return false;
   ++r->path_count;return true;
  }
  const MarvelPrologueDiagnosticBlockProfile*bp=marvel_prologue_diagnostic_camblock_profile(r->catalog,a);
  if(r->block_root&&bp&&(bp->ordinal==5||(bp->ordinal==6&&r->camblock_001_enabled)||(bp->ordinal==7&&r->camblock_002_enabled))&&l->emitted==bp->ordinal&&
     r->wrappers[bp->ordinal]==data&&r->block_count==bp->ordinal-5&&r->path_count==2&&r->paths[1].path&&r->paths[1].path->appended&&
     path_retained(r,r->paths[1].path,NULL)&&path_complete(r->paths+1,r->paths[1].path,1)){
   MarvelDiagnosticBlockSource*s=bp->ordinal==5?&r->block:bp->ordinal==6?&r->block_001:&r->block_002;
   if(s->data||(bp->ordinal>5&&!block_prior_committed(r,bp->ordinal)))return false;
   s->data=r->wrappers[bp->ordinal];
   if(!marvel_product_prologue_camblock_construct(&s->block,l,s->data,&r->block_ops,out))return false;
   ++r->block_count;return true;
  }
  r->failure=MDR_CLASS_UNAVAILABLE;r->blocked_ordinal=l->emitted;r->blocked_type=a->type;return false;
 }
 if(i!=l->emitted||r->wrappers[i]!=data||r->textures[i].data)return false;
 MarvelDiagnosticTextureSource*s=r->textures+i;s->data=r->wrappers[i];
 if(!marvel_product_prologue_texture_construct(&s->texture,l,s->data,&r->texture_ops,out))return false;
 ++r->texture_count;return true;
}
static MarvelDiagnosticTextureSource*item_entry(MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i){
 size_t k;if(!live(r)||!i||!exact_row(r,i->typed,&k))return NULL;
 MarvelDiagnosticTextureSource*s=r->textures+k;
 return s->texture&&i->data==s->data&&i->body==&s->texture->native.obj&&marvel_product_prologue_texture_owns(s->texture,i)?s:NULL;
}
static bool camera_item(MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i){
 const MarvelDiagnosticCameraSource*s=&r->camera;
 return i&&s->camera&&camera_retained(r,s->camera)&&s->base_read&&s->actor_registered&&
 marvel_product_prologue_camera_owns(s->camera,i);
}
static MarvelDiagnosticPathSource*path_item(MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i){
 size_t k;if(!i||!exact_path_row(r,i->typed,&k))return NULL;
 MarvelDiagnosticPathSource*s=r->paths+k;MarvelProloguePathActor*p=s->path;
 if(!p||!path_retained(r,p,NULL)||!path_complete(s,p,k)||!marvel_product_prologue_path_owns(p,i))return NULL;
 return s;
}
static MarvelDiagnosticBlockSource*block_item(MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i){
 if(!live(r)||!i)return NULL;
 MarvelDiagnosticBlockSource*s=i->typed==r->catalog->objects+5?&r->block:
    (i->typed==r->catalog->objects+6?&r->block_001:i->typed==r->catalog->objects+7?&r->block_002:NULL);
 return s&&s->block&&block_complete(r,s->block)&&marvel_product_prologue_camblock_owns(s->block,i)?s:NULL;
}
static bool owns_class(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;return l==&r->layer&&(item_entry(r,i)||camera_item(r,i)||path_item(r,i)||block_item(r,i));}
static bool owns_item(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){return owns_class(u,l,i);}
static bool set_go(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);if(l!=&r->layer)return false;
 if(s)return marvel_product_prologue_texture_set_game_object(s->texture);
 if(camera_item(r,i))return marvel_product_prologue_camera_set_game_object(r->camera.camera);
 MarvelDiagnosticBlockSource*b=block_item(r,i);if(b)return marvel_product_prologue_camblock_set_game_object(b->block);
 MarvelDiagnosticPathSource*p=path_item(r,i);return p&&marvel_product_prologue_path_set_game_object(p->path);
}
static bool set_template(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);if(l!=&r->layer)return false;
 if(s)return marvel_product_prologue_texture_set_empty_template(s->texture);
 if(camera_item(r,i))return marvel_product_prologue_camera_set_empty_template(r->camera.camera);
 MarvelDiagnosticBlockSource*b=block_item(r,i);if(b)return marvel_product_prologue_camblock_set_empty_template(b->block);
 MarvelDiagnosticPathSource*p=path_item(r,i);return p&&marvel_product_prologue_path_set_empty_template(p->path);
}
static bool append_data(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);
 if(l!=&r->layer)return false;
 bool ok=false;MarvelDiagnosticBlockSource*b=block_item(r,i);
 if(s)ok=marvel_product_prologue_texture_append(s->texture);
 else if(camera_item(r,i))ok=marvel_product_prologue_camera_append(r->camera.camera);
 else if(b)ok=marvel_product_prologue_camblock_append(b->block);
 else{MarvelDiagnosticPathSource*p=path_item(r,i);ok=p&&marvel_product_prologue_path_append(p->path);}
 return ok&&marvel_prologue_scene_append_data(r->scene,l,i);
}
static bool no_tail(void*u,MarvelProductPrologueLayer*l){
 /* This owner cannot reach source tail with current eight rows; no
    fake exact EOF, no PlayfieldPath load, no scene cache publication. */
 (void)l;return fail(u);
}
bool marvel_prologue_diagnostic_reader_prepare(MarvelPrologueDiagnosticReader*r,const MarvelPrologueDiagnosticReaderOps*o,MarvelPrologueSceneOwner*s,const MarvelPrologueSceneContentLoad*d,const MarvelStage01TypedCatalog*c,const MarvelCookedSceneData*scene,MarvelSourceNewGuidOwner*guid){
 if(!r||r->prepared||!o||!s||!d||!c||!scene||!guid||!s->diagnostic||!s->diagnostic_prefix_read||s->diagnostic_content!=d||
    !marvel_prologue_scene_content_owns_read(d,s,c->accepted_scene)||!o->owns_reader||!o->retain_gameobjectdata||!o->owns_gameobjectdata||!o->read_gameobjectdata_base||!o->retain_native_texture_actor||!o->owns_native_texture_actor||
    !o->owns_guid_owner||!o->retain_source_component||!o->owns_source_component||!o->unlink_original||!o->read_original_object_base||!o->read_original_priority||!o->load_original_texture||!o->owns_original_texture||!o->fault)return false;
 *r=(MarvelPrologueDiagnosticReader){.ops=o,.scene=s,.content=d,.catalog=c,.source=scene,.guid=guid,.prepared=true};
 r->layer_ops=(MarvelProductPrologueLayerOps){.ctx=r,.owns_visit=layer_visit,.owns_concrete_class=owns_class,.owns_item=owns_item,.read_count=layer_count,.read_item=layer_item,.construct_data=construct_data,.read_concrete=read_concrete,.set_game_object=set_go,.set_empty_template=set_template,.append_data=append_data,.read_actual_scene_tail=no_tail};
 r->texture_ops=(MarvelPrologueTextureOps){.ctx=r,.owns_source=owns_source,.load_texture=texture_load,.owns_texture=texture_owns,.fault=texture_fault,.diagnostic_construct_base=construct_base,.diagnostic_read_base=read_base};
 if(!live(r)||!o->owns_guid_owner(o->ctx,r,guid)||!exact_row(r,c->objects,NULL)||!exact_row(r,c->objects+1,NULL)||
    !marvel_product_prologue_layer_prepare_diagnostic(&r->layer,&r->layer_ops,c,scene,d,s,marvel_prologue_scene_actual_go_list(s),s->scene)||!marvel_prologue_scene_bind_layer(s,&r->layer))return fail(r);
 return true;
}
bool marvel_prologue_diagnostic_reader_bind_camera(MarvelPrologueDiagnosticReader*r,const MarvelDiagnosticCameraRootOps*o){
 if(!live(r)||r->entered||r->camera_root||!o||!o->retain_native_camera||!o->owns_native_camera||!o->retain_component||!o->owns_component||
 !o->unlink_original||!o->read_object_base||!o->read_priority||!o->read_editor||!o->read_renderer||!o->read_resolution||!o->read_cheat7||!o->read_active||
 !exact_camera_row(r,r->catalog->objects+2))return false;
 r->camera_root=o;
 r->camera_ops=(MarvelPrologueCameraOps){.ctx=r,.owns_source=camera_source,.read_base_source=camera_read_base,.read_editor=camera_editor,.read_render_size=camera_render_size,
 .read_game_resolution=camera_resolution,.position_boundaries=camera_boundaries,.store_position_dirty=camera_position,.fault=camera_fault,.diagnostic_ctor_part=camera_part,
 .diagnostic_construct_base=camera_base_ctor,.diagnostic_renderer_present=camera_renderer_present};return true;
}
bool marvel_prologue_diagnostic_reader_bind_path(MarvelPrologueDiagnosticReader*r,const MarvelDiagnosticPathRootOps*o){
 if(!live(r)||r->entered||r->path_root||!r->camera_root||!o||!o->retain_native_path||!o->owns_native_path||
 !o->retain_component||!o->owns_component||!o->unlink_original||!o->read_object_base||!o->read_priority||!o->read_waypoint_base||!o->read_waypoints||
 !exact_path_row(r,r->catalog->objects+3,NULL))return false;
 r->path_root=o;r->path_ops=(MarvelProloguePathOps){.ctx=r,.owns_source=path_source,.read_base_source=path_read_base,.fault=path_fault,
 .diagnostic_ctor_list=path_ctor_list,.diagnostic_construct_base=path_ctor_base,.diagnostic_read_waypoint=path_read_waypoint,
 .diagnostic_add_waypoint=path_add_waypoint};return true;
}
bool marvel_prologue_diagnostic_reader_enable_spawnpoint(MarvelPrologueDiagnosticReader*r){
 if(!live(r)||r->entered||r->spawnpoint_enabled||!r->path_root||
    !marvel_prologue_diagnostic_spawnpoint_row(r->catalog,r->catalog->objects+4))return false;
 r->spawnpoint_enabled=true;return true;
}
bool marvel_prologue_diagnostic_reader_bind_camblock(MarvelPrologueDiagnosticReader*r,const MarvelDiagnosticBlockRootOps*o){
 if(!live(r)||r->entered||r->block_root||!r->spawnpoint_enabled||!o||!o->retain_native_block||!o->owns_native_block||
    !o->retain_component||!o->owns_component||!o->unlink_original||!o->read_object_base||!o->read_priority||
    !o->read_cameo||!o->read_wave_base||!o->read_group||!o->add_wave||
    !marvel_prologue_diagnostic_camblock_row(r->catalog,r->catalog->objects+5))return false;
 r->block_root=o;
 r->block_ops=(MarvelPrologueCamBlockOps){.ctx=r,.owns_source=block_source,.read_base_source=block_read_base,.fault=block_fault,
   .diagnostic_ctor_part=block_ctor_part,.diagnostic_construct_base=block_ctor_base,
   .diagnostic_read_cameo=block_read_cameo,.diagnostic_wave_part=block_wave_part,
   .read_serializing=block_trigger_serializing,.read_active_scene=block_trigger_active,.first_waypoint=block_trigger_waypoint,
   .read_resolution=block_trigger_resolution};return true;
}
bool marvel_prologue_diagnostic_reader_enable_camblock_001(MarvelPrologueDiagnosticReader*r){
 if(!live(r)||r->entered||r->camblock_001_enabled||!r->block_root||!r->spawnpoint_enabled||
    !marvel_prologue_diagnostic_camblock_row6(r->catalog,r->catalog->objects+6))return false;
 r->camblock_001_enabled=true;return true;
}
bool marvel_prologue_diagnostic_reader_enable_camblock_002(MarvelPrologueDiagnosticReader*r){
 if(!live(r)||r->entered||r->camblock_002_enabled||!r->camblock_001_enabled||!r->block_root||
    !marvel_prologue_diagnostic_camblock_row7(r->catalog,r->catalog->objects+7))return false;
 r->camblock_002_enabled=true;return true;
}
bool marvel_prologue_diagnostic_reader_emit(MarvelPrologueDiagnosticReader*r){
 if(!live(r)||r->entered)return false;r->entered=true;
 /* Return false on first missing concrete source class; no full read. */
 if(!marvel_product_prologue_layer_emit(&r->layer))return fail(r);return true;
}
static const MarvelDiagnosticTextureSource*source_entry(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 if(!live(r)||!x||!x->object||!x->native||!x->incarnation)return NULL;
 for(size_t i=0;i<2;i++){
  const MarvelDiagnosticTextureSource*s=r->textures+i;
  if(s->texture&&x->object==s->texture&&x->native==&s->texture->native.obj&&s->data&&x->incarnation==s->data->incarnation&&s->actor_registered&&r->ops->owns_native_texture_actor(r->ops->ctx,r,s->texture,x->incarnation))return s;
 }
 return NULL;
}
bool marvel_prologue_diagnostic_texture_source_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i,MarvelPrologueSceneObjectRef*out){
 if(!live(r)||!out||!i)return false;size_t k;
 if(!exact_row(r,i->typed,&k))return false;const MarvelDiagnosticTextureSource*s=r->textures+k;
 if(!s->texture||i->data!=s->data||i->body!=&s->texture->native.obj||i->incarnation!=s->data->incarnation||!s->base_read)return false;
 MarvelPrologueSceneObjectRef x={s->texture,i->body,i->incarnation};
 if(!source_entry(r,&x))return false;*out=x;return true;
}
bool marvel_prologue_diagnostic_texture_owns_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){return source_entry(r,x)!=NULL;}
bool marvel_prologue_diagnostic_texture_source_id(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,MarvelCookedGuid*out){
 const MarvelDiagnosticTextureSource*s=source_entry(r,x);if(!out||!s||!s->base_read||!same_guid(s->id,s->texture->typed->common.id))return false;*out=s->id;return true;
}
bool marvel_prologue_diagnostic_texture_source_scene(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,const Scene**out){
 const MarvelDiagnosticTextureSource*s=source_entry(r,x);if(!out||!s)return false;*out=s->source_scene;return true;
}
static const MarvelDiagnosticCameraSource*camera_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 if(!r||!x||!r->camera.camera||!camera_retained(r,r->camera.camera)||!r->camera.base_read||!r->camera.actor_registered||
 x->object!=r->camera.camera||x->native!=&r->camera.camera->native.obj||x->incarnation!=r->camera.data->incarnation)return NULL;
 return &r->camera;
}
static const MarvelDiagnosticPathSource*path_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 if(!r||!x)return NULL;
 for(size_t i=0;i<2;++i){
  const MarvelDiagnosticPathSource*s=r->paths+i;MarvelProloguePathActor*p=s->path;
  if(p&&x->object==p&&x->native==&p->native&&x->incarnation==p->data->incarnation&&path_retained(r,p,NULL)&&path_complete(s,p,i))return s;
 }
 return NULL;
}
static const MarvelDiagnosticBlockSource*block_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 if(!r||!x)return NULL;
 const MarvelDiagnosticBlockSource*s=x->object==r->block.block?&r->block:
    (x->object==r->block_001.block?&r->block_001:x->object==r->block_002.block?&r->block_002:NULL);
 if(!s||!s->block||!block_complete(r,s->block)||x->native!=&s->block->native.obj||x->incarnation!=s->data->incarnation)return NULL;
 return s;
}
bool marvel_prologue_diagnostic_reader_source_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i,MarvelPrologueSceneObjectRef*out){
 if(!r||!i||!out||!live(r))return false;
 if(marvel_prologue_diagnostic_texture_source_ref(r,i,out))return true;
 if(camera_item((MarvelPrologueDiagnosticReader*)r,i)){
  MarvelPrologueSceneObjectRef x={r->camera.camera,i->body,i->incarnation};
  if(!camera_ref(r,&x))return false;*out=x;return true;
 }
 MarvelDiagnosticBlockSource*b=block_item((MarvelPrologueDiagnosticReader*)r,i);
 if(b){
  MarvelPrologueSceneObjectRef x={b->block,i->body,i->incarnation};
  if(!block_ref(r,&x))return false;*out=x;return true;
 }
 MarvelDiagnosticPathSource*p=path_item((MarvelPrologueDiagnosticReader*)r,i);
 if(!p)return false;MarvelPrologueSceneObjectRef x={p->path,i->body,i->incarnation};
 if(!path_ref(r,&x))return false;*out=x;return true;
}
bool marvel_prologue_diagnostic_reader_owns_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 return marvel_prologue_diagnostic_texture_owns_ref(r,x)||camera_ref(r,x)||path_ref(r,x)||block_ref(r,x);
}
bool marvel_prologue_diagnostic_reader_source_id(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,MarvelCookedGuid*out){
 if(marvel_prologue_diagnostic_texture_source_id(r,x,out))return true;
 if(!out)return false;
 const MarvelDiagnosticCameraSource*s=camera_ref(r,x);
 if(s){if(!same_guid(s->id,s->camera->typed->common.id))return false;*out=s->id;return true;}
 const MarvelDiagnosticBlockSource*b=block_ref(r,x);if(b){*out=b->id;return true;}
 const MarvelDiagnosticPathSource*p=path_ref(r,x);if(!p||!same_guid(p->id,p->path->typed->common.id))return false;*out=p->id;return true;
}
bool marvel_prologue_diagnostic_reader_source_scene(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,const Scene**out){
 if(marvel_prologue_diagnostic_texture_source_scene(r,x,out))return true;
 if(!out)return false;
 const MarvelDiagnosticCameraSource*s=camera_ref(r,x);if(s){*out=s->source_scene;return true;}
 const MarvelDiagnosticBlockSource*b=block_ref(r,x);if(b){*out=b->source_scene;return true;}
 const MarvelDiagnosticPathSource*p=path_ref(r,x);if(!p)return false;*out=p->source_scene;return true;
}
#endif
