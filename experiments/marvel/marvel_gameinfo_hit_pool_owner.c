#include "marvel_gameinfo_hit_pool_owner.h"
#include <string.h>
static const char*const keys[]={"FX\\ParticleHitLight","FX\\ParticleHitBlocked","FX\\ParticleHitElectric","FX\\ParticleHitFire"};
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool live(const MarvelGameInfoHitOwner*o){return o&&o->prepared&&!o->failed&&o->global&&o->global->prepared&&o->global->source_product_mode&&o->generation==o->global->dictionary.source_generation&&o->guid&&o->serial&&o->plan&&o->plan->prepared&&o->generation==o->plan->generation;}
static int owner_index(const MarvelGameInfoHitOwner*o,const MarvelLooseParticlePoolOwner*p){if(!o||!p)return -1;for(int i=0;i<4;i++)if(p==o->pool+i)return i;return -1;}
static bool asset(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t g){MarvelGameInfoHitOwner*o=u;return o&&!o->failed&&o->owns_asset&&g==o->generation&&o->owns_asset(o->source_ctx,k,b,g);}
static bool id(void*u,MarvelLooseParticlePoolOwner*p,MarvelParticleFXNative*b,size_t j){
 MarvelGameInfoHitOwner*o=u;int i=owner_index(o,p);MarvelCookedGuid ctor;
 if(!live(o)||i<0||j>=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||b!=p->pool+j||b->source!=&p->actor||!b->shell_prepared||b->initialized||!b->native.obj.pooled||o->member[i][j].prepared||eq(p->actor.prefix.id,(MarvelCookedGuid){0})||*o->serial==UINT64_MAX||!marvel_source_new_guid(o->guid,&ctor)||*o->serial==UINT64_MAX)return false;
 /* Actual detached native source class shell has no Scene index. */
 b->native.obj.index=-1;
 o->member[i][j]=(MarvelGameInfoHitMember){.particle=b,.authored_guid=p->actor.prefix.id,.allocation=++*o->serial,.prepared=true};return true;
}
static MarvelGameInfoHitMember*member(MarvelGameInfoHitOwner*o,const MarvelLooseParticlePoolOwner*p,const SceneObject*b){int i=owner_index(o,p);if(i<0||!b||!p->pool)return NULL;for(size_t j=0;j<MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE;j++){MarvelGameInfoHitMember*m=o->member[i]+j;if(m->prepared&&m->particle==p->pool+j&&b==&m->particle->native.obj)return m;}return NULL;}
static bool mark_disposed(void*u,MarvelLooseParticlePoolOwner*p,SceneObject*b){MarvelGameInfoHitOwner*o=u;MarvelGameInfoHitMember*m=member(o,p,b);int64_t t;if(!live(o)||!m||!b->disposed||!marvel_source_local_datetime_ticks(NULL,&t)||t<0)return false;m->disposed_time=(uint64_t)t;m->disposed_recorded=true;return true;}
bool marvel_gameinfo_hit_owner_class(void*u,const ScenePool*p,uint64_t gen){
 MarvelGameInfoHitOwner*o=u;if(!live(o)||!p||!gen)return false;
 for(size_t i=0;i<4;i++){
  const MarvelLooseParticlePoolOwner*s=o->pool+i;if(p!=&s->native_pool)continue;
  if(gen!=s->pool_generation||s->configured_count!=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||!s->pool||!s->members||p->key!=s->actor_key||strcmp(p->key,keys[i])||p->count!=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||p->objects!=s->members||p->sceneObject!=-1||p->ownsObjects)return false;
  for(size_t j=0;j<MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE;j++){
   const MarvelGameInfoHitMember*m=o->member[i]+j;const MarvelParticleFXNative*b=s->pool+j;
   if(!m->prepared||!m->allocation||!m->disposed_recorded||m->particle!=b||!eq(m->authored_guid,s->actor.prefix.id)||p->objects[j]!=&b->native.obj||!marvel_loose_particle_pool_owns_member(s,b))return false;
   for(size_t k=0;k<j;k++)if(m->allocation==o->member[i][k].allocation||m->particle==o->member[i][k].particle)return false;
  }return true;
 }return false;
}
static bool reg(void*u,MarvelLooseParticlePoolOwner*p,ScenePool*n,uint64_t g,bool persistent){MarvelGameInfoHitOwner*o=u;return live(o)&&owner_index(o,p)>=0&&persistent&&n==&p->native_pool&&marvel_gameinfo_hit_owner_class(o,n,g)&&marvel_original_global_pool_runtime_register(o->global,n,g);}
static bool owns(void*u,const MarvelLooseParticlePoolOwner*p,const ScenePool*n,uint64_t g,bool persistent){MarvelGameInfoHitOwner*o=u;return live(o)&&owner_index(o,p)>=0&&persistent&&n==&p->native_pool&&marvel_gameinfo_hit_owner_class(o,n,g)&&marvel_original_global_pool_runtime_owns(o->global,n,g);}
static bool time_read(void*u,const MarvelLooseParticlePoolOwner*p,const SceneObject*b,uint64_t*t){MarvelGameInfoHitOwner*o=u;MarvelGameInfoHitMember*m=member(o,p,b);if(!live(o)||!m||!t||!m->disposed_recorded||!b->disposed)return false;*t=m->disposed_time;return true;}
static bool admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*s){MarvelGameInfoHitOwner*o=u;return live(o)&&o->owns_admitted&&o->owns_admitted(o->source_ctx,p,b,s);}
static bool unallocated(void*u,const MarvelLooseParticlePoolOwner*p){MarvelGameInfoHitOwner*o=u;return owner_index(o,p)>=0&&!p->registered&&!p->pool&&!p->members&&!p->pool_generation;}
static bool reserve(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadPlan*p,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,uint64_t*serial,MarvelRetainedAnimOwner*a,void*u,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*),bool per_visit){
 if(!o||o->prepared||o->failed||!p||!p->prepared||!g||!g->prepared||!g->source_product_mode||!g->native_lock_ctx||!g->native_lock_enter||!g->native_lock_leave||p->generation!=g->dictionary.source_generation||!guid||!serial||!a||!owns_asset)return false;
 o->global=g;o->guid=guid;o->serial=serial;o->generation=p->generation;o->plan=p;o->source_ctx=u;o->owns_asset=owns_asset;o->owns_admitted=owns_admitted;o->animations=a;o->per_visit=per_visit;
 o->source_ops=(MarvelLooseParticlePoolSourceOps){o,asset,id,mark_disposed,reg,owns,time_read,admitted};
 for(size_t i=0;i<4;i++){
  bool found=false;for(size_t j=0;j<p->count;j++){
   const MarvelGameInfoPreloadVisit*v=p->visits+j;if(v->kind!=(MarvelGameInfoPreloadKind)(MARVEL_PRELOAD_HIT_LIGHT+i))continue;
   if(found||v->count!=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||!v->persistent||!marvel_cooked_string_equals(v->key,keys[i]))goto fail;found=true;
  }
  if(!found)goto fail;
 }
 o->prepared=true;return true;
fail:o->failed=true;return false;
}
bool marvel_gameinfo_hit_owner_reserve(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadPlan*p,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,uint64_t*serial,MarvelRetainedAnimOwner*a,void*u,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*)){
 return reserve(o,p,g,guid,serial,a,u,owns_asset,owns_admitted,true);
}
static bool prepare_input(MarvelGameInfoHitOwner*o,size_t i,const MarvelGameInfoHitInput*in){
 return live(o)&&i<4&&in&&!o->pool[i].prepared&&marvel_cooked_string_equals(in->actor_key,keys[i])&&
  marvel_loose_particle_pool_prepare_sized(o->pool+i,NULL,o->animations,&o->source_ops,in->actor_key,in->actor,in->project_key,in->project,o->generation,o->serial,MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE);
}
bool marvel_gameinfo_hit_owner_prepare(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadPlan*p,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,uint64_t*serial,MarvelRetainedAnimOwner*a,const MarvelGameInfoHitInput in[4],void*u,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*)){
 if(!in||!reserve(o,p,g,guid,serial,a,u,owns_asset,owns_admitted,false))return false;
 for(size_t i=0;i<4;i++)if(!prepare_input(o,i,in+i))goto fail;
 return true;
fail:
 for(size_t i=0;i<4;i++)if(o->pool[i].prepared&&!marvel_loose_particle_pool_retire(o->pool+i,o,unallocated)){o->failed=true;return false;}
 o->failed=true;return false;
}
static int visit(const MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadVisit*v){if(!live(o)||!v||v->kind<MARVEL_PRELOAD_HIT_LIGHT||v->kind>MARVEL_PRELOAD_HIT_FIRE)return -1;for(size_t i=0;i<o->plan->count;i++)if(v==o->plan->visits+i){int j=(int)(v->kind-MARVEL_PRELOAD_HIT_LIGHT);return v->persistent&&v->count==MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE&&marvel_cooked_string_equals(v->key,keys[j])?j:-1;}return -1;}
static bool owns_scope(const MarvelGameInfoHitOwner*o){
 const MarvelOriginalGlobalPoolOwner*d=&o->global->dictionary;uint64_t tid=0;
 return d->initialized&&!d->failed&&d->scope_depth&&d->ops&&d->ops->read_current_game_thread&&
   d->ops->read_current_game_thread(d->ops->ctx,&tid)&&tid&&tid==d->scope_thread;
}
bool marvel_gameinfo_hit_owner_prepare_one(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadVisit*v,const MarvelGameInfoHitInput*in){
 int i=visit(o,v);
 if(i<0||!o->per_visit||!owns_scope(o)||!in||o->pool[i].prepared)return false;
 /* Source GameInfo enumerates Light, Blocked, Electric, Fire separately.
  * Later keys are not reached until earlier source AddPool completed. */
 for(int j=0;j<i;j++)if(!o->pool[j].registered)return false;
 if(!prepare_input(o,(size_t)i,in)){o->failed=true;return false;}
 return true;
}
bool marvel_gameinfo_hit_owner_add(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadVisit*v){
 int i=visit(o,v);if(i<0||!owns_scope(o)||!o->pool[i].prepared)return false;
 return marvel_loose_particle_pool_add(o->pool+i,v->key,v->count,v->persistent);
}
bool marvel_gameinfo_hit_owner_owns(MarvelGameInfoHitOwner*o,const MarvelGameInfoPreloadVisit*v){int i=visit(o,v);return i>=0&&marvel_loose_particle_pool_owns(o->pool+i);}
bool marvel_gameinfo_hit_owner_guid_exists(void*u,MarvelCookedGuid g,bool*out){MarvelGameInfoHitOwner*o=u;if(!live(o)||!out)return false;*out=false;for(size_t i=0;i<4;i++)for(size_t j=0;j<MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE;j++){const MarvelGameInfoHitMember*m=o->member[i]+j;if(!m->prepared)continue;if(!o->pool[i].pool||m->particle!=o->pool[i].pool+j||!m->allocation)return false;if(eq(m->authored_guid,g))*out=true;}return true;}
