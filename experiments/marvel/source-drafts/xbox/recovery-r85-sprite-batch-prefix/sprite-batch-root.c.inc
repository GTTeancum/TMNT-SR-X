/* Actual retained original SpriteBatch source constructor. Source static
   and GraphicsResource order distinct from native C2D support. */
static bool sprite_batch_source_owner(void*u,const MarvelSourceSpriteBatch*b,bool constructing){
 NativeApp*a=u;MarvelProductBootRenderer*r=a?&a->render.renderer:NULL;
 if(!root(a)||!r||b!=&a->source_sprite_batch||b->statics!=&a->sprite_statics||
    b->device!=&a->platform.source_init||r->source_init!=b->device||
    b->resources!=&a->platform.source_resources||r->source_resources!=b->resources||
    b->generation!=a->generation||b->serial!=&a->serial||!r->prefix_ready||!a->process.priority_complete)return false;
 if(constructing)return a->sprite_constructing&&b->constructing&&!r->source_sprite_batch_field&&
   marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT);
 return b->constructed&&((a->sprite_constructing&&!r->source_sprite_batch_field&&
    marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))||
    (!a->sprite_constructing&&r->source_sprite_batch_field==b));
}
static bool sprite_static_resource_owned(void*u,const MarvelSourceSpriteBatch*b,MarvelCookedBytes bytes,uint64_t id){
 NativeApp*a=u;return a&&b==&a->source_sprite_batch&&sprite_batch_source_owner(u,b,b->constructing)&&
   a->sprite_resource_id&&id==a->sprite_resource_id&&bytes.data==a->sprite_resource.data&&bytes.size==a->sprite_resource.size&&bytes.size==1104;
}
static bool sprite_static_resource_read(void*u,const MarvelSourceSpriteBatch*b,MarvelCookedBytes*out,uint64_t*id){
 NativeApp*a=u;if(!sprite_batch_source_owner(u,b,true)||b->phase!=1||!b->statics->constructing||!out||out->data||out->size||!id||*id)return false;
 if(!a->sprite_resource.data){
  if(a->sprite_resource_id||a->serial==UINT64_MAX)return false;
  size_t n=0;void*b0=dataReadFile("resources/FNA/SpriteEffect.fxb",&n);
  static const uint8_t sha[32]={0xeb,0xed,0x64,0xc8,0xf1,0x9e,0x79,0xeb,0xc3,0x11,0x48,0xee,0x3a,0xc8,0xc3,0x2d,
    0xca,0x30,0x9e,0x8e,0x01,0x45,0xf6,0x98,0xf7,0x34,0x8e,0x37,0x41,0xdd,0x8c,0x56};
  uint8_t h[32];if(!b0||n!=1104){free(b0);return false;}
  marvel_source_sha256(b0,n,h);if(memcmp(h,sha,32)){free(b0);return false;}
  a->sprite_resource=(MarvelCookedBytes){b0,n};a->sprite_resource_id=++a->serial;
 }
 *out=a->sprite_resource;*id=a->sprite_resource_id;return sprite_static_resource_owned(u,b,*out,*id);
}
static bool sprite_buffer_source_owned(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const MarvelSourceVertexDeclaration*d){
 if(!sprite_batch_source_owner(u,b,b->constructing)||!v||!v->identity||!v->native||!v->native_identity||
   !marvel_source_graphics_resources_owns(b->resources,v,v->identity,&v->graphics_resource))return false;
 if(v==&b->vertex_buffer){
  if(v->kind!=1||d!=&b->statics->declaration||v->declaration!=d||!d||!d->constructed||d->elements_pin!=d->elements||
     d->stride!=24||!marvel_source_graphics_resources_owns(b->resources,d,d->identity,&d->graphics_resource))return false;
 }else if(v!=&b->index_buffer||v->kind!=2||d||v->declaration||v->index_element_size!=0)return false;
 return v->dynamic&&v->usage==1&&tmnxOriginalSpriteBufferOwns(b->device->device_identity,v->identity,v->kind,v->count,v->stride,v->native);
}
static bool sprite_buffer_source_create(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const MarvelSourceVertexDeclaration*d,const void**out,uint64_t*id){
 NativeApp*a=u;
 if(!sprite_batch_source_owner(u,b,true)||!v||!v->identity||!v->dynamic||v->usage!=1||!out||*out||!id||*id||a->serial==UINT64_MAX||
    !marvel_source_graphics_resources_owns(b->resources,v,v->identity,&v->graphics_resource))return false;
 if(v==&b->vertex_buffer){
  if(b->phase!=4||v->kind!=1||d!=&b->statics->declaration||v->declaration!=d||!d||!d->constructed||d->elements_pin!=d->elements||
     !marvel_source_graphics_resources_owns(b->resources,d,d->identity,&d->graphics_resource))return false;
 }else if(v!=&b->index_buffer||b->phase!=5||v->kind!=2||d||v->declaration||v->index_element_size!=0)return false;
 if(!tmnxOriginalSpriteBufferCreate(b->device->device_identity,v->identity,v->kind,v->count,v->stride,
    d?(const int32_t*)d->elements_pin:NULL,d?3:0,out)||!*out)return false;
 *id=++a->serial;return true;
}
static bool sprite_index_upload(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const uint16_t*data,size_t n,uint64_t pin){
 return sprite_batch_source_owner(u,b,true)&&b->phase==6&&v==&b->index_buffer&&b->index_pin_live&&pin&&pin==b->index_pin_identity&&
  b->statics->index_data==data&&marvel_source_sprite_static_indices(data,n)&&sprite_buffer_source_owned(u,b,v,NULL)&&
  tmnxOriginalSpriteIndexUpload(b->device->device_identity,v->identity,v->native,data,n);
}
static bool sprite_index_owns(void*u,const MarvelSourceSpriteBatch*b,const MarvelSourceSpriteBuffer*v,const uint16_t*data,size_t n){
 return v==&b->index_buffer&&b->statics->index_data==data&&!b->index_pin_live&&sprite_buffer_source_owned(u,b,v,NULL)&&
  tmnxOriginalSpriteIndexOwns(b->device->device_identity,v->identity,v->native,data,n);
}
static bool sprite_no_overwrite(void*u,const MarvelSourceSpriteBatch*b,bool*out){
 return sprite_batch_source_owner(u,b,true)&&b->phase==9&&b->sprite_effect==&b->effect&&
  b->sprite_matrix_transform&&b->sprite_effect_pass&&!b->begin_called&&!b->num_sprites&&
  tmnxOriginalSpriteSupportsNoOverwrite(b->device->device_identity,b->vertex_buffer.native,b->index_buffer.native,out);
}
static bool sprite_effect_source_owner(void*u,const MarvelOriginalSpriteEffect*e,bool constructing){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 if(e!=&b->effect||e->source_effect!=e||!b->effect_identity||e->source_identity!=b->effect_identity||
    e->sprite_batch!=b||e->batch_identity!=b->identity||e->graphics_device!=b->device||
    e->device_identity!=b->device->device_identity||e->generation!=b->generation||
    !sprite_batch_source_owner(u,b,b->constructing))return false;
 if(constructing)return b->phase==7&&e->constructing&&!b->sprite_effect&&b->index_buffer.index_data_set;
 return e->constructed&&b->sprite_effect==e&&b->phase>=8&&
  marvel_source_graphics_resources_owns(b->resources,e,e->source_identity,&b->effect_resource);
}
static bool sprite_effect_resource_owns(void*u,const MarvelOriginalSpriteEffect*e,MarvelCookedBytes bytes,uint64_t id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 return sprite_effect_source_owner(u,e,e->constructing)&&b->statics->constructed&&
   bytes.data==b->statics->sprite_effect_code.data&&bytes.size==b->statics->sprite_effect_code.size&&
   id==b->statics->sprite_effect_code_identity&&sprite_static_resource_owned(u,b,bytes,id);
}
static bool sprite_effect_resource_read(void*u,const MarvelOriginalSpriteEffect*e,MarvelCookedBytes*out,uint64_t*id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 if(!out||out->data||out->size||!id||*id||!sprite_effect_source_owner(u,e,true)||!b->statics->constructed)return false;
 *out=b->statics->sprite_effect_code;*id=b->statics->sprite_effect_code_identity;return sprite_effect_resource_owns(u,e,*out,*id);
}
static bool sprite_effect_alloc_owns(void*u,const MarvelOriginalSpriteEffect*e,MarvelSpriteEffectAllocationKind k,const void*obj,unsigned ordinal,uint64_t id){
 NativeApp*a=u;if(!obj||!id||!sprite_effect_source_owner(u,e,e->constructing))return false;
 for(size_t i=0;i<a->sprite_effect_allocation_count;i++){const MarvelSpriteEffectAllocation*v=a->sprite_effect_allocations+i;
  if(v->object==obj&&v->identity==id&&v->kind==k&&v->ordinal==ordinal)return true;
 }return false;
}
static bool sprite_effect_retain(void*u,MarvelOriginalSpriteEffect*e,MarvelSpriteEffectAllocationKind k,const void*obj,unsigned ordinal,uint64_t*out){
 NativeApp*a=u;if(!sprite_effect_source_owner(u,e,true)||!obj||!k||!out||*out||a->sprite_effect_allocation_count>=32||a->serial==UINT64_MAX)return false;
 for(size_t i=0;i<a->sprite_effect_allocation_count;i++)if(a->sprite_effect_allocations[i].object==obj||
  (a->sprite_effect_allocations[i].kind==k&&a->sprite_effect_allocations[i].ordinal==ordinal))return false;
 *out=++a->serial;a->sprite_effect_allocations[a->sprite_effect_allocation_count++]=(MarvelSpriteEffectAllocation){obj,*out,k,ordinal};return true;
}
static bool sprite_effect_base_resource(void*u,MarvelOriginalSpriteEffect*e){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;size_t count=0;
 return sprite_effect_source_owner(u,e,true)&&e->sampler_map&&
  marvel_source_graphics_resources_count(b->resources,&count)&&count==266&&
  marvel_source_graphics_resources_add(b->resources,e,e->source_identity,&b->effect_resource);
}
/* Actual R123 backend source provider will replace these strict missing
   native callbacks only after exact source native proof. */
