static bool sprite_effect_create_native(void*u,MarvelOriginalSpriteEffect*e,const MarvelSpriteEffectMetadata*m,const void**native,uint64_t*id){
 NativeApp*a=u;MarvelSourceSpriteBatch*b=&a->source_sprite_batch;
 if(sprite_effect_source_owner(u,e,true)&&m==&e->metadata&&m->complete&&native&&!*native&&id&&!*id&&
    marvel_source_graphics_resources_owns(b->resources,e,e->source_identity,&b->effect_resource))
  a->sprite_native_gate_reached=true;
 return false;
}
static bool sprite_effect_native_owns(void*u,const MarvelOriginalSpriteEffect*e,const void*n,uint64_t id){(void)u;(void)e;(void)n;(void)id;return false;}
static bool sprite_effect_read_values(void*u,const MarvelOriginalSpriteEffect*e,unsigned i,uint32_t**v,size_t*n){(void)u;(void)e;(void)i;(void)v;(void)n;return false;}
static bool sprite_effect_owns_values(void*u,const MarvelOriginalSpriteEffect*e,unsigned i,const uint32_t*v,size_t n){(void)u;(void)e;(void)i;(void)v;(void)n;return false;}
static bool sprite_effect_select(void*u,MarvelOriginalSpriteEffect*e,const MarvelOriginalEffectTechnique*t){(void)u;(void)e;(void)t;return false;}
