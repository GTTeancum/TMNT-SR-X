#include "marvel_prologue_texture_cache.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_source_singletons.h"
#include "marvel_source_identity_time.h"
#include <SDL_timer.h>
#include <stdlib.h>
#include <string.h>
static const char *const plain[2]={"bg/prologue/main01","bg/prologue/main00"};
static const char *const filename[2]={"Main01","Main00"};
static const char *const authored[2]={"BG\\Prologue\\Main01","BG\\Prologue\\Main00"};
static const unsigned width[2]={2565,407};
static bool equal(MarvelCookedBytes k,const char*s){return k.data&&k.size==strlen(s)&&!memcmp(k.data,s,k.size);}
static bool same_context(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool content_live(const MarvelPrologueTextureCache*c){
 if(!c||!c->prepared||c->failed||!c->ops||!c->reader||!c->content||c->reader->content!=c->content||
    !c->reader->prepared||c->reader->failed||!c->content->process||!c->content->scene||!c->scene_item||!c->content->cache_item||
    !marvel_prologue_scene_content_owns_read(c->content,c->content->scene,c->content->file.decoded))return false;
 MarvelSourceObjectCache*z=NULL;
 return marvel_product_frontend_disc_typed_cache(c->content->disc,c->content->manager,&z)&&
   marvel_source_object_cache_owns_item(z,c->scene_item)&&!strcmp(c->scene_item->key,"level/scene2d/levelprologue/levelprologue")&&
   !c->scene_item->object&&!c->scene_item->object_identity&&c->ops->owns_scene_item(c->ops->ctx,c,c->scene_item,c->content->cache_item);
}
bool marvel_prologue_texture_cache_prepare(MarvelPrologueTextureCache*c,const MarvelPrologueTextureCacheOps*o,MarvelPrologueSceneContentLoad*s,const MarvelPrologueDiagnosticReader*r,const MarvelSourceObjectCacheItem*i){
 if(!c||c->prepared||!o||!s||!r||!i||!o->owns_path_setter||!o->owns_cache_coverage||!o->owns_scene_item||!o->visit_load||
   !o->next_identity||!o->owns_identity||!o->load_native_texture||!o->owns_native_texture)return false;
 *c=(MarvelPrologueTextureCache){.ops=o,.content=s,.reader=r,.scene_item=i,.prepared=true};
 if(!content_live(c)){c->failed=true;return false;}return true;
}
static bool actor_live(const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelCookedBytes path,unsigned i,bool setter){
 if(!content_live(c)||!a||i>=2||!equal(path,authored[i])||a->layer!=&c->reader->layer||!a->layer->diagnostic||
    a->layer->diagnostic_content!=c->content||a->layer->diagnostic_scene_object!=c->content->scene||
    !a->typed||!a->typed->is_texture||!a->data||a->data->typed!=a->typed||
    !equal(a->typed->texture.texture_asset_path,authored[i])||
    c->reader->textures[i].texture!=a||c->reader->textures[i].data!=a->data||
    !c->reader->textures[i].base_read||c->reader->textures[i].texture_path.data!=path.data||
    c->reader->textures[i].texture_path.size!=path.size)return false;
 return !setter||(a->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&a->layer->constructing_row==a->typed&&
   c->ops->owns_path_setter(c->ops->ctx,c,a,path));
}
typedef struct LoadRoute {
 MarvelProductContentContext manager;
 MarvelSourceObjectCache *cache;
 char key[192];
} LoadRoute;
static bool manager_cache(const MarvelPrologueTextureCache*c,MarvelProductContentContext m,MarvelSourceObjectCache**z){
 return marvel_product_frontend_disc_typed_cache(c->content->disc,m,z)&&c->ops->owns_cache_coverage(c->ops->ctx,c,m,*z);
}
static bool visit(MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelCookedBytes path,LoadRoute*r,MarvelPrologueTextureCacheType t,MarvelPrologueTextureCacheVisit v){
 if(!content_live(c)||!c->entered||c->inflight_actor!=a)return false;
 c->inflight_manager=r->manager;c->inflight_type=t;c->inflight_visit=v;
 return c->ops->visit_load(c->ops->ctx,c,a,path,r->manager,t,v);
}
static bool route(MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelCookedBytes path,unsigned i,MarvelPrologueTextureCacheType t,LoadRoute*r){
 if(!actor_live(c,a,path,i,true)||!r||r->cache||!c->content->names||
   c->content->disc->source->owns_current_global_worker(c->content->disc->source->ctx,c->content->generation))return false;
 uint64_t names=0;
 if(!marvel_product_source_preloaded_names_owns(c->content->process->globals->source_singletons,&names)||names!=c->content->names)return false;
 /* Original #20055 global IsAssetLoaded checks plain normalized lowercase
    key for BOTH wrapper and underlying; #9777 appends "Reloadable" only
    AFTER manager selection. Reevaluate for nested default overload. */
 MarvelProductContentContext global={.manager=c->content->disc->global_manager,.global=true};
 MarvelSourceObjectCache*g=NULL;const MarvelSourceObjectCacheItem*prior=NULL;
 if(!manager_cache(c,global,&g)||!marvel_source_object_cache_lookup(g,plain[i],&prior))return false;
 r->manager=(c->content->current.use_global_content||prior)?global:c->content->consumer;
 if(!manager_cache(c,r->manager,&r->cache))return false;
 if(t==MPT_RELOADABLE){if(!marvel_source_object_cache_reloadable_key(plain[i],r->key))return false;}
 else if(t==MPT_TEXTURE2D)memcpy(r->key,plain[i],strlen(plain[i])+1);
 else return false;
 return visit(c,a,path,r,t,MPT_SELECT);
}
bool marvel_prologue_texture_cache_owns_fallback(const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes path,MarvelPrologueTextureCacheVisit phase){
 if(!c||!c->entered||c->count>=2||!c->inflight_item||c->inflight_actor!=a||c->inflight_type!=MPT_TEXTURE2D||
    c->inflight_visit!=phase||!same_context(c->inflight_manager,manager)||!actor_live(c,a,path,c->count,true))return false;
 unsigned i=c->count;const MarvelSourceObjectCacheItem*item=c->inflight_item;MarvelSourceObjectCache*z=NULL;
 if(item->object||item->object_identity||strcmp(item->key,plain[i])||
    !manager_cache(c,manager,&z)||!marvel_source_object_cache_owns_item(z,item)||
    !z->stack.count||z->stack.rows[z->stack.count-1]!=item)return false;
 if(phase==MPT_NATIVE_LOAD){
  const MarvelPrologueTexture2D*t=c->texture2d[i];
  return t&&t->identity&&t->identity==c->inflight_identity&&same_context(t->manager,manager)&&
     c->ops->owns_identity(c->ops->ctx,c,t,t->identity);
 }
 return (phase==MPT_BINARY_LOOKUP||phase==MPT_RAWDATA_MISS||phase==MPT_JSON_LOOKUP)&&!c->texture2d[i]&&!c->inflight_identity;
}
static bool owns_underlying(const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,const MarvelPrologueTexture2D*t,unsigned i){
 if(!t||!t->identity||!c->ops->owns_identity(c->ops->ctx,c,t,t->identity)||!equal(t->source_path,authored[i])||t->backing.generation!=c->content->generation||
    !t->backing.native_texture||t->backing.native_texture==t||!t->backing.lease||t->backing.width!=width[i]||t->backing.height!=288||
    (i&&(!c->texture2d[0]||t->identity==c->texture2d[0]->identity||t->backing.native_texture==c->texture2d[0]->backing.native_texture||
       t->backing.lease==c->texture2d[0]->backing.lease||!c->wrapper[0]||t->identity==c->wrapper[0]->identity)))return false;
 MarvelSourceObjectCache*z=NULL;const MarvelSourceObjectCacheItem*item=NULL;
 return manager_cache(c,t->manager,&z)&&marvel_source_object_cache_lookup(z,plain[i],&item)&&item&&
  item->object==t&&item->object_identity==t->identity&&
  c->ops->owns_native_texture(c->ops->ctx,c,a,t->manager,t->source_path,t->identity,&t->backing);
}
static uint64_t finished(const MarvelSourceObjectCacheItem*i){return i->started_ms+(uint32_t)(SDL_GetTicks()-(uint32_t)i->started_ms);}
static bool read_2d(MarvelPrologueTextureCache*c,MarvelProloguePhysicalTexture*a,MarvelCookedBytes path,unsigned i,MarvelPrologueTexture2D**out){
 LoadRoute r={0};if(!route(c,a,path,i,MPT_TEXTURE2D,&r)||SDL_TryLockMutex(c->content->content_lock))return false;
 bool ok=false;const MarvelSourceObjectCacheItem*prior=NULL;MarvelSourceObjectCacheItem*item=NULL;MarvelPrologueTexture2D*t=NULL;
 if(!marvel_source_object_cache_lookup(r.cache,r.key,&prior))goto done;
 if(prior){
  t=c->texture2d[i];
  if(!t||prior->object!=t||!same_context(t->manager,r.manager)||!owns_underlying(c,a,t,i)||!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_LOOKUP_HIT))goto done;
 }else{
  if(c->texture2d[i]||!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_REPLACEMENT_CHECK))goto done;
  uint32_t started=SDL_GetTicks();
  if(!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_MISS_NOTICE)||
     !marvel_source_object_cache_begin(r.cache,r.key,filename[i],started,&item)||
     !visit(c,a,path,&r,MPT_TEXTURE2D,MPT_DLC_MISS))goto done;
  /* #9777 exact generic fallback order. These are actual prior source
     cache/route occurrences, not a physical DVD absence assumption.
     Original binary and JSON probes use same retained #9795 static.
     Root independently owns RawDataMode false/LoadRawData null and
     actual compressedJsonCache miss at the corresponding visits. */
  c->inflight_item=item;c->inflight_identity=0;
  MarvelProductProcessCtor*p=c->content->process;
  if(!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_BINARY_LOOKUP)||
     !marvel_product_process_texture_manifest_probe(p,c,a,r.manager,path,false)||
     !visit(c,a,path,&r,MPT_TEXTURE2D,MPT_RAWDATA_MISS)||
     !marvel_prologue_texture_cache_owns_fallback(c,a,r.manager,path,MPT_RAWDATA_MISS)||
     !visit(c,a,path,&r,MPT_TEXTURE2D,MPT_JSON_LOOKUP)||
     !marvel_product_process_texture_manifest_probe(p,c,a,r.manager,path,true))goto done;
  t=calloc(1,sizeof*t);if(!t)goto done;c->texture2d[i]=t;
  t->manager=r.manager;t->source_path=path;
  if(!c->ops->next_identity(c->ops->ctx,c,t,&t->identity)||!t->identity||
     !c->ops->owns_identity(c->ops->ctx,c,t,t->identity))goto done;
  c->inflight_identity=t->identity;c->inflight_item=item;
  if(!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_NATIVE_LOAD)||
     !marvel_product_process_texture_manifest_owns_probes(p,c,a,r.manager,path)||
     !c->ops->load_native_texture(c->ops->ctx,c,a,t->manager,path,t->identity,&t->backing)||
     !t->backing.native_texture||!t->backing.lease||t->backing.generation!=c->content->generation||t->backing.width!=width[i]||t->backing.height!=288||
     !c->ops->owns_native_texture(c->ops->ctx,c,a,t->manager,path,t->identity,&t->backing)||
     !marvel_source_object_cache_publish(r.cache,item,t,t->identity,finished(item))||
     !owns_underlying(c,a,t,i)||!visit(c,a,path,&r,MPT_TEXTURE2D,MPT_COMPLETE_NOTICE))goto done;
 }
 *out=t;ok=true;
