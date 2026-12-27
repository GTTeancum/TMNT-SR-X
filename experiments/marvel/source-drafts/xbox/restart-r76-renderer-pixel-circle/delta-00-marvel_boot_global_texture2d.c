#include "marvel_boot_global_texture2d.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_source_singletons.h"
#include "marvel_source_sha256.h"
#include "cooked_deflate.h"
#include "opening_texture_xnb_meta.h"
#include <string.h>
#include <limits.h>
#include <SDL_timer.h>
static const char key[]="global/transparentpixel";
static const char source_path[]="Global\\transparentpixel";
static bool fail(MarvelBootGlobalTexture2DOwner*o){if(o)o->failed=true;return false;}
static bool root(const MarvelBootGlobalTexture2DOwner*o){
 const MarvelProductProcessCtor*p=o?o->process:NULL;
 const MarvelProductFrontendDiscProvider*d=o?o->disc:NULL;
 return o&&o->prepared&&!o->failed&&o->ops&&p&&p->prepared&&!p->failed&&p->source&&p->boot&&p->globals&&
 d&&d->prepared&&!d->failed&&p->typed_disc==d&&d->process==p&&d->globals==p->globals&&o->render&&o->render->prepared&&!o->render->failed&&o->render->globals==p->globals&&
 o->render->boot==p->boot&&o->generation==p->generation&&o->manager==d->global_manager&&o->cache==&p->typed_global&&
 o->cache->initialized&&!o->cache->failed&&o->cache->generation==o->generation&&o->cache->manager==o->manager&&
 p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
static bool menu_source(const MarvelBootGlobalTexture2DOwner*o){
 MarvelProductContextSnapshot s={0};
 return root(o)&&o->source_context&&o->process->thread==SDL_ThreadID()&&
 marvel_product_global_services_step_current(o->process->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&
 o->render->ops->owns_actual_menu_context_ctor(o->render->ops->ctx,o->source_context)&&
 o->ops->owns_first_menu(o->ops->ctx,o,o->source_context)&&
 marvel_product_context_state_read(&o->process->source_context_state,&s)&&s.generation==o->generation&&!s.context&&!s.worker&&!s.worker_alive&&!s.serializing&&!s.editor&&!s.handed_off;
}
static bool scope(const MarvelBootGlobalTexture2DOwner*o,MarvelBootPixelPhase phase){
 return menu_source(o)&&o->locked&&o->input_started&&o->phase==phase;
}
static bool item_scope(const MarvelBootGlobalTexture2DOwner*o,MarvelBootPixelPhase phase){
 return scope(o,phase)&&o->item&&!o->item->object&&!o->item->object_identity&&
 marvel_source_object_cache_owns_item(o->cache,o->item)&&o->cache->stack.count==o->prior_stack+1&&
 o->cache->stack.rows[o->prior_stack]==o->item&&o->item->parent==o->prior_parent&&!strcmp(o->item->key,key)&&
 o->cache->loaded.count==o->prior_loaded;
}
bool marvel_boot_global_texture_prepare(MarvelBootGlobalTexture2DOwner*o,const MarvelBootGlobalTexture2DOps*h,MarvelProductProcessCtor*p,MarvelProductFrontendDiscProvider*d,MarvelProductBootRenderRegistration*r){
 if(!o||o->prepared||!h||!h->owns_prior_cache||!h->owns_scene_cache||!h->owns_first_menu||!h->owns_route||!h->manifest_probe||!h->asset_notice||!p||!d||!r||
 !p->typed_global.initialized||!p->source_initial_preloaded_names||!p->source_static_dlc||!p->source_manifest.initialized||
 !p->engine_create_or_load_complete||!p->game_create_or_load_complete||!r->prepared||r->menu_shared||
 !r->textures.prepared||r->textures.count!=MARVEL_BOOT_TEXTURE_COUNT||r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].live||
 r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].width!=1||r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].height!=1||
 r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].native_width!=8||r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].native_height!=8)return false;
 *o=(MarvelBootGlobalTexture2DOwner){.ops=h,.process=p,.disc=d,.render=r,.cache=&p->typed_global,.manager=d->global_manager,.generation=p->generation,.prepared=true};
 return root(o)||fail(o);
}
static bool unique_native(const MarvelBootGlobalTexture2DOwner*o){
 const MarvelNativeBootTexture*t=o->render->textures.entries+MARVEL_BOOT_TRANSPARENT_PIXEL;
 return t->source==&o->render->raw.content&&t->width==1&&t->height==1&&t->native_width==8&&t->native_height==8&&
 t->format==GPU_RGBA8&&t->decoded_bytes==256&&t->original.size==71&&
 marvel_native_boot_texture_live(&o->render->textures,MARVEL_BOOT_TRANSPARENT_PIXEL);
}
static bool same_key(MarvelCookedBytes b){return b.data&&b.size==sizeof source_path-1&&!memcmp(b.data,source_path,b.size);}
typedef struct PixelCursor {const uint8_t*data;size_t size,at;} PixelCursor;
static bool pull(void*u,void*buf,size_t cap,size_t*n){
 PixelCursor*c=u;size_t z=c->size-c->at;if(z>cap)z=cap;
 memcpy(buf,c->data+c->at,z);c->at+=z;*n=z;return true;
}
static bool read_meta(void*u,uint8_t*b,unsigned n){
 PixelCursor*c=u;if(n>c->size-c->at)return false;memcpy(b,c->data+c->at,n);c->at+=n;return true;
}
static bool skip_meta(void*u,uint32_t n){PixelCursor*c=u;if(n>c->size-c->at)return false;c->at+=n;return true;}
static bool eof_meta(void*u,uint32_t n){PixelCursor*c=u;return c->at==c->size&&c->size==n;}
static bool hash_hex(MarvelCookedBytes b,const char*want){
 uint8_t h[32];const char*const hex="0123456789abcdef";if(!b.data||!b.size)return false;
 marvel_source_sha256(b.data,b.size,h);for(unsigned i=0;i<32;++i)if(want[2*i]!=hex[h[i]>>4]||want[2*i+1]!=hex[h[i]&15])return false;
 return true;
}
static bool exact_pixel(MarvelCookedBytes raw){
 if(raw.size!=71||!hash_hex(raw,"61e3864c87f2845d5872a40343aa8d5fe32e90d5f71717109e24366a1e7fb51b"))return false;
 uint8_t decoded[89],staging[128];MarvelCookedBytes b={0};PixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(pull,&c,decoded,sizeof decoded,staging,sizeof staging,&b)!=MARVEL_COOKED_INFLATE_OK||
 b.data!=decoded||b.size!=89||c.at!=raw.size||!hash_hex(b,"cddfabb8ea06e5fb1066b18f95028afa8e1542b4340272de965e77aae9aa8a77"))return false;
 PixelCursor d={b.data,b.size,0};MxtSource s={&d,read_meta,skip_meta,eof_meta};MxtMeta m={0};
 return mxt_texture_meta(&s,true,&m)==MXT_OK&&m.complete_stream_verified&&m.format==MXT_COLOR_RGBA8&&
 m.width==1&&m.height==1&&m.mip_count==1&&m.mip[0].block_bytes==4&&m.mip[0].offset==85&&
 !(decoded[85]||decoded[86]||decoded[87]||decoded[88]);
}
static bool own_cached(const MarvelBootGlobalTexture2DOwner*o){
 const MarvelSourceObjectCacheItem*i=NULL;
 if(!root(o)||!o->item||!o->texture.initialized||!o->texture.identity||!unique_native(o)||
 !marvel_source_object_cache_lookup(o->cache,key,&i)||i!=o->item||i->object!=&o->texture||i->object_identity!=o->texture.identity||
 !marvel_source_object_cache_owns_item(o->cache,i)||i->parent!=o->prior_parent||
 o->texture.manager.manager!=o->manager||!o->texture.manager.global||o->texture.manager.context||o->texture.width!=1||o->texture.height!=1)return false;
 if(o->cache->stack.count<=o->prior_stack||o->cache->stack.rows[o->prior_stack]!=i)return false;
 if(o->prior_parent){
  if(!o->prior_stack||o->cache->stack.rows[o->prior_stack-1]!=o->prior_parent)return false;
  size_t children=0;for(size_t j=0;j<o->prior_parent->children.count;++j)if(o->prior_parent->children.rows[j]==i)++children;
  if(children!=1)return false;
 }else if(o->prior_stack)return false;
 const MarvelNativeBootTexture*t=o->render->textures.entries+MARVEL_BOOT_TRANSPARENT_PIXEL;
 return o->texture.physical==t&&o->texture.identity!=t->resource&&o->texture.identity!=t->lease&&
 o->texture.generation==o->generation&&t->generation==o->generation&&o->texture.resource==t->resource&&o->texture.lease==t->lease&&
 o->texture.original.data==t->original.data&&o->texture.original.size==t->original.size;
}
bool marvel_boot_global_texture_owns(const MarvelBootGlobalTexture2DOwner*o){
 SDL_mutex*m=NULL;
 if(!root(o)||o->phase!=MBP_RETURN||o->menu_loads!=1||o->menu_static!=&o->texture||o->manifest_reads!=2||
 o->names_reads!=1||o->global_loaded_reads!=1||o->current_manager_reads!=1||o->global_manager_reads!=1||o->cache_lookups!=1||
 !marvel_product_process_content_monitor_read(o->process,&m)||SDL_LockMutex(m))return false;
 bool ok=own_cached(o);return !SDL_UnlockMutex(m)&&ok;
}
bool marvel_boot_global_texture_owns_manifest(const MarvelBootGlobalTexture2DOwner*o,const MarvelProductProcessCtor*p,uint64_t manager,const char*path){
 if(!o||p!=o->process||manager!=o->manager||!path)return false;
 return (item_scope(o,MBP_BINARY)&&!strcmp(path,"D:/Content/Global/transparentpixel.zpbn"))||
 (item_scope(o,MBP_JSON)&&!strcmp(path,"D:/Content/Global/transparentpixel.zjson"));
}
bool marvel_boot_global_texture_owns_notice(const MarvelBootGlobalTexture2DOwner*o,const MarvelProductProcessCtor*p,bool complete){
 return o&&p==o->process&&(complete?(scope(o,MBP_DONE_NOTICE)&&own_cached(o)):scope(o,MBP_NOTICE));
}
static bool next_id(MarvelBootGlobalTexture2DOwner*o,uint64_t*out){
 MarvelProductGlobalServices*g=o->process->globals;
 if(!out||*out||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
bool marvel_boot_global_texture_menu_load(MarvelBootGlobalTexture2DOwner*o,uint64_t context){
 SDL_mutex*m=NULL;const MarvelSourceObjectCacheItem*i=NULL;MarvelProductContentContext current={0};
 if(!root(o)||!context||o->source_context||o->menu_static||o->item||o->menu_loads||o->phase||o->input_started||
 o->render->menu_shared||o->render->raw.retained[MARVEL_BOOT_TRANSPARENT_PIXEL].data||
 o->render->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].live||
 !marvel_product_process_content_monitor_read(o->process,&m))return false;
 o->source_context=context;o->phase=MBP_SELECT;
 if(!menu_source(o)||!o->ops->owns_prior_cache(o->ops->ctx,o,o->cache))return fail(o);
 /* #20055 actual original preloaded names dictionary (empty), then
    actual original IsAssetLoaded lower-key miss, current global fallback,
    explicit true selects global manager again; false skips ForceReload. */
 if(!o->process->source_initial_preloaded_names||o->process->source_initial_preloaded_names->count)return fail(o);
 ++o->names_reads;
 if(!marvel_source_object_cache_lookup(o->cache,key,&i)||i)return fail(o);
 ++o->global_loaded_reads;
 if(!marvel_product_frontend_disc_read_context(o->disc,&current)||!current.global||current.context||current.manager!=o->manager)return fail(o);
 ++o->current_manager_reads;
 if(!o->disc->global_active||o->disc->global_manager!=o->manager)return fail(o);
 ++o->global_manager_reads;
 if(SDL_TryLockMutex(m))return fail(o);
 o->locked=o->input_started=true;o->phase=MBP_LOOKUP;
 bool ok=false;
 if(!scope(o,MBP_LOOKUP)||!o->ops->owns_prior_cache(o->ops->ctx,o,o->cache)||!marvel_source_object_cache_lookup(o->cache,key,&i)||i)goto done;
 ++o->cache_lookups;o->phase=MBP_REPLACE;
 if(!o->ops->owns_route(o->ops->ctx,o,MBP_REPLACE))goto done;
 uint32_t started=SDL_GetTicks();o->phase=MBP_NOTICE;
 if(!o->ops->owns_route(o->ops->ctx,o,MBP_NOTICE)||!o->ops->asset_notice(o->ops->ctx,o,false))goto done;
 o->phase=MBP_CACHE;
 o->prior_stack=o->cache->stack.count;o->prior_loaded=o->cache->loaded.count;
 o->prior_parent=o->prior_stack?o->cache->stack.rows[o->prior_stack-1]:NULL;
 if(!marvel_source_object_cache_begin(o->cache,key,"transparentpixel",started,&o->item)||o->item->parent!=o->prior_parent)goto done;
 /* Original #9777 constructs/pushes actual item before LoadDLCAsset;
    genuine DLC dictionary lookup/no replacement only now. */
 if(!item_scope(o,MBP_CACHE)||!o->process->source_static_dlc||o->process->source_static_dlc->count||
    !o->ops->owns_route(o->ops->ctx,o,MBP_CACHE))goto done;
 o->phase=MBP_BINARY;bool exists=true;
 if(!o->ops->manifest_probe(o->ops->ctx,o,"D:/Content/Global/transparentpixel.zpbn",&exists)||exists)goto done;
 ++o->manifest_reads;o->phase=MBP_RAW_NULL;
 if(!o->ops->owns_route(o->ops->ctx,o,MBP_RAW_NULL))goto done;
 o->phase=MBP_JSON;exists=true;
 if(!o->ops->owns_route(o->ops->ctx,o,MBP_JSON)||!o->ops->manifest_probe(o->ops->ctx,o,"D:/Content/Global/transparentpixel.zjson",&exists)||exists)goto done;
 ++o->manifest_reads;o->phase=MBP_XNB;
 MarvelCookedBytes raw={0};uint64_t actual_generation=0;
 if(!item_scope(o,MBP_XNB)||!o->ops->owns_route(o->ops->ctx,o,MBP_XNB)||
 !o->render->raw.content.read(o->render->raw.content.ctx,source_path,&raw,&actual_generation)||actual_generation!=o->generation||
 !o->render->raw.content.owns(o->render->raw.content.ctx,source_path,raw,actual_generation)||!exact_pixel(raw)||
 !marvel_native_boot_texture_load(&o->render->textures,MARVEL_BOOT_TRANSPARENT_PIXEL,&o->render->raw.content,o->process->serial)||!unique_native(o))goto done;
 const MarvelNativeBootTexture*t=o->render->textures.entries+MARVEL_BOOT_TRANSPARENT_PIXEL;
 if(t->original.data!=raw.data||t->original.size!=raw.size||!next_id(o,&o->texture.identity))goto done;
 /* Actual source Texture2D object identity distinct from physical texture
    and native resource/lease; no ReloadableTexture wrapper/cache suffix. */
 o->texture.manager=current;o->texture.physical=t;o->texture.original=t->original;
 o->texture.generation=t->generation;o->texture.resource=t->resource;o->texture.lease=t->lease;
 o->texture.width=1;o->texture.height=1;o->texture.initialized=true;o->phase=MBP_PUBLISH;
 if(!item_scope(o,MBP_PUBLISH)||!marvel_source_object_cache_publish(o->cache,o->item,&o->texture,o->texture.identity,started+(uint32_t)(SDL_GetTicks()-started))||
 !own_cached(o))goto done;
 o->phase=MBP_DONE_NOTICE;
 if(!o->ops->asset_notice(o->ops->ctx,o,true))goto done;
 ok=true;
done:
 if(SDL_UnlockMutex(m))ok=false;o->locked=false;
 if(!ok)return fail(o);
 /* Original #13895 actual static backing store only after Load returns.
    Later Scene2d has independent static field, same typed cache object. */
 o->menu_static=&o->texture;o->menu_loads=1;o->phase=MBP_RETURN;return marvel_boot_global_texture_owns(o)||fail(o);
}
bool marvel_boot_global_texture_scene_hit(MarvelBootGlobalTexture2DOwner*o,const MarvelPrologueSceneContentLoad*d,MarvelCookedBytes path,bool global,bool reload,const MarvelBootGlobalTexture2D**out,uint64_t*id){
 SDL_mutex*m=NULL;MarvelProductContextSnapshot current={0};MarvelProductContentContext c={0};uint64_t names=0;
 if(!marvel_boot_global_texture_owns(o)||!d||d->process!=o->process||d->disc!=o->disc||
 !marvel_prologue_scene_content_owns_constructor(d,d->file.decoded)||!same_key(path)||!global||reload||
 !out||*out||!id||*id||o->scene_loads||!marvel_product_process_content_monitor_read(o->process,&m)||m!=d->content_lock||
 !marvel_product_context_state_read(&o->process->source_context_state,&current)||current.serializing||
 !marvel_product_source_preloaded_names_owns(o->process->globals->source_singletons,&names)||!names||
 !o->ops->owns_scene_cache(o->ops->ctx,o,d,o->cache))return false;
 /* #20055 actual current (Main) manager read then forced source global
    branch, original IsAssetLoaded hit, forceReload false; #9777 actual
    recursive same Monitor and exact lower plain-key ObjectCacheItem hit. */
 const MarvelSourceObjectCacheItem*i=NULL;
 if(!marvel_source_object_cache_lookup(o->cache,key,&i)||i!=o->item||
 !marvel_product_frontend_disc_read_context(o->disc,&c)||c.global||c.context!=current.context||c.manager!=d->consumer.manager||
 !o->disc->global_active||o->disc->global_manager!=o->manager||SDL_LockMutex(m))return false;
 i=NULL;bool ok=marvel_source_object_cache_lookup(o->cache,key,&i)&&i==o->item&&own_cached(o);
 if(SDL_UnlockMutex(m))ok=false;
 if(!ok)return false;
 ++o->scene_loads;*out=&o->texture;*id=o->texture.identity;return true;
}
#endif
