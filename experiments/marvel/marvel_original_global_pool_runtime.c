#include "marvel_original_global_pool_runtime.h"
#include <string.h>
#define K(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool thread(void*u,uint64_t*out){
 MarvelOriginalGlobalPoolRuntime*r=u;
 return r&&r->prepared&&r->read_current_game_thread&&r->read_current_game_thread(r->source_ctx,out);
}
static bool class_pool(void*u,const ScenePool*p,uint64_t gen){
 MarvelOriginalGlobalPoolRuntime*r=u;
 if(!r||!r->prepared||!p||!gen)return false;
 MarvelAttackFXRuntime*a=r->ordinary;
 if(a)for(size_t i=0;i<a->registered_count;i++){
  const MarvelStage01AttackFXPool*q=a->registered[i];
  if(q&&p==&q->native_pool){
   MarvelCookedBytes key={(const uint8_t*)q->key,strlen(q->key)};
   return gen==q->pool_generation&&marvel_stage01_attack_fx_pool_owns(&a->pools,key,q->allocated_count,true);
  }
 }
 MarvelParticleRuntimeOwner*b=r->particle;
 if(b&&p==&b->registered_pool)return gen==b->pool_generation&&marvel_particle_runtime_owns_spawnbin(b,K("FX\\SpawnBin"),5,true);
 MarvelNewspaperParticleOwner*n=r->newspapers;
 if(n&&p==&n->native_pool){
  if(gen!=n->pool_generation||p->count!=MARVEL_NEWSPAPER_POOL_SIZE||p->objects!=n->members||strcmp(p->key,"FX\\Newspapers"))return false;
  for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(!marvel_newspaper_particle_owns_member(n,n->pool+i))return false;
  return true;
 }
 if(p->key&&!strncmp(p->key,"SceneInstance:",14))return r->owns_instance_source_pool&&r->owns_instance_source_pool(r->instance_ctx,p,gen);
 if(p->key&&(!strncmp(p->key,"Player\\",7)||!strncmp(p->key,"Player/",7))&&r->hero_ctx)
  return r->owns_hero_source_pool&&r->owns_hero_source_pool(r->hero_ctx,p,gen);
 if(r->loose_particle_ctx&&r->owns_loose_particle_source_pool&&r->owns_loose_particle_source_pool(r->loose_particle_ctx,p,gen))return true;
 return r->owns_other_source_pool&&r->owns_other_source_pool(r->source_ctx,p,gen);
}
bool marvel_original_global_pool_runtime_prepare(MarvelOriginalGlobalPoolRuntime*r,MarvelAttackFXRuntime*a,MarvelParticleRuntimeOwner*b,uint64_t gen,void*u,bool(*current)(void*,uint64_t*),bool(*other)(void*,const ScenePool*,uint64_t)){
 if(!r||r->prepared||!a||!b||!gen||a->source_generation!=gen||b->source_generation!=gen||!current)return false;
 r->ordinary=a;r->particle=b;r->source_ctx=u;r->read_current_game_thread=current;r->owns_other_source_pool=other;
 r->ops=(MarvelOriginalGlobalPoolOps){r,thread,class_pool};r->prepared=true;
 if(!marvel_original_global_pool_init(&r->dictionary,gen,&r->ops)){memset(r,0,sizeof *r);return false;}
 return true;
}
bool marvel_original_global_pool_runtime_attach_newspapers(MarvelOriginalGlobalPoolRuntime*r,MarvelNewspaperParticleOwner*n){
 if(!r||!r->prepared||!n||r->newspapers||!n->prepared||n->generation!=r->dictionary.source_generation||n->registered)return false;
 r->newspapers=n;return true;
}
bool marvel_original_global_pool_runtime_attach_instances(MarvelOriginalGlobalPoolRuntime*r,void*u,bool(*owns)(void*,const ScenePool*,uint64_t)){
 if(!r||!r->prepared||r->instance_ctx||!u||!owns)return false;
 r->instance_ctx=u;r->owns_instance_source_pool=owns;return true;
}
bool marvel_original_global_pool_runtime_attach_heroes(MarvelOriginalGlobalPoolRuntime*r,void*u,bool(*owns)(void*,const ScenePool*,uint64_t)){
 if(!r||!r->prepared||r->hero_ctx||!u||!owns)return false;
 r->hero_ctx=u;r->owns_hero_source_pool=owns;return true;
}
bool marvel_original_global_pool_runtime_attach_loose_particles(MarvelOriginalGlobalPoolRuntime*r,void*u,
 bool(*owns)(void*,const ScenePool*,uint64_t),bool(*guid)(void*,MarvelCookedGuid,bool*)){
 if(!r||!r->prepared||r->loose_particle_ctx||!u||!owns||!guid)return false;
 r->loose_particle_ctx=u;r->owns_loose_particle_source_pool=owns;r->read_loose_particle_guid=guid;return true;
}
bool marvel_original_global_pool_runtime_register_mode(void*u,ScenePool*p,uint64_t gen,bool persistent){MarvelOriginalGlobalPoolRuntime*r=u;return r&&marvel_original_global_pool_register_mode(&r->dictionary,p,gen,persistent);}
bool marvel_original_global_pool_runtime_begin(void*u){MarvelOriginalGlobalPoolRuntime*r=u;return r&&marvel_original_global_pool_begin(&r->dictionary);}
bool marvel_original_global_pool_runtime_end(void*u){MarvelOriginalGlobalPoolRuntime*r=u;return r&&marvel_original_global_pool_end(&r->dictionary);}
bool marvel_original_global_pool_runtime_register(void*u,ScenePool*p,uint64_t gen){MarvelOriginalGlobalPoolRuntime*r=u;return r&&marvel_original_global_pool_register(&r->dictionary,p,gen);}
bool marvel_original_global_pool_runtime_owns(void*u,const ScenePool*p,uint64_t gen){MarvelOriginalGlobalPoolRuntime*r=u;return r&&marvel_original_global_pool_owns(&r->dictionary,p,gen);}
bool marvel_original_global_pool_runtime_adopt_current(MarvelOriginalGlobalPoolRuntime*r){
 if(!r||!r->prepared||!marvel_original_global_pool_runtime_begin(r))return false;
 bool ok=true;MarvelAttackFXRuntime*a=r->ordinary;MarvelParticleRuntimeOwner*b=r->particle;
 for(size_t i=0;i<a->registered_count&&ok;i++){
  const MarvelStage01AttackFXPool*p=a->registered[i];ok=p&&marvel_original_global_pool_runtime_register(r,(ScenePool*)&p->native_pool,p->pool_generation);
 }
 if(ok&&b->pool_generation)ok=marvel_original_global_pool_runtime_register(r,&b->registered_pool,b->pool_generation);
 bool ended=marvel_original_global_pool_runtime_end(r);return ok&&ended;
}
