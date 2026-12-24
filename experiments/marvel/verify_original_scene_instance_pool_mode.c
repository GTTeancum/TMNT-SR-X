/* Dictionary algorithm unit test only, not a guest/native source class
 * proof. Positive ownership callback deliberately confined to unit test. */
#include "marvel_original_global_pool_owner.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {const ScenePool *ordinary,*instance;uint64_t tid;bool allow;} Fixture;
static bool thread(void*u,uint64_t*out){Fixture*f=u;*out=f->tid;return !!f->tid;}
static bool owns(void*u,const ScenePool*p,uint64_t g){Fixture*f=u;return f->allow&&((p==f->ordinary&&g==1)||(p==f->instance&&g==2));}
typedef struct {const ScenePool*p;size_t visits;} Cleanup;
static bool uninit(void*u,const ScenePool*p,size_t i,SceneObject*m){Cleanup*c=u;
 if(p!=c->p||i!=c->visits++||p->objects[i]!=m||!m->initialized)return false;
 m->initialized=false;return true;
}
static bool fail_uninit(void*u,const ScenePool*p,size_t i,SceneObject*m){(void)u;(void)p;(void)i;(void)m;return false;}
int main(void){
 ObjectVT vt={0};SceneObject a={.vt=&vt,.pooled=true,.disposed=true,.initialized=true,.index=-1},b=a;
 SceneObject*oa[]={&a};SceneObject*ob[]={&b};
 ScenePool p={.key="FX\\HealthRegen",.objects=oa,.count=1},q={.key="SceneInstance:12345678-1234-1234-1234-123456789abc",.objects=ob,.count=1};
 Fixture f={&p,&q,11,true};MarvelOriginalGlobalPoolOps ops={&f,thread,owns};MarvelOriginalGlobalPoolOwner o={0};
 assert(marvel_original_global_pool_init(&o,10,&ops));
 assert(!marvel_original_global_pool_register(&o,&p,1));
 assert(marvel_original_global_pool_begin(&o));
 assert(marvel_original_global_pool_register(&o,&p,1));
 assert(!marvel_original_global_pool_register_mode(&o,&p,1,false));
 assert(!marvel_original_global_pool_register(&o,&q,2));
 const char*actual=q.key;q.key="SceneInstance:bogus";
 assert(!marvel_original_global_pool_register_mode(&o,&q,2,false));
 q.key=actual;
 assert(marvel_original_global_pool_register_mode(&o,&q,2,false));
 assert(marvel_original_global_pool_register_mode(&o,&q,2,false));
 assert(o.count==2&&o.entries[0].persistent&&!o.entries[1].persistent);
 assert(marvel_original_global_pool_owns(&o,&q,2)&&!marvel_original_global_pool_owns(&o,&q,1));
 assert(marvel_original_global_pool_find(&o,(MarvelCookedBytes){(const uint8_t*)q.key,strlen(q.key)})==o.entries+1);
 assert(marvel_original_global_pool_begin(&o));
 f.tid=12;assert(!marvel_original_global_pool_end(&o));f.tid=11;
 assert(marvel_original_global_pool_end(&o));
 b.active=true;assert(!marvel_original_global_pool_remove(&o,&q,2));b.active=false;
 assert(marvel_original_global_pool_remove(&o,&q,2));
 assert(o.count==1&&marvel_original_global_pool_owns(&o,&p,1));
 assert(!marvel_original_global_pool_owns(&o,&q,2));
 /* Actual source list order test; changing Initialized invalidates ordinary
  * live proof, but original RemovePoolInner removes dictionary afterward. */
 SceneObject c=b;SceneObject*two[]={&b,&c};q.objects=two;q.count=2;
 assert(marvel_original_global_pool_register_mode(&o,&q,2,false));Cleanup cl={&q,0};
 assert(!marvel_original_global_pool_remove_original_instance(&o,&p,1,&cl,uninit));
 assert(marvel_original_global_pool_remove_original_instance(&o,&q,2,&cl,uninit));
 assert(cl.visits==2&&!b.initialized&&!c.initialized&&o.count==1&&marvel_original_global_pool_owns(&o,&p,1));
 assert(marvel_original_global_pool_end(&o));
 b.initialized=c.initialized=true;
 assert(marvel_original_global_pool_begin(&o));assert(marvel_original_global_pool_register_mode(&o,&q,2,false));
 assert(!marvel_original_global_pool_remove_original_instance(&o,&q,2,&cl,fail_uninit));
 assert(o.failed&&marvel_original_global_pool_end(&o)&&!o.scope_depth);
 assert(!marvel_original_global_pool_begin(&o));
 puts("source original persistent/nonpersistent pool dictionary algorithm: PASS");return 0;
}
