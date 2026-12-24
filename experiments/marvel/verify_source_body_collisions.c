#include "marvel_source_body_collisions.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef struct FixtureBody {
    SceneObject object;MarvelSourceCollisionBodyState state;MarvelSourceBodyCollisionPose pose;uint64_t allocation;
    unsigned commits,reads;
} FixtureBody;
static MarvelSourceCollisionBodyRef ref(FixtureBody*b){return(MarvelSourceCollisionBodyRef){b,&b->object,b->allocation};}
static FixtureBody*body(const MarvelSourceCollisionBodyRef*r){FixtureBody*b=r->actual_body;return b&&r->object==&b->object&&r->allocation==b->allocation?b:NULL;}
static bool read(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out)
{(void)u;FixtureBody*b=body(r);if(!b)return false;*out=b->state;return true;}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*r){(void)u;return body(r)!=NULL;}
static bool pose(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyCollisionPose*out)
{(void)u;FixtureBody*b=body(r);if(!b)return false;++b->reads;*out=b->pose;return marvel_source_body_collision_quadrant(out->rect,out->position,&out->quadrant_x,&out->quadrant_y);}
static bool commit(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 p)
{(void)u;FixtureBody*b=body(r);if(!b)return false;b->pose.position=p;++b->commits;return true;}
int main(void)
{
    BodyBox rect={-8,-8,16,16}; /* actual authored hero typed box, host fixture positions */
    float dx,dy;int32_t x,y;
    assert(marvel_source_body_collision_depth(rect,(Vec3){272,744,0},rect,(Vec3){288,744,99},&dx,&dy)&&!dx&&!dy);
    assert(marvel_source_body_collision_depth(rect,(Vec3){272,744,0},rect,(Vec3){280,744,999},&dx,&dy)&&dx==-8&&dy==-16);
    assert(marvel_source_body_collision_depth(rect,(Vec3){272,744,0},rect,(Vec3){264,744,0},&dx,&dy)&&dx==8&&dy==-16);
    assert(marvel_source_body_collision_quadrant(rect,(Vec3){-1,-256.8,0},&x,&y)&&x==-1&&y==-1);
    assert(marvel_source_body_collision_quadrant(rect,(Vec3){-.8,-257.2,0},&x,&y)&&x==0&&y==-2);
    Scene*s=calloc(1,sizeof *s);assert(s);
    FixtureBody player={.allocation=1,.state={s,1,2,true,false},.pose={.rect=rect,.position={274.33334f,744,0},.previous={272,744,0}}},
    near={.allocation=2,.state={s,0,1,true,false},.pose={.rect=rect,.position={305,740,0},.previous={305,740,0}}},
    far={.allocation=3,.state={s,0,1,true,false},.pose={.rect=rect,.position={1024,744,0},.previous={1024,744,0}}},
    disabled={.allocation=4,.state={s,1,2,true,false},.pose={.rect=rect}};
    MarvelSourceCollisionCache c={0};const MarvelSourceCollisionCacheOps cache_ops={NULL,read,cleanup};
    assert(marvel_source_collision_cache_prepare(&c,s,1,&cache_ops,4));
    assert(marvel_source_collision_cache_invalidate(&c,ref(&player),false)&&marvel_source_collision_cache_invalidate(&c,ref(&near),false)&&
      marvel_source_collision_cache_invalidate(&c,ref(&far),false)&&marvel_source_collision_cache_invalidate(&c,ref(&disabled),false));
    assert(marvel_source_collision_cache_update(&c,s,1));
    disabled.state.enabled=false;assert(marvel_source_collision_cache_invalidate(&c,ref(&disabled),false)&&marvel_source_collision_cache_update(&c,s,1));
    const MarvelSourceBodyCollisionOps ops={.read_pose=pose,.commit_position=commit};
    MarvelSourceBodyCollisionStats stats;
    assert(marvel_source_body_collisions(&c,&ops,&stats));
    assert(stats.tests==2&&stats.contacts==0&&player.commits==1&&disabled.reads==0&&near.reads==2&&far.reads==2);
    assert(fabsf(player.pose.position.x-274.33334f)<1e-4&&player.pose.position.y==744);
    near.pose.position.x=280;
    assert(!marvel_source_body_collisions(&c,&ops,&stats)&&stats.tests==1&&player.commits==1);
    marvel_source_collision_cache_release(&c);free(s);
    puts("source XY minimum depth / signed quadrant / Y-X ordered cache / disabled skip / no-contact commit / contact refused PASS (host fixture)");
}
