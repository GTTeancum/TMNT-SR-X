/* Reached original embedded FNA AlphaTestEffect source context. Current
   native physical SM2/PRES owner is explicitly absent; no ctor success. */
static bool alpha_effect_owner(void*u,const MarvelOriginalAlphaTestEffect*e,bool constructing){
 NativeApp*a=u;MarvelProductBootRenderer*r=a?&a->render.renderer:NULL;
 if(!root(a)||!r||e!=&a->alpha_effect||!a->alpha_identity||e->source_effect!=e||
    e->source_identity!=a->alpha_identity||e->graphics_device!=r->source_init||
    !r->source_init||e->device_identity!=r->source_init->device_identity||e->generation!=a->generation||
    r->source_init!=&a->platform.source_init||r->source_resources!=&a->platform.source_resources||
    !r->source_init->viewport_native_store||!r->source_init->sampler1_set)return false;
 if(constructing)return a->alpha_constructing&&e->constructing&&!r->source_alpha_field&&
  marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT);
 return r->source_alpha_field==e&&e->constructed&&!a->alpha_constructing&&
  marvel_source_graphics_resources_owns(r->source_resources,e,e->source_identity,&a->alpha_link);
}
static bool alpha_resource_owns(void*u,const MarvelOriginalAlphaTestEffect*e,MarvelCookedBytes raw,uint64_t id){
 NativeApp*a=u;return a&&e==&a->alpha_effect&&a->alpha_resource_id&&id==a->alpha_resource_id&&raw.data==a->alpha_resource.data&&
  raw.size==a->alpha_resource.size&&raw.size==5592&&alpha_effect_owner(u,e,e->constructing);
}
static bool alpha_resource_read(void*u,const MarvelOriginalAlphaTestEffect*e,MarvelCookedBytes*out,uint64_t*id){
 NativeApp*a=u;if(!out||out->data||out->size||!id||*id||!alpha_effect_owner(u,e,true))return false;
 if(!a->alpha_resource.data){
  if(a->alpha_resource_id||a->serial==UINT64_MAX)return false;
  /* Private exact original FNA manifest resource extracted from supplied
     FNA.dll, never arbitrary desktop or generated alpha shader. */
  size_t n=0;void*b=dataReadFile("resources/FNA/AlphaTestEffect.fxb",&n);
  static const uint8_t sha[32]={0x6d,0xb6,0x96,0x51,0x1b,0x0a,0x5a,0xe5,0x2b,0xe0,0x2c,0xff,0x9c,0x90,0x2d,0x28,0x04,0x6a,0xdb,0xcb,0x7e,0x6c,0x15,0x6a,0x09,0xb7,0xe3,0xf6,0x30,0x15,0x3a,0x48};
  uint8_t h[32];if(!b||n!=5592){free(b);return false;}
  marvel_source_sha256(b,n,h);if(memcmp(h,sha,32)){free(b);return false;}
  a->alpha_resource=(MarvelCookedBytes){b,n};a->alpha_resource_id=++a->serial;
 }
 *out=a->alpha_resource;*id=a->alpha_resource_id;return alpha_resource_owns(u,e,*out,*id);
}
static bool alpha_alloc_owns(void*u,const MarvelOriginalAlphaTestEffect*e,MarvelAlphaAllocationKind k,const void*obj,unsigned ordinal,uint64_t id){
 NativeApp*a=u;if(!obj||!id||!alpha_effect_owner(u,e,e->constructing))return false;
 for(size_t i=0;i<a->alpha_allocation_count;i++){const MarvelAlphaAllocation*v=a->alpha_allocations+i;
  if(v->object==obj&&v->identity==id&&v->kind==k&&v->ordinal==ordinal)return true;
 }return false;
}
static bool alpha_alloc_retain(void*u,MarvelOriginalAlphaTestEffect*e,MarvelAlphaAllocationKind k,const void*obj,unsigned ordinal,uint64_t*out){
 NativeApp*a=u;if(!alpha_effect_owner(u,e,true)||!obj||!out||*out||!k||a->alpha_allocation_count>=MARVEL_ALPHA_ALLOCS||a->serial==UINT64_MAX)return false;
 for(size_t i=0;i<a->alpha_allocation_count;i++)if(a->alpha_allocations[i].object==obj||
   (a->alpha_allocations[i].kind==k&&a->alpha_allocations[i].ordinal==ordinal))return false;
 *out=++a->serial;a->alpha_allocations[a->alpha_allocation_count++]=(MarvelAlphaAllocation){obj,*out,k,ordinal};return true;
}
static bool alpha_base_graphics_resource(void*u,MarvelOriginalAlphaTestEffect*e){
 NativeApp*a=u;size_t resources=0;MarvelProductBootRenderer*r=&a->render.renderer;
 /* Actual prior source resources: 262 Texture2D, full source SpriteBatch
    + its VB/VertexDeclaration/IB/embedded SpriteEffect (5), then 5 named original Effects.
    Current truthful root cannot enter until actual SpriteBatch owner. */
 return alpha_effect_owner(u,e,true)&&!a->alpha_link.device&&e->sampler_map&&
  r->owns_source_sprite_batch&&r->owns_source_sprite_batch(r)&&
  marvel_source_graphics_resources_count(r->source_resources,&resources)&&resources==272&&
  marvel_source_graphics_resources_add(r->source_resources,e,e->source_identity,&a->alpha_link);
}
static bool alpha_create_native(void*u,MarvelOriginalAlphaTestEffect*e,const MarvelAlphaMetadata*m,const void**native,uint64_t*id){
 NativeApp*a=u;
 if(alpha_effect_owner(u,e,true)&&m==&e->metadata&&m->complete&&native&&!*native&&id&&!*id&&
    marvel_source_graphics_resources_owns(a->render.renderer.source_resources,e,e->source_identity,&a->alpha_link))
  a->alpha_native_gate_reached=true;
 /* Native existing original effect backend only admits nine SM3 game
    programs, not this exact eight SM2 + two PRES AlphaTest effect. */
 return false;
}
static bool alpha_native_owns(void*u,const MarvelOriginalAlphaTestEffect*e,const void*n,uint64_t id){(void)u;(void)e;(void)n;(void)id;return false;}
static bool alpha_read_native_values(void*u,const MarvelOriginalAlphaTestEffect*e,unsigned row,uint32_t**v,size_t*n){(void)u;(void)e;(void)row;(void)v;(void)n;return false;}
static bool alpha_owns_native_values(void*u,const MarvelOriginalAlphaTestEffect*e,unsigned row,const uint32_t*v,size_t n){(void)u;(void)e;(void)row;(void)v;(void)n;return false;}
static bool alpha_select_technique(void*u,MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectTechnique*t){(void)u;(void)e;(void)t;return false;}
static bool alpha_owns_set(void*u,const MarvelOriginalAlphaTestEffect*e,MarvelAlphaSetter kind,const void*r,uint64_t visit,const float*v,size_t count,int scalar){
 NativeApp*a=u;MarvelProductBootRenderer*b=&a->render.renderer;
 if(!alpha_effect_owner(u,e,false)||r!=b||!visit||visit!=a->alpha_set_visit||kind!=e->source_setters+1||
    !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return false;
 if(kind==MAE_SET_VERTEX_COLOR||kind==MAE_SET_FUNCTION||kind==MAE_SET_REFERENCE)
  return !v&&!count&&scalar==(kind==MAE_SET_VERTEX_COLOR?1:kind==MAE_SET_FUNCTION?6:0);
 if(!v)return false;
 if(kind==MAE_SET_DIFFUSE){if(count!=3)return false;for(unsigned i=0;i<3;i++)if(v[i]!=1.f)return false;return true;}
 if(count!=16)return false;
 if(kind==MAE_SET_PROJECTION)return !memcmp(v,b->source_init->default_projection,16*sizeof *v);
 if(kind==MAE_SET_WORLD||kind==MAE_SET_VIEW){for(unsigned i=0;i<16;i++)if(v[i]!=(i%5==0?1.f:0.f))return false;return true;}
 return false;
}
static bool alpha_set_source(NativeApp*a,MarvelAlphaSetter k,const float*v,size_t n,int scalar){
 if(a->serial==UINT64_MAX||a->alpha_set_visit)return false;
 a->alpha_set_visit=++a->serial;bool ok=marvel_original_alpha_effect_source_set(&a->alpha_effect,&a->render.renderer,a->alpha_set_visit,k,v,n,scalar);
 a->alpha_set_visit=0;return ok;
}
static bool source_alpha_test_owns(const MarvelProductBootRenderer*r,uint64_t id){
 NativeApp*a=actual;return a&&r==&a->render.renderer&&id&&id==a->alpha_effect.native_identity&&
  a->alpha_effect.source_setters==7&&marvel_original_alpha_effect_owns(&a->alpha_effect,&a->alpha_effect,a->alpha_identity);
}
static bool source_alpha_test_construct(MarvelProductBootRenderer*r,uint64_t*out){
 NativeApp*a=actual;if(!root(a)||r!=&a->render.renderer||!out||*out||r->source_alpha_field||
    a->alpha_identity||a->alpha_constructing||!r->source_init||!r->source_init->viewport_native_store||
    !r->source_init->sampler1_set||a->serial==UINT64_MAX||
    !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return false;
 a->alpha_identity=++a->serial;a->alpha_constructing=true;
 a->alpha_ops=(MarvelOriginalAlphaOps){.ctx=a,.owns_effect=alpha_effect_owner,.read_resource=alpha_resource_read,.owns_resource=alpha_resource_owns,
  .retain=alpha_alloc_retain,.owns_allocation=alpha_alloc_owns,.base_graphics_resource=alpha_base_graphics_resource,
  .create_native_effect=alpha_create_native,.owns_native_effect=alpha_native_owns,.read_native_values=alpha_read_native_values,
  .owns_native_values=alpha_owns_native_values,.select_actual_technique=alpha_select_technique,.owns_set=alpha_owns_set};
 bool ok=marvel_original_alpha_effect_construct(&a->alpha_effect,&a->alpha_ops,&a->alpha_effect,a->alpha_identity,
     r->source_init,r->source_init->device_identity,a->generation);
 a->alpha_constructing=false;
 if(!ok)return false;
 /* Actual Renderer._alphaTestFX store only after genuine ctor return. */
 r->source_alpha_field=&a->alpha_effect;
 static const float white[3]={1,1,1},identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 if(!alpha_set_source(a,MAE_SET_VERTEX_COLOR,NULL,0,1)||!alpha_set_source(a,MAE_SET_DIFFUSE,white,3,0)||
    !alpha_set_source(a,MAE_SET_FUNCTION,NULL,0,6)||!alpha_set_source(a,MAE_SET_REFERENCE,NULL,0,0)||
    !alpha_set_source(a,MAE_SET_WORLD,identity,16,0)||!alpha_set_source(a,MAE_SET_VIEW,identity,16,0)||
    !alpha_set_source(a,MAE_SET_PROJECTION,r->source_init->default_projection,16,0)||
    !source_alpha_test_owns(r,a->alpha_effect.native_identity))return false;
 *out=a->alpha_effect.native_identity;return true;
}
