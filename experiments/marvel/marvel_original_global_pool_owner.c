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
 MarvelOriginalGlobalPoolOwner*o=u;uint64_t current=0;
 /* Always allow actual owning game-thread finally-release after a
  * partially failed original virtual Uninit; no new read/register is
  * allowed by the failed owner's scope gate. */
 if(!o||!o->initialized||!o->ops||!o->ops->read_current_game_thread||!o->scope_depth||
    !o->ops->read_current_game_thread(o->ops->ctx,&current)||!current||current!=o->scope_thread)return false;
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
static bool instance_prefix(const char*k){return k&&!strncmp(k,"SceneInstance:",14);}
static bool instance_key(const char*k){
 if(!instance_prefix(k)||strlen(k)!=50)return false;
 for(size_t i=0;i<36;i++){
  char c=k[14+i];bool hyphen=i==8||i==13||i==18||i==23;
  if(hyphen?c!='-':!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;
 }
 return true;
}
static bool live(MarvelOriginalGlobalPoolOwner*o,const MarvelOriginalGlobalPoolEntry*e){
 return o&&o->initialized&&!o->failed&&e&&e->generation&&e->persistent!=instance_key(e->exact_key)&&e->actual_pool&&e->exact_key==e->actual_pool->key&&
    pool_shape(e->actual_pool)&&o->ops->owns_class_pool(o->ops->ctx,e->actual_pool,e->generation);
}
bool marvel_original_global_pool_register_mode(void*u,ScenePool*p,uint64_t g,bool persistent){
 MarvelOriginalGlobalPoolOwner*o=u;
 if(!scope(o)||!g||!pool_shape(p)||(persistent?instance_prefix(p->key):!instance_key(p->key))||!o->ops->owns_class_pool(o->ops->ctx,p,g))return false;
 /* No duplicate same-key or physical pool. Existing persistent source
  * AddPool requests return the existing exact authority rather than
  * allocating a substitute or replacing live source members. */
 for(size_t i=0;i<o->count;i++){
  MarvelOriginalGlobalPoolEntry*e=o->entries+i;
  if(e->actual_pool==p||!strcmp(e->exact_key,p->key))
   return e->actual_pool==p&&e->generation==g&&e->persistent==persistent&&live(o,e);
 }
 if(o->count>=SCENE_MAX_POOLS)return false;
 o->entries[o->count++]=(MarvelOriginalGlobalPoolEntry){p,g,p->key,persistent};return true;
}
bool marvel_original_global_pool_register(void*u,ScenePool*p,uint64_t g){return marvel_original_global_pool_register_mode(u,p,g,true);}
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

bool marvel_original_global_pool_remove_original_instance(MarvelOriginalGlobalPoolOwner*o,const ScenePool*p,uint64_t g,
    void*u,bool(*uninit)(void*,const ScenePool*,size_t,SceneObject*)){
 if(!scope(o)||!p||!g||!uninit)return false;
 size_t index=0;while(index<o->count&&o->entries[index].actual_pool!=p)index++;
 if(index==o->count)return false;
 const MarvelOriginalGlobalPoolEntry e=o->entries[index];
 if(e.persistent||e.generation!=g||!live(o,&e))return false;
 /* Exact current detached class list only; active source Scene must
  * retire native memberships before this product cleanup owner. */
 SceneObject**members=p->objects;const int count=p->count;
 for(int i=0;i<count;i++)if(members[i]->index!=-1||!members[i]->disposed||members[i]->active)return false;
 for(int i=0;i<count;i++){
  SceneObject*m=members[i];
  if(!scope(o)||index>=o->count||o->entries[index].actual_pool!=p||o->entries[index].generation!=g||
    p->objects!=members||p->count!=count||!uninit(u,p,(size_t)i,m)||members[i]!=m||m->initialized||!m->disposed){o->failed=true;return false;}
 }
 if(!scope(o)||index>=o->count||o->entries[index].actual_pool!=p||o->entries[index].generation!=g||p->objects!=members||p->count!=count){o->failed=true;return false;}
 memmove(o->entries+index,o->entries+index+1,(o->count-index-1)*sizeof *o->entries);--o->count;
 memset(o->entries+o->count,0,sizeof *o->entries);return true;
}
