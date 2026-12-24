#include "marvel_stage01_instanced_pool_runtime.h"
#include <string.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool live(const MarvelStage01InstancePoolRuntime*r){
 return r&&r->prepared&&r->bound&&!r->failed&&!r->unregistered&&r->global&&r->global->prepared&&r->common&&r->common->prepared&&
  !r->common->failed&&r->registry&&r->pools&&r->pools->prepared&&!r->pools->failed&&r->pools->room==r->registry->room&&
  r->common->room==r->pools->room&&r->bindings&&r->count<=r->capacity;
}
static bool context(const MarvelStage01InstancePoolRuntime*r){
 MarvelCommonContext c;
 return live(r)&&marvel_stage01_product_common_read_context(r->common,&c)&&!c.editor&&
  c.active_scene==r->pools->room->scene&&c.room_generation==r->pools->room->room_generation&&r->registry->generation;
}
static void fault(void*u){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!r)return;
 /* Restore actual caller content/invalidation flags on rejected path. */
 if(r->content_scope.entered)marvel_stage01_product_common_pool_end(r->common,&r->content_scope);
 r->pending=NULL;r->failed=true;r->common->failed=true;r->common->common.failed=true;
 if(r->hooks&&r->hooks->fault)r->hooks->fault(r->hooks->ctx);
}
static MarvelStage01InstancePoolBinding*binding(MarvelStage01InstancePoolRuntime*r,const MarvelStage01InstancedPoolEntry*entry){
 if(!r||!entry)return NULL;
 for(size_t i=0;i<r->count;i++)if(r->bindings[i].entry==entry)return r->bindings+i;
 return NULL;
}
static const MarvelStage01InstancedPoolEntry*entry_by_key(const MarvelStage01InstancePoolRuntime*r,const char*key){
 if(!r||!key)return NULL;
 for(size_t i=0;i<r->pools->count;i++)if(!strcmp(r->pools->rows[i].key,key))return r->pools->rows+i;
 return NULL;
}
/* External original GUID collision domain includes every current real
 * registered loose FX, SpawnBin and Newspaper source body. Repeated
 * authored IDs in detached loose members remain source data, not a new
 * per-body synthetic GUID. Registry bridge handles authored Scene IDs,
 * actual native spawned rows and all SceneInstance clone IDs separately. */
