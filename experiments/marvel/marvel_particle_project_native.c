#include "marvel_particle_project_native.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef struct D {const char *name;MarvelParticleProjectWire wire;size_t width,offset,cap;} D;
#define NO_OFFSET SIZE_MAX
#define F(S,N,W,K) {#N,W,K,offsetof(S,N),sizeof(((S*)0)->N)}
static const D emitter_fields[]={
 {"AttachToSystem",MARVEL_PARTICLE_BOOL,1,offsetof(LvlEmitterInstance,attachToSystem),sizeof(((LvlEmitterInstance*)0)->attachToSystem)},
 {"ClusterID",MARVEL_PARTICLE_INT,1,offsetof(LvlEmitterInstance,clusterId),sizeof(((LvlEmitterInstance*)0)->clusterId)},
 {"EmitterInstanceDelay",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlEmitterInstance,emitterInstanceDelay),sizeof(((LvlEmitterInstance*)0)->emitterInstanceDelay)},
 {"Offset",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlEmitterInstance,offset),sizeof(((LvlEmitterInstance*)0)->offset)},
 {"PatternID",MARVEL_PARTICLE_INT,1,offsetof(LvlEmitterInstance,patternId),sizeof(((LvlEmitterInstance*)0)->patternId)},
 {"Stopped",MARVEL_PARTICLE_BOOL,1,offsetof(LvlEmitterInstance,stopped),sizeof(((LvlEmitterInstance*)0)->stopped)},
 {NULL,0,0,0,0}};
