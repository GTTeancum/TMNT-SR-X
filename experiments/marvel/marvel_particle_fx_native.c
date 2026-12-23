#include "marvel_particle_fx_native.h"
#include <string.h>

typedef struct Collect{MarvelParticleFXSource value;size_t expected;bool count,root_auto,root_time;uint8_t seen[PARTICLEFX_MAX_SYSTEMS];}Collect;
static bool collect(void*u,const MarvelCookedRoleField*f){
 Collect*c=u;
 if(!f->depth){
  if(!strcmp(f->name,"Definitions")&&f->kind==MARVEL_ROLE_LIST_COUNT){
    if(c->count||f->value.count>PARTICLEFX_MAX_SYSTEMS)return false;
    c->count=true;c->expected=f->value.count;return true;
  }
  if(!strcmp(f->name,"StartWithAutoScroll")&&f->kind==MARVEL_ROLE_BOOL&&!c->root_auto){
    c->root_auto=true;c->value.start_auto_scroll=f->value.flag;return true;}
  if(!strcmp(f->name,"TimeLimit")&&f->kind==MARVEL_ROLE_F32&&f->width==1&&!c->root_time){
    c->root_time=true;c->value.time_limit=f->value.floatv[0];return true;}
  return false;
 }
 if(f->depth!=1||!c->count||strcmp(f->list[0],"Definitions")||f->index[0]>=c->expected||
    strcmp(f->owner,"ParticleFXSystemDefinition"))return false;
 size_t i=f->index[0];MarvelParticleFXDefinition*d=&c->value.defs[i];
 if(!strcmp(f->name,"Delay")&&f->kind==MARVEL_ROLE_F32&&f->width==1&&!(c->seen[i]&1)){
    c->seen[i]|=1;d->delay=f->value.floatv[0];return true;}
 if(!strcmp(f->name,"Path")&&f->kind==MARVEL_ROLE_STRING&&f->width==1&&!(c->seen[i]&2)){
    c->seen[i]|=2;d->project_key=f->value.text[0];return true;}
 if(!strcmp(f->name,"TimeLimit")&&f->kind==MARVEL_ROLE_F32&&f->width==1&&!(c->seen[i]&4)){
    c->seen[i]|=4;d->time_limit=f->value.floatv[0];return true;}
 return false;
}
bool marvel_particle_fx_source_read(const MarvelCookedObjectPrefix*p,MarvelCookedReader tail,
 uint64_t generation,uint64_t owner,MarvelParticleFXSource*out){
 if(!p||!out||!generation||!owner||!marvel_cooked_string_equals(p->reader_name,"ParisSerializer.ParticleFXReadWriter"))return false;
 Collect c={.value={.prefix=*p,.tail=tail,.source_generation=generation,.source_owner=owner}};
 if(!marvel_cooked_stage01_role_read(&tail,MARVEL_COOKED_STAGE_PARTICLE_FX,collect,&c)||!c.count||!c.root_auto||!c.root_time)return false;
 for(size_t i=0;i<c.expected;i++)if(c.seen[i]!=7)return false;
 c.value.count=c.expected;*out=c.value;return true;
}
bool marvel_particle_fx_loose_read(MarvelCookedBytes bytes,uint64_t generation,uint64_t owner,MarvelParticleFXSource*out){
 MarvelCookedReader r={.bytes=bytes},tail;MarvelCookedObjectPrefix p;MarvelParticleFXSource s;
 if(!marvel_cooked_flat_object_open(&r,&p,&tail)||r.at!=bytes.size||!marvel_particle_fx_source_read(&p,tail,generation,owner,&s))return false;
 s.complete_source=bytes;*out=s;return true;
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
bool marvel_particle_fx_native_prepare_shell(MarvelParticleFXNative*n,const MarvelParticleFXSource*s,
 const MarvelParticleFXOwnerOps*ops,bool pooled,const char*name){
 if(!n||n->initialized||n->shell_prepared||!s||s->count!=1||!ops||!name||strlen(name)>=sizeof n->object.name||
    !ops->owns_source||!ops->owns_source(ops->ctx,s))return false;
 memset(n,0,sizeof *n);n->source=s;n->ops=ops;n->data.timeLimit=s->time_limit;
 n->data.startWithAutoScroll=s->start_auto_scroll;
 /* Constructor #15962 actual runtime fields: shouldFinish true, forceShader=-1. */
 n->data.shouldFinishWhenStopped=true;
 memcpy(n->object.name,name,strlen(name)+1);n->object.flags=pooled?LVL_OBJ_POOLED:0;
 n->object.startActive=s->prefix.starts_active;n->object.pos[0]=s->prefix.x;
 n->object.pos[1]=s->prefix.y;n->object.pos[2]=s->prefix.z;
 if(!particleFXInitOriginalShell(&n->native,&n->data,&n->object))return false;
 n->shell_prepared=true;return true;
}
bool marvel_particle_fx_native_init(MarvelParticleFXNative*n,const MarvelParticleFXSource*s,
 const MarvelParticleFXOwnerOps*ops,bool pooled,const char*name,Scene*scene){
 if(!n||n->initialized||!s||s->count!=1||!ops||!name||!ops->owns_source||
   !ops->load_original_project||!ops->owns_original_project||!ops->init_original_project_data||!ops->owns_source(ops->ctx,s))return false;
 if(!n->shell_prepared&&!marvel_particle_fx_native_prepare_shell(n,s,ops,pooled,name))return false;
 if(n->source!=s||n->ops!=ops||n->native.obj.initialized||n->native.systemCount||
    n->native.obj.pooled!=pooled||strcmp(n->object.name,name))return false;
 const ParticleLibrary*libs[PARTICLEFX_MAX_SYSTEMS]={0};
 int32_t*indices[]={&n->data.project0,&n->data.project1,&n->data.project2,&n->data.project3};
 for(size_t i=0;i<s->count;i++){
  const MarvelParticleFXDefinition*d=s->defs+i;if(!d->project_key.size)continue;
  /* Native stock LvlParticleFX can't retain distinct per-definition
   * delay/time; original reached rows are zero, reject nonzero. */
  if(d->delay!=0.0f||d->time_limit!=0.0f)return false;
  size_t j=(size_t)n->data.definitionCount;MarvelParticleProjectView*p=n->projects+j;
  if(!ops->load_original_project(ops->ctx,s,i,d->project_key,p)||!p->project||!p->resource||!p->lease||!p->generation||
     !eq(d->project_key,p->actual_key)||!ops->owns_original_project(ops->ctx,s,i,p)||
     !ops->init_original_project_data(ops->ctx,p)||!p->project->resources_bound||!p->project->omitted_behavior_neutral)return false;
  libs[j]=&p->project->library;*indices[j]=0;++n->data.definitionCount;
 }
 if(!n->data.definitionCount)return false;
 for(size_t i=(size_t)n->data.definitionCount;i<4;i++)*indices[i]=-1;
 if(!particleFXBindOriginalSystems(&n->native,libs,scene)||
    !particleFXCompleteOriginalEagerInit(&n->native))return false;
 /* The exact reached source objects have one definition. Original instance.Init #16000 calls ParticleSystem.Init once again
  * over same source data, after original initial Reset. */
 for(size_t i=0;i<(size_t)n->data.definitionCount;i++)
   if(!ops->init_original_project_data(ops->ctx,n->projects+i))return false;
 n->initialized=true;
 return marvel_particle_fx_native_is_live(n);
}
bool marvel_particle_fx_native_is_live(const MarvelParticleFXNative*n){
 if(!n||!n->initialized||!n->source||!n->ops||!n->ops->owns_source(n->ops->ctx,n->source)||
    !n->native.obj.initialized||n->native.obj.kind!=OBJ_PARTICLEFX||n->native.data!=&n->data||
    n->native.systemCount!=n->data.definitionCount)return false;
 size_t j=0;
 for(size_t i=0;i<n->source->count;i++){
   if(!n->source->defs[i].project_key.size)continue;
   if(j>=(size_t)n->native.systemCount)return false;
   const MarvelParticleProjectView*p=n->projects+j;const ParticleSystem*sys=n->native.systems+j;
   if(!p->project||!p->project->resources_bound||!n->ops->owns_original_project(n->ops->ctx,n->source,i,p)||
       sys->lib!=&p->project->library||sys->project!=&p->project->project||!sys->marvelOriginalLifecycle||
       sys->marvelSourceFault)return false;
   ++j;
 }
 return j==(size_t)n->native.systemCount;
}
