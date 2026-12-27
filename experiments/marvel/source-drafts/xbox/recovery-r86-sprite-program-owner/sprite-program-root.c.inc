/* Real native CPU SpriteEffect source programs attached to the same actual
   native source device/VB/IB. This constructor owner does not authorize
   source matrix write, Apply or DrawIndexedPrimitives later. */
static bool sprite_program_backend(void*u,const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,uint64_t id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 if(!root(a)||p!=&a->sprite_programs||e!=&b->effect||!id||id!=a->sprite_program_id||
    p->native_identity!=id||p->effect!=e||p->metadata!=&e->metadata||!e->metadata.complete||
    p->ops!=&a->sprite_program_ops||p->generation!=a->generation||p->source_identity!=e->source_identity||
    p->device_identity!=b->device->device_identity||p->batch_identity!=b->identity||
    !sprite_effect_source_owner(u,e,e->constructing)||
    !marvel_source_graphics_resources_owns(b->resources,e,e->source_identity,&b->effect_resource)||
    !sprite_buffer_source_owned(u,b,&b->vertex_buffer,&b->statics->declaration)||
    !sprite_buffer_source_owned(u,b,&b->index_buffer,NULL)||
    !sprite_index_owns(u,b,&b->index_buffer,b->statics->index_data,MARVEL_SOURCE_SPRITE_INDICES))return false;
 if(!e->constructing)return e->native_effect==p&&e->native_identity==id;
 return b->phase==7&&(!e->native_effect||e->native_effect==p)&&(!e->native_identity||e->native_identity==id);
}
static bool sprite_program_create_owns(void*u,const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,uint64_t id){
 NativeApp*a=u;return sprite_program_backend(u,p,e,id)&&p->preparing&&!p->prepared&&e->constructing&&!e->native_effect&&
  !a->sprite_shader_count&&!p->selected;
}
static bool sprite_program_shader_owned(void*u,const MarvelOriginalSpritePrograms*p,const MarvelSpriteRoutine*r,uint64_t id){
 NativeApp*a=u;if(!r||!id||!sprite_program_backend(u,p,p->effect,p->native_identity)||!r->accepted||r->identity!=id)return false;
 unsigned i=r==&p->pixel?0:r==&p->vertex?1:2;
 if(i>=a->sprite_shader_count||i>=2||a->sprite_shaders[i].routine!=r||a->sprite_shaders[i].identity!=id)return false;
 const MarvelSpriteEffectMetadata*m=p->metadata;
 return r->vertex==(i==1)&&r->object_index==(i==0?m->pixel_object:m->vertex_object)&&
  r->bytecode.data==(i==0?m->pixel.data:m->vertex.data)&&r->bytecode.size==(i==0?m->pixel.size:m->vertex.size);
}
static bool sprite_program_shader_retain(void*u,MarvelOriginalSpritePrograms*p,const MarvelSpriteRoutine*r,uint64_t*out){
 NativeApp*a=u;
 if(!r||!out||*out||!p->preparing||p->prepared||!sprite_program_backend(u,p,p->effect,p->native_identity)||
   a->sprite_shader_count>=2||a->serial==UINT64_MAX||!r->accepted||r->identity)return false;
 size_t i=a->sprite_shader_count;
 if(r!=(i==0?&p->pixel:&p->vertex)||r->vertex!=(i==1)||r->object_index!=(i==0?4u:3u)||
   r->bytecode.data!=(i==0?p->metadata->pixel.data:p->metadata->vertex.data)||
   r->bytecode.size!=(i==0?p->metadata->pixel.size:p->metadata->vertex.size))return false;
 a->sprite_shaders[i].routine=r;a->sprite_shaders[i].identity=*out=++a->serial;a->sprite_shader_count++;return true;
}
static bool sprite_program_native_owns(void*u,const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,uint64_t id){
 NativeApp*a=u;return sprite_program_backend(u,p,e,id)&&p->prepared&&!p->preparing&&!p->failed&&a->sprite_shader_count==2&&
  sprite_program_shader_owned(u,p,&p->pixel,p->pixel.identity)&&sprite_program_shader_owned(u,p,&p->vertex,p->vertex.identity);
}
static bool sprite_program_select_owns(void*u,const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,const MarvelOriginalEffectTechnique*t){
 return sprite_program_native_owns(u,p,e,p->native_identity)&&e->constructing&&!e->current_technique&&!p->selected&&
  t==&e->technique&&t->identity&&t->pass.identity&&t->pass.index==0&&
  sprite_effect_alloc_owns(u,e,MSE_TECHNIQUE,t,0,t->identity)&&sprite_effect_alloc_owns(u,e,MSE_PASS,&t->pass,0,t->pass.identity);
}
/* Non-reached original matrix/state/physical raster occurrences remain
   unavailable until actual source SpriteBatch.PrepRenderState/Draw route,
   including builtin/custom discrimination and real native buffer writes. */
