#include "marvel_newspaper_particle_owner.h"
#include <stdio.h>
#include <string.h>
#define K(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static void news_progress(MarvelNewspaperParticleOwner*o,uint32_t step){if(o&&o->guest_progress)*o->guest_progress=step;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool source_project(void*u,const MarvelParticleNativeProject*p){
 MarvelNewspaperParticleOwner*o=u;
 return o&&o->prepared&&p==&o->project&&p->exact_decoded&&o->source_ops->owns_asset(o->source_ops->ctx,K("Particles\\Newspapers"),p->source,o->generation);
}
static const MarvelRetainedAnimAsset *anim(MarvelNewspaperParticleOwner*o,MarvelCookedBytes key){
 if(!eq(key,K("Animations\\Particles\\Stage1Newspaper\\Stage1Newspaper")))return NULL;
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(o->animations,key);
 return a&&a->source_generation==o->generation&&o->source_ops->owns_asset(o->source_ops->ctx,key,a->source_data,a->source_generation)?a:NULL;
}
static bool read_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes key,MarvelParticleNativeResource*out){
 MarvelNewspaperParticleOwner*o=u;
 if(!out||!source_project(o,p)||i>=(size_t)p->project.particlePatternCount||!eq(key,p->pattern_source[i].animation_path))return false;
 const MarvelRetainedAnimAsset*a=anim(o,key);if(!a)return false;
 *out=(MarvelParticleNativeResource){&a->base,a->native_key,&a->backing,a->backing.blob_bytes,a->resource,a->lease,a->parse_generation};return true;
}
static bool owns_anim(void*u,const MarvelParticleNativeProject*p,size_t i,MarvelCookedBytes key,const MarvelParticleNativeResource*r){
 MarvelParticleNativeResource actual;
 return r&&read_anim(u,p,i,key,&actual)&&r->view==actual.view&&r->native_key==actual.native_key&&
    r->backing==actual.backing&&r->blob_bytes==actual.blob_bytes&&r->resource==actual.resource&&r->lease==actual.lease&&r->generation==actual.generation;
}
static bool actor_source(void*u,const MarvelParticleFXSource*s){
 MarvelNewspaperParticleOwner*o=u;
 return o&&o->prepared&&s==&o->actor&&s->source_generation==o->generation&&
    o->source_ops->owns_asset(o->source_ops->ctx,K("FX\\Newspapers"),s->complete_source,o->generation);
}
static bool project_view(void*u,const MarvelParticleFXSource*s,size_t i,MarvelCookedBytes key,MarvelParticleProjectView*out){
 MarvelNewspaperParticleOwner*o=u;
 if(!out||!actor_source(o,s)||i>=s->count||!eq(key,s->defs[i].project_key)||!eq(key,K("Particles\\Newspapers"))||
    !source_project(o,&o->project))return false;
 *out=(MarvelParticleProjectView){s->defs[i].project_key,&o->project,o->project_resource,o->project_lease,o->generation};return true;
}
static bool owns_view(void*u,const MarvelParticleFXSource*s,size_t i,const MarvelParticleProjectView*v){
 MarvelNewspaperParticleOwner*o=u;MarvelParticleProjectView a;
 return v&&project_view(o,s,i,v->actual_key,&a)&&v->project==a.project&&v->resource==a.resource&&v->lease==a.lease&&v->generation==a.generation&&
    (!o->project.resources_bound||marvel_particle_native_project_still_live(&o->project,&o->project_ops));
}
static bool project_init(void*u,const MarvelParticleProjectView*v){
 MarvelNewspaperParticleOwner*o=u;
 if(!owns_view(o,&o->actor,0,v))return false;
 return o->project.resources_bound?marvel_particle_native_project_revisit(&o->project,&o->project_ops):marvel_particle_native_project_bind(&o->project,&o->project_ops);
}
bool marvel_newspaper_particle_prepare(MarvelNewspaperParticleOwner*o,MarvelRetainedAnimOwner*a,const MarvelNewspaperParticleSourceOps*s,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t generation,uint64_t*serial){
 if(!o||o->prepared||!a||!a->accepted_manifest||!s||!s->owns_asset||!s->prepare_member_identity||!s->record_disposed_transition||!s->register_pool||!s->owns_pool||!s->read_disposed_time||
    !generation||!serial||*serial>UINT64_MAX-3||
    !s->owns_asset(s->ctx,K("FX\\Newspapers"),actor,generation)||!s->owns_asset(s->ctx,K("Particles\\Newspapers"),project,generation))return false;
 if(!marvel_particle_fx_loose_read(actor,generation,generation,&o->actor)||o->actor.count!=1||
    !eq(o->actor.defs[0].project_key,K("Particles\\Newspapers"))||o->actor.defs[0].delay!=0||o->actor.defs[0].time_limit!=0||
    !marvel_particle_native_project_read(project,&o->project)||!o->project.omitted_behavior_neutral)goto fail;
 o->animations=a;o->source_ops=s;o->generation=generation;o->serial=serial;
 o->project_resource=++*serial;o->project_lease=++*serial;
 o->project_ops=(MarvelParticleNativeProjectOps){o,source_project,read_anim,owns_anim};
 o->actor_ops=(MarvelParticleFXOwnerOps){o,actor_source,project_view,owns_view,project_init};
 o->prepared=true;return true;
fail:marvel_particle_native_project_free(&o->project);memset(o,0,sizeof *o);return false;
}
bool marvel_newspaper_particle_owns_member(const MarvelNewspaperParticleOwner*o,const MarvelParticleFXNative*p){
 if(!o||!o->prepared||o->failed||!p||!marvel_particle_fx_native_is_live(p))return false;
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(p==o->pool+i)return o->members[i]==&p->native.obj&&p->native.obj.pooled;
 return false;
}
bool marvel_newspaper_particle_owns_pool(const MarvelNewspaperParticleOwner*o){
 if(!o||!o->registered||!o->pool_generation||o->native_pool.count!=MARVEL_NEWSPAPER_POOL_SIZE||
    o->native_pool.objects!=o->members||!o->source_ops->owns_pool(o->source_ops->ctx,&o->native_pool,o->pool_generation))return false;
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(!marvel_newspaper_particle_owns_member(o,o->pool+i)||
    (o->pool[i].native.obj.disposed&&!o->pool[i].instances_released))return false;
 return true;
}
bool marvel_newspaper_particle_add_pool(MarvelNewspaperParticleOwner*o,MarvelCookedBytes key,int32_t size,bool persistent){
 news_progress(o,100);
 if(!o||!o->prepared||o->failed||!eq(key,K("FX\\Newspapers"))||size!=MARVEL_NEWSPAPER_POOL_SIZE||!persistent)return false;
 news_progress(o,101);
 if(o->registered){bool ok=marvel_newspaper_particle_owns_pool(o);if(ok)news_progress(o,102);return ok;}
 if(*o->serial==UINT64_MAX)return false;
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
  uint32_t step=200u+(uint32_t)i*16u;news_progress(o,step);
  char name[32];int n=snprintf(name,sizeof name,"POOLED_Newspapers_%03u",(unsigned)i);
  if(n<0||(size_t)n>=sizeof name||!marvel_particle_fx_native_prepare_shell(o->pool+i,&o->actor,&o->actor_ops,true,name))goto fail;
  news_progress(o,step+1);
  if(!o->source_ops->prepare_member_identity(o->source_ops->ctx,o->pool+i,i))goto fail;
  news_progress(o,step+2);
  if(!marvel_particle_fx_native_init(o->pool+i,&o->actor,&o->actor_ops,true,name,NULL))goto fail;
  news_progress(o,step+3);
  ParticleFX*p=&o->pool[i].native;
  p->obj.disposed=true;
  if(!o->source_ops->record_disposed_transition(o->source_ops->ctx,&p->obj)||
     !marvel_particle_fx_native_dispose_instances(o->pool+i))goto fail;
  news_progress(o,step+4);
  p->obj.active=false;
  if(p->systemCount||!o->pool[i].instances_released||o->pool[i].instance_incarnation!=1||o->pool[i].uninit_visits!=1)goto fail;
  o->members[i]=&p->obj;news_progress(o,step+5);
 }
 o->native_pool=(ScenePool){.key="FX\\Newspapers",.objects=o->members,.count=MARVEL_NEWSPAPER_POOL_SIZE,.sceneObject=-1,.ownsObjects=false};
 o->pool_generation=++*o->serial;news_progress(o,300);
 if(!o->source_ops->register_pool(o->source_ops->ctx,&o->native_pool,o->pool_generation))goto fail;
 o->registered=true;news_progress(o,301);
 bool ok=marvel_newspaper_particle_owns_pool(o);if(ok)news_progress(o,302);return ok;