static const D instance_fields[]={
 {"Angle",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticleInstance,angle),sizeof(((LvlParticleInstance*)0)->angle)},
 {"AngleScatter",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticleInstance,angleScatter),sizeof(((LvlParticleInstance*)0)->angleScatter)},
 {"AngleSpreadMax",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticleInstance,angleSpreadMax),sizeof(((LvlParticleInstance*)0)->angleSpreadMax)},
 {"AngleSpreadMin",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticleInstance,angleSpreadMin),sizeof(((LvlParticleInstance*)0)->angleSpreadMin)},
 {"AngleSpreadPerExtraParticle",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticleInstance,angleSpreadPerExtraParticle),sizeof(((LvlParticleInstance*)0)->angleSpreadPerExtraParticle)},
 {"AttachSpawnPointToSystem",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,attachSpawnPointToSystem),sizeof(((LvlParticleInstance*)0)->attachSpawnPointToSystem)},
 {"AttachToSystem",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,attachToSystem),sizeof(((LvlParticleInstance*)0)->attachToSystem)},
 {"BounceEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,bounceEnabled),sizeof(((LvlParticleInstance*)0)->bounceEnabled)},
 {"BounceLimitMax",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,bounceLimitMax),sizeof(((LvlParticleInstance*)0)->bounceLimitMax)},
 {"BounceLimitMin",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,bounceLimitMin),sizeof(((LvlParticleInstance*)0)->bounceLimitMin)},
 {"BouncePerpendicularSpeedRatioMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,bouncePerpendicularSpeedRatioMax),sizeof(((LvlParticleInstance*)0)->bouncePerpendicularSpeedRatioMax)},
 {"BouncePerpendicularSpeedRatioMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,bouncePerpendicularSpeedRatioMin),sizeof(((LvlParticleInstance*)0)->bouncePerpendicularSpeedRatioMin)},
 {"BounceSurfaceSpeedRatioMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,bounceSurfaceSpeedRatioMax),sizeof(((LvlParticleInstance*)0)->bounceSurfaceSpeedRatioMax)},
 {"BounceSurfaceSpeedRatioMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,bounceSurfaceSpeedRatioMin),sizeof(((LvlParticleInstance*)0)->bounceSurfaceSpeedRatioMin)},
 {"Disabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,disabled),sizeof(((LvlParticleInstance*)0)->disabled)},
 {"Hidden",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,hidden),sizeof(((LvlParticleInstance*)0)->hidden)},
 {"HorizontalFlipped",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,horizontalFlipped),sizeof(((LvlParticleInstance*)0)->horizontalFlipped)},
 {"Offset",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,offset),sizeof(((LvlParticleInstance*)0)->offset)},
 {"OffsetStep",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,offsetStep),sizeof(((LvlParticleInstance*)0)->offsetStep)},
 {"ParticleInstanceDelay",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,particleInstanceDelay),sizeof(((LvlParticleInstance*)0)->particleInstanceDelay)},
 {"PatternID",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,patternId),sizeof(((LvlParticleInstance*)0)->patternId)},
 {"Priority",MARVEL_PARTICLE_PRIORITY_ID,1,offsetof(LvlParticleInstance,priority),sizeof(((LvlParticleInstance*)0)->priority)},
 {"RotationAngle",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,rotationAngle),sizeof(((LvlParticleInstance*)0)->rotationAngle)},
 {"RotationClockwise",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,rotationClockwise),sizeof(((LvlParticleInstance*)0)->rotationClockwise)},
 {"RotationDelayMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,rotationDelayMax),sizeof(((LvlParticleInstance*)0)->rotationDelayMax)},
 {"RotationDelayMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,rotationDelayMin),sizeof(((LvlParticleInstance*)0)->rotationDelayMin)},
 {"SpawnChance",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,spawnChance),sizeof(((LvlParticleInstance*)0)->spawnChance)},
 {"SpawnExtraParticlesPerEmit",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,spawnExtraParticlesPerEmit),sizeof(((LvlParticleInstance*)0)->spawnExtraParticlesPerEmit)},
 {"SpawnIntervalMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,spawnIntervalMax),sizeof(((LvlParticleInstance*)0)->spawnIntervalMax)},
 {"SpawnIntervalMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,spawnIntervalMin),sizeof(((LvlParticleInstance*)0)->spawnIntervalMin)},
 {"SpawnMaxLoops",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,spawnMaxLoops),sizeof(((LvlParticleInstance*)0)->spawnMaxLoops)},
 {"SpawnRangeMax",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,spawnRangeMax),sizeof(((LvlParticleInstance*)0)->spawnRangeMax)},
 {"SpawnRangeMin",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,spawnRangeMin),sizeof(((LvlParticleInstance*)0)->spawnRangeMin)},
 {"SpawnScatter",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,spawnScatter),sizeof(((LvlParticleInstance*)0)->spawnScatter)},
 {"SpawnShape",MARVEL_PARTICLE_INT,1,offsetof(LvlParticleInstance,spawnShape),sizeof(((LvlParticleInstance*)0)->spawnShape)},
 {"SpeedRatioMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,speedRatioMax),sizeof(((LvlParticleInstance*)0)->speedRatioMax)},
 {"SpeedRatioMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,speedRatioMin),sizeof(((LvlParticleInstance*)0)->speedRatioMin)},
 {"TargetEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,targetEnabled),sizeof(((LvlParticleInstance*)0)->targetEnabled)},
 {"TargetOffset",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticleInstance,targetOffset),sizeof(((LvlParticleInstance*)0)->targetOffset)},
 {"TimeLimitOverrideEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,timeLimitOverrideEnabled),sizeof(((LvlParticleInstance*)0)->timeLimitOverrideEnabled)},
 {"TimeLimitOverrideMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,timeLimitOverrideMax),sizeof(((LvlParticleInstance*)0)->timeLimitOverrideMax)},
 {"TimeLimitOverrideMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticleInstance,timeLimitOverrideMin),sizeof(((LvlParticleInstance*)0)->timeLimitOverrideMin)},
 {"VerticalFlipped",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticleInstance,verticalFlipped),sizeof(((LvlParticleInstance*)0)->verticalFlipped)},
 {NULL,0,0,0,0}};
static const D pattern_fields[]={
 {"AnimationPath",MARVEL_PARTICLE_STRING,1,offsetof(LvlParticlePattern,animSet),sizeof(((LvlParticlePattern*)0)->animSet)},
 {"AudioMesssageEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,audioMessageEnabled),sizeof(((LvlParticlePattern*)0)->audioMessageEnabled)},
 {"BlinkNearDeath",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,blinkNearDeath),sizeof(((LvlParticlePattern*)0)->blinkNearDeath)},
 {"Disabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,disabled),sizeof(((LvlParticlePattern*)0)->disabled)},
 {"DisappearAtEndSpeed",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,disappearAtEndSpeed),sizeof(((LvlParticlePattern*)0)->disappearAtEndSpeed)},
 {"DisappearAtTarget",MARVEL_PARTICLE_BOOL,1,NO_OFFSET,0},
 {"EnableMidSpeedAdjust",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,enableMidSpeedAdjust),sizeof(((LvlParticlePattern*)0)->enableMidSpeedAdjust)},
 {"EndAngularSpeed",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticlePattern,endAngularSpeed),sizeof(((LvlParticlePattern*)0)->endAngularSpeed)},
 {"EndAnimation",MARVEL_PARTICLE_ANIMATION_ID,1,offsetof(LvlParticlePattern,endAnimation),sizeof(((LvlParticlePattern*)0)->endAnimation)},
 {"EndAnimationEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,endAnimationEnabled),sizeof(((LvlParticlePattern*)0)->endAnimationEnabled)},
 {"EndHoldLastFrame",MARVEL_PARTICLE_BOOL,1,NO_OFFSET,0},
 {"EndScale",MARVEL_PARTICLE_FLOAT,1,NO_OFFSET,0},
 {"EndSpeed",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,endSpeed),sizeof(((LvlParticlePattern*)0)->endSpeed)},
 {"GravityAccel",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,gravityAccel),sizeof(((LvlParticlePattern*)0)->gravityAccel)},
 {"GravityEndSpeed",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,gravityEndSpeed),sizeof(((LvlParticlePattern*)0)->gravityEndSpeed)},
 {"GravityStartSpeedMax",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,gravityStartSpeedMax),sizeof(((LvlParticlePattern*)0)->gravityStartSpeedMax)},
 {"GravityStartSpeedMin",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,gravityStartSpeedMin),sizeof(((LvlParticlePattern*)0)->gravityStartSpeedMin)},
 {"Hidden",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,hidden),sizeof(((LvlParticlePattern*)0)->hidden)},
 {"IdleAnimation",MARVEL_PARTICLE_ANIMATION_ID,1,offsetof(LvlParticlePattern,idleAnimation),sizeof(((LvlParticlePattern*)0)->idleAnimation)},
 {"IdleAnimationLoopCount",MARVEL_PARTICLE_INT,1,offsetof(LvlParticlePattern,idleAnimationLoopCount),sizeof(((LvlParticlePattern*)0)->idleAnimationLoopCount)},
 {"IdleHoldLastFrame",MARVEL_PARTICLE_BOOL,1,NO_OFFSET,0},
 {"MidAccel",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,midAccel),sizeof(((LvlParticlePattern*)0)->midAccel)},
 {"MidAccelDelay",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticlePattern,midAccelDelay),sizeof(((LvlParticlePattern*)0)->midAccelDelay)},
 {"MidAngularAccel",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticlePattern,midAngularAccel),sizeof(((LvlParticlePattern*)0)->midAngularAccel)},
 {"MidAngularSpeed",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticlePattern,midAngularSpeed),sizeof(((LvlParticlePattern*)0)->midAngularSpeed)},
 {"MidSpeed",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,midSpeed),sizeof(((LvlParticlePattern*)0)->midSpeed)},
 {"Name",MARVEL_PARTICLE_STRING,1,NO_OFFSET,0},
 {"RotationSnap90",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,rotationSnap90),sizeof(((LvlParticlePattern*)0)->rotationSnap90)},
 {"RotationSpeed",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticlePattern,rotationSpeed),sizeof(((LvlParticlePattern*)0)->rotationSpeed)},
 {"ScaleSpeed",MARVEL_PARTICLE_FLOAT,1,NO_OFFSET,0},
 {"SpawnEmitterOnDeathClusterID",MARVEL_PARTICLE_INT,1,offsetof(LvlParticlePattern,spawnEmitterOnDeathClusterId),sizeof(((LvlParticlePattern*)0)->spawnEmitterOnDeathClusterId)},
 {"SpawnEmitterOnStartClusterID",MARVEL_PARTICLE_INT,1,NO_OFFSET,0},
 {"StartAccel",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,startAccel),sizeof(((LvlParticlePattern*)0)->startAccel)},
 {"StartAccelDelay",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticlePattern,startAccelDelay),sizeof(((LvlParticlePattern*)0)->startAccelDelay)},
 {"StartAngularAccel",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticlePattern,startAngularAccel),sizeof(((LvlParticlePattern*)0)->startAngularAccel)},
 {"StartAngularSpeed",MARVEL_PARTICLE_FLOAT,2,offsetof(LvlParticlePattern,startAngularSpeed),sizeof(((LvlParticlePattern*)0)->startAngularSpeed)},
 {"StartAnimation",MARVEL_PARTICLE_ANIMATION_ID,1,offsetof(LvlParticlePattern,startAnimation),sizeof(((LvlParticlePattern*)0)->startAnimation)},
 {"StartAnimationEnabled",MARVEL_PARTICLE_BOOL,1,offsetof(LvlParticlePattern,startAnimationEnabled),sizeof(((LvlParticlePattern*)0)->startAnimationEnabled)},
 {"StartScale",MARVEL_PARTICLE_FLOAT,1,NO_OFFSET,0},
 {"StartScaleDelay",MARVEL_PARTICLE_FLOAT,1,NO_OFFSET,0},
 {"StartSpeed",MARVEL_PARTICLE_FLOAT,3,offsetof(LvlParticlePattern,startSpeed),sizeof(((LvlParticlePattern*)0)->startSpeed)},
 {"TimeLimitMax",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticlePattern,timeLimitMax),sizeof(((LvlParticlePattern*)0)->timeLimitMax)},
 {"TimeLimitMin",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlParticlePattern,timeLimitMin),sizeof(((LvlParticlePattern*)0)->timeLimitMin)},
 {NULL,0,0,0,0}};
