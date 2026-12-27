#include "marvel_source_body_collisions.h"
#include <math.h>
#include <limits.h>
#include <stdlib.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static Vec3 sub(Vec3 a,Vec3 b){return (Vec3){a.x-b.x,a.y-b.y,a.z-b.z};}
static bool eq(MarvelSourceCollisionBodyRef a,MarvelSourceCollisionBodyRef b)
{return a.actual_body==b.actual_body&&a.object==b.object&&a.allocation==b.allocation;}
/* Original GetQuadrant: signed int32 center then arithmetic >>8. */
static bool quad(float p,int x,int size,int32_t*out)
{
    float center=(p+(float)x)+(float)(size/2);
    if(!isfinite(center)||(double)center<INT32_MIN||(double)center>=2147483648.0)return false;
    int32_t n=(int32_t)center;*out=n>=0?n/256:(int32_t)(-((-(int64_t)n+255)/256));return true;
}
bool marvel_source_body_collision_quadrant(BodyBox r,Vec3 p,int32_t*x,int32_t*y)
{return x&&y&&finite3(p)&&quad(p.x,r.x,r.w,x)&&quad(p.y,r.y,r.h,y);}
static float axis(float p,float size,float q,float other)
{
    /* Original ParisMath.GetMinimumIntersectionDepth; touch is not overlap. */
    float h=size/2.f,k=other/2.f,d=(p+h)-(q+k),sum=fabsf(h)+fabsf(k);
    if(fabsf(d)>=sum)return 0;
    return d>0?sum-d:-sum-d;
}
bool marvel_source_body_collision_depth(BodyBox a,Vec3 p,BodyBox b,Vec3 q,float*x,float*y)
{
    if(!x||!y||!finite3(p)||!finite3(q)||a.w<=0||a.h<=0||b.w<=0||b.h<=0)return false;
    float dx=axis(p.x+(float)a.x,(float)a.w,q.x+(float)b.x,(float)b.w);
    float dy=axis(p.y+(float)a.y,(float)a.h,q.y+(float)b.y,(float)b.h);
    if(!isfinite(dx)||!isfinite(dy))return false;
    *x=dx&&dy?dx:0.f;*y=dx&&dy?dy:0.f;return true;
}
static bool pose(const MarvelSourceBodyCollisionOps*o,const MarvelSourceCollisionBodyRef*r,MarvelSourceBodyCollisionPose*out)
{return o->read_pose(o->ctx,r,out)&&out->rect.w>0&&out->rect.h>0&&finite3(out->position)&&finite3(out->previous);}
bool marvel_source_body_collisions(MarvelSourceCollisionCache*c,const MarvelSourceBodyCollisionOps*o,MarvelSourceBodyCollisionStats*stats)
{
    if(!c||!c->prepared||c->failed||!o||!o->read_pose||!o->commit_position||!stats)return false;
    *stats=(MarvelSourceBodyCollisionStats){0};
    for(size_t i=0;i<c->need_test.count;i++){
        MarvelSourceCollisionBodyRef ref=c->need_test.rows[i];MarvelSourceCollisionBodyState a;
        if(!marvel_source_collision_cache_read(c,&ref,&a))return false;
        if(!a.enabled||!a.mask)continue;
        if(a.owner_scene!=c->active_scene)return false;
        MarvelSourceBodyCollisionPose p;if(!pose(o,&ref,&p))return false;
        Vec3 current=p.position,prior=p.previous,displaced=p.position;
        if(o->read_original_displacement_position&&
           (!o->read_original_displacement_position(o->ctx,&ref,&displaced)||!finite3(displaced)))return false;
        Vec3 delta=sub(displaced,p.previous);
        /* Original TestBodyCollisions first Y then X, cached source
         * bit-list insertion order, actual separate target/current reads. */
        for(unsigned pass=0;pass<2;pass++){
            bool y_axis=pass==0;if(y_axis)prior.y+=delta.y;else prior.x+=delta.x;
            for(unsigned bit=0;bit<MARVEL_SOURCE_COLLISION_TYPE_BITS;bit++){
                if(!(a.mask&(1u<<bit)))continue;
                MarvelSourceCollisionList*l=&c->type[bit];
                for(size_t j=0;j<l->count;j++){
                    MarvelSourceCollisionBodyRef target=l->rows[j];MarvelSourceCollisionBodyState b;
                    if(!marvel_source_collision_cache_read(c,&target,&b))return false;
                    if(!b.enabled||!b.type||eq(ref,target))continue;
                    if(b.owner_scene!=c->active_scene)return false;
                    MarvelSourceBodyCollisionPose q;if(!pose(o,&target,&q))return false;
                    int64_t maxx=((int64_t)p.rect.w+q.rect.w)/256+1,maxy=((int64_t)p.rect.h+q.rect.h)/256+1;
                    if(llabs((int64_t)p.quadrant_x-q.quadrant_x)>maxx||llabs((int64_t)p.quadrant_y-q.quadrant_y)>maxy||!(a.mask&b.type))continue;
                    if(stats->tests==UINT32_MAX)return false;stats->tests++;
                    float dx,dy;if(!marvel_source_body_collision_depth(p.rect,current,q.rect,q.position,&dx,&dy))return false;
                    if(!dx&&!dy)continue;
                    bool allow,solved;if(!o->on_collision||!o->on_collision(o->ctx,&ref,&target,&allow))return false;
                    if(!allow)continue;
                    if(y_axis&&fabsf(dx)<fabsf(dy)&&fabsf(dy)>fabsf(delta.y))continue;
                    Vec3 correction;if(!o->solve||!o->solve(o->ctx,&ref,&target,&prior,delta,y_axis,&solved,&correction,&stats->contacts)||
                       !finite3(prior)||!finite3(correction))return false;
                    if(solved){if(y_axis){delta.y+=correction.y;current.y+=correction.y;}else{delta.x+=correction.x;current.x+=correction.x;}}
                }
            }
        }
        prior.z+=delta.z;
        /* Original final source RigidBody and source owner setter even
         * when all actual collision candidates were disjoint. */
        if(!finite3(prior)||!o->commit_position(o->ctx,&ref,prior))return false;
    }
    return true;
}
