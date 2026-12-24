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
/* If the exact dictionary has just been synchronously fully proved by
 * known_class_dictionary, avoid re-entering the same class/resource
 * graph. Independently require every current pool's exact single
 * dictionary entry; an unregistered current pool cannot slip through.
 * This never caches across a source callback, body or frame. */
static bool raw_owned_dictionary(const MarvelOriginalGlobalPoolRuntime*g,const ScenePool*p,uint64_t gen){
 if(!g||!g->dictionary.initialized||g->dictionary.failed||!p||!p->key||!gen)return false;
 size_t matches=0;
 for(size_t i=0;i<g->dictionary.count;i++){
  const MarvelOriginalGlobalPoolEntry*e=g->dictionary.entries+i;
  if(e->actual_pool==p){if(e->generation!=gen||e->exact_key!=p->key)return false;++matches;}
 }
 return matches==1;
}
static bool guid_member_pool(MarvelStage01InstancePoolRuntime*r,const ScenePool*p,uint64_t g,bool prequalified){
 return prequalified?raw_owned_dictionary(r->global,p,g):marvel_original_global_pool_runtime_owns(r->global,p,g);
}
static bool global_guid(MarvelStage01InstancePoolRuntime*r,MarvelCookedGuid id,bool*out,bool prequalified){
 bool found=false;if(!context(r)||!out)return false;
 MarvelAttackFXRuntime*a=r->global->ordinary;
 MarvelParticleRuntimeOwner*p=r->global->particle;
 MarvelNewspaperParticleOwner*n=r->global->newspapers;
 if(!a||!p||!a->prepared||!p->prepared)return false;
 for(size_t i=0;i<a->registered_count;i++){
  const MarvelStage01AttackFXPool*v=a->registered[i];
  if(!v||v!=a->pools.pools+i||v->allocated_count<=0||v->allocated_count>16)return false;
  if(!guid_member_pool(r,&v->native_pool,v->pool_generation,prequalified))return false;
  for(int j=0;j<v->allocated_count;j++){
   const MarvelAttackFXRuntimeBody*b=&a->body[i][j];
   if(!b->source_bound||!b->fx||b->fx!=v->bodies+j||!b->base.initialized||b->base.input!=&b->input)return false;
   found|=eq(id,b->input.prefix.id);
  }
 }
 if(p->pool_generation){
  if(!guid_member_pool(r,&p->registered_pool,p->pool_generation,prequalified))return false;
  for(size_t i=0;i<5;i++){
   if(!p->pool[i].initialized||!p->pool[i].source)return false;
   found|=eq(id,p->pool[i].source->prefix.id);
  }
 }
 if(n&&n->registered){
  if(!guid_member_pool(r,&n->native_pool,n->pool_generation,prequalified))return false;
  for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
   if(!n->pool[i].initialized||!n->pool[i].source)return false;
   found|=eq(id,n->pool[i].source->prefix.id);
  }
 }
 if(r->global->loose_particle_ctx){bool loose=false;
  if(!r->global->read_loose_particle_guid||!r->global->read_loose_particle_guid(r->global->loose_particle_ctx,id,&loose))return false;
  found|=loose;
 }
 *out=found;return true;
}
static bool known_class_dictionary(MarvelStage01InstancePoolRuntime*);
static bool no_allocated_hero(const MarvelStage01InstancePoolRuntime*r){
 /* Actual full allocation table, not a source PlayerManager count. */
 for(size_t i=0;i<r->common->common.capacity;i++)if(r->common->common.actors[i].hero)return false;
 return true;
}
static bool external_guid(void*u,MarvelCookedGuid id,bool*out){
 MarvelStage01InstancePoolRuntime*r=u;bool extra=false,global=false;
 if(!context(r)||!out)return false;
 if(r->hooks->scoped_class_guid_domain){
  /* Exact local source no-extra domain followed immediately by the real
   * global physical member scan; no arbitrary callback between the full
   * dictionary class proof and the raw unique-entry verification. Keep
   * all independent current source GUID/member checks in global_guid. */
  if(!known_class_dictionary(r)||!no_allocated_hero(r)||!global_guid(r,id,&global,true))return false;
 }else if(!r->hooks->external_guid_exists(r->hooks->ctx,id,&extra)||!global_guid(r,id,&global,false))return false;
 *out=extra||global;return true;
}
static bool known_class_dictionary(MarvelStage01InstancePoolRuntime*r)
{
 if(!context(r)||!r->common->class_only||!r->common->class_local_scene||!r->registry->class_proof||
   !marvel_stage01_source_registry_class_ready(r->registry)||!r->global->dictionary.initialized||r->global->dictionary.failed)return false;
 const MarvelOriginalGlobalPoolRuntime*g=r->global;
 for(size_t i=0;i<g->dictionary.count;i++){
  const MarvelOriginalGlobalPoolEntry*v=g->dictionary.entries+i;
  const ScenePool*p=v->actual_pool;bool known=false;
  if(!p||!v->generation)return false;
  for(size_t j=0;j<g->ordinary->registered_count;j++)if(g->ordinary->registered[j]&&p==&g->ordinary->registered[j]->native_pool)known=true;
  if(p==&g->particle->registered_pool&&g->particle->pool_generation)known=true;
  if(g->newspapers&&g->newspapers->registered&&p==&g->newspapers->native_pool)known=true;
  for(size_t j=0;j<r->count;j++)if(r->bindings[j].registered&&p==r->bindings[j].native)known=true;
  /* Actual same global HeroPoolOwner is caller's own GUID domain. Its
   * real class membership proof may certify a recognized dictionary row
   * but peer GUID scan does not recurse into it. */
  if(g->hero_ctx&&g->owns_hero_source_pool&&p->key&&(!strncmp(p->key,"Player\\",7)||!strncmp(p->key,"Player/",7)))known=true;
  if(!known&&g->loose_particle_ctx&&g->owns_loose_particle_source_pool&&g->owns_loose_particle_source_pool(g->loose_particle_ctx,p,v->generation))known=true;
  if(!known||!marvel_original_global_pool_runtime_owns(r->global,p,v->generation))return false;
 }
 return true;
}
bool marvel_stage01_instance_pool_runtime_class_no_extra_guids(void*u,MarvelCookedGuid id,bool*out){
 MarvelStage01InstancePoolRuntime*r=u;(void)id;
 if(!out||!known_class_dictionary(r)||!no_allocated_hero(r))return false;
 *out=false;return true;
}
bool marvel_stage01_instance_pool_runtime_peer_guid_exists(void*u,MarvelCookedGuid id,bool*out){
 MarvelStage01InstancePoolRuntime*r=u;bool instance=false,global=false;
 if(!out||!known_class_dictionary(r)||!marvel_stage01_instanced_pool_guid_exists(r->pools,id,&instance)||!global_guid(r,id,&global,true))return false;
 *out=instance||global;return true;
}
bool marvel_stage01_instance_pool_runtime_owns_class(void*u,const ScenePool*p,uint64_t gen){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!live(r)||!p||!p->key||!gen)return false;
 const MarvelStage01InstancedPoolEntry*e=entry_by_key(r,p->key);
 const MarvelStage01InstancePoolBinding*b=binding(r,e);
 const Scene*s=r->pools->room->scene;
 if(!e||!b||b->native!=p||b->generation!=gen||(!b->registered&&r->pending!=e)||
   e->owner!=r->pools||e->native!=p||!e->open||!e->count||e->count>e->capacity||p->objects!=e->objects||p->ownsObjects||
   p->sceneObject!=(int)e->join->emitted_index||!s||s->poolCount<1||s->poolCount>SCENE_MAX_POOLS)return false;
 /* Original existing pool keeps its already-registered prefix during
  * AddPoolInternal growth (source list append one body after each Init).
  * Our detached allocation table records in-flight shells separately;
  * validate only the previously committed native prefix while growing,
  * never assert newly allocated shell registered before virtual Init. */
 size_t verified=e->count;
 if(r->pending==e&&b->registered&&e->max_count==b->committed_count&&e->count>=b->committed_count&&p->count==(int)b->committed_count)
  verified=b->committed_count;
 else if(e->max_count!=e->count||p->count!=(int)e->count||(r->pending!=e&&b->committed_count!=e->count))return false;
 if(!verified)return false;
 size_t matches=0;for(int i=0;i<s->poolCount;i++)if(s->pools+i==p)matches++;
 if(matches!=1)return false;
 for(size_t i=0;i<verified;i++){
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
 size_t raw_matches=0;
 for(size_t i=0;i<r->global->dictionary.count;i++)if(r->global->dictionary.entries[i].exact_key&&!strcmp(r->global->dictionary.entries[i].exact_key,key))raw_matches++;
 bool ok=b?raw_matches==1&&b->registered&&g&&g->actual_pool==b->native&&g->generation==b->generation&&!g->persistent:
  !raw_matches&&!e->native&&!g&&r->count<r->capacity;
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
  b=r->bindings+r->count++;*b=(MarvelStage01InstancePoolBinding){.entry=e,.native=p,.generation=++*r->serial};
 }
 bool ok=b&&b->native==p&&marvel_original_global_pool_runtime_register_mode(r->global,(ScenePool*)p,b->generation,false);
 if(ok){b->registered=true;b->committed_count=e->count;}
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
  v->actor->native.common.scene||!v->actor->native.common.obj.disposed)return false;
 Character*c=&v->actor->native.common;
 if(r->common->class_only){
  if(!r->hooks->retire_class_enemy||!r->hooks->retire_class_enemy(r->hooks->ctx,v))return false;
 }else if(!r->original_uninit_done||c->obj.initialized)return false;
 return marvel_stage01_common_runtime_retire_actor(&r->common->common,c);
}
bool marvel_stage01_instance_pool_runtime_prepare_services(MarvelStage01InstancePoolRuntime*r,MarvelOriginalGlobalPoolRuntime*g,
 MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*registry,MarvelStage01InstancedPoolOwner*p,
 MarvelStage01InstancePoolBinding*bindings,size_t cap,const MarvelStage01InstancePoolRuntimeHooks*h,uint64_t*serial){
 if(!r||r->prepared||!g||!g->prepared||!c||!c->prepared||!c->room||g->dictionary.source_generation!=c->source_generation||
  !registry||!registry->prepared||registry->room!=c->room||!p||p->prepared||!bindings||cap<6||
  !h||!h->ctx||!h->external_guid_exists||!h->fault||!serial||g->instance_ctx)return false;
 for(size_t i=0;i<cap;i++)if(bindings[i].entry||bindings[i].native||bindings[i].generation||bindings[i].committed_count||bindings[i].registered)return false;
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
 if(!live(r)||!r->common->class_only||!r->common->class_local_scene||r->pending||r->content_scope.entered||!marvel_original_global_pool_runtime_begin(r->global))return false;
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

static bool uninit_actual(void*u,const ScenePool*p,size_t i,SceneObject*m){
 MarvelStage01InstancePoolRuntime*r=u;
 if(!r||!r->prepared||r->common->class_only||!r->hooks->retire_original_enemy||!p||!p->key)return false;
 const MarvelStage01InstancedPoolEntry*e=entry_by_key(r,p->key);
 if(!e||e->native!=p||i>=e->count||e->objects[i]!=m)return false;
 MarvelStage01InstancedBody*v=e->bodies[i];
 if(!v||!v->initialized||!v->actor||v->admission_registered||v->actor->admitted||v->actor->native.common.scene||
  m!=&v->actor->native.common.obj||!m->initialized||!m->disposed||m->active)return false;
 return r->hooks->retire_original_enemy(r->hooks->ctx,v)&&!m->initialized&&m->disposed;
}
bool marvel_stage01_instance_pool_runtime_uninit_original(MarvelStage01InstancePoolRuntime*r){
 if(!live(r)||r->common->class_only||!r->hooks->retire_original_enemy||r->pending||r->content_scope.entered||
  !marvel_original_global_pool_runtime_begin(r->global))return false;
 bool ok=true;
 for(size_t i=0;i<r->count&&ok;i++){
  MarvelStage01InstancePoolBinding*b=r->bindings+i;
  ok=b->registered&&marvel_original_global_pool_remove_original_instance(&r->global->dictionary,b->native,b->generation,r,uninit_actual);
  if(ok)b->registered=false;
 }
 bool ended=marvel_original_global_pool_runtime_end(r->global);
 if(!ok||!ended)return false;
 r->global->instance_ctx=NULL;r->global->owns_instance_source_pool=NULL;r->original_uninit_done=true;r->unregistered=true;return true;
}