static bool tag(MarvelCookedReader*r,const char*s){MarvelCookedBytes k;return marvel_cooked_string(r,&k)&&marvel_cooked_string_equals(k,s);}
static bool count(MarvelCookedReader*r,size_t*out){int32_t n;if(!marvel_cooked_i32(r,&n)||n<0||n>4096)return false;*out=(size_t)n;return true;}
static bool emit(MarvelParticleNativeProject*p,const MarvelParticleProjectField*f){
 if(p->field_count==p->field_capacity){
  if(p->field_capacity>SIZE_MAX/2/sizeof(*p->fields))return false;
  size_t n=p->field_capacity?p->field_capacity*2:512;
  void*q=realloc(p->fields,n*sizeof(*p->fields));if(!q)return false;p->fields=q;p->field_capacity=n;
 }
 p->fields[p->field_count++]=*f;return true;
}
static bool string_native(char*dst,size_t cap,MarvelCookedBytes k,bool path){
 if(!k.size){if(cap)dst[0]=0;return true;}
 if(!k.data||memchr(k.data,0,k.size))return false;
 const size_t extra=path?9:0;
 if(k.size+extra>=cap)return false;
 if(path)memcpy(dst,"anim/",5);
 size_t start=path?5:0;
 for(size_t i=0;i<k.size;i++)dst[start+i]=(char)(path&&k.data[i]=='\\'?'/':k.data[i]);
 if(path)memcpy(dst+start+k.size,".anm",4);
 dst[k.size+extra]=0;return true;
}
static bool fields(MarvelCookedReader*r,MarvelParticleNativeProject*p,const D*d,const char*owner,size_t ordinal,
 size_t parent,void*native,MarvelParticleNativePatternSource*source){
 for(;d->name;d++){
  MarvelParticleProjectField f={.owner=owner,.name=d->name,.ordinal=ordinal,.parent_ordinal=parent,.width=d->width,.wire=d->wire};
  uint8_t*dst=d->offset==NO_OFFSET?NULL:(uint8_t*)native+d->offset;
  switch(d->wire){
  case MARVEL_PARTICLE_BOOL:{bool v;if(!marvel_cooked_flag(r,&v))return false;f.value.i=v;if(dst)memcpy(dst,&f.value.i,4);break;}
  case MARVEL_PARTICLE_INT:if(!marvel_cooked_i32(r,&f.value.i))return false;if(dst)memcpy(dst,&f.value.i,4);break;
  case MARVEL_PARTICLE_FLOAT:
   for(size_t i=0;i<d->width;i++)if(!marvel_cooked_f32(r,&f.value.f[i]))return false;
   if(dst)memcpy(dst,f.value.f,4*d->width);
   break;
  case MARVEL_PARTICLE_ANIMATION_ID:if(!tag(r,"ParisSerializer.AnimationIDReadWriter"))return false;goto str;
  case MARVEL_PARTICLE_PRIORITY_ID:if(!tag(r,"ParisSerializer.RenderPriorityIDReadWriter"))return false;goto str;
  case MARVEL_PARTICLE_STRING:str:
   if(!marvel_cooked_string(r,&f.value.text))return false;
   if(dst&&!string_native((char*)dst,d->cap,f.value.text,!strcmp(d->name,"AnimationPath")))return false;
   if(source){
     if(!strcmp(d->name,"AnimationPath"))source->animation_path=f.value.text;
     else if(!strcmp(d->name,"StartAnimation"))source->start=f.value.text;
     else if(!strcmp(d->name,"IdleAnimation"))source->idle=f.value.text;
     else if(!strcmp(d->name,"EndAnimation"))source->end=f.value.text;
   }
   break;
  default:return false;
  }
  if(!emit(p,&f))return false;
 }
 return true;
}
static bool emitter_pattern(MarvelCookedReader*r,MarvelParticleNativeProject*p,size_t i){
 static const D head[]={
  {"EmitterClassDelay",MARVEL_PARTICLE_FLOAT,1,offsetof(LvlEmitterPattern,emitterClassDelay),4},
  {"Looping",MARVEL_PARTICLE_BOOL,1,offsetof(LvlEmitterPattern,looping),4},
  {"Name",MARVEL_PARTICLE_STRING,1,NO_OFFSET,0},{NULL,0,0,0,0}};
 static const D tail[]={{"Stopped",MARVEL_PARTICLE_BOOL,1,offsetof(LvlEmitterPattern,stopped),4},{NULL,0,0,0,0}};
 LvlEmitterPattern*e=p->emitter_patterns+i;size_t n;
 if(!tag(r,"ParisSerializer.ParticleEmitterPatternReadWriter")||
    !fields(r,p,head,"ParticleEmitterPattern",i,SIZE_MAX,e,NULL)||!count(r,&n)||
    n>PARTICLE_MAX_ENTRIES||p->instance_count>4096-n)return false;
 e->firstParticleInstance=(int32_t)p->instance_count;e->particleInstanceCount=(int32_t)n;
 if(p->instance_count+n>p->instance_capacity){
  size_t cap=p->instance_capacity?p->instance_capacity:32;
  while(cap<p->instance_count+n)cap*=2;
  void*q=realloc(p->instances,cap*sizeof(*p->instances));if(!q)return false;
  p->instances=q;p->instance_capacity=cap;
 }
 for(size_t j=0;j<n;j++){
  LvlParticleInstance*row=p->instances+p->instance_count++;
  memset(row,0,sizeof *row);
  if(!tag(r,"ParisSerializer.ParticleInstanceReadWriter")||
     !fields(r,p,instance_fields,"ParticleInstance",j,i,row,NULL))return false;
 }
 return fields(r,p,tail,"ParticleEmitterPattern",i,SIZE_MAX,e,NULL);
}
void marvel_particle_native_project_free(MarvelParticleNativeProject*p){
 if(!p)return;
 free(p->emitters);free(p->emitter_patterns);free(p->instances);free(p->patterns);
 free(p->pattern_sets);free(p->pattern_source);free(p->fields);memset(p,0,sizeof *p);
}
bool marvel_particle_native_project_read(MarvelCookedBytes bytes,MarvelParticleNativeProject*out){
 if(!out||out->exact_decoded||out->fields)return false;
 MarvelParticleNativeProject p={.source=bytes};MarvelCookedReader r={.bytes=bytes};size_t n;
 if(!tag(&r,"ParisSerializer.ParticleSystemProjectReadWriter")||!count(&r,&n))goto fail;
 p.project.emitterInstanceCount=(int32_t)n;p.emitters=calloc(n?n:1,sizeof *p.emitters);if(!p.emitters)goto fail;
 for(size_t i=0;i<n;i++)if(!tag(&r,"ParisSerializer.ParticleEmitterInstanceReadWriter")||
   !fields(&r,&p,emitter_fields,"ParticleEmitterInstance",i,SIZE_MAX,p.emitters+i,NULL))goto fail;
 if(!count(&r,&n))goto fail;
 p.project.emitterPatternCount=(int32_t)n;p.emitter_patterns=calloc(n?n:1,sizeof *p.emitter_patterns);
 if(!p.emitter_patterns)goto fail;
 for(size_t i=0;i<n;i++)if(!emitter_pattern(&r,&p,i))goto fail;
 if(!count(&r,&n))goto fail;
 p.project.particlePatternCount=(int32_t)n;p.patterns=calloc(n?n:1,sizeof *p.patterns);
 p.pattern_source=calloc(n?n:1,sizeof *p.pattern_source);p.pattern_sets=calloc(n?n:1,sizeof *p.pattern_sets);
 if(!p.patterns||!p.pattern_source||!p.pattern_sets)goto fail;
 for(size_t i=0;i<n;i++)if(!tag(&r,"ParisSerializer.ParticlePatternReadWriter")||
   !fields(&r,&p,pattern_fields,"ParticlePattern",i,SIZE_MAX,p.patterns+i,p.pattern_source+i))goto fail;
 if(r.at!=bytes.size)goto fail;
 /* Original list references are local, never substitute neighboring IDs. */
 for(int32_t i=0;i<p.project.emitterInstanceCount;i++)
  if(p.emitters[i].patternId<0||p.emitters[i].patternId>=p.project.emitterPatternCount)goto fail;
 for(size_t i=0;i<p.instance_count;i++)if(p.instances[i].patternId<0||p.instances[i].patternId>=p.project.particlePatternCount)goto fail;
 *out=p;out->library=(ParticleLibrary){&out->project,out->emitters,out->emitter_patterns,out->instances,out->patterns,out->pattern_sets};
 out->omitted_behavior_neutral=true;
 for(size_t i=0;i<out->field_count;i++){
  const MarvelParticleProjectField*f=&out->fields[i];
  if(strcmp(f->owner,"ParticlePattern"))continue;
  if((!strcmp(f->name,"DisappearAtTarget")||!strcmp(f->name,"EndHoldLastFrame")||
      !strcmp(f->name,"IdleHoldLastFrame")||!strcmp(f->name,"SpawnEmitterOnStartClusterID"))&&f->value.i!=0)
    out->omitted_behavior_neutral=false;
  if((!strcmp(f->name,"StartScale")||!strcmp(f->name,"EndScale"))&&f->value.f[0]!=1.0f)
    out->omitted_behavior_neutral=false;
  if((!strcmp(f->name,"ScaleSpeed")||!strcmp(f->name,"StartScaleDelay"))&&f->value.f[0]!=0.0f)
    out->omitted_behavior_neutral=false;
 }
 out->exact_decoded=true;return true;
fail:marvel_particle_native_project_free(&p);return false;
}
bool marvel_particle_native_project_bind(MarvelParticleNativeProject*p,const MarvelParticleNativeProjectOps*ops){
 if(!p||!p->exact_decoded||p->resources_bound||!ops||!ops->owns_source||!ops->load_original_animator||
    !ops->owns_animator||!ops->owns_source(ops->ctx,p))return false;
 for(size_t i=0;i<(size_t)p->project.particlePatternCount;i++){
  MarvelParticleNativePatternSource*s=p->pattern_source+i;
  if(!s->animation_path.size)continue;
  MarvelParticleNativeResource r={0};uint32_t bytes=0;
  if(!ops->load_original_animator(ops->ctx,p,i,s->animation_path,&r)||
     !r.resource||!r.lease||!r.generation||!r.native_key||strcmp(r.native_key,p->patterns[i].animSet)||
     !ops->owns_animator(ops->ctx,p,i,s->animation_path,&r)||
     !marvel_native_anim_backing_live(r.view,r.blob_bytes,r.native_key,r.backing,&bytes)||!bytes)return false;
  p->pattern_sets[i]=s->native_view=r.view;s->resource=r.resource;s->lease=r.lease;s->generation=r.generation;
  s->actual_native_key=r.native_key;s->backing=r.backing;s->blob_bytes=r.blob_bytes;
 }
 p->resources_bound=true;return true;
}