done:
 if(SDL_UnlockMutex(c->content->content_lock))ok=false;
 return ok;
}
static bool owns_wrapper(const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,const MarvelPrologueReloadableTexture*w,unsigned i){
 if(!w||!w->identity||!c->ops->owns_identity(c->ops->ctx,c,w,w->identity)||!w->instance_properties||w->instance_properties->count||w->saved_data_scope!=3||!w->has_focus||!w->initialized||
   !w->first_now||!w->last_update||!equal(w->filename,authored[i])||!w->texture||w->texture!=c->texture2d[i]||
   w->identity==w->texture->identity||
   (i&&(!c->wrapper[0]||w->identity==c->wrapper[0]->identity||!c->texture2d[0]||w->identity==c->texture2d[0]->identity)))return false;
 MarvelSourceObjectCache*z=NULL;const MarvelSourceObjectCacheItem*item=NULL;char key[192];
 return manager_cache(c,w->manager,&z)&&marvel_source_object_cache_reloadable_key(plain[i],key)&&
   marvel_source_object_cache_lookup(z,key,&item)&&item&&item->object==w&&item->object_identity==w->identity&&
   owns_underlying(c,a,w->texture,i);
}
bool marvel_prologue_texture_cache_load(MarvelPrologueTextureCache*c,MarvelProloguePhysicalTexture*a,MarvelCookedBytes path,MarvelPrologueTextureLease*out){
 if(!c||!out||out->source_texture||out->native_texture||out->lease||c->entered||c->count>=2)return false;
 unsigned i=c->count;if(!actor_live(c,a,path,i,true))return false;
 c->entered=true;c->inflight_actor=a;LoadRoute r={0};bool ok=false,locked=false;
 const MarvelSourceObjectCacheItem*prior=NULL;MarvelSourceObjectCacheItem*item=NULL;MarvelPrologueReloadableTexture*w=NULL;
 if(!route(c,a,path,i,MPT_RELOADABLE,&r)||SDL_TryLockMutex(c->content->content_lock))goto done;
 locked=true;
 if(!marvel_source_object_cache_lookup(r.cache,r.key,&prior))goto done;
 if(prior){
  w=c->wrapper[i];
  if(!w||prior->object!=w||!same_context(w->manager,r.manager)||!owns_wrapper(c,a,w,i)||!visit(c,a,path,&r,MPT_RELOADABLE,MPT_LOOKUP_HIT))goto done;
 }else{
  if(c->wrapper[i]||!visit(c,a,path,&r,MPT_RELOADABLE,MPT_REPLACEMENT_CHECK))goto done;
  uint32_t started=SDL_GetTicks();
  if(!visit(c,a,path,&r,MPT_RELOADABLE,MPT_MISS_NOTICE)||
     !marvel_source_object_cache_begin(r.cache,r.key,filename[i],started,&item)||
     !visit(c,a,path,&r,MPT_RELOADABLE,MPT_DLC_MISS))goto done;
  w=calloc(1,sizeof*w);if(!w)goto done;c->wrapper[i]=w;w->manager=r.manager;
  /* #15449 initial filename ""/actual DateTime.Now; #9685
     SavedDataScope3, HasFocus=true, new own instanceProperties. */
  static const uint8_t empty[]="";
  w->filename=(MarvelCookedBytes){empty,0};
  if(!marvel_source_local_datetime_ticks(NULL,&w->first_now))goto done;
  w->last_update=w->first_now;w->saved_data_scope=3;w->has_focus=true;
  w->instance_properties=calloc(1,sizeof*w->instance_properties);if(!w->instance_properties)goto done;
  if(!c->ops->next_identity(c->ops->ctx,c,w,&w->identity)||!w->identity||
     !c->ops->owns_identity(c->ops->ctx,c,w,w->identity))goto done;
  w->filename=path;
  /* #15450 actual nested default LoadContent<Texture2D>, set_Texture,
     then second DateTime.Now. Original #9699 Init source HasFocus/
     Initialized true; #15447 nonpool AddMessageLinks calls literal ret. */
  if(!read_2d(c,a,path,i,&w->texture)||!w->texture||
     !marvel_source_local_datetime_ticks(NULL,&w->last_update))goto done;
  w->has_focus=true;w->initialized=true;c->inflight_identity=w->identity;c->inflight_item=item;
  if(!marvel_source_object_cache_publish(r.cache,item,w,w->identity,finished(item))||
     !owns_wrapper(c,a,w,i)||!visit(c,a,path,&r,MPT_RELOADABLE,MPT_COMPLETE_NOTICE))goto done;
 }
 c->actors[i]=a;const MarvelPrologueTextureBacking*b=&w->texture->backing;
 *out=(MarvelPrologueTextureLease){.source_texture=w,.native_texture=b->native_texture,.source_generation=b->generation,.lease=b->lease,.width=b->width,.height=b->height};
 c->count++;ok=true;
done:
 if(locked&&SDL_UnlockMutex(c->content->content_lock))ok=false;
 c->entered=false;c->inflight_actor=NULL;c->inflight_item=NULL;c->inflight_manager=(MarvelProductContentContext){0};c->inflight_type=0;c->inflight_visit=0;c->inflight_identity=0;
 /* #9777 finally exits Monitor, no fabricated cache unwind/Dispose or
    source Scene Read completion on actual failed nested load. */
 if(!ok)c->failed=true;
 return ok;
}
bool marvel_prologue_texture_cache_owns(const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,const MarvelPrologueTextureLease*l){
 if(!content_live(c)||!a||!l)return false;
 for(unsigned i=0;i<c->count;i++)if(c->actors[i]==a){
  const MarvelPrologueReloadableTexture*w=c->wrapper[i];
  if(!actor_live(c,a,a->typed->texture.texture_asset_path,i,false)||!owns_wrapper(c,a,w,i))return false;
  const MarvelPrologueTextureBacking*b=&w->texture->backing;
  return l->source_texture==w&&l->native_texture==b->native_texture&&l->source_generation==b->generation&&l->lease==b->lease&&l->width==b->width&&l->height==b->height;
 }
 return false;
}
#endif
