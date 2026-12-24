#include "marvel_loose_particle_pool_owner.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static void progress(MarvelLooseParticlePoolOwner*o,uint32_t n){if(o&&o->guest_progress)*o->guest_progress=n;}
static bool norm(MarvelCookedBytes a,const char*b){
 if(!a.data||!b||a.size!=strlen(b))return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(uint8_t)b[i])return false;return true;
}
static bool safe_actor_key(MarvelCookedBytes k,char out[128]){
 if(!k.data||k.size<=3||k.size>=128||memcmp(k.data,"FX\\",3))return false;
 for(size_t i=3;i<k.size;i++){
  unsigned c=k.data[i];if(c<33||c>=127||c=='/'||c=='\\'||c=='.'||c==':')return false;
 }
 memcpy(out,k.data,k.size);out[k.size]=0;return true;
}
static bool project_source(void*u,const MarvelParticleNativeProject*p){
 MarvelLooseParticlePoolOwner*o=u;
 return o&&o->prepared&&!o->failed&&p==&o->project&&p->exact_decoded&&o->source_ops->owns_asset(o->source_ops->ctx,o->project_key,p->source,o->generation);
}
static const MarvelParticleAssetRow*mpab_row(const MarvelLooseParticlePoolOwner*o,MarvelCookedBytes k){
 if(!o||!o->shared_particles||!o->shared_particles->prepared||!o->shared_particles->source_generation||!o->shared_particles->assets.receipt_read)return NULL;
 const MarvelParticleAssetRow*found=NULL;
 for(size_t i=0;i<3;i++){
  const MarvelParticleAssetRow*r=o->shared_particles->assets.rows+i;
  if(r->live&&norm(k,r->source_key)){if(found)return NULL;found=r;}
 }
 return found;
}
static const MarvelRetainedAnimAsset*retained_row(MarvelLooseParticlePoolOwner*o,MarvelCookedBytes k){
 if(!o||!o->extra_animations)return NULL;
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->extra_animations,k);
 return a&&a->source_generation?a:NULL;
}
static bool resource(MarvelLooseParticlePoolOwner*o,MarvelCookedBytes k,MarvelParticleNativeResource*out){
 if(!o||!out)return false;
 const MarvelParticleAssetRow*mpab=mpab_row(o,k);const MarvelRetainedAnimAsset*extra=retained_row(o,k);
 if(mpab&&extra)return false; /* one canonical physical master, not two */
 if(mpab)return o->source_ops->owns_asset(o->source_ops->ctx,k,mpab->actual_source,o->shared_particles->source_generation)&&
    marvel_particle_assets_read(&o->shared_particles->assets,k,out);
 if(!extra||!o->source_ops->owns_asset(o->source_ops->ctx,k,extra->source_data,extra->source_generation))return false;
 *out=(MarvelParticleNativeResource){&extra->base,extra->native_key,&extra->backing,extra->backing.blob_bytes,
    extra->resource,extra->lease,extra->parse_generation};return true;
}
static bool read_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes k,MarvelParticleNativeResource*out){
 MarvelLooseParticlePoolOwner*o=u;
 return out&&project_source(o,p)&&i<(size_t)p->project.particlePatternCount&&eq(k,p->pattern_source[i].animation_path)&&resource(o,k,out);
}
static bool owns_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes k,const MarvelParticleNativeResource*r){
 MarvelParticleNativeResource actual;
 return r&&read_anim(u,p,i,k,&actual)&&r->view==actual.view&&r->native_key==actual.native_key&&r->backing==actual.backing&&
    r->blob_bytes==actual.blob_bytes&&r->resource==actual.resource&&r->lease==actual.lease&&r->generation==actual.generation;
}
static bool actor_source(void*u,const MarvelParticleFXSource*s){
 MarvelLooseParticlePoolOwner*o=u;
 return o&&o->prepared&&!o->failed&&s==&o->actor&&s->source_generation==o->generation&&s->source_owner==o->source_owner&&
    o->source_ops->owns_asset(o->source_ops->ctx,key(o->actor_key),s->complete_source,o->generation);
}
static bool project_view(void*u,const MarvelParticleFXSource*s,size_t i,MarvelCookedBytes k,MarvelParticleProjectView*out){
 MarvelLooseParticlePoolOwner*o=u;
 if(!out||!actor_source(o,s)||i!=0||s->count!=1||!eq(k,s->defs[0].project_key)||!eq(k,o->project_key)||!project_source(o,&o->project))return false;
 *out=(MarvelParticleProjectView){o->project_key,&o->project,o->project_resource,o->project_lease,o->generation};return true;
}
static bool owns_project(void*u,const MarvelParticleFXSource*s,size_t i,const MarvelParticleProjectView*v){
 MarvelLooseParticlePoolOwner*o=u;MarvelParticleProjectView a;
 return v&&project_view(o,s,i,v->actual_key,&a)&&v->project==a.project&&v->resource==a.resource&&v->lease==a.lease&&v->generation==a.generation&&
   (!o->project.resources_bound||marvel_particle_native_project_still_live(&o->project,&o->project_ops));
}
static bool init_project(void*u,const MarvelParticleProjectView*v){
 MarvelLooseParticlePoolOwner*o=u;
 if(!o||!owns_project(o,&o->actor,0,v))return false;
 return o->project.resources_bound?marvel_particle_native_project_revisit(&o->project,&o->project_ops):
   marvel_particle_native_project_bind(&o->project,&o->project_ops);
}
static bool exact_source_count(MarvelCookedBytes k,size_t n){
 if(n==MARVEL_LOOSE_PARTICLE_POOL_SIZE)return true;
 if(n==MARVEL_ROCKET_PARTICLE_POOL_SIZE)return eq(k,key("FX\\RocketRacoonRocketAttached"))||eq(k,key("FX\\RocketRacoonRocketDetached"));
 if(n==MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE)return eq(k,key("FX\\ParticleHitLight"))||eq(k,key("FX\\ParticleHitBlocked"))||eq(k,key("FX\\ParticleHitElectric"))||eq(k,key("FX\\ParticleHitFire"));
 return false;
}
bool marvel_loose_particle_pool_prepare_sized(MarvelLooseParticlePoolOwner*o,MarvelParticleRuntimeOwner*shared,
 MarvelRetainedAnimOwner*extra,const MarvelLooseParticlePoolSourceOps*s,MarvelCookedBytes actor_key,MarvelCookedBytes actor,
 MarvelCookedBytes project_key,MarvelCookedBytes project,uint64_t generation,uint64_t*serial,size_t exact_count){
 if(!exact_source_count(actor_key,exact_count)||!o||o->prepared||o->failed||(!shared&&!extra)||!s||!s->owns_asset||!s->prepare_member_identity||!s->record_disposed_transition||
    !s->register_pool||!s->owns_pool||!s->read_disposed_time||!s->owns_admitted||!generation||!serial||*serial>UINT64_MAX-4||
    (shared&&(!shared->prepared||!shared->source_generation))||(extra&&!extra->accepted_manifest)||
    !s->owns_asset(s->ctx,actor_key,actor,generation)||!s->owns_asset(s->ctx,project_key,project,generation)||
    !safe_actor_key(actor_key,o->actor_key))return false;
 uint64_t source_owner=++*serial;
 if(!marvel_particle_fx_loose_read(actor,generation,source_owner,&o->actor)||o->actor.count!=1||
    !eq(project_key,o->actor.defs[0].project_key)||o->actor.defs[0].delay!=0.f||o->actor.defs[0].time_limit!=0.f||
    !marvel_particle_native_project_read(project,&o->project)||!o->project.omitted_behavior_neutral)goto fail;
 o->shared_particles=shared;o->extra_animations=extra;o->source_ops=s;o->generation=generation;o->source_owner=source_owner;o->serial=serial;
 o->project_key=o->actor.defs[0].project_key;o->project_resource=++*serial;o->project_lease=++*serial;
 o->project_ops=(MarvelParticleNativeProjectOps){o,project_source,read_anim,owns_anim};
 o->actor_ops=(MarvelParticleFXOwnerOps){o,actor_source,project_view,owns_project,init_project};
 o->configured_count=exact_count;o->prepared=true;return true;
fail:marvel_particle_native_project_free(&o->project);memset(o,0,sizeof *o);return false;
}
bool marvel_loose_particle_pool_prepare(MarvelLooseParticlePoolOwner*o,MarvelParticleRuntimeOwner*shared,
 MarvelRetainedAnimOwner*extra,const MarvelLooseParticlePoolSourceOps*s,MarvelCookedBytes actor_key,MarvelCookedBytes actor,
 MarvelCookedBytes project_key,MarvelCookedBytes project,uint64_t generation,uint64_t*serial){
 return marvel_loose_particle_pool_prepare_sized(o,shared,extra,s,actor_key,actor,project_key,project,generation,serial,MARVEL_LOOSE_PARTICLE_POOL_SIZE);
}
bool marvel_loose_particle_pool_owns_member(const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*p){
 if(!o||!o->prepared||o->failed||!o->pool||!o->members||!p||p->source!=&o->actor||p->ops!=&o->actor_ops||!marvel_particle_fx_native_is_live(p))return false;
 for(size_t i=0;i<o->configured_count;i++)if(p==o->pool+i)return o->members[i]==&p->native.obj&&p->native.obj.pooled;
 return false;
}
bool marvel_loose_particle_pool_owns(const MarvelLooseParticlePoolOwner*o){
 if(!o||!o->prepared||o->failed||!o->registered||!o->pool||!o->members||!o->pool_generation||o->native_pool.key!=o->actor_key||
    o->native_pool.count!=(int)o->configured_count||o->native_pool.objects!=o->members||
    !o->source_ops->owns_pool(o->source_ops->ctx,o,&o->native_pool,o->pool_generation,true))return false;
 for(size_t i=0;i<o->configured_count;i++)if(!marvel_loose_particle_pool_owns_member(o,o->pool+i)||
    (o->pool[i].native.obj.disposed&&!o->pool[i].instances_released))return false;
 return true;
}
bool marvel_loose_particle_pool_source_ready(MarvelLooseParticlePoolOwner*o){
 if(!o||!o->prepared||o->failed||!actor_source(o,&o->actor)||!project_source(o,&o->project)||!o->project.omitted_behavior_neutral)return false;
 for(size_t i=0;i<(size_t)o->project.project.particlePatternCount;i++){
    MarvelCookedBytes k=o->project.pattern_source[i].animation_path;if(!k.size)continue;
    MarvelParticleNativeResource r={0};uint32_t bytes=0;
    if(!read_anim(o,&o->project,i,k,&r)||!owns_anim(o,&o->project,i,k,&r)||!r.resource||!r.lease||!r.generation||
       !marvel_native_anim_backing_live(r.view,r.blob_bytes,r.native_key,r.backing,&bytes)||!bytes)return false;
 }
 return true;
}
bool marvel_loose_particle_pool_add(MarvelLooseParticlePoolOwner*o,MarvelCookedBytes k,int32_t size,bool persistent){
 progress(o,100);
 if(!o||!o->prepared||o->failed||!eq(k,key(o->actor_key))||size!=(int32_t)o->configured_count||!persistent||o->actual_add_visits==SIZE_MAX)return false;
 progress(o,101);
 if(o->registered){if(!marvel_loose_particle_pool_owns(o))return false;++o->actual_add_visits;progress(o,102);return true;}
 if(*o->serial==UINT64_MAX||o->pool||o->members||!o->configured_count)return false;
 o->pool=calloc(o->configured_count,sizeof *o->pool);
 o->members=calloc(o->configured_count,sizeof *o->members);
 if(!o->pool||!o->members){free(o->pool);free(o->members);o->pool=NULL;o->members=NULL;return false;}
 for(size_t i=0;i<o->configured_count;i++){
  uint32_t step=200u+(uint32_t)i*16u;progress(o,step);char name[128];
  int n=snprintf(name,sizeof name,"POOLED_%s_%03u",o->actor_key+3,(unsigned)i);
  MarvelParticleFXNative*p=o->pool+i;
  if(n<0||(size_t)n>=sizeof name||!marvel_particle_fx_native_prepare_shell(p,&o->actor,&o->actor_ops,true,name))goto fail;
  progress(o,step+1);
  if(!o->source_ops->prepare_member_identity(o->source_ops->ctx,o,p,i))goto fail;
  progress(o,step+2);
  if(!marvel_particle_fx_native_init(p,&o->actor,&o->actor_ops,true,name,NULL))goto fail;
  progress(o,step+3);
  p->native.obj.disposed=true;
  if(!o->source_ops->record_disposed_transition(o->source_ops->ctx,o,&p->native.obj)||
     !marvel_particle_fx_native_dispose_instances(p))goto fail;
  p->native.obj.active=false;progress(o,step+4);
  if(p->native.systemCount||!p->instances_released||p->instance_incarnation!=1||p->uninit_visits!=1)goto fail;
  o->members[i]=&p->native.obj;progress(o,step+5);
 }
 o->native_pool=(ScenePool){.key=o->actor_key,.objects=o->members,.count=(int)o->configured_count,.sceneObject=-1,.ownsObjects=false};
 if(*o->serial==UINT64_MAX)goto fail;
 o->pool_generation=++*o->serial;progress(o,300);
 if(!o->source_ops->register_pool(o->source_ops->ctx,o,&o->native_pool,o->pool_generation,true))goto fail;
 o->registered=true;progress(o,301);
 if(!marvel_loose_particle_pool_owns(o))goto fail;
 ++o->actual_add_visits;progress(o,302);return true;
fail:o->failed=true;return false;
}
MarvelParticleFXNative*marvel_loose_particle_pool_pick_disposed(MarvelLooseParticlePoolOwner*o){
 progress(o,400);if(!marvel_loose_particle_pool_owns(o))return NULL;
 MarvelParticleFXNative*old=NULL;uint64_t time=0;
 for(size_t i=0;i<o->configured_count;i++){
  MarvelParticleFXNative*p=o->pool+i;if(!p->native.obj.disposed)continue;
  uint64_t t;if(p->native.obj.active||!o->source_ops->read_disposed_time(o->source_ops->ctx,o,&p->native.obj,&t))return NULL;
  if(!old||t<time){old=p;time=t;}
 }
 if(old)progress(o,420u+(uint32_t)(old-o->pool));
 return old; /* original growth branch is separate; never steal live body */
}
bool marvel_loose_particle_pool_reset_admitted(MarvelLooseParticlePoolOwner*o,MarvelParticleFXNative*p,Scene*s,Vec3 pos){
 progress(o,500);
 if(!s||!marvel_loose_particle_pool_owns(o)||!marvel_loose_particle_pool_owns_member(o,p)||
    !o->source_ops->owns_admitted(o->source_ops->ctx,o,p,s))return false;
 SceneObject*n=&p->native.obj;
 if(n->disposed||!n->startActive||n->index<0||n->index>=s->objectCount||s->objects[n->index]!=n||
    n->initialPos.x!=pos.x||n->initialPos.y!=pos.y||n->initialPos.z!=pos.z||!n->vt||!n->vt->reset)return false;
 progress(o,502);particleFXSetScene(&p->native,s);
 if(!marvel_particle_fx_native_reset_admitted(p,s))return false;progress(o,503);
 bool ok=n->active&&!n->disposed&&n->pos.x==pos.x&&n->pos.y==pos.y&&n->pos.z==pos.z&&
    !p->instances_released&&p->native.systemCount==1&&p->native.systems[0].scene==s&&p->native.systems[0].marvelStartPending&&
    !p->native.systems[0].emitterCount&&!p->native.systems[0].particleCount&&o->source_ops->owns_admitted(o->source_ops->ctx,o,p,s);
 if(ok)progress(o,504);return ok;
}
bool marvel_loose_particle_pool_frame_read(const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*p,const Scene*s,MarvelLooseParticleFrameObservation*out){
 if(!s||!out||!marvel_loose_particle_pool_owns(o)||!marvel_loose_particle_pool_owns_member(o,p)||p->native.systemCount!=1||
    !o->source_ops->owns_admitted(o->source_ops->ctx,o,p,s))return false;
 const SceneObject*b=&p->native.obj;const ParticleSystem*sys=p->native.systems;
 if(b->disposed||b->index<0||b->index>=s->objectCount||s->objects[b->index]!=b||sys->scene!=s||!sys->marvelOriginalLifecycle)return false;
 *out=(MarvelLooseParticleFrameObservation){.time_alive=p->native.timeAlive[0],.initial_x=sys->initialPosition.x,.initial_y=sys->initialPosition.y,.initial_z=sys->initialPosition.z,
   .system_x=sys->position.x,.system_y=sys->position.y,.system_z=sys->position.z,.emitters=sys->emitterCount,.particles=sys->particleCount,
   .pending_start=sys->marvelStartPending,.source_fault=sys->marvelSourceFault,.finished=sys->finished,.active=b->active,.flipped=sys->flipped};return true;
}
bool marvel_loose_particle_pool_retire(MarvelLooseParticlePoolOwner*o,void*ctx,bool(*owns_retired)(void*,const MarvelLooseParticlePoolOwner*)){
 if(!o||!o->prepared||!owns_retired||!owns_retired(ctx,o))return false;
 if((o->pool==NULL)!=(o->members==NULL))return false;
 for(size_t i=0;o->pool&&i<o->configured_count;i++){
  MarvelParticleFXNative*p=o->pool+i;
  if(p->native.obj.initialized&&(p->native.obj.active||!p->native.obj.disposed))return false;
  for(int j=0;j<p->native.systemCount;j++)if(p->native.systems[j].scene)return false;
 }
 for(size_t i=0;o->pool&&i<o->configured_count;i++)if(o->pool[i].native.systemCount)particleFXFree(&o->pool[i].native);
 free(o->pool);free(o->members);
 marvel_particle_native_project_free(&o->project);memset(o,0,sizeof *o);return true;
}