fail:o->failed=true;return false;
}
MarvelParticleFXNative*marvel_newspaper_particle_pick_disposed(MarvelNewspaperParticleOwner*o){
 news_progress(o,400);if(!marvel_newspaper_particle_owns_pool(o))return NULL;
 news_progress(o,401);MarvelParticleFXNative*old=NULL;uint64_t time=0;
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){
  MarvelParticleFXNative*p=o->pool+i;if(!p->native.obj.disposed)continue;
  news_progress(o,410u+(uint32_t)i);uint64_t t;if(p->native.obj.active||!o->source_ops->read_disposed_time(o->source_ops->ctx,&p->native.obj,&t))return NULL;
  if(!old||t<time){old=p;time=t;}
 }
 if(old)news_progress(o,420u+(uint32_t)(old-o->pool));
 return old; /* exhausted dynamic growth is separate; never steal active body */
}
bool marvel_newspaper_particle_reset_admitted(MarvelNewspaperParticleOwner*o,MarvelParticleFXNative*p,Scene*s,Vec3 pos){
 news_progress(o,500);if(!s||!marvel_newspaper_particle_owns_pool(o)||!marvel_newspaper_particle_owns_member(o,p))return false;
 news_progress(o,501);SceneObject*n=&p->native.obj;
 if(n->disposed||!n->startActive||n->index<0||n->index>=s->objectCount||s->objects[n->index]!=n||
    n->initialPos.x!=pos.x||n->initialPos.y!=pos.y||n->initialPos.z!=pos.z||!n->vt||!n->vt->reset)return false;
 news_progress(o,502);particleFXSetScene(&p->native,s);
 if(!marvel_particle_fx_native_reset_admitted(p,s))return false;news_progress(o,503);
 bool ok=n->active&&!n->disposed&&n->pos.x==pos.x&&n->pos.y==pos.y&&n->pos.z==pos.z&&
    !p->instances_released&&p->native.systemCount==1&&p->native.systems[0].scene==s&&p->native.systems[0].marvelStartPending&&
    !p->native.systems[0].emitterCount&&!p->native.systems[0].particleCount;
 if(ok)news_progress(o,504);
 return ok;
}
bool marvel_newspaper_particle_frame_read(const MarvelNewspaperParticleOwner*o,const MarvelParticleFXNative*p,const Scene*s,MarvelNewspaperParticleFrameObservation*out){
 if(!s||!out||!marvel_newspaper_particle_owns_pool(o)||!marvel_newspaper_particle_owns_member(o,p)||p->native.systemCount!=1)return false;
 const SceneObject*b=&p->native.obj;const ParticleSystem*sys=p->native.systems;
 if(b->disposed||b->index<0||b->index>=s->objectCount||s->objects[b->index]!=b||sys->scene!=s||!sys->marvelOriginalLifecycle)return false;
 *out=(MarvelNewspaperParticleFrameObservation){.time_alive=p->native.timeAlive[0],.initial_x=sys->initialPosition.x,.initial_y=sys->initialPosition.y,.initial_z=sys->initialPosition.z,
   .system_x=sys->position.x,.system_y=sys->position.y,.system_z=sys->position.z,.emitters=sys->emitterCount,.particles=sys->particleCount,.pending_start=sys->marvelStartPending,.source_fault=sys->marvelSourceFault,.finished=sys->finished,.active=b->active,.flipped=sys->flipped};
 return true;
}
bool marvel_newspaper_particle_release_detached(MarvelNewspaperParticleOwner*o){
 if(!o||!o->prepared||o->registered)return false; /* real owner deregisters first */
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(o->pool[i].native.obj.initialized&&
   (o->pool[i].native.obj.active||!o->pool[i].native.obj.disposed))return false;
 for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(o->pool[i].native.obj.initialized)particleFXFree(&o->pool[i].native);
 marvel_particle_native_project_free(&o->project);memset(o,0,sizeof *o);return true;
}
