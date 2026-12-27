#include "marvel_prologue_raw_texture_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_prologue_raw_texture_file.h"
static const char *const plain[2]={"bg/prologue/main01","bg/prologue/main00"};
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size==b.size;}
static bool manager_same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static int key_row(MarvelCookedBytes k){
 for(unsigned i=0;i<2;i++){
  const char*s=marvel_prologue_first_static_key(i);MarvelCookedBytes a={(const uint8_t*)s,strlen(s)};
  if(equal(k,a))return (int)i;
 }
 return -1;
}
static bool live(const MarvelPrologueRawTextureSource*o){
 if(!o||!o->prepared||o->failed||!o->ops||!o->cache||!o->physical||!o->cache->prepared||o->cache->failed||
    !o->physical->prepared||o->physical->failed||o->physical->closed||!o->cache->content||
    o->physical->generation!=o->cache->content->generation||!o->ops->owns_actual_root(o->ops->ctx,o))return false;
 const MarvelPrologueSceneContentLoad*c=o->cache->content;
 return marvel_prologue_scene_content_owns_read(c,c->scene,c->file.decoded);
}
bool marvel_prologue_raw_texture_prepare(MarvelPrologueRawTextureSource*o,const MarvelPrologueRawTextureOps*ops,const MarvelPrologueTextureCache*c,MarvelPrologueFirstStaticBacking*p){
 if(!o||o->prepared||!ops||!ops->owns_actual_root||!ops->owns_original_xnb_route||!c||!p)return false;
 *o=(MarvelPrologueRawTextureSource){.ops=ops,.cache=c,.physical=p,.prepared=true};
 if(!live(o)){o->failed=true;return false;}return true;
}
static bool typed_cache(const MarvelPrologueRawTextureSource*o,MarvelProductContentContext manager,MarvelSourceObjectCache**out){
 const MarvelPrologueTextureCache*c=o->cache;
 return marvel_product_frontend_disc_typed_cache(c->content->disc,manager,out)&&
   c->ops->owns_cache_coverage(c->ops->ctx,c,manager,*out);
}
static bool source_object(const MarvelPrologueRawTextureSource*o,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,uint64_t id,unsigned row){
 if(!live(o)||row>=2||!id||!a||!a->typed||!a->layer)return false;
 const MarvelPrologueTextureCache*c=o->cache;const MarvelPrologueTexture2D*t=c->texture2d[row];
 return key_row(key)==(int)row&&a==c->reader->textures[row].texture&&
   a->layer==&c->reader->layer&&a->layer->diagnostic&&a->layer->diagnostic_content==c->content&&
   same(key,a->typed->texture.texture_asset_path)&&t&&same(t->source_path,key)&&t->identity==id&&
   manager_same(t->manager,manager)&&c->ops->owns_identity(c->ops->ctx,c,t,id);
}
static bool inflight(const MarvelPrologueRawTextureSource*o,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,uint64_t id,unsigned row){
 if(!o||!o->cache||row>=2||!source_object(o,a,manager,key,id,row))return false;
 const MarvelPrologueTextureCache*c=o->cache;MarvelSourceObjectCache*z=NULL;
 const MarvelSourceObjectCacheItem*i=c->inflight_item;
 return c->entered&&c->inflight_type==MPT_TEXTURE2D&&c->inflight_visit==MPT_NATIVE_LOAD&&
   c->inflight_actor==a&&c->inflight_identity==id&&manager_same(c->inflight_manager,manager)&&
   i&&!i->object&&!i->object_identity&&!strcmp(i->key,plain[row])&&typed_cache(o,manager,&z)&&
   marvel_source_object_cache_owns_item(z,i)&&z->stack.count&&z->stack.rows[z->stack.count-1]==i;
}
/* Real source typed Texture2D is either still in the same exact load
   transaction or has already been published into the same source cache. */
