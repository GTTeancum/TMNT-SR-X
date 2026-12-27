#include "marvel_prologue_rusher_plain_texture.h"
#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE)
#include "marvel_prologue_swarmer_texture_source.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_product_source_singletons.h"
#include "data.h"
#include <SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char authored[]="Animations\\Enemies\\SwarmerBiter\\SwarmerBiterTexture";
static const char cache_key[]="animations/enemies/swarmerbiter/swarmerbitertexture";
static const char native_key[]="ui/Animations/Enemies/SwarmerBiter/SwarmerBiterTexture.t3x";
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool live(const MarvelRusherPlainTextureOwner*s,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d){
 const MarvelPrologueRusherContent*a=s?s->content:NULL;const MarvelPrologueDiagnosticEnemyRoot*e=a?a->enemy:NULL;
 const MarvelPrologueSceneContentLoad*c=e?e->scene_root->content:NULL;
 const MarvelSourceObjectCacheItem*hit=NULL;
 return s&&s->prepared&&!s->failed&&s->ops&&a&&a->complete&&!a->failed&&e&&e->native==r&&d==&r->read&&a->rusher==r&&a->read==d&&
 d->typed_loaded&&d->typed_animation.object==&a->data&&d->typed_animation.item==a->item&&d->typed_animation.cache==a->cache&&
 d->typed_animation.object_identity==a->data.id&&a->data.read&&
 d->phase==MDRR_LOAD_TEXTURES&&d->ops->owns(d->ops->ctx,r,d,MDRR_LOAD_TEXTURES)&&c&&
 marvel_prologue_scene_content_owns_read(c,c->scene,c->file.decoded)&&
 marvel_source_object_cache_lookup(a->cache,a->item->key,&hit)&&hit==a->item&&hit->object==&a->data&&hit->object_identity==a->data.id;
}
bool marvel_prologue_rusher_plain_texture_prepare(MarvelRusherPlainTextureOwner*s,const MarvelRusherPlainTextureOps*o,MarvelPrologueRusherContent*c){
 if(!s||s->prepared||!o||!o->visit||!o->read_actual_graphics_device||!c||!c->prepared||c->failed)return false;
 *s=(MarvelRusherPlainTextureOwner){.ops=o,.content=c,.prepared=true};return true;
}
static bool identity(MarvelRusherPlainTextureOwner*s,uint64_t*out){
 MarvelProductGlobalServices*g=s->content->enemy->scene_root->globals;
 if(!out||*out||!live(s,s->rusher,s->read)||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool visit(MarvelRusherPlainTextureOwner*s,MarvelRusherTextureVisit p){
 if(!live(s,s->rusher,s->read))return false;s->phase=p;return s->ops->visit(s->ops->ctx,s,p);
}
static bool context(MarvelRusherPlainTextureOwner*s,MarvelProductContextSnapshot*out){
 MarvelProductProcessCtor*p=s->content->enemy->scene_root->process;const MarvelProductSourceSingletons*x=p->globals->source_singletons;
 if(!x||!x->prepared||x->failed||x->context_manager!=p->context||!x->ops||!x->ops->owns_actual_context_manager||
 !x->ops->owns_actual_context_manager(x->ops->ctx,x->context_manager)||!marvel_product_context_state_read(&p->source_context_state,out))return false;
 const MarvelProductContextSnapshot*prior=&s->read->serializing_context;
 if(out->context!=prior->context||out->ticket!=prior->ticket||out->manager!=prior->manager||out->generation!=prior->generation||
 out->actual_source_object!=prior->actual_source_object||out->serializing||out->worker||out->worker_alive||out->exiting)return false;
 ++s->context_reads;return true;
}
static bool read_raw(MarvelRusherPlainTextureOwner*s){
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/Animations/Enemies/SwarmerBiter/SwarmerBiterTexture.zxnb","rb");if(!f)return false;
 uint8_t*b=malloc(29163),*d=malloc(574650);bool ok=b&&d&&fread(b,1,29163,f)==29163&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);if(fclose(f))ok=false;
 MarvelCookedBytes raw={b,29163},decoded={0};
 if(!ok||!marvel_prologue_swarmer_texture_decode(raw,d,574650,&decoded)){free(b);free(d);return false;}
 s->texture.raw=raw;s->texture.decoded=decoded;return true;
}
static bool native_file(void){
 size_t n=0;void*b=dataReadFile(native_key,&n);
 bool ok=b&&n==1048597&&mrpc_sha((MarvelCookedBytes){b,n},"3dbdee242a70e64d28fc5de783c62bc7f568aae59823941902697d23199bbbaf");free(b);return ok;
}
bool marvel_prologue_rusher_plain_texture_load(MarvelRusherPlainTextureOwner*s,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherRead*d){
 if(!live(s,r,d)||s->rusher||s->locked||s->complete)return false;
 s->rusher=r;s->read=d;MarvelPrologueRusherContent*a=s->content;
 MarvelPrologueSceneContentLoad*c=a->enemy->scene_root->content;MarvelProductProcessCtor*p=c->process;
 /* #16992 actual Path=GetFolderSafe(source path), nonnull original
    TextureFilenames list, false force so no clear, starts Texture.Count0. */
 if(a->data.path.data||a->data.texture_count||a->data.textures[0]||!marvel_cooked_string_equals(a->data.filename,"SwarmerBiterTexture"))return false;
 static const uint8_t folder[]="Animations\\Enemies\\SwarmerBiter\\";
 a->data.path=(MarvelCookedBytes){folder,sizeof folder-1};
 MarvelProductContextSnapshot first={0},second={0};
 if(!context(s,&first)||a->data.path.size+a->data.filename.size>=sizeof s->source_key)goto failed;
 memcpy(s->source_key,a->data.path.data,a->data.path.size);memcpy(s->source_key+a->data.path.size,a->data.filename.data,a->data.filename.size);
 s->source_key[a->data.path.size+a->data.filename.size]=0;
 if(strcmp(s->source_key,authored)||!context(s,&second)||second.use_global_content)goto failed;
 /* First genuine local fresh miss only. Global existing texture path
    would select global; reject rather than invent a local miss. */
 MarvelProductContentContext g={.manager=c->disc->global_manager,.global=true};MarvelSourceObjectCache*z=NULL;
 const MarvelSourceObjectCacheItem*cached=NULL;const MarvelFnaObjectEntry*fna_hit=NULL;
 if(!marvel_product_frontend_disc_typed_cache(c->disc,g,&z)||!a->ops->owns_coverage(a->ops->ctx,a,g,z)||
 !marvel_source_object_cache_lookup(z,cache_key,&cached)||cached)goto failed;
 s->manager=c->consumer;
 if(s->manager.global||!same(s->manager,a->manager)||!marvel_product_frontend_disc_typed_cache(c->disc,s->manager,&s->typed)||
 s->typed!=a->cache||!a->ops->owns_coverage(a->ops->ctx,a,s->manager,s->typed)||
 !marvel_product_frontend_disc_local_fna_cache(c->disc,s->manager,&s->fna_cache))goto failed;
 for(size_t i=0;i<c->disc->contexts_used;++i){
  MarvelProductFrontendDiscContext*x=c->disc->contexts+i;if(&x->fna_cache==s->fna_cache&&same(x->source,s->manager))s->fna=&x->fna_owner;
 }
 if(!s->fna||!marvel_source_fna_manager_owns(&p->fna_managers,s->fna,s->manager.manager)||
 !visit(s,MRT_SELECT)||SDL_TryLockMutex(c->content_lock))goto failed;
 s->locked=true;
 if(!marvel_source_object_cache_lookup(s->typed,cache_key,&cached)||cached||!marvel_source_fna_lookup(s->fna_cache,authored,&fna_hit)||fna_hit||
 !visit(s,MRT_REPLACE)||!visit(s,MRT_NOTICE)||!marvel_source_object_cache_begin(s->typed,cache_key,"SwarmerBiterTexture",SDL_GetTicks(),&s->item)||
 s->item->parent!=a->item||!visit(s,MRT_DLC)||!visit(s,MRT_BINARY_MISS)||!visit(s,MRT_RAW_MISS)||
 !marvel_product_frontend_disc_json_cache_miss(c->disc,s->manager,(MarvelCookedBytes){(const uint8_t*)authored,sizeof authored-1})||!visit(s,MRT_JSON_MISS)||!visit(s,MRT_XNB)||!read_raw(s))goto failed;
 /* Real FNA ContentManager .GetGraphicsDevice() #4260 lazy source
    service getter; no native device assumption and no global cache. */
 s->graphics=p->source_pixel_renderer?p->source_pixel_renderer->source_resources:NULL;
 if(!s->graphics||!visit(s,MRT_DEVICE))goto failed;
 if(!s->fna->cached_graphics_device){
  const void*device=NULL;uint64_t id=0;
  if(!s->ops->read_actual_graphics_device(s->ops->ctx,s,s->fna->services,&device,&id)||!device||!id||
    device!=s->graphics->actual_device||id!=s->graphics->device_identity)goto failed;
  s->fna->cached_graphics_device=device;s->fna->cached_graphics_device_identity=id;
 }
 if(s->fna->cached_graphics_device!=s->graphics->actual_device||s->fna->cached_graphics_device_identity!=s->graphics->device_identity||
 !identity(s,&s->texture.identity))goto failed;
 s->texture.width=379;s->texture.height=379;
 if(!marvel_source_graphics_resources_add(s->graphics,&s->texture,s->texture.identity,&s->texture.link))goto failed;
 s->texture.registered=true;
 if(!visit(s,MRT_NATIVE)||!native_file()||!dataLoadTexture(native_key,&s->texture.native))goto failed;
 dataDecodeFinish();
 if(!native_file()||!s->texture.native.data||s->texture.native.width!=512||s->texture.native.height!=512||
 s->texture.native.fmt!=GPU_RGBA8||s->texture.native.size!=1048576||!identity(s,&s->texture.resource)||!identity(s,&s->texture.lease))goto failed;
 s->texture.live=true;
 /* Original FNA ReadAsset RecordDisposable then Load dictionary;
    original Paris Obj/Time/DONE after actual native object returned. */
 if(!marvel_source_graphics_resources_owns(s->graphics,&s->texture,s->texture.identity,&s->texture.link)||
 !marvel_source_fna_publish(s->fna_cache,authored,&s->texture,s->texture.identity,MFNA_TEXTURE2D)||
 !marvel_source_object_cache_publish(s->typed,s->item,&s->texture,s->texture.identity,s->item->started_ms+(uint32_t)(SDL_GetTicks()-(uint32_t)s->item->started_ms))||
 !visit(s,MRT_DONE))goto failed;
 s->locked=false;if(SDL_UnlockMutex(c->content_lock))goto failed;
 /* #16992 actual returned Texture2D Add, source palette key empty. */
 a->data.textures[0]=&s->texture;a->data.texture_count=1;s->complete=true;return true;
failed:if(s->locked){(void)SDL_UnlockMutex(c->content_lock);s->locked=false;}s->failed=true;return false;
}
#endif
