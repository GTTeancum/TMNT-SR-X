#include "marvel_original_tribute_texture_source.h"
#if defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_DEVICE_SERVICE_SOURCE)
#include "marvel_tribute_plain_texture_source.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_product_source_singletons.h"
#include <SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char source_key[]="Animations\\Global\\Tribute\\TributeTexture";
static const char anim_key[]="animations/global/tribute/tribute";
static const char cache_key[]="animations/global/tribute/tributetexture";
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
/* Same actual first Logo worker even after typed #10502 EndRead.
   No R113 scope2 use after actual scope restored to3. */
static bool first_worker(const MarvelOriginalTributeAnimatorSource*a){
 const MarvelProductProcessCtor*p=a?a->process:NULL;const MarvelProductFrontendDiscProvider*d=a?a->disc:NULL;
 if(!a||!a->entered||!a->read||a->failed||!a->data.read||a->data.failed||!p||!d||d->process!=p||p->typed_disc!=d||p->boot!=d->boot||
   p->paris_object_scope!=3||a->thread!=SDL_ThreadID()||p->thread==SDL_ThreadID()||!a->manager.manager||a->manager.global||a->manager.context!=a->context)return false;
 const MarvelStage01NativeBootRuntime*b=d->boot;
 const MarvelStage01NativeBootContextInfo*i=b->registry.current;const MarvelProductRegisteredLogoContent*z=&d->logo_source;
 MarvelProductContextSnapshot q={0};
 return i&&i->id==a->context&&i->ticket==a->ticket&&i->worker==a->worker&&i->kind==MARVEL_BOOT_LOGO&&i->registered&&!i->retired&&
 i->base_init==1&&!i->base_reset&&!i->base_uninit&&!i->loaded&&i->actual_source_object==&b->session.logo&&
 b->session.logo.live&&!b->session.logo.logo&&!b->session.logo.transition_requested&&z->prepared&&z->inflight==marvel_source_original_logos&&!z->next&&
 z->ticket==a->ticket&&same(z->consumer,a->manager)&&
 marvel_product_context_state_read(&p->source_context_state,&q)&&q.context==a->context&&q.ticket==a->ticket&&q.worker==a->worker&&q.worker_alive&&
 q.loading_state==0&&!q.serializing&&!q.use_global_content&&q.actual_source_object==i->actual_source_object&&
 marvel_stage01_native_boot_load_on_worker((void*)&b->worker,a->worker,&b->worker.request)&&
 marvel_product_frontend_disc_no_uncovered_local_route((void*)d,a->manager);
}
static bool anim_published(const MarvelOriginalTributeAnimatorSource*a){
 const MarvelSourceObjectCacheItem*x=NULL;MarvelSourceObjectCache*z=NULL;
 return first_worker(a)&&a->published&&a->item&&a->cache&&marvel_product_frontend_disc_typed_cache(a->disc,a->manager,&z)&&z==a->cache&&
 marvel_source_object_cache_lookup(z,anim_key,&x)&&x==a->item&&x->object==&a->data&&x->object_identity==a->data.identity&&
 !a->data.initialized&&a->data.texture_count<=1;
}
bool marvel_original_tribute_animator_publish(MarvelOriginalTributeAnimatorSource*a,const MarvelOriginalTributeTextureOps*o){
 if(!o||!o->owns_actual_anim_return||!first_worker(a)||a->published||!a->item||!a->cache||
    a->item->object||a->item->object_identity||a->cache->stack.count!=1||a->cache->stack.rows[0]!=a->item||
    a->cache->loaded.count||a->item->parent||strcmp(a->item->key,anim_key)||
    !o->owns_actual_anim_return(o->ctx,a))return false;
 uint64_t elapsed=(uint32_t)(SDL_GetTicks()-(uint32_t)a->item->started_ms);
 if(!marvel_source_object_cache_publish(a->cache,a->item,&a->data,a->data.identity,a->item->started_ms+elapsed)||
    !marvel_product_process_tribute_anim_done(a->process,a,o)){a->failed=true;return false;}
 a->published=true;
 if(!anim_published(a)){a->failed=true;return false;}
 return true;
}
static bool live(const MarvelOriginalTributeTextureSource*s){
 return s&&s->entered&&!s->failed&&!s->complete&&s->ops&&s->animation&&anim_published(s->animation)&&
   s->process==s->animation->process&&s->disc==s->animation->disc&&s->thread==SDL_ThreadID()&&s->renderer&&
   s->renderer==s->process->source_pixel_renderer&&
   marvel_product_boot_renderer_owns_texture_update((void*)s->renderer,s->animation->context);
}
static bool identity(MarvelOriginalTributeTextureSource*s,uint64_t*out){
 MarvelProductGlobalServices*g=s->process->globals;
 if(!out||*out||!live(s)||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool read_context(MarvelOriginalTributeTextureSource*s,MarvelProductContextSnapshot*out){
 MarvelProductProcessCtor*p=s->process;const MarvelProductSourceSingletons*x=p->globals->source_singletons;
 if(!live(s)||!x||!x->prepared||x->failed||x->context_manager!=p->context||!x->ops||!x->ops->owns_actual_context_manager||
    !x->ops->owns_actual_context_manager(x->ops->ctx,x->context_manager)||!marvel_product_context_state_read(&p->source_context_state,out)||
    out->context!=s->animation->context||out->ticket!=s->animation->ticket||out->worker!=s->animation->worker||!out->worker_alive||
    out->serializing||out->use_global_content)return false;
 ++s->context_reads;return true;
}
bool marvel_original_tribute_texture_owns_route(const MarvelOriginalTributeTextureSource*s,MarvelTributeTexturePhase phase){
 if(!live(s)||s->phase!=(unsigned)phase||!s->locked||phase<MTT_REPLACEMENT||phase>MTT_DONE||
    !s->fna||!s->fna_cache||!s->typed||s->typed!=s->animation->cache||s->fna->typed!=s->typed||s->fna->cache!=s->fna_cache||
    !same(s->manager,s->animation->manager)||strcmp(s->source_key,source_key)||s->context_reads!=3)return false;
 const MarvelSourceObjectCacheItem*hit=NULL;
 if(!marvel_source_object_cache_lookup(s->typed,cache_key,&hit))return false;
 if(phase==MTT_REPLACEMENT||phase==MTT_NOTICE)return !hit&&!s->item&&s->typed->stack.count==1;
 if(!s->item||!marvel_source_object_cache_owns_item(s->typed,s->item)||s->item->parent!=s->animation->item||strcmp(s->item->key,cache_key)||
    s->typed->stack.count!=2||s->typed->stack.rows[1]!=s->item)return false;
 return phase==MTT_DONE?(hit==s->item&&hit->object==&s->texture&&hit->object_identity==s->texture.identity):
   (!hit&&!s->item->object&&!s->item->object_identity);
}
static bool visit(MarvelOriginalTributeTextureSource*s,MarvelTributeTexturePhase phase){
 if(!live(s))return false;s->phase=phase;
 if(!s->ops->owns_actual_phase(s->ops->ctx,s,phase))return false;
 if(phase==MTT_REPLACEMENT||phase==MTT_NOTICE||phase==MTT_DLC||phase==MTT_BINARY_MISS||phase==MTT_RAW_MISS||
    phase==MTT_JSON_MISS||phase==MTT_XNB||phase==MTT_DONE)return marvel_product_process_tribute_texture_route(s->process,s,phase);
 return true;
}
static bool raw_read(MarvelOriginalTributeTextureSource*s){
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/Animations/Global/Tribute/TributeTexture.zxnb","rb");if(!f)return false;
 uint8_t*b=malloc(5266),*d=malloc(524858);
 bool ok=b&&d&&fread(b,1,5266,f)==5266&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);if(fclose(f))ok=false;
 MarvelCookedBytes raw={b,5266},decoded={0};
 if(!ok||!marvel_tribute_plain_texture_decode(raw,d,524858,&decoded)){free(b);free(d);return false;}
 s->texture.raw=raw;s->texture.decoded=decoded;s->texture.pixels=(MarvelCookedBytes){d+85,387u*339u*4u};return true;
}
static bool graphics_scope(void*u,const MarvelSourceGraphicsResources*g,const void*object,uint64_t id,const MarvelSourceGraphicsResourceLink*l){
 MarvelOriginalTributeTextureSource*s=u;
 return s&&!s->failed&&s->entered&&s->animation&&anim_published(s->animation)&&
    s->renderer==s->process->source_pixel_renderer&&marvel_product_boot_renderer_owns_texture_update((void*)s->renderer,s->animation->context)&&
    ((s->locked&&!s->complete)||(s->complete&&!s->locked&&s->phase==MTT_DONE&&s->animation->data.texture_count==1&&
     s->animation->data.textures[0]==&s->texture))&&s->graphics==g&&g->serial==s->process->serial&&object==&s->texture&&id==s->texture.identity&&l==&s->texture.graphics_resource&&
    (s->phase==MTT_CONSTRUCT||s->phase==MTT_UPLOAD||s->phase==MTT_NAME||s->phase==MTT_DONE)&&
    s->process->graphics_manager->resources==g&&s->fna->cached_graphics_device==g->actual_device&&s->fna->cached_graphics_device_identity==g->device_identity;
}
static bool native_shape(const MarvelOriginalTributeTextureSource*s){
 const MarvelTributeTextureObject*t=&s->texture;
 return t->identity&&t->weak_identity&&t->registered&&t->constructed&&!t->disposed&&
    t->graphics_resource.self_reference&&t->graphics_resource.self_reference->identity==t->weak_identity&&t->width==387&&t->height==339&&t->format==0&&t->level_count==1&&
    t->resource&&t->lease&&t->resource!=t->lease&&t->resource!=t->identity&&t->lease!=t->identity&&
    t->resource!=t->weak_identity&&t->lease!=t->weak_identity&&t->native.data&&t->native.width==512&&t->native.height==512&&
    t->native.fmt==GPU_RGBA8&&t->native.size==1048576;
}
bool marvel_original_tribute_texture_load(MarvelOriginalTributeTextureSource*s,MarvelOriginalTributeAnimatorSource*a,const MarvelOriginalTributeTextureOps*o,const MarvelProductBootRenderer*r){
 if(!s||s->entered||s->failed||!a||!o||!o->owns_actual_phase||!o->owns_actual_native_input||!o->allocate_actual_texture||
    !o->upload_actual_texture||!o->owns_actual_texture||!r||!anim_published(a)||a->data.path.size||a->data.texture_count||a->data.textures[0]||
    !marvel_cooked_string_equals(a->data.filename,"TributeTexture"))return false;
 *s=(MarvelOriginalTributeTextureSource){.ops=o,.animation=a,.process=a->process,.disc=a->disc,.renderer=r,.manager=a->manager,.typed=a->cache,
  .thread=SDL_ThreadID(),.entered=true};
 MarvelProductProcessCtor*p=s->process;MarvelProductContextSnapshot q={0};
 /* #16991 second Singleton.Serializing, then #16992 actual folder
    write; separate two ContextManager singleton reads around path+name
    and actual current UseGlobalContentManager flag. */
 if(!read_context(s,&q))goto failed;
 static const uint8_t folder[]="Animations\\Global\\Tribute\\";
 a->data.path=(MarvelCookedBytes){folder,sizeof folder-1};
 if(!read_context(s,&q)||a->data.path.size+a->data.filename.size>=sizeof s->source_key)goto failed;
 memcpy(s->source_key,a->data.path.data,a->data.path.size);memcpy(s->source_key+a->data.path.size,a->data.filename.data,a->data.filename.size);
 s->source_key[a->data.path.size+a->data.filename.size]=0;
 if(strcmp(s->source_key,source_key)||!read_context(s,&q))goto failed;
 const MarvelSourceObjectCacheItem*hit=NULL;const MarvelFnaObjectEntry*fh=NULL;MarvelSourceObjectCache*g=NULL;
 MarvelProductContentContext global={.manager=s->disc->global_manager,.global=true};uint64_t names=0;
 if(!marvel_product_source_preloaded_names_owns(p->globals->source_singletons,&names)||!names||
    !marvel_product_frontend_disc_typed_cache(s->disc,global,&g)||g!=&p->typed_global||!marvel_source_object_cache_lookup(g,cache_key,&hit)||hit||
    !marvel_product_frontend_disc_local_fna_cache(s->disc,s->manager,&s->fna_cache)||s->fna_cache->loaded_count||s->fna_cache->disposable_count)goto failed;
 for(size_t i=0;i<s->disc->contexts_used;i++){MarvelProductFrontendDiscContext*c=s->disc->contexts+i;
  if(&c->fna_cache==s->fna_cache&&same(c->source,s->manager)){if(s->fna)goto failed;s->fna=&c->fna_owner;}}
 if(!s->fna||!marvel_source_fna_manager_owns(&p->fna_managers,s->fna,s->manager.manager)||s->fna->cached_graphics_device||
    !visit(s,MTT_SELECT)||SDL_LockMutex(p->paris_content_monitor))goto failed;
 s->locked=true;
 if(!marvel_source_object_cache_lookup(s->typed,cache_key,&hit)||hit||!marvel_source_fna_lookup(s->fna_cache,source_key,&fh)||fh||
    !visit(s,MTT_REPLACEMENT))goto failed;
 uint32_t started=SDL_GetTicks();
 if(!visit(s,MTT_NOTICE)||!marvel_source_object_cache_begin(s->typed,cache_key,"TributeTexture",started,&s->item)||
    s->item->parent!=a->item||!visit(s,MTT_DLC)||!visit(s,MTT_BINARY_MISS)||!visit(s,MTT_RAW_MISS)||
    !marvel_product_frontend_disc_json_cache_miss(s->disc,s->manager,(MarvelCookedBytes){(const uint8_t*)source_key,sizeof source_key-1})||
    !visit(s,MTT_JSON_MISS)||!visit(s,MTT_XNB)||!raw_read(s))goto failed;
 /* FNA #4397 reads format/dimensions/mip count then actual ContentManager.GetGraphicsDevice. */
 s->graphics=s->renderer->source_resources;
 const void*device=NULL;uint64_t did=0;
 if(!visit(s,MTT_DEVICE)||!s->graphics||!s->renderer->source_init||!s->renderer->source_init->bound||
    s->renderer->source_init->renderer!=s->renderer||!p->graphics_manager||!p->graphics_manager->backbuffer_reached||
    p->graphics_manager->services!=&p->game_services||s->fna->services!=&p->game_services||
    !marvel_source_fna_graphics_owns_device(p->graphics_manager,s->renderer->source_init,s->graphics)||
    !marvel_source_fna_content_device(&p->fna_managers,s->fna,p->graphics_manager,&device,&did)||
    device!=s->graphics->actual_device||did!=s->graphics->device_identity)goto failed;
 /* If a future actual source root lacks genuine native backing, stop
    here: no fake Texture2D ctor, no source cache object or Add. */
 if(!o->owns_actual_native_input(o->ctx,s)||!visit(s,MTT_CONSTRUCT)||!identity(s,&s->texture.identity)||!identity(s,&s->texture.weak_identity)||
    !marvel_source_graphics_resources_add_scoped(s->graphics,&s->texture,s->texture.identity,s->texture.weak_identity,&s->texture.graphics_resource,s,graphics_scope))goto failed;
 s->texture.registered=true;s->texture.width=387;s->texture.height=339;s->texture.level_count=1;s->texture.format=0;
 if(!o->allocate_actual_texture(o->ctx,s))goto failed;s->texture.constructed=true;
 if(!native_shape(s)||!o->owns_actual_texture(o->ctx,s,false)||!visit(s,MTT_UPLOAD)||!o->upload_actual_texture(o->ctx,s,s->texture.pixels))goto failed;
 s->texture.uploaded=true;
 if(!native_shape(s)||!o->owns_actual_texture(o->ctx,s,true)||!visit(s,MTT_NAME))goto failed;
 /* #4258 actual GraphicsResource.Name write before RecordDisposable. */
 s->texture.name=(MarvelCookedBytes){(const uint8_t*)source_key,sizeof source_key-1};
 if(!marvel_source_graphics_resources_owns_scoped(s->graphics,&s->texture,s->texture.identity,&s->texture.graphics_resource,s,graphics_scope)||
    !marvel_source_fna_publish(s->fna_cache,source_key,&s->texture,s->texture.identity,MFNA_TEXTURE2D)||
    !marvel_source_object_cache_publish(s->typed,s->item,&s->texture,s->texture.identity,s->item->started_ms+(uint32_t)(SDL_GetTicks()-(uint32_t)s->item->started_ms))||
    !visit(s,MTT_DONE))goto failed;
 if(SDL_UnlockMutex(p->paris_content_monitor)){s->locked=false;goto failed;}s->locked=false;
 /* #16992 actual returned Texture2D list Add, shader palette absent. */
 a->data.textures[0]=&s->texture;a->data.texture_count=1;s->complete=true;return true;
failed:if(s->locked){(void)SDL_UnlockMutex(p->paris_content_monitor);s->locked=false;}s->failed=true;return false;
}
bool marvel_original_tribute_texture_owns_loaded(const MarvelOriginalTributeTextureSource*s){
 const MarvelSourceObjectCacheItem*hit=NULL;
 return s&&s->complete&&!s->failed&&!s->locked&&s->phase==MTT_DONE&&s->animation&&anim_published(s->animation)&&
    s->ops&&s->ops->owns_actual_texture(s->ops->ctx,s,true)&&
    marvel_source_graphics_resources_owns_scoped(s->graphics,&s->texture,s->texture.identity,&s->texture.graphics_resource,(void*)s,graphics_scope)&&
    s->animation->data.texture_count==1&&
    s->animation->data.textures[0]==&s->texture&&s->texture.uploaded&&native_shape(s)&&
    marvel_source_fna_owns(s->fna_cache,source_key,&s->texture,s->texture.identity,MFNA_TEXTURE2D)&&
    marvel_source_object_cache_lookup(s->typed,cache_key,&hit)&&hit==s->item&&hit->object==&s->texture&&hit->object_identity==s->texture.identity;
}
#endif