static bool retained(const MarvelPrologueRawTextureSource*o,unsigned row){
 if(!live(o)||row>=2)return false;
 const MarvelPrologueRawTextureSlot*s=o->slots+row;
 if(!s->accepted||!s->item||!s->identity||s->generation!=o->cache->content->generation||
    !source_object(o,s->actor,s->manager,s->key,s->identity,row))return false;
 unsigned actual=2;
 if(!marvel_prologue_first_static_source(s->key,s->raw,&actual)||actual!=row)return false;
 if(inflight(o,s->actor,s->manager,s->key,s->identity,row))return s->item==o->cache->inflight_item;
 MarvelSourceObjectCache*z=NULL;const MarvelSourceObjectCacheItem*i=NULL;
 const MarvelPrologueTexture2D*t=o->cache->texture2d[row];
 return typed_cache(o,s->manager,&z)&&marvel_source_object_cache_lookup(z,plain[row],&i)&&i==s->item&&
   i&&i->object==t&&i->object_identity==s->identity;
}
bool marvel_prologue_raw_texture_owns_load(void*u,const MarvelPrologueFirstStaticBacking*p,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t manager,uint64_t gen,uint64_t id){
 MarvelPrologueRawTextureSource*o=u;int row=key_row(key);
 if(!live(o)||p!=o->physical||row<0)return false;
 const MarvelPrologueRawTextureSlot*s=o->slots+row;
 return s->accepted&&s->manager.manager==manager&&s->generation==gen&&s->identity==id&&same(s->raw,raw)&&
   inflight(o,s->actor,s->manager,s->key,id,(unsigned)row)&&s->item==o->cache->inflight_item;
}
bool marvel_prologue_raw_texture_owns_raw(void*u,const MarvelPrologueFirstStaticBacking*p,MarvelCookedBytes key,MarvelCookedBytes raw,uint64_t manager,uint64_t gen){
 MarvelPrologueRawTextureSource*o=u;int row=key_row(key);
 if(!live(o)||p!=o->physical||row<0||!retained(o,(unsigned)row))return false;
 const MarvelPrologueRawTextureSlot*s=o->slots+row;
 return s->manager.manager==manager&&s->generation==gen&&same(s->raw,raw);
}
bool marvel_prologue_raw_texture_owns_logical(void*u,const MarvelPrologueFirstStaticBacking*p,const MarvelPrologueFirstStaticLogical*l){
 MarvelPrologueRawTextureSource*o=u;
 if(!live(o)||p!=o->physical||!l||l->row>=2||l!=p->logical+l->row||!retained(o,l->row))return false;
 const MarvelPrologueRawTextureSlot*s=o->slots+l->row;
 return l->owner==p&&l->live&&!l->retired&&l->lease&&l->manager==s->manager.manager&&l->source_generation==s->generation&&
   l->identity==s->identity&&same(l->raw,s->raw)&&
   (s->logical==l||(!s->logical&&inflight(o,s->actor,s->manager,s->key,s->identity,l->row)));
}
bool marvel_prologue_raw_texture_load(void*u,const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,uint64_t id,MarvelPrologueTextureBacking*out){
 MarvelPrologueRawTextureSource*o=u;int row=key_row(key);
 if(!live(o)||c!=o->cache||row<0||!out||out->native_texture||out->lease||
    !inflight(o,a,manager,key,id,(unsigned)row)||
    !marvel_product_process_texture_manifest_owns_probes(c->content->process,c,a,manager,key)||
    !o->ops->owns_original_xnb_route(o->ops->ctx,o,a,manager,key,id))return false;
 MarvelPrologueRawTextureSlot*s=o->slots+row;MarvelCookedBytes raw={0};
 unsigned actual=2;
 if(s->accepted||s->raw.data||!marvel_prologue_raw_file_read((unsigned)row,key,&raw)||
    !marvel_prologue_first_static_source(key,raw,&actual)||actual!=(unsigned)row){
  free((void*)raw.data);o->failed=true;return false;
 }
 *s=(MarvelPrologueRawTextureSlot){.actor=a,.item=c->inflight_item,.manager=manager,.key=key,.raw=raw,.generation=c->content->generation,.identity=id,.accepted=true};
 const MarvelPrologueFirstStaticLogical*l=NULL;
 if(!marvel_prologue_raw_texture_owns_load(o,o->physical,key,raw,manager.manager,s->generation,id)||
    !marvel_prologue_first_static_load(o->physical,key,raw,manager.manager,s->generation,id,&l)||!l||
    !marvel_prologue_raw_texture_owns_logical(o,o->physical,l)){o->failed=true;return false;}
 s->logical=l;
 *out=(MarvelPrologueTextureBacking){.native_texture=l,.lease=l->lease,.generation=l->source_generation,.width=l->width,.height=l->height};
 if(!marvel_prologue_raw_texture_owns(o,c,a,manager,key,id,out)){o->failed=true;return false;}
 return true;
}
bool marvel_prologue_raw_texture_owns(void*u,const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,uint64_t id,const MarvelPrologueTextureBacking*b){
 MarvelPrologueRawTextureSource*o=u;int row=key_row(key);
 if(!live(o)||c!=o->cache||row<0||!b||!retained(o,(unsigned)row))return false;
 const MarvelPrologueRawTextureSlot*s=o->slots+row;const MarvelPrologueFirstStaticLogical*l=s->logical;
 return s->actor==a&&manager_same(s->manager,manager)&&s->identity==id&&l&&
   b->native_texture==l&&b->lease==l->lease&&b->generation==l->source_generation&&b->width==l->width&&b->height==l->height&&
   marvel_prologue_first_static_owns(o->physical,l);
}
#endif
