#include "marvel_particle_runtime_owner.h"
#include <stdio.h>
#include <string.h>

static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool keyeq(MarvelCookedBytes a,const char*s){return a.data&&a.size==strlen(s)&&!memcmp(a.data,s,a.size);}
static MarvelParticleRuntimeProject *row(MarvelParticleRuntimeOwner*o,MarvelCookedBytes key){
 const char*keys[]={"Particles\\CarDebris","Particles\\SpawnBrickDebrisHorizontal","Particles\\SpawnBin"};
 if(!o||!o->prepared)return NULL;
 for(size_t i=0;i<3;i++)if(keyeq(key,keys[i]))return o->projects+i;
 return NULL;
}
static MarvelParticleRuntimeProject*row_native(MarvelParticleRuntimeOwner*o,const MarvelParticleNativeProject*p){
 if(!o||!o->prepared||!p)return NULL;
 for(size_t i=0;i<3;i++)if(p==&o->projects[i].native)return o->projects+i;
 return NULL;
}
static bool owns_native_project(void*u,const MarvelParticleNativeProject*p){
 MarvelParticleRuntimeProject*r=row_native(u,p);
 return r&&r->native.exact_decoded&&r->resource&&r->lease&&r->generation;
}
static bool load_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes key,MarvelParticleNativeResource*out){
 MarvelParticleRuntimeOwner*o=u;
 return owns_native_project(u,p)&&i<(size_t)p->project.particlePatternCount&&
  eq(key,p->pattern_source[i].animation_path)&&marvel_particle_assets_read(&o->assets,key,out);
}
static bool owns_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes key,const MarvelParticleNativeResource*r){
 MarvelParticleRuntimeOwner*o=u;
 return owns_native_project(u,p)&&i<(size_t)p->project.particlePatternCount&&
  eq(key,p->pattern_source[i].animation_path)&&marvel_particle_assets_owns(&o->assets,key,r);
}
static bool actor_source(void*u,const MarvelParticleFXSource*s){
 MarvelParticleRuntimeOwner*o=u;
 if(!o||!o->prepared||!s)return false;
 if(s==&o->spawn_bin)return o->has_spawn_bin&&s->source_generation==o->source_generation&&s->complete_source.size!=0;
 return o->scene_source_owner&&o->owns_scene_source&&o->owns_scene_source(o->scene_source_owner,s);
}
static bool project_view(void*u,const MarvelParticleFXSource*s,size_t i,MarvelCookedBytes key,MarvelParticleProjectView*out){
 MarvelParticleRuntimeOwner*o=u;MarvelParticleRuntimeProject*p=row(o,key);
 if(!out||!actor_source(u,s)||i>=s->count||!eq(key,s->defs[i].project_key)||!p||!p->native.exact_decoded||!p->generation)return false;
 *out=(MarvelParticleProjectView){p->key,&p->native,p->resource,p->lease,p->generation};return true;
}
static bool owns_view(void*u,const MarvelParticleFXSource*s,size_t i,const MarvelParticleProjectView*v){
 MarvelParticleProjectView actual;
 return v&&project_view(u,s,i,v->actual_key,&actual)&&actual.project==v->project&&actual.resource==v->resource&&
   actual.lease==v->lease&&actual.generation==v->generation&&
   (!actual.project->resources_bound||marvel_particle_native_project_still_live(actual.project,&((MarvelParticleRuntimeOwner*)u)->project_ops));
}
static bool project_init(void*u,const MarvelParticleProjectView*v){
 MarvelParticleRuntimeOwner*o=u;
 if(!v||!v->project||!owns_native_project(o,v->project))return false;
 MarvelParticleRuntimeProject*p=row_native(o,v->project);
 if(!eq(p->key,v->actual_key)||p->resource!=v->resource||p->lease!=v->lease||p->generation!=v->generation)return false;
 return p->native.resources_bound?marvel_particle_native_project_revisit(&p->native,&o->project_ops):
   marvel_particle_native_project_bind(&p->native,&o->project_ops);
}
bool marvel_particle_runtime_prepare(MarvelParticleRuntimeOwner*o,MarvelCookedBytes receipt,uint64_t generation,
 const void*scene_source,bool(*owns_scene)(const void*,const MarvelParticleFXSource*)){
 if(!o||o->prepared||!generation||!marvel_particle_assets_read_receipt(&o->assets,receipt))return false;
 o->source_generation=generation;o->scene_source_owner=scene_source;o->owns_scene_source=owns_scene;
 o->project_ops=(MarvelParticleNativeProjectOps){.ctx=o,.owns_source=owns_native_project,.load_original_animator=load_anim,.owns_animator=owns_anim};
 o->actor_ops=(MarvelParticleFXOwnerOps){.ctx=o,.owns_source=actor_source,.load_original_project=project_view,
    .owns_original_project=owns_view,.init_original_project_data=project_init};
 o->prepared=true;return true;
}
bool marvel_particle_runtime_load_animator(MarvelParticleRuntimeOwner*o,MarvelCookedBytes key,MarvelCookedBytes decoded){
 return o&&o->prepared&&marvel_particle_assets_load(&o->assets,key,decoded);
}
bool marvel_particle_runtime_load_project(MarvelParticleRuntimeOwner*o,MarvelCookedBytes key,MarvelCookedBytes decoded){
 MarvelParticleRuntimeProject*p=row(o,key);
 if(!p||p->native.exact_decoded||o->next_id>UINT64_MAX-3||!marvel_particle_native_project_read(decoded,&p->native))return false;
 p->key=key;p->resource=++o->next_id;p->lease=++o->next_id;p->generation=++o->next_id;return true;
}
bool marvel_particle_runtime_load_spawnbin(MarvelParticleRuntimeOwner*o,MarvelCookedBytes actual_actor){
 if(!o||!o->prepared||o->has_spawn_bin||o->next_id==UINT64_MAX)return false;
 if(!marvel_particle_fx_loose_read(actual_actor,o->source_generation,++o->next_id,&o->spawn_bin)||
   o->spawn_bin.count!=1||!keyeq(o->spawn_bin.defs[0].project_key,"Particles\\SpawnBin"))return false;
 o->has_spawn_bin=true;return true;
}
bool marvel_particle_runtime_prepare_direct_shell(MarvelParticleRuntimeOwner*o,const MarvelParticleFXSource*s,const char*name,MarvelParticleFXNative*out){
 return o&&s&&s!=&o->spawn_bin&&actor_source(o,s)&&marvel_particle_fx_native_prepare_shell(out,s,&o->actor_ops,false,name);
}
bool marvel_particle_runtime_init_direct(MarvelParticleRuntimeOwner*o,const MarvelParticleFXSource*s,
 const char*name,Scene*scene,MarvelParticleFXNative*out){
 if(!o||!s||s==&o->spawn_bin||!scene||!actor_source(o,s)||!marvel_particle_fx_native_init(out,s,&o->actor_ops,false,name,scene))return false;
 ++o->direct_count;return true;
}
bool marvel_particle_runtime_owns_spawnbin(MarvelParticleRuntimeOwner*o,MarvelCookedBytes k,int32_t n,bool persistent){
 if(!o||!o->pool_generation||!keyeq(k,"FX\\SpawnBin")||n!=5||!persistent||
    o->registered_pool.count!=5||o->registered_pool.objects!=o->members)return false;
 for(size_t i=0;i<5;i++){
   const MarvelParticleFXNative*b=o->pool+i;const MarvelParticleProjectView*v=b->projects;
   if(&b->native.obj!=o->members[i]||!b->native.obj.pooled||!marvel_particle_fx_native_is_live(b)||
      (b->native.obj.disposed&&!b->instances_released)||
      !marvel_particle_native_project_still_live(v->project,&o->project_ops))return false;
 }
 return true;
}
bool marvel_particle_runtime_add_spawnbin(MarvelParticleRuntimeOwner*o,MarvelCookedBytes key,int32_t size,bool persistent){
 if(!o||!o->prepared||!o->has_spawn_bin||!keyeq(key,"FX\\SpawnBin")||size!=5||!persistent)return false;
 if(o->pool_generation){if(!marvel_particle_runtime_owns_spawnbin(o,key,size,persistent))return false;++o->add_visits;return true;}
 if(o->next_id==UINT64_MAX)return false;
 for(size_t i=0;i<5;i++){
  char name[32];int n=snprintf(name,sizeof name,"POOLED_SpawnBin_%03u",(unsigned)i);
  if(n<0||(size_t)n>=sizeof name||!marvel_particle_fx_native_init(o->pool+i,&o->spawn_bin,&o->actor_ops,true,name,NULL))goto failed_new;
  ParticleFX*p=&o->pool[i].native;
  p->obj.disposed=true;
  if(!marvel_particle_fx_native_dispose_instances(o->pool+i))goto failed_new;
  p->obj.active=false;
  if(p->systemCount||!o->pool[i].instances_released||o->pool[i].instance_incarnation!=1||o->pool[i].uninit_visits!=1)goto failed_new;
  o->members[i]=&p->obj;
 }
 o->registered_pool=(ScenePool){.key="FX\\SpawnBin",.objects=o->members,.count=5,.sceneObject=-1,.ownsObjects=false};
 o->pool_generation=++o->next_id;++o->add_visits;
 return marvel_particle_runtime_owns_spawnbin(o,key,size,persistent);
failed_new:
 /* This new detached transaction was never registered; release any
  * native system storage, no user-visible source effect escaped. */
 for(size_t i=0;i<5;i++)particleFXFree(&o->pool[i].native);
 memset(o->pool,0,sizeof o->pool);memset(o->members,0,sizeof o->members);
 return false;
}
bool marvel_particle_runtime_release_direct_detached(MarvelParticleRuntimeOwner*o,MarvelParticleFXNative*p){
 if(!o||!p||!o->direct_count||p->ops!=&o->actor_ops||!p->initialized||p->native.obj.pooled||
  p->native.obj.active)return false;
 /* Actual direct Scene owner must already have detached this object. */
 if(p->native.obj.index>=0&&p->native.systemCount&&p->native.systems[0].scene){
   Scene*s=p->native.systems[0].scene;int i=p->native.obj.index;
   if(i<s->objectCount&&s->objects[i]==&p->native.obj)return false;
 }
 particleFXFree(&p->native);memset(p,0,sizeof *p);--o->direct_count;return true;
}
bool marvel_particle_runtime_release_detached(MarvelParticleRuntimeOwner*o){
 if(!o||!o->prepared||o->direct_count)return false;
 for(size_t i=0;i<5;i++)if(o->pool[i].native.obj.initialized&&
    (o->pool[i].native.obj.active||!o->pool[i].native.obj.disposed))return false;
 for(size_t i=0;i<5;i++)if(o->pool[i].native.obj.initialized)particleFXFree(&o->pool[i].native);
 for(size_t i=0;i<3;i++)marvel_particle_native_project_free(&o->projects[i].native);
 marvel_particle_assets_release(&o->assets);memset(o,0,sizeof *o);return true;
}