SPRITE_PROGRAM_CALLBACKS
static bool sprite_effect_batch_bind(void*u,const MarvelOriginalSpriteEffect*e,const void* batch,uint64_t id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 return batch==b&&id==b->identity&&b->constructing&&b->phase==8&&sprite_effect_source_owner(u,e,false)&&!b->sprite_matrix_transform&&!b->sprite_effect_pass;
}
static bool source_sprite_batch_owns(const MarvelProductBootRenderer*r){
 NativeApp*a=actual;return root(a)&&r==&a->render.renderer&&r->source_sprite_batch_field==&a->source_sprite_batch&&
  marvel_source_sprite_batch_owns(&a->source_sprite_batch);
}
static bool source_sprite_batch_construct(MarvelProductBootRenderer*r){
 NativeApp*a=actual;
 if(!root(a)||r!=&a->render.renderer||a->sprite_constructing||r->source_sprite_batch_field||!r->source_init||
    r->source_resources!=&a->platform.source_resources||!a->process.priority_complete||
    !marvel_product_process_priority_owns(&a->process,r)||!marvel_product_button_texture_reprove(&a->button_texture)||
    !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return false;
 a->sprite_constructing=true;
 a->sprite_batch_ops=(MarvelSourceSpriteBatchOps){.ctx=a,.owns_batch=sprite_batch_source_owner,
  .read_static_resource=sprite_static_resource_read,.owns_static_resource=sprite_static_resource_owned,
  .create_native_buffer=sprite_buffer_source_create,.owns_native_buffer=sprite_buffer_source_owned,
  .set_index_data=sprite_index_upload,.owns_index_data=sprite_index_owns,.read_supports_no_overwrite=sprite_no_overwrite};
 a->sprite_effect_ops=(MarvelOriginalSpriteEffectOps){.ctx=a,.owns_effect=sprite_effect_source_owner,.read_static_resource=sprite_effect_resource_read,
  .owns_static_resource=sprite_effect_resource_owns,.retain=sprite_effect_retain,.owns_allocation=sprite_effect_alloc_owns,
  .base_graphics_resource=sprite_effect_base_resource,.create_native_effect=sprite_effect_create_native,
  .owns_native_effect=sprite_effect_native_owns,.read_native_values=sprite_effect_read_values,.owns_native_values=sprite_effect_owns_values,
  .select_actual_technique=sprite_effect_select,.owns_batch_bind=sprite_effect_batch_bind};
 bool ok=marvel_source_sprite_batch_construct(&a->source_sprite_batch,&a->sprite_statics,&a->sprite_batch_ops,&a->sprite_effect_ops,
    r->source_init,r->source_resources,a->generation,&a->serial);
 a->sprite_constructing=false;if(!ok)return false;
 /* Original #15537 Renderer._spriteBatch field store after newobj. */
 r->source_sprite_batch_field=&a->source_sprite_batch;
 C2D_Prepare(); /* Native renderer support only, not source ctor proof. */
 return source_sprite_batch_owns(r);
}