static bool same_resource(const MarvelParticleNativePatternSource*s,const MarvelParticleNativeResource*r){
 return s->native_view==r->view&&s->actual_native_key==r->native_key&&s->backing==r->backing&&
    s->blob_bytes==r->blob_bytes&&s->resource==r->resource&&s->lease==r->lease&&s->generation==r->generation;
}
bool marvel_particle_native_project_revisit(MarvelParticleNativeProject*p,const MarvelParticleNativeProjectOps*ops){
 if(!marvel_particle_native_project_still_live(p,ops)||!ops->load_original_animator)return false;
 for(size_t i=0;i<(size_t)p->project.particlePatternCount;i++){
  MarvelParticleNativePatternSource*s=p->pattern_source+i;
  if(!s->animation_path.size)continue;
  MarvelParticleNativeResource r={0};
  if(!ops->load_original_animator(ops->ctx,p,i,s->animation_path,&r)||!same_resource(s,&r)||
     !ops->owns_animator(ops->ctx,p,i,s->animation_path,&r))return false;
 }
 return true;
}
bool marvel_particle_native_project_still_live(const MarvelParticleNativeProject*p,const MarvelParticleNativeProjectOps*ops){
 if(!p||!p->exact_decoded||!p->resources_bound||!ops||!ops->owns_source||!ops->owns_animator||
    !ops->owns_source(ops->ctx,p))return false;
 for(size_t i=0;i<(size_t)p->project.particlePatternCount;i++){
  const MarvelParticleNativePatternSource*s=p->pattern_source+i;
  if(!s->animation_path.size){if(p->pattern_sets[i])return false;continue;}
  MarvelParticleNativeResource r={s->native_view,s->actual_native_key,s->backing,s->blob_bytes,s->resource,s->lease,s->generation};
  uint32_t bytes=0;
  if(!r.resource||!r.lease||!r.generation||p->pattern_sets[i]!=r.view||
      !ops->owns_animator(ops->ctx,p,i,s->animation_path,&r)||
      !marvel_native_anim_backing_live(r.view,r.blob_bytes,r.native_key,r.backing,&bytes)||!bytes)return false;
 }
 return true;
}