static bool sprite_program_matrix(void*u,const MarvelOriginalSpritePrograms*p,const void*b,uint64_t v,const float*m,unsigned w,unsigned h){(void)u;(void)p;(void)b;(void)v;(void)m;(void)w;(void)h;return false;}
static bool sprite_program_apply(void*u,const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,const MarvelOriginalEffectPass*pass,uint64_t m,uint64_t v){(void)u;(void)p;(void)e;(void)pass;(void)m;(void)v;return false;}
static bool sprite_program_activate(void*u,MarvelOriginalSpritePrograms*p,const MarvelOriginalEffectStateChanges*s,const uint32_t*m,uint64_t v){(void)u;(void)p;(void)s;(void)m;(void)v;return false;}
static bool sprite_program_active(void*u,const MarvelOriginalSpritePrograms*p,uint64_t v){(void)u;(void)p;(void)v;return false;}
static bool sprite_program_draw(void*u,const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d){(void)u;(void)p;(void)d;return false;}
static bool sprite_program_vertex(void*u,const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d,unsigned i,const uint8_t*b,size_t n){(void)u;(void)p;(void)d;(void)i;(void)b;(void)n;return false;}
static bool sprite_program_fragment(void*u,const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d,const MarvelSpriteFragment*f){(void)u;(void)p;(void)d;(void)f;return false;}
static bool sprite_program_sample(void*u,const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d,float x,float y,float out[4]){(void)u;(void)p;(void)d;(void)x;(void)y;(void)out;return false;}
static bool sprite_effect_create_native(void*u,MarvelOriginalSpriteEffect*e,const MarvelSpriteEffectMetadata*m,const void**native,uint64_t*id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 if(!sprite_effect_source_owner(u,e,true)||m!=&e->metadata||!m->complete||!native||*native||!id||*id||a->sprite_program_id||
    a->serial==UINT64_MAX||!marvel_source_graphics_resources_owns(b->resources,e,e->source_identity,&b->effect_resource))return false;
 a->sprite_native_gate_reached=true;a->sprite_program_id=++a->serial;
 a->sprite_program_ops=(MarvelOriginalSpriteProgramOps){.ctx=a,.owns_create=sprite_program_create_owns,
  .retain_shader=sprite_program_shader_retain,.owns_shader=sprite_program_shader_owned,.owns_native=sprite_program_native_owns,
  .owns_select=sprite_program_select_owns,.owns_matrix_write=sprite_program_matrix,.owns_apply=sprite_program_apply,
  .activate=sprite_program_activate,.owns_active=sprite_program_active,.owns_draw=sprite_program_draw,
  .owns_vertex=sprite_program_vertex,.owns_fragment=sprite_program_fragment,.sample=sprite_program_sample};
 if(!marvel_original_sprite_programs_prepare(&a->sprite_programs,&a->sprite_program_ops,e,a->sprite_program_id))return false;
 *native=&a->sprite_programs;*id=a->sprite_program_id;return true;
}
static bool sprite_effect_native_owns(void*u,const MarvelOriginalSpriteEffect*e,const void*n,uint64_t id){
 NativeApp*a=u;return n==&a->sprite_programs&&id==a->sprite_program_id&&marvel_original_sprite_programs_owns(&a->sprite_programs,e,id);
}
static bool sprite_effect_read_values(void*u,const MarvelOriginalSpriteEffect*e,unsigned i,uint32_t**v,size_t*n){
 NativeApp*a=u;return sprite_effect_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_sprite_programs_read_values(&a->sprite_programs,e,i,v,n);
}
static bool sprite_effect_owns_values(void*u,const MarvelOriginalSpriteEffect*e,unsigned i,const uint32_t*v,size_t n){
 NativeApp*a=u;return sprite_effect_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_sprite_programs_owns_values(&a->sprite_programs,e,i,v,n);
}
static bool sprite_effect_select(void*u,MarvelOriginalSpriteEffect*e,const MarvelOriginalEffectTechnique*t){
 NativeApp*a=u;return sprite_effect_native_owns(u,e,e->native_effect,e->native_identity)&&marvel_original_sprite_programs_select(&a->sprite_programs,e,t);
}
