#include "marvel_original_global_pool_owner.h"
#include <string.h>
static bool keyeq(MarvelCookedBytes a,const char*k){return a.data&&k&&a.size==strlen(k)&&!memcmp(a.data,k,a.size);}
static bool thread(MarvelOriginalGlobalPoolOwner*o,uint64_t*out){
 return o&&o->initialized&&!o->failed&&o->ops&&o->ops->read_current_game_thread&&
    o->ops->read_current_game_thread(o->ops->ctx,out)&&*out;
}
static bool scope(MarvelOriginalGlobalPoolOwner*o){
 uint64_t current=0;return thread(o,&current)&&o->scope_depth&&current==o->scope_thread;
}
bool marvel_original_global_pool_init(MarvelOriginalGlobalPoolOwner*o,uint64_t gen,const MarvelOriginalGlobalPoolOps*ops){
 if(!o||o->initialized||!gen||!ops||!ops->read_current_game_thread||!ops->owns_class_pool)return false;
 o->source_generation=gen;o->ops=ops;o->initialized=true;return true;
}
bool marvel_original_global_pool_begin(void*u){
 MarvelOriginalGlobalPoolOwner*o=u;uint64_t current=0;
 if(!thread(o,&current)||o->scope_depth==SIZE_MAX)return false;
 if(o->scope_depth&&o->scope_thread!=current)return false;
 o->scope_thread=current;o->scope_depth++;return true;
}
bool marvel_original_global_pool_end(void*u){
 MarvelOriginalGlobalPoolOwner*o=u;if(!scope(o))return false;
 if(!--o->scope_depth)o->scope_thread=0;
 return true;
}
static bool pool_shape(const ScenePool*p){
 if(!p||!p->key||!*p->key||p->count<=0||p->count>SCENE_MAX_POOLED_OBJECTS||!p->objects)return false;
 for(int i=0;i<p->count;i++){
  const SceneObject*b=p->objects[i];if(!b||!b->pooled||!b->initialized||!b->vt)return false;
  for(int j=0;j<i;j++)if(p->objects[j]==b)return false;
 }
 return true;
}
static bool live(MarvelOriginalGlobalPoolOwner*o,const MarvelOriginalGlobalPoolEntry*e){
 return o&&o->initialized&&!o->failed&&e&&e->persistent&&e->generation&&e->actual_pool&&e->exact_key==e->actual_pool->key&&
    pool_shape(e->actual_pool)&&o->ops->owns_class_pool(o->ops->ctx,e->actual_pool,e->generation);
}
bool marvel_original_global_pool_register(void*u,ScenePool*p,uint64_t g){
 MarvelOriginalGlobalPoolOwner*o=u;
 if(!scope(o)||!g||!pool_shape(p)||!o->ops->owns_class_pool(o->ops->ctx,p,g))return false;
 /* No duplicate same-key or physical pool. Existing persistent source
  * AddPool requests return the existing exact authority rather than
  * allocating a substitute or replacing live source members. */
 for(size_t i=0;i<o->count;i++){
  MarvelOriginalGlobalPoolEntry*e=o->entries+i;
  if(e->actual_pool==p||!strcmp(e->exact_key,p->key))
   return e->actual_pool==p&&e->generation==g&&live(o,e);
 }
 if(o->count>=SCENE_MAX_POOLS)return false;
 o->entries[o->count++]=(MarvelOriginalGlobalPoolEntry){p,g,p->key,true};return true;
}
bool marvel_original_global_pool_owns(void*u,const ScenePool*p,uint64_t g){
 MarvelOriginalGlobalPoolOwner*o=u;if(!o||!o->initialized||!p||!g)return false;
 for(size_t i=0;i<o->count;i++)if(o->entries[i].actual_pool==p&&o->entries[i].generation==g)return live(o,o->entries+i);
 return false;
}
const MarvelOriginalGlobalPoolEntry*marvel_original_global_pool_find(MarvelOriginalGlobalPoolOwner*o,MarvelCookedBytes key){
 if(!scope(o))return NULL;
 for(size_t i=0;i<o->count;i++)if(keyeq(key,o->entries[i].exact_key))return live(o,o->entries+i)?o->entries+i:NULL;
 return NULL;
}
bool marvel_original_global_pool_remove(MarvelOriginalGlobalPoolOwner*o,const ScenePool*p,uint64_t g){
 if(!scope(o)||!marvel_original_global_pool_owns(o,p,g))return false;
 /* Original global teardown may only retire after all physical members
  * are disposed and detached. Class owner still owns actual data here. */
 for(int i=0;i<p->count;i++)if(p->objects[i]->active||!p->objects[i]->disposed)return false;
 for(size_t i=0;i<o->count;i++)if(o->entries[i].actual_pool==p&&o->entries[i].generation==g){
  memmove(o->entries+i,o->entries+i+1,(o->count-i-1)*sizeof *o->entries);--o->count;
  memset(o->entries+o->count,0,sizeof *o->entries);return true;
 }
 return false;
}
