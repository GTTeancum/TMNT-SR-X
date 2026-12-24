#include "marvel_product_animation_message_owner.h"
#include <stdlib.h>
#include <string.h>
/* Original AnimationMessageSystem..ctor eight Func delegates in array order;
 * GameAnimationMessageSystem..ctor actual empty custom array. */
static const MarvelProductAnimationMessageClass classes[8]={
 {0,"SpawnAnimationMessageData"},{1,"CombatReactionAnimationMessageData"},
 {2,"ThrowReactionAnimationMessageData"},{3,"ShakeObjectAnimationMessageData"},
 {4,"ActivateSpawnerAnimationMessageData"},{5,"CameraShakeAnimationMessageData"},
 {6,"PlayfieldFlashAnimationMessageData"},{7,"ActivateTriggerHandleAnimationMessageData"}};
bool marvel_product_animation_message_owns(const MarvelProductAnimationMessageOwner*m){
 if(!m||!m->initialized||m->failed||!m->ops||!m->singleton)return false;
 for(unsigned i=0;i<8;++i)if(!m->factory[i]||!m->ops->owns_original_factory(m->ops->ctx,m->singleton,&classes[i],m->factory[i]))return false;
 return true;
}
bool marvel_product_animation_message_init(MarvelProductAnimationMessageOwner*m,const MarvelProductAnimationMessageOwnerOps*o,uint64_t id){
 if(!m||m->initialized||m->failed||!id||!o||!o->owns_actual_init_visit||!o->register_original_factory||!o->owns_original_factory||
 !o->lock_actual_cache||!o->unlock_actual_cache||!o->construct_parse||!o->retain_actual_value||!o->release_actual_value||
 !o->owns_actual_init_visit(o->ctx,id))return false;
 memset(m,0,sizeof *m);m->ops=o;m->singleton=id;
 for(unsigned i=0;i<8;++i){
  if(!o->register_original_factory(o->ctx,id,&classes[i],&m->factory[i])||!m->factory[i]){m->failed=true;return false;}
  for(unsigned j=0;j<i;++j)if(m->factory[i]==m->factory[j]){m->failed=true;return false;}
 }
 m->initialized=true;return marvel_product_animation_message_owns(m);
}
static size_t find(MarvelProductAnimationMessageOwner*m,int32_t type,const char*v){
 size_t i=0;while(i<m->count&&(m->cache[i].type!=type||strcmp(m->cache[i].value,v)))++i;return i;
}
bool marvel_product_animation_message_get(MarvelProductAnimationMessageOwner*m,int32_t type,const char*v,void**out){
 if(!out||!v||!marvel_product_animation_message_owns(m))return false;*out=NULL;
 const MarvelProductAnimationMessageOwnerOps*o=m->ops;
 if(!o->lock_actual_cache(o->ctx,m->singleton))return false;
 size_t i=find(m,type,v);
 if(i<m->count){bool ok=o->retain_actual_value(o->ctx,m->cache[i].data);if(ok)*out=m->cache[i].data;return o->unlock_actual_cache(o->ctx,m->singleton)&&ok;}
 if(!o->unlock_actual_cache(o->ctx,m->singleton))return false;
 /* Source lookup of unregistered ID returns null, not a custom factory. */
 if(type<0||type>=8)return true;
 void*data=NULL;if(!o->construct_parse(o->ctx,m->singleton,&classes[type],m->factory[type],v,&data)||!data)return false;
 /* Original constructs+parses outside cache Monitor and set_Item inside
  * Monitor (not GetOrAdd), preserving concurrent replacement semantics. */
 if(!o->lock_actual_cache(o->ctx,m->singleton)){o->release_actual_value(o->ctx,data);return false;}
 i=find(m,type,v);bool ok=true;
 if(i==m->count){
  if(m->count==m->capacity){size_t cap=m->capacity?m->capacity*2:16;
   if(cap<m->capacity||cap>SIZE_MAX/sizeof(*m->cache))ok=false;
   else {void*p=realloc(m->cache,cap*sizeof(*m->cache));if(!p)ok=false;else{m->cache=p;m->capacity=cap;}}
  }
  if(ok){size_t n=strlen(v);char*copy=malloc(n+1);if(!copy)ok=false;else{memcpy(copy,v,n+1);m->cache[i]=(MarvelProductAnimationMessageEntry){type,copy,NULL};++m->count;}}
 }
 if(ok&&o->retain_actual_value(o->ctx,data)){
  if(m->cache[i].data)o->release_actual_value(o->ctx,m->cache[i].data);
  m->cache[i].data=data;*out=data;
 }else{ok=false;if(i+1==m->count&&!m->cache[i].data){free(m->cache[i].value);--m->count;}o->release_actual_value(o->ctx,data);}
 return o->unlock_actual_cache(o->ctx,m->singleton)&&ok;
}
bool marvel_product_animation_message_clear(MarvelProductAnimationMessageOwner*m){
 if(!marvel_product_animation_message_owns(m)||!m->ops->lock_actual_cache(m->ops->ctx,m->singleton))return false;
 for(size_t i=0;i<m->count;++i){free(m->cache[i].value);m->ops->release_actual_value(m->ops->ctx,m->cache[i].data);}
 m->count=0;return m->ops->unlock_actual_cache(m->ops->ctx,m->singleton);
}
