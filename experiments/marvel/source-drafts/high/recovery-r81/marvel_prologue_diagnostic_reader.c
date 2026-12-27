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
static bool properties(MarvelDiagnosticSourceCollection*p,MarvelCookedBytes x){
 size_t start=0;for(size_t i=0;i<=x.size;i++)if(i==x.size||x.data[i]==','){
  if(p->count==5||i==start)return false;
  p->values[p->count++]=(MarvelCookedBytes){x.data+start,i-start};start=i+1;
 }return p->count==5;
}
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
 /* No skipped source order: actual row2 failure CLOSED, not substitute. */
 if(!live(r)||l!=&r->layer||!a)return false;
 if(!exact_row(r,a,&i)){r->failure=MDR_CLASS_UNAVAILABLE;r->blocked_ordinal=l->emitted;r->blocked_type=a->type;return false;}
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
static bool owns_class(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;return l==&r->layer&&item_entry(r,i);}
static bool owns_item(void*u,const MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){return owns_class(u,l,i);}
static bool set_go(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);return l==&r->layer&&s&&marvel_product_prologue_texture_set_game_object(s->texture);}
static bool set_template(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);return l==&r->layer&&s&&marvel_product_prologue_texture_set_empty_template(s->texture);}
static bool append_data(void*u,MarvelProductPrologueLayer*l,const MarvelPrologueLayerItem*i){
 MarvelPrologueDiagnosticReader*r=u;MarvelDiagnosticTextureSource*s=item_entry(r,i);
 return l==&r->layer&&s&&marvel_product_prologue_texture_append(s->texture)&&marvel_prologue_scene_append_data(r->scene,l,i);
}
static bool no_tail(void*u,MarvelProductPrologueLayer*l){
 /* This owner cannot reach source tail with current two classes; no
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
#endif
