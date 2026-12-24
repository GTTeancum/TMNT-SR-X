#include "marvel_rocket_particle_pool_owner.h"
#include <string.h>
static const char*const keys[]={"FX\\RocketRacoonRocketAttached","FX\\RocketRacoonRocketDetached"};
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool live(const MarvelRocketParticleOwner*o){return o&&o->prepared&&!o->failed&&o->global&&o->global->prepared&&o->global->source_product_mode&&o->generation==o->global->dictionary.source_generation&&o->guid&&o->serial;}
static int owner_index(const MarvelRocketParticleOwner*o,const MarvelLooseParticlePoolOwner*p){if(!o||!p)return -1;for(int i=0;i<2;i++)if(p==o->pool+i)return i;return -1;}
static bool asset(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t g){MarvelRocketParticleOwner*o=u;return o&&!o->failed&&o->owns_asset&&g==o->generation&&o->owns_asset(o->source_ctx,k,b,g);}
static bool id(void*u,MarvelLooseParticlePoolOwner*p,MarvelParticleFXNative*b,size_t j){
 MarvelRocketParticleOwner*o=u;int i=owner_index(o,p);MarvelCookedGuid ctor;
 if(!live(o)||i<0||j>=MARVEL_ROCKET_PARTICLE_POOL_SIZE||b!=p->pool+j||b->source!=&p->actor||!b->shell_prepared||b->initialized||!b->native.obj.pooled||o->member[i][j].prepared||eq(p->actor.prefix.id,(MarvelCookedGuid){0})||*o->serial==UINT64_MAX||!marvel_source_new_guid(o->guid,&ctor)||*o->serial==UINT64_MAX)return false;
 /* Actual detached native source class shell has no Scene index. */
 b->native.obj.index=-1;
 o->member[i][j]=(MarvelRocketParticleMember){.particle=b,.authored_guid=p->actor.prefix.id,.allocation=++*o->serial,.prepared=true};return true;
}
static MarvelRocketParticleMember*member(MarvelRocketParticleOwner*o,const MarvelLooseParticlePoolOwner*p,const SceneObject*b){int i=owner_index(o,p);if(i<0||!b||!p->pool)return NULL;for(size_t j=0;j<MARVEL_ROCKET_PARTICLE_POOL_SIZE;j++){MarvelRocketParticleMember*m=o->member[i]+j;if(m->prepared&&m->particle==p->pool+j&&b==&m->particle->native.obj)return m;}return NULL;}
static bool mark_disposed(void*u,MarvelLooseParticlePoolOwner*p,SceneObject*b){MarvelRocketParticleOwner*o=u;MarvelRocketParticleMember*m=member(o,p,b);int64_t t;if(!live(o)||!m||!b->disposed||!marvel_source_local_datetime_ticks(NULL,&t)||t<0)return false;m->disposed_time=(uint64_t)t;m->disposed_recorded=true;return true;}
bool marvel_rocket_particle_owner_class(void*u,const ScenePool*p,uint64_t gen){
 MarvelRocketParticleOwner*o=u;if(!live(o)||!p||!gen)return false;
 for(size_t i=0;i<2;i++){
  const MarvelLooseParticlePoolOwner*s=o->pool+i;if(p!=&s->native_pool)continue;
  if(gen!=s->pool_generation||s->configured_count!=MARVEL_ROCKET_PARTICLE_POOL_SIZE||!s->pool||!s->members||p->key!=s->actor_key||strcmp(p->key,keys[i])||p->count!=MARVEL_ROCKET_PARTICLE_POOL_SIZE||p->objects!=s->members||p->sceneObject!=-1||p->ownsObjects)return false;
  for(size_t j=0;j<MARVEL_ROCKET_PARTICLE_POOL_SIZE;j++){
   const MarvelRocketParticleMember*m=o->member[i]+j;const MarvelParticleFXNative*b=s->pool+j;
   if(!m->prepared||!m->allocation||!m->disposed_recorded||m->particle!=b||!eq(m->authored_guid,s->actor.prefix.id)||p->objects[j]!=&b->native.obj||!marvel_loose_particle_pool_owns_member(s,b))return false;
   for(size_t k=0;k<j;k++)if(m->allocation==o->member[i][k].allocation||m->particle==o->member[i][k].particle)return false;
  }return true;
 }return false;
}
static bool reg(void*u,MarvelLooseParticlePoolOwner*p,ScenePool*n,uint64_t g,bool persistent){MarvelRocketParticleOwner*o=u;return live(o)&&owner_index(o,p)>=0&&persistent&&n==&p->native_pool&&marvel_rocket_particle_owner_class(o,n,g)&&marvel_original_global_pool_runtime_register(o->global,n,g);}
static bool owns(void*u,const MarvelLooseParticlePoolOwner*p,const ScenePool*n,uint64_t g,bool persistent){MarvelRocketParticleOwner*o=u;return live(o)&&owner_index(o,p)>=0&&persistent&&n==&p->native_pool&&marvel_rocket_particle_owner_class(o,n,g)&&marvel_original_global_pool_runtime_owns(o->global,n,g);}
static bool time_read(void*u,const MarvelLooseParticlePoolOwner*p,const SceneObject*b,uint64_t*t){MarvelRocketParticleOwner*o=u;MarvelRocketParticleMember*m=member(o,p,b);if(!live(o)||!m||!t||!m->disposed_recorded||!b->disposed)return false;*t=m->disposed_time;return true;}
static bool admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*s){MarvelRocketParticleOwner*o=u;return live(o)&&o->owns_admitted&&o->owns_admitted(o->source_ctx,p,b,s);}
static bool unallocated(void*u,const MarvelLooseParticlePoolOwner*p){MarvelRocketParticleOwner*o=u;return owner_index(o,p)>=0&&!p->registered&&!p->pool&&!p->members&&!p->pool_generation;}
bool marvel_rocket_particle_owner_prepare(MarvelRocketParticleOwner*o,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,uint64_t*serial,MarvelRetainedAnimOwner*a,const MarvelRocketParticleInput in[2],void*u,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),bool(*owns_body_input)(void*,const MarvelStage01BodyInput*),bool(*owns_reached_add)(void*,const MarvelStage01BodyInput*,MarvelCookedBytes),bool(*owns_admitted)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*)){
 if(!o||o->prepared||o->failed||!g||!g->prepared||!g->source_product_mode||!g->native_lock_ctx||!g->native_lock_enter||!g->native_lock_leave||!g->dictionary.source_generation||!guid||!serial||!a||!in||!owns_asset||!owns_body_input||!owns_reached_add)return false;
 o->global=g;o->guid=guid;o->serial=serial;o->generation=g->dictionary.source_generation;o->source_ctx=u;o->owns_asset=owns_asset;o->owns_admitted=owns_admitted;o->owns_body_input=owns_body_input;o->owns_reached_add=owns_reached_add;
 o->source_ops=(MarvelLooseParticlePoolSourceOps){o,asset,id,mark_disposed,reg,owns,time_read,admitted};
 for(size_t i=0;i<2;i++){
  if(!marvel_cooked_string_equals(in[i].actor_key,keys[i])||!marvel_loose_particle_pool_prepare_sized(o->pool+i,NULL,a,&o->source_ops,in[i].actor_key,in[i].actor,in[i].project_key,in[i].project,o->generation,serial,MARVEL_ROCKET_PARTICLE_POOL_SIZE))goto fail;
 }
 o->prepared=true;return true;
fail:
 for(size_t i=0;i<2;i++)if(o->pool[i].prepared&&!marvel_loose_particle_pool_retire(o->pool+i,o,unallocated)){o->failed=true;return false;}
 o->failed=true;return false;
}
bool marvel_rocket_particle_owner_owns_body_resources(void*u,const MarvelStage01BodyInput*d){
 MarvelRocketParticleOwner*o=u;
 return live(o)&&d&&d->decoded&&d->type==MARVEL_BODY_TEMPLATE_ROCKET_RACOON&&
    marvel_cooked_string_equals(d->source.actor_template_key,"Player\\Rocket")&&
    marvel_cooked_string_equals(d->prefix.reader_name,"ParisSerializer.RocketRacoonReadWriter")&&
    d->source.content_owner==o->generation&&o->owns_body_input(o->source_ctx,d)&&
    marvel_cooked_string_equals(d->rocket_attached_fx,keys[0])&&marvel_cooked_string_equals(d->rocket_detached_fx,keys[1])&&
    marvel_loose_particle_pool_source_ready(o->pool)&&marvel_loose_particle_pool_source_ready(o->pool+1);
}
static int visit(MarvelRocketParticleOwner*o,const MarvelStage01BodyInput*d,MarvelCookedBytes k,int32_t count,bool persistent){
 if(!marvel_rocket_particle_owner_owns_body_resources(o,d)||!persistent||count!=MARVEL_ROCKET_PARTICLE_POOL_SIZE)return -1;
 for(int i=0;i<2;i++)if(marvel_cooked_string_equals(k,keys[i]))return i;return -1;
}
bool marvel_rocket_particle_owner_add(MarvelRocketParticleOwner*o,const MarvelStage01BodyInput*d,MarvelCookedBytes k,int32_t count,bool persistent){
 int i=visit(o,d,k,count,persistent);if(i<0||!o->owns_reached_add(o->source_ctx,d,k))return false;
 const MarvelOriginalGlobalPoolOwner*g=&o->global->dictionary;uint64_t tid=0;
 if(!g->initialized||g->failed||!g->scope_depth||!g->ops||!g->ops->read_current_game_thread||!g->ops->read_current_game_thread(g->ops->ctx,&tid)||!tid||tid!=g->scope_thread)return false;
 return marvel_loose_particle_pool_add(o->pool+i,k,count,persistent);
}
bool marvel_rocket_particle_owner_owns(MarvelRocketParticleOwner*o,const MarvelStage01BodyInput*d,MarvelCookedBytes k,int32_t count,bool persistent){int i=visit(o,d,k,count,persistent);return i>=0&&marvel_loose_particle_pool_owns(o->pool+i);}
bool marvel_rocket_particle_owner_guid_exists(void*u,MarvelCookedGuid g,bool*out){MarvelRocketParticleOwner*o=u;if(!live(o)||!out)return false;*out=false;for(size_t i=0;i<2;i++)for(size_t j=0;j<MARVEL_ROCKET_PARTICLE_POOL_SIZE;j++){const MarvelRocketParticleMember*m=o->member[i]+j;if(!m->prepared)continue;if(!o->pool[i].pool||m->particle!=o->pool[i].pool+j||!m->allocation)return false;if(eq(m->authored_guid,g))*out=true;}return true;}
