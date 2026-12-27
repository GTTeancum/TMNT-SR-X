#include "marvel_product_button_texture_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_button_texture_source_verify.h"
#include <SDL_timer.h>
#include <stdio.h>
#include <string.h>
static bool fail(MarvelProductButtonTextureSource*o){if(o)o->failed=true;return false;}
static bool root(const MarvelProductButtonTextureSource*o){
 const MarvelProductProcessCtor*p=o?o->process:NULL;const MarvelProductFrontendContentOwner*f=o?o->frontend:NULL;
 return o&&o->prepared&&!o->failed&&o->ops&&p&&p->prepared&&!p->failed&&p->source_button_owner==o&&p->globals->frontend==f&&
  p->typed_disc&&p->typed_disc->process==p&&p->typed_global.initialized&&!p->typed_global.failed&&p->typed_global.manager==p->typed_disc->global_manager&&
  f&&f->prepared&&!f->failed&&f->generation==p->generation&&f->serial==p->serial&&f->controllers.prepared&&
  f->raw_buttons.controller==&f->controllers&&f->raw_buttons.generation==p->generation&&
  f->source_buttons==&o->native_ops&&f->button_source_owner==o&&
  o->renderer==p->source_pixel_renderer&&o->renderer->services==p->globals&&p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
static bool visit_live(const MarvelProductButtonTextureSource*o){
 MarvelProductContextSnapshot s={0};const MarvelProductProcessCtor*p=o?o->process:NULL;
 return root(o)&&!o->complete&&p->thread==SDL_ThreadID()&&marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
  o->renderer->prefix_ready&&!o->renderer->tail_ready&&p->globals->renderer_prefix==o->renderer->prefix&&!p->globals->buttons&&
  p->renderer_pixel_count==2&&!p->renderer_pixel_scope&&p->paris_object_scope==3&&p->source_initial_preloaded_names&&!p->source_initial_preloaded_names->count&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&s.generation==p->generation&&!s.context&&!s.worker&&!s.worker_alive&&!s.use_global_content&&!s.serializing&&!s.editor&&!s.handed_off;
}
static bool expected(void*u,const char*k,bool normal){
 MarvelProductButtonTextureSource*o=u;if(o->expected_count>=480||!k||!*k)return false;
 o->expected[o->expected_count]=k;o->expected_normal[o->expected_count++]=normal;return true;
}
static bool normalize(const char*k,char lower[192],char binary[256],char json[256]){
 if(!k||strncmp(k,"Global\\Controller\\",18)||strlen(k)>=192)return false;
 char authored[192];size_t n=strlen(k);
 for(size_t z=0;z<n;z++){unsigned c=(unsigned char)k[z];if(c=='\\')c='/';if(c<32||c>=127)return false;authored[z]=(char)c;lower[z]=(char)(c>='A'&&c<='Z'?c+32:c);}
 authored[n]=lower[n]=0;int a=snprintf(binary,256,"D:/Content/%s.zpbn",authored),b=snprintf(json,256,"D:/Content/%s.zjson",authored);
 return a>0&&a<256&&b>0&&b<256;
}
static const char*basename(const char*k){const char*p=strrchr(k,'\\');return p?p+1:NULL;}
static bool own_object(const MarvelProductButtonTextureSource*o,const MarvelProductButtonTexture*v,const MarvelNativeControllerTexture*t){
 return v&&t&&v->physical==t&&v->item&&v->item->object==v&&v->item->object_identity==v->identity&&v->identity&&
  v->identity!=t->resource&&v->identity!=t->lease&&t->live&&t->texture.data&&t->resource==v->resource&&t->lease==v->lease&&
  t->source_generation==v->generation&&v->generation==o->process->generation&&v->raw.data==t->source_raw.data&&v->raw.size==t->source_raw.size&&
  v->width==t->width&&v->height==t->height&&o->frontend->raw_buttons.content.owns(o->frontend->raw_buttons.content.ctx,t->source_key,v->raw,v->generation);
}
static const MarvelProductButtonTexture*find_object(const MarvelProductButtonTextureSource*o,const MarvelSourceObjectCacheItem*i){
 for(size_t n=0;n<o->misses;n++)if(o->objects[n].item==i)return o->objects+n;
 return NULL;
}
bool marvel_product_button_texture_owns_manifest(const MarvelProductButtonTextureSource*o,const MarvelProductProcessCtor*p,uint64_t manager,const char*path){
 return visit_live(o)&&o->process==p&&o->locked&&o->pending&&o->pending_item&&manager==o->manager.manager&&path&&
  marvel_source_object_cache_owns_item(&p->typed_global,o->pending_item)&&!o->pending_item->object&&!o->pending_item->object_identity&&
  p->typed_global.stack.count==9+o->misses&&p->typed_global.stack.rows[8+o->misses]==o->pending_item&&
  ((o->phase==MBT_BINARY&&!o->manifest_bits&&!strcmp(path,o->binary_path))||(o->phase==MBT_JSON&&o->manifest_bits==1&&!strcmp(path,o->json_path)));
}
bool marvel_product_button_texture_owns_notice(const MarvelProductButtonTextureSource*o,const MarvelProductProcessCtor*p,bool done,const char*name){
 return visit_live(o)&&o->process==p&&o->locked&&o->pending&&name&&basename(o->pending->source_key)&&!strcmp(name,basename(o->pending->source_key))&&
  (done?(o->phase==MBT_DONE&&own_object(o,o->pending_object,o->pending)):(o->phase==MBT_LOOKUP&&!o->pending_item));
}
static void clear_pending(MarvelProductButtonTextureSource*o){o->pending=NULL;o->pending_item=NULL;o->pending_object=NULL;o->phase=MBT_IDLE;o->manifest_bits=0;o->key[0]=o->binary_path[0]=o->json_path[0]=0;}
static bool begin(void*u,MarvelNativeControllerOwner*n,MarvelNativeControllerTexture*t,const char*k,bool normal,MarvelCookedBytes*out,uint64_t*gen,bool*hit){
 MarvelProductButtonTextureSource*o=u;MarvelProductProcessCtor*p=o?o->process:NULL;const MarvelSourceObjectCacheItem*item=NULL;
 if(!visit_live(o)||!n||n!=&o->frontend->controllers||!t||t!=marvel_native_controller_find(n,k)||!out||out->data||out->size||!gen||*gen||!hit||
  o->locked||o->pending||o->phase||o->visited>=480||n->visit_count!=o->visited||strcmp(o->expected[o->visited],k)||normal!=o->expected_normal[o->visited]||
  !normalize(k,o->key,o->binary_path,o->json_path)||!marvel_product_process_content_monitor_read(p,&o->lock)||
  !marvel_product_frontend_disc_read_context(p->typed_disc,&o->manager)||!o->manager.global||o->manager.context||o->manager.manager!=p->typed_global.manager)return fail(o);
 /* Explicit true,false. #20055 actual names lookup and plain global
    IsAssetLoaded before the actual same global manager Monitor. */
 if(!marvel_source_object_cache_lookup(&p->typed_global,o->key,&item)||SDL_TryLockMutex(o->lock))return fail(o);
 o->locked=true;o->pending=t;o->phase=MBT_LOOKUP;
 bool ok=false;const MarvelSourceObjectCacheItem*current=NULL;
 if(p->typed_global.loaded.count!=8+o->misses||p->typed_global.stack.count!=8+o->misses||p->content->count!=6||
  o->frontend->raw_buttons.loaded!=o->misses||n->live_count!=o->misses||
  !marvel_source_object_cache_lookup(&p->typed_global,o->key,&current)||current!=item)goto done;
 if(item){
  const MarvelProductButtonTexture*v=find_object(o,item);
  if(!own_object(o,v,t))goto done;
  *out=v->raw;*gen=v->generation;*hit=true;o->pending_object=(MarvelProductButtonTexture*)v;o->phase=MBT_HIT;return true;
 }
 if(t->live||o->misses>=260||!o->ops->owns_visit(o->ops->ctx,o,false))goto done;
 o->started=SDL_GetTicks();const char*name=basename(k);
 if(!name||!o->ops->owns_visit(o->ops->ctx,o,true)||!marvel_product_process_button_asset_notice(p,o,name,false))goto done;
 MarvelSourceObjectCacheItem*parent=o->misses?o->objects[o->misses-1].item:p->renderer_pixel_item[1];
 if(!parent||p->typed_global.stack.rows[7+o->misses]!=parent||
  !marvel_source_object_cache_begin(&p->typed_global,o->key,name,o->started,&o->pending_item)||o->pending_item->parent!=parent||
  !p->source_static_dlc||p->source_static_dlc->count)goto done;
 o->phase=MBT_BINARY;bool exists=true;
 if(!marvel_product_process_button_manifest_probe(p,o,o->binary_path,&exists)||exists)goto done;o->manifest_bits=1;
 /* #9782 default(T) null; original global compressed JSON dictionary
    still actual CLR null until later preload worker. */
 if(p->source_json_assembly||p->source_global_compressed_json_cache||p->source_global_compressed_json_identity)goto done;
 o->phase=MBT_JSON;exists=true;
 if(!marvel_product_process_button_manifest_probe(p,o,o->json_path,&exists)||exists)goto done;o->manifest_bits=3;o->phase=MBT_XNB;
 if(!o->frontend->raw_buttons.content.read(o->frontend->raw_buttons.content.ctx,k,out,gen)||*gen!=p->generation||
  !o->frontend->raw_buttons.content.owns(o->frontend->raw_buttons.content.ctx,k,*out,*gen)||
  !marvel_button_texture_source_verify(*out,t->width,t->height))goto done;
 *hit=false;return true;
done:
 if(SDL_UnlockMutex(o->lock))ok=false;o->locked=false;clear_pending(o);return ok||fail(o);
}
static bool end(void*u,MarvelNativeControllerOwner*n,MarvelNativeControllerTexture*t,bool hit,bool completed){
 MarvelProductButtonTextureSource*o=u;MarvelProductProcessCtor*p=o?o->process:NULL;
 if(!o||!o->locked||!o->lock||!p)return false;
 bool ok=visit_live(o)&&n==&o->frontend->controllers&&t==o->pending&&completed&&t->live;
 if(ok&&hit)ok=o->phase==MBT_HIT&&own_object(o,o->pending_object,t);
 if(ok&&!hit){
  ok=o->phase==MBT_XNB&&o->manifest_bits==3&&o->pending_item&&o->misses<260&&*p->serial<UINT64_MAX&&
    n->live_count==o->misses+1&&o->frontend->raw_buttons.loaded==o->misses+1;
  if(ok){
   MarvelProductButtonTexture*v=&o->objects[o->misses];*v=(MarvelProductButtonTexture){.physical=t,.item=o->pending_item,.raw=t->source_raw,
     .identity=++*p->serial,.generation=t->source_generation,.resource=t->resource,.lease=t->lease,.width=t->width,.height=t->height};
   o->pending_object=v;o->phase=MBT_DONE;
   ok=marvel_source_object_cache_publish(&p->typed_global,o->pending_item,v,v->identity,o->started+(uint32_t)(SDL_GetTicks()-o->started))&&
    own_object(o,v,t)&&marvel_product_process_button_asset_notice(p,o,basename(t->source_key),true);
  }
 }
 if(ok){const MarvelProductButtonTexture*v=o->pending_object;
  if(hit)o->hits++;else o->misses++;
  if(o->expected_normal[o->visited])o->normal_count++;
  o->returns[o->visited++]=v;
 }
 if(SDL_UnlockMutex(o->lock))ok=false;o->locked=false;clear_pending(o);return ok||fail(o);
}
bool marvel_product_button_texture_reprove(const MarvelProductButtonTextureSource*o){
 if(!root(o)||o->locked||o->phase||o->pending||o->visited!=480||o->misses!=260||o->hits!=220||o->normal_count!=229)return false;
 MarvelProductProcessCtor*p=o->process;SDL_mutex*m=NULL;
 if(!marvel_product_process_content_monitor_read(p,&m)||SDL_LockMutex(m))return false;
 bool ok=p->typed_global.loaded.count>=268&&p->typed_global.stack.count>=268;
 for(size_t i=0;i<o->misses&&ok;i++){
  const MarvelProductButtonTexture*v=&o->objects[i];const MarvelSourceObjectCacheItem*item=NULL;
  ok=own_object(o,v,v->physical)&&v->item->parent==(i?o->objects[i-1].item:p->renderer_pixel_item[1])&&
   p->typed_global.stack.rows[8+i]==v->item&&marvel_source_object_cache_lookup(&p->typed_global,v->item->key,&item)&&item==v->item;
 }
 for(size_t i=0;i<o->visited&&ok;i++){const MarvelProductButtonTexture*v=o->returns[i];
  ok=v&&v->physical&&find_object(o,v->item)==v&&own_object(o,v,v->physical)&&!strcmp(v->physical->source_key,o->expected[i]);
 }
 return !SDL_UnlockMutex(m)&&ok;
}
static bool finish(void*u,const MarvelNativeControllerOwner*n){
 MarvelProductButtonTextureSource*o=u;
 if(!root(o)||o->complete||n!=&o->frontend->controllers||!n->initialized||n->visit_count!=480||n->live_count!=260||
  o->frontend->raw_buttons.loaded!=260||o->frontend->raw_buttons.visits!=260||
  o->process->typed_global.loaded.count!=268||o->process->typed_global.stack.count!=268||!marvel_product_button_texture_reprove(o))return fail(o);
 o->complete=true;return true;
}
bool marvel_product_button_texture_owns_complete(const MarvelProductButtonTextureSource*o){
 return root(o)&&o->complete&&!o->locked&&!o->pending&&o->visited==480&&o->misses==260&&o->hits==220&&o->normal_count==229;
}
bool marvel_product_button_texture_prepare(MarvelProductButtonTextureSource*o,const MarvelProductButtonTextureSourceOps*h,MarvelProductProcessCtor*p,MarvelProductFrontendContentOwner*f,const MarvelProductBootRenderer*r){
 if(!o||o->prepared||!h||!h->owns_visit||!p||p->source_button_owner||!f||!r||!p->globals||p->globals->frontend!=f||
  p->globals->binary_process!=p||r->services!=p->globals||r->boot!=p->boot||r->generation!=p->generation||
  f->generation!=p->generation||f->serial!=p->serial||f->raw_buttons.controller!=&f->controllers||
  !f->prepared||!f->controllers.prepared||f->controllers.count!=285||f->controllers.initialized||f->controllers.live_count||
  f->raw_buttons.loaded||f->raw_buttons.visits||f->source_buttons||!r->prepared||r->prefix_ready||p->renderer_pixel_count)return false;
 *o=(MarvelProductButtonTextureSource){.ops=h,.process=p,.frontend=f,.renderer=r,.prepared=true};
 if(!marvel_controller_source_init_visit(expected,o)||o->expected_count!=480)return fail(o);
 o->native_ops=(MarvelNativeControllerSourceLoadOps){o,p->serial,begin,end,finish};
 p->source_button_owner=o;f->source_buttons=&o->native_ops;f->button_source_owner=o;return true;
}
#endif
