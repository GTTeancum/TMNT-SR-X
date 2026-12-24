/* UNIT ONLY source arithmetic and ordered cache Reset controls; fixture
 * bodies are not original game objects, source admission or movement. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "marvel_source_body_contact_solver.h"
typedef struct {
    Scene*s;
    SceneObject objects[2];
    MarvelSourceCollisionBodyRef ref[2];
    MarvelSourceCollisionBodyState cached[2];
    MarvelSourceBodyContactState state[2];
    unsigned pushes,writes,falls,links;
    bool linked;
} Harness;
static int which(Harness*h,const MarvelSourceCollisionBodyRef*r)
{
    for(int i=0;i<2;i++)if(r->actual_body==h->ref[i].actual_body&&r->object==h->ref[i].object&&r->allocation==h->ref[i].allocation)return i;
    return -1;
}
static bool read_cache(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceCollisionBodyState*out)
{Harness*h=u;int i=which(h,r);if(i<0)return false;*out=h->cached[i];return true;}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*r)
{return which(u,r)>=0;}
static bool read_contact(void*u,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyContactState*out)
{Harness*h=u;int i=which(h,r);if(i<0)return false;*out=h->state[i];return true;}
static bool write_correction(void*u,const MarvelSourceCollisionBodyRef*r,Vec3 v)
{Harness*h=u;int i=which(h,r);if(i<0)return false;h->state[i].correction=v;h->writes++;return true;}
static bool fell(void*u,const MarvelSourceCollisionBodyRef*r)
{Harness*h=u;int i=which(h,r);if(i<0)return false;h->state[i].fell_thru=true;h->falls++;return true;}
static bool pushed(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b)
{Harness*h=u;if(which(h,a)!=0||which(h,b)!=1)return false;h->pushes++;return true;}
static bool contains(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out)
{Harness*h=u;if(which(h,a)!=1||which(h,b)!=0)return false;*out=h->linked;return true;}
static bool attach(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b)
{Harness*h=u;if(which(h,a)!=1||which(h,b)!=0)return false;h->linked=true;h->state[0].link_parent=true;h->links++;return true;}
static bool fall_link(void*u,const MarvelSourceCollisionBodyRef*a)
{Harness*h=u;if(which(h,a)!=0)return false;h->state[0].fallthrough_link=true;return true;}
int main(void)
{
    Harness h={0};h.s=calloc(1,sizeof *h.s);assert(h.s);
    for(int i=0;i<2;i++){
        h.ref[i]=(MarvelSourceCollisionBodyRef){&h.state[i],&h.objects[i],(uint64_t)(i+1)};
        h.cached[i]=(MarvelSourceCollisionBodyState){.owner_scene=h.s,.mask=1,.type=(uint16_t)(i?1:2),.enabled=true};
    }
    MarvelSourceCollisionCache c={0};const MarvelSourceCollisionCacheOps cops={&h,read_cache,cleanup};
    assert(marvel_source_collision_cache_prepare(&c,h.s,9,&cops,3));
    assert(marvel_source_collision_cache_invalidate(&c,h.ref[0],false));
    assert(marvel_source_collision_cache_invalidate(&c,h.ref[1],false));
    assert(marvel_source_collision_cache_update(&c,h.s,9));
    assert(c.active.count==2&&c.need_test.count==2&&c.type[0].count==1&&c.type[1].count==1);
    assert(marvel_source_collision_cache_invalidate(&c,h.ref[1],false));
    c.collision_peak_time=1.5;c.total_collision_time=4;c.total_collision_count=12;c.body_collision_count=3;
    assert(!marvel_source_collision_cache_reset_body_lists(&c,h.s,8));
    assert(marvel_source_collision_cache_reset_body_lists(&c,h.s,9));
    assert(!c.active.count&&!c.type[0].count&&!c.type[1].count&&c.need_test.count==2&&c.invalidated.count==1);
    assert(marvel_source_collision_cache_reset_timing(&c,h.s,9));
    assert(!c.collision_peak_time&&!c.total_collision_time&&!c.total_collision_count&&c.body_collision_count==3);
    assert(marvel_source_collision_cache_update(&c,h.s,9));
    assert(c.active.count==1&&c.need_test.count==2&&c.type[0].count==1&&!c.invalidated.count);
    marvel_source_collision_cache_release(&c);
    const BodyBox box={-5,-5,10,10};
    h.state[0]=(MarvelSourceBodyContactState){.pose={box,{0,8,0},{0,0,0},0,0},.type=2,.collide_with_tiles=65535,.can_go_up=true};
    h.state[1]=(MarvelSourceBodyContactState){.pose={box,{0,15,0},{0,15,0},0,0},.type=128,.playfield_type=131};
    const MarvelSourceBodyContactOps ops={&h,read_contact,write_correction,fell,pushed,contains,attach,fall_link};
    Vec3 prior={0,8,0},correction;bool solved;uint32_t contacts=0;
    assert(marvel_source_body_contact_solve(&ops,&h.ref[0],&h.ref[1],&prior,(Vec3){0,8,0},true,&solved,&correction,&contacts));
    assert(!solved&&!contacts&&!h.writes&&!h.pushes&&prior.y==8);
    h.state[1].type=129;
    assert(marvel_source_body_contact_solve(&ops,&h.ref[0],&h.ref[1],&prior,(Vec3){0,8,0},true,&solved,&correction,&contacts));
    assert(solved&&contacts==1&&h.writes==1&&h.pushes==1&&prior.y==5&&correction.y==-3);
    h.state[0].correction=(Vec3){0};
    h.state[1].disable_y=true;prior.y=8;
    assert(marvel_source_body_contact_solve(&ops,&h.ref[0],&h.ref[1],&prior,(Vec3){0,8,0},true,&solved,&correction,&contacts));
    assert(!solved&&contacts==1&&prior.y==8);
    h.state[1].disable_y=false;h.state[1].playfield_type=8;h.state[0].fall_thru=true;
    assert(marvel_source_body_contact_solve(&ops,&h.ref[0],&h.ref[1],&prior,(Vec3){0,8,0},true,&solved,&correction,&contacts));
    assert(!solved&&h.state[0].fell_thru&&h.falls==1&&prior.y==8);
    h.state[1].playfield_type=131;h.state[0].fall_thru=h.state[0].fell_thru=false;
    h.state[1].link_with_collided_objects=true;prior.y=8;
    assert(marvel_source_body_contact_solve(&ops,&h.ref[0],&h.ref[1],&prior,(Vec3){0,8,0},true,&solved,&correction,&contacts));
    assert(solved&&h.linked&&h.links==1&&h.state[0].link_parent&&contacts==2);
    free(h.s);
    puts("UNIT ONLY source CollisionManager Reset lists/timing and SolveCollision nonplayfield/repulse/fallthrough/link controls PASS");
    return 0;
}