static bool external_guid(void*u,MarvelCookedGuid id,bool*out){
 MarvelStage01InstancePoolRuntime*r=u;bool found=false;
 if(!context(r)||!out||!r->hooks->external_guid_exists(r->hooks->ctx,id,&found))return false;
 MarvelAttackFXRuntime*a=r->global->ordinary;
 MarvelParticleRuntimeOwner*p=r->global->particle;
 MarvelNewspaperParticleOwner*n=r->global->newspapers;
 if(!a||!p||!a->prepared||!p->prepared)return false;
 for(size_t i=0;i<a->registered_count;i++){
  const MarvelStage01AttackFXPool*v=a->registered[i];
  if(!v||v!=a->pools.pools+i||v->allocated_count<=0||v->allocated_count>16)return false;
  if(!marvel_original_global_pool_runtime_owns(r->global,&v->native_pool,v->pool_generation))return false;
  for(int j=0;j<v->allocated_count;j++){
   const MarvelAttackFXRuntimeBody*b=&a->body[i][j];
   if(!b->source_bound||!b->fx||b->fx!=v->bodies+j||!b->base.initialized||b->base.input!=&b->input)return false;
   found|=eq(id,b->input.prefix.id);
  }
 }
 if(p->pool_generation){
  if(!marvel_original_global_pool_runtime_owns(r->global,&p->registered_pool,p->pool_generation))return false;
  for(size_t i=0;i<5;i++){
   if(!p->pool[i].initialized||!p->pool[i].source)return false;
   found|=eq(id,p->pool[i].source->prefix.id);
  }
 }
 if(n&&n->registered){
  if(!marvel_original_global_pool_runtime_owns(r->global,&n->native_pool,n->pool_generation))return false;
  for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
   if(!n->pool[i].initialized||!n->pool[i].source)return false;
   found|=eq(id,n->pool[i].source->prefix.id);
  }
 }
 *out=found;return true;
}
bool marvel_stage01_instance_pool_runtime_owns_class(void*u,const ScenePool*p,uint64_t gen){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!live(r)||!p||!p->key||!gen)return false;
 const MarvelStage01InstancedPoolEntry*e=entry_by_key(r,p->key);
 const MarvelStage01InstancePoolBinding*b=binding(r,e);
 const Scene*s=r->pools->room->scene;
 if(!e||!b||b->native!=p||b->generation!=gen||(!b->registered&&r->pending!=e)||
   e->owner!=r->pools||e->native!=p||!e->open||!e->count||e->max_count!=e->count||p->count!=(int)e->count||p->objects!=e->objects||p->ownsObjects||
   p->sceneObject!=(int)e->join->emitted_index||!s||s->poolCount<1||s->poolCount>SCENE_MAX_POOLS)return false;
 size_t matches=0;for(int i=0;i<s->poolCount;i++)if(s->pools+i==p)matches++;
 if(matches!=1)return false;
 for(size_t i=0;i<e->count;i++){
  const MarvelStage01InstancedBody*v=e->bodies[i];
  if(!v||v->pool!=e||!v->prepared||!v->initialized||!v->allocation_generation||!v->actor||
   p->objects[i]!=&v->actor->native.common.obj||!p->objects[i]->pooled||!p->objects[i]->initialized||
   !marvel_stage01_live_character_pool_matches(v->actor))return false;
  const MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->common->common,&v->actor->native.common);
  if(!a||a->eager!=v->actor||a->common!=&v->actor->base||!a->common->initialized)return false;
  if(!v->actor->admitted&&(!v->disposed_recorded||!p->objects[i]->disposed||p->objects[i]->active||p->objects[i]->index!=-1))return false;
 }
 return true;
}
static bool begin_pool(void*u,const char*key,bool persistent){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!context(r)||persistent||r->pending||r->content_scope.entered||!key||strncmp(key,"SceneInstance:",14))return false;
 const MarvelStage01InstancedPoolEntry*e=entry_by_key(r,key);if(!e||!e->open||e->owner!=r->pools)return false;
 MarvelStage01InstancePoolBinding*b=binding(r,e);
 if(!marvel_original_global_pool_runtime_begin(r->global))return false;
 const MarvelOriginalGlobalPoolEntry*g=marvel_original_global_pool_find(&r->global->dictionary,(MarvelCookedBytes){(const uint8_t*)key,strlen(key)});
 bool ok=b?b->registered&&g&&g->actual_pool==b->native&&g->generation==b->generation&&!g->persistent:!e->native&&!g&&r->count<r->capacity;
 if(ok)ok=marvel_stage01_product_common_pool_begin(r->common,false,&r->content_scope);
 /* Source AddPoolInternal marks poolStack, changes content flags and
  * releases its inner dictionary acquisition while allocating/Init.
  * Separate original caller lock may still remain reentrant. */
 if(ok)r->pending=e;
 bool ended=marvel_original_global_pool_runtime_end(r->global);
 return ok&&ended;
}
static bool finish_pool(void*u,const char*key,const ScenePool*p){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!context(r)||!p||!r->pending||!r->content_scope.entered||strcmp(r->pending->key,key)||r->pending->native!=p||
   !marvel_original_global_pool_runtime_begin(r->global))return false;
 const MarvelStage01InstancedPoolEntry*e=r->pending;MarvelStage01InstancePoolBinding*b=binding(r,e);
 if(!b&&r->count<r->capacity&&*r->serial!=UINT64_MAX){
  b=r->bindings+r->count++;*b=(MarvelStage01InstancePoolBinding){e,p,++*r->serial,false};
 }
 bool ok=b&&b->native==p&&marvel_original_global_pool_runtime_register_mode(r->global,(ScenePool*)p,b->generation,false);
 if(ok)b->registered=true;
 /* Source restores UseGlobalContentManager and DisableInvalidate inside
  * its final lock scope before releasing. Actual pool max is retained
  * by the group owner from its real count. */
 bool restored=marvel_stage01_product_common_pool_end(r->common,&r->content_scope);
 if(ok&&restored)r->pending=NULL;
 bool ended=marvel_original_global_pool_runtime_end(r->global);
 return ok&&restored&&ended;
}
static bool owns_pool(void*u,const char*key,const ScenePool*p,bool persistent){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!live(r)||persistent||!key||!p||p->key!=key)return false;
 const MarvelStage01InstancedPoolEntry*e=entry_by_key(r,key);const MarvelStage01InstancePoolBinding*b=binding(r,e);
 return b&&b->registered&&b->native==p&&marvel_original_global_pool_runtime_owns(r->global,p,b->generation);
}
static bool spawned(void*u,MarvelStage01InstancedBody*v){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!context(r)||!v||!v->actor||!v->actor->admitted||!v->actor->post_reset_done||!v->admission_registered||!v->live_id||
  !r->hooks->visible_rect||!r->hooks->enemy_just_spawned_after_base)return false;
 const MarvelStage01SourceRegistryRow*row=NULL;Character*c=&v->actor->native.common;
 if(c->obj.kind!=OBJ_ENEMY||!marvel_stage01_source_registry_find_body(r->registry,&c->obj,&row)||!row||row->member_id!=v->live_id||
  !row->pooled||!eq(row->id,v->id))return false;
 /* Original GameObject2d.Load is exact empty for source Enemy. Original
  * Enemy.JustSpawned first calls base RecomputeVisibleAudibleOnScreen. */
 return marvel_stage01_common_runtime_visibility(&r->common->common,c,r->hooks->camera_owner,r->hooks->visible_rect)&&
  r->hooks->enemy_just_spawned_after_base(r->hooks->ctx,v);
}
static bool retire(void*u,MarvelStage01InstancedBody*v){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!r||!r->prepared||!r->unregistered||!v||!v->actor||v->admission_registered||v->actor->admitted||
  v->actor->native.common.scene||!v->actor->native.common.obj.disposed||!r->hooks->retire_original_enemy)return false;
 Character*c=&v->actor->native.common;
 return r->hooks->retire_original_enemy(r->hooks->ctx,v)&&marvel_stage01_common_runtime_retire_actor(&r->common->common,c);
}
bool marvel_stage01_instance_pool_runtime_prepare_services(MarvelStage01InstancePoolRuntime*r,MarvelOriginalGlobalPoolRuntime*g,
 MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*registry,MarvelStage01InstancedPoolOwner*p,
 MarvelStage01InstancePoolBinding*bindings,size_t cap,const MarvelStage01InstancePoolRuntimeHooks*h,uint64_t*serial){
 if(!r||r->prepared||!g||!g->prepared||!c||!c->prepared||!c->room||g->dictionary.source_generation!=c->source_generation||
  !registry||!registry->prepared||registry->room!=c->room||!p||p->prepared||!bindings||cap<6||
  !h||!h->ctx||!h->external_guid_exists||!h->fault||!serial||g->instance_ctx)return false;
 for(size_t i=0;i<cap;i++)if(bindings[i].entry||bindings[i].native||bindings[i].generation||bindings[i].registered)return false;
 r->global=g;r->common=c;r->registry=registry;r->pools=p;r->hooks=h;r->bindings=bindings;r->capacity=cap;r->serial=serial;
 r->services=(MarvelStage01InstancedPoolServices){.ctx=r,.external_guid_exists=external_guid,.begin_source_add_pool=begin_pool,
  .finish_source_add_pool=finish_pool,.owns_source_pool=owns_pool,.load_and_just_spawned=spawned,.retire_source_clone=retire,.fault=fault};
 r->prepared=true;return true;
}
bool marvel_stage01_instance_pool_runtime_bind_prepared(MarvelStage01InstancePoolRuntime*r,MarvelStage01InstancedPoolRegistryBridge*b){
 if(!r||!r->prepared||r->bound||r->failed||r->count||r->global->instance_ctx||!b||!b->configured||b->failed||
  b->services!=&r->services||b->registry!=r->registry||b->pools!=r->pools||!r->pools->prepared||r->pools->ops!=&b->ops||
  r->pools->room!=r->common->room||r->pools->capacity>r->capacity||r->pools->count)return false;
 if(!marvel_original_global_pool_runtime_attach_instances(r->global,r,marvel_stage01_instance_pool_runtime_owns_class))return false;
 r->bound=true;return live(r);
}
bool marvel_stage01_instance_pool_runtime_prepare(MarvelStage01InstancePoolRuntime*r,MarvelOriginalGlobalPoolRuntime*g,
 MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*registry,MarvelStage01InstancedPoolOwner*p,
 MarvelStage01LiveFactoryOwner*f,MarvelStage01InstancedPoolEntry*rows,size_t rowcap,MarvelStage01InstancePoolBinding*bindings,size_t cap,
 const MarvelStage01InstancePoolRuntimeHooks*h,uint64_t*serial,uint64_t*allocation,uint64_t*guids){
 if(!r||!f||!f->configured||!c||f->room!=c->room||!rows||rowcap<6||cap<rowcap||!allocation||!guids||
  !marvel_stage01_instance_pool_runtime_prepare_services(r,g,c,registry,p,bindings,cap,h,serial))return false;
 return marvel_stage01_instanced_pool_registry_bridge_prepare(&r->bridge,registry,p,&r->services,c->source_generation,guids)&&
  marvel_stage01_instanced_pool_prepare(p,c->room,f,&r->bridge.ops,rows,rowcap,allocation)&&
  marvel_stage01_instance_pool_runtime_bind_prepared(r,&r->bridge);
}
bool marvel_stage01_instance_pool_runtime_unregister(MarvelStage01InstancePoolRuntime*r){
 if(!live(r)||r->pending||r->content_scope.entered||!marvel_original_global_pool_runtime_begin(r->global))return false;
 bool ok=true;
 for(size_t i=0;i<r->count&&ok;i++){
  MarvelStage01InstancePoolBinding*b=r->bindings+i;
  ok=b->registered&&marvel_original_global_pool_remove(&r->global->dictionary,b->native,b->generation);
  if(ok)b->registered=false;
 }
 bool ended=marvel_original_global_pool_runtime_end(r->global);
 if(!ok||!ended)return false;
 r->global->instance_ctx=NULL;r->global->owns_instance_source_pool=NULL;r->unregistered=true;return true;
}
