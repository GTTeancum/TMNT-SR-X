#include "marvel_source_collision_cache.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct FixtureBody {SceneObject native;MarvelSourceCollisionBodyState state;uint64_t alloc;unsigned cleanups;} FixtureBody;
static bool read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out)
{
 FixtureBody*body=r->actual_body; (void)u;
 if(!body||r->object!=&body->native||r->allocation!=body->alloc)return false;
 *out=body->state;return true;
}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*r)
{
 FixtureBody*body=r->actual_body;MarvelSourceCollisionBodyState state;
 if(!read(u,r,&state))return false;
 ++body->cleanups;return true;
}
static MarvelSourceCollisionBodyRef ref(FixtureBody*b){return(MarvelSourceCollisionBodyRef){b,&b->native,b->alloc};}
int main(void)
{
 Scene*s=calloc(1,sizeof *s);assert(s);FixtureBody a={.alloc=1,.state={s,1,4,true,false}},
 b={.alloc=2,.state={s,1,4,true,false}},linked={.alloc=3,.state={s,3,2,true,true}};
 MarvelSourceCollisionCache cache={0};MarvelSourceCollisionCacheOps o={NULL,read,cleanup};
 assert(marvel_source_collision_cache_prepare(&cache,s,10,&o,5));
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&a),false));
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&a),false)); /* HashSet duplicate */
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&b),false));
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&linked),false));
 assert(cache.invalidated.count==3&&marvel_source_collision_cache_update(&cache,s,10));
 assert(cache.active.count==3&&cache.active.rows[0].actual_body==&linked&&cache.active.rows[1].actual_body==&a&&cache.active.rows[2].actual_body==&b);
 assert(cache.need_test.count==3&&cache.type[2].count==2&&cache.type[1].count==1);
 /* Actual source re-invalidation of a linked body moves it to front. */
 b.state.link_with_collided_objects=true;
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&b),false)&&marvel_source_collision_cache_update(&cache,s,10));
 assert(cache.active.rows[0].actual_body==&b&&cache.need_test.rows[0].actual_body==&b);
 a.state.enabled=false;
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&a),true)); /* source DisableInvalidate */
 assert(cache.invalidated.count==0);
 assert(marvel_source_collision_cache_invalidate(&cache,ref(&a),false)&&marvel_source_collision_cache_update(&cache,s,10));
 assert(a.cleanups==1&&cache.active.count==2&&cache.type[2].count==1&&cache.need_test.count==3);
 marvel_source_collision_cache_release(&cache);free(s);
 puts("original HashSet invalidation order / ListOfUnique active & collision type cache / disabled retained need-test PASS (host fixture)");
}
