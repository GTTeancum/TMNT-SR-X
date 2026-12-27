#include "marvel_prologue_diagnostic_reader.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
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
static bool camera_retained(const MarvelPrologueDiagnosticReader*r,const MarvelProloguePhysicalCamera*c){
 if(!live(r)||!r->camera_root||!c||r->camera.camera!=c||r->camera.data!=c->data||c->layer!=&r->layer||
 !exact_camera_row(r,c->typed)||r->texture_count!=2||!r->textures[0].texture||!r->textures[0].texture->appended||
 !r->textures[1].texture||!r->textures[1].texture->appended||!r->textures[0].path_loaded||!r->textures[1].path_loaded||
 r->wrappers[2]!=c->data||!r->ops->owns_gameobjectdata(r->ops->ctx,r,c->data))return false;
 if(r->scene->scene->camera||r->scene->scene->map||r->scene->collections[MPS_GAME_CAMERAS].count||
    r->scene->scene->objectCount!=(c->appended?3:2)||r->scene->scene->levelCount!=(c->appended?3:2)||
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
static void texture_fault(void*u,MarvelProloguePhysicalTexture*t){(void)t;(void)fail(u);}
static bool layer_visit(void*u,const MarvelProductPrologueLayer*l,MarvelPrologueLayerVisit v,unsigned round){
 MarvelPrologueDiagnosticReader*r=u;return live(r)&&l==&r->layer&&v==MARVEL_PROLOGUE_LAYER_EMIT&&!round&&l->diagnostic&&!l->stage_owner&&!l->stage_ticket&&!l->scene_id;
}
static bool layer_count(void*u,const MarvelProductPrologueLayer*l,size_t*out){
 MarvelPrologueDiagnosticReader*r=u;return live(r)&&l==&r->layer&&marvel_prologue_scene_read_count(r->scene,l,out);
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
    row3 failure CLOSED, not substitute. */
 if(!live(r)||l!=&r->layer||!a)return false;
 if(!exact_row(r,a,&i)){
  if(r->camera_root&&exact_camera_row(r,a)&&l->emitted==2&&r->wrappers[2]==data&&!r->camera.data&&r->texture_count==2){
   r->camera.data=r->wrappers[2];
   if(!marvel_product_prologue_camera_construct(&r->camera.camera,l,r->camera.data,&r->camera_ops,out))return false;
   ++r->camera_count;return true;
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
static bool owns_class(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;return l==&r->layer&&(item_entry(r,i)||camera_item(r,i));}
static bool owns_item(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){return owns_class(u,l,i);}
static bool set_go(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);return l==&r->layer&&(s?marvel_product_prologue_texture_set_game_object(s->texture):(camera_item(r,i)&&marvel_product_prologue_camera_set_game_object(r->camera.camera)));}
static bool set_template(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);return l==&r->layer&&(s?marvel_product_prologue_texture_set_empty_template(s->texture):(camera_item(r,i)&&marvel_product_prologue_camera_set_empty_template(r->camera.camera)));}
static bool append_data(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);
 return l==&r->layer&&(s?marvel_product_prologue_texture_append(s->texture):(camera_item(r,i)&&marvel_product_prologue_camera_append(r->camera.camera)))&&marvel_prologue_scene_append_data(r->scene,l,i);
}
static bool no_tail(void*u,MarvelProductPrologueLayer*l){
 /* This owner cannot reach source tail with current three rows; no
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
bool marvel_prologue_diagnostic_reader_source_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueLayerItem*i,MarvelPrologueSceneObjectRef*out){
 if(!r||!i||!out||!live(r))return false;
 if(marvel_prologue_diagnostic_texture_source_ref(r,i,out))return true;
 if(!camera_item((MarvelPrologueDiagnosticReader*)r,i))return false;
 MarvelPrologueSceneObjectRef x={r->camera.camera,i->body,i->incarnation};
 if(!camera_ref(r,&x))return false;*out=x;return true;
}
bool marvel_prologue_diagnostic_reader_owns_ref(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x){
 return marvel_prologue_diagnostic_texture_owns_ref(r,x)||camera_ref(r,x);
}
bool marvel_prologue_diagnostic_reader_source_id(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,MarvelCookedGuid*out){
 if(marvel_prologue_diagnostic_texture_source_id(r,x,out))return true;
 const MarvelDiagnosticCameraSource*s=camera_ref(r,x);if(!out||!s||!same_guid(s->id,s->camera->typed->common.id))return false;*out=s->id;return true;
}
bool marvel_prologue_diagnostic_reader_source_scene(const MarvelPrologueDiagnosticReader*r,const MarvelPrologueSceneObjectRef*x,const Scene**out){
 if(marvel_prologue_diagnostic_texture_source_scene(r,x,out))return true;
 const MarvelDiagnosticCameraSource*s=camera_ref(r,x);if(!out||!s)return false;*out=s->source_scene;return true;
}
#endif
