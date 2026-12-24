#include "marvel_source_body_contact_solver.h"
#include <math.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool finite_state(const MarvelSourceBodyContactState*a)
{
    return a->pose.rect.w>0&&a->pose.rect.h>0&&finite3(a->pose.position)&&finite3(a->pose.previous)&&
        finite3(a->correction)&&finite3(a->link_displacement);
}
static int sign(float x){return x>0?1:x<0?-1:0;}
bool marvel_source_body_contact_solve(const MarvelSourceBodyContactOps*o,const MarvelSourceCollisionBodyRef*m,
    const MarvelSourceCollisionBodyRef*t,Vec3*prior,Vec3 delta,bool y,bool*solved,Vec3*correction,uint32_t*contacts)
{
    MarvelSourceBodyContactState a,b;
    if(!o||!o->read||!m||!t||!prior||!solved||!correction||!contacts||!finite3(*prior)||!finite3(delta)||
       !o->read(o->ctx,m,&a)||!o->read(o->ctx,t,&b)||!finite_state(&a)||!finite_state(&b))return false;
    *solved=false;*correction=a.correction;
    /* Source only repulses against Playfield collision bit and tile
     * type intersection. All other actual OnCollision visits may succeed
     * without SolveCollision returning true. */
    if(!(b.type&1u)||!(a.collide_with_tiles&b.playfield_type))return true;
    double bottom=floor((double)a.pose.previous.y)+(double)a.pose.rect.y+(double)a.pose.rect.h;
    double top=ceil((double)b.pose.previous.y)+(double)b.pose.rect.y;
    bool above=bottom<=top,skip=false,fell=false;
    if(b.playfield_type&8u){
        bool falling=a.fell_thru||a.fall_thru||a.fallthrough_link;
        if(delta.y-a.link_displacement.y<0.f||(falling&&above)||!y||(!above&&a.can_go_up)){
            skip=true;fell=y&&falling;
        }
    }
    Vec3 target_delta={b.pose.position.x-b.pose.previous.x,b.pose.position.y-b.pose.previous.y,b.pose.position.z-b.pose.previous.z};
    if(!finite3(target_delta))return false;
    if(!skip){
        float dx,dy;
        if(!marvel_source_body_collision_depth(a.pose.rect,*prior,b.pose.rect,b.pose.position,&dx,&dy))return false;
        if(dx||dy){
            if(y&&fabsf(dx)>=fabsf(target_delta.x)&&!b.disable_y){
                prior->y+=dy;
                if(fabsf(dy)>fabsf(a.correction.y)||dy<0.f){
                    a.correction.y=dy;
                    if(!o->write_correction||!o->write_correction(o->ctx,m,a.correction))return false;
                }
                *solved=true;
            }else if(!y&&(!a.playfield_type||delta.x!=0.f)&&fabsf(dy)>=fabsf(target_delta.y)&&!b.disable_x){
                prior->x+=dx;
                if(fabsf(dx)>fabsf(a.correction.x)){
                    a.correction.x=dx;
                    if(!o->write_correction||!o->write_correction(o->ctx,m,a.correction))return false;
                }
                *solved=true;
            }
        }
    }
    if(fell){if(!o->set_fell_thru||!o->set_fell_thru(o->ctx,m))return false;a.fell_thru=true;}
    if(*solved){
        if(*contacts==UINT32_MAX||!o->has_collided_and_push)return false;
        ++*contacts;
        if(!o->has_collided_and_push(o->ctx,m,t))return false;
        if(!a.link_parent&&!a.link_ignore&&b.link_with_collided_objects&&a.correction.x==0.f&&a.correction.y<0.f){
            bool contains;
            if(!o->contains_link||!o->contains_link(o->ctx,t,m,&contains))return false;
            if(!contains){
                if(!o->attach_link||!o->attach_link(o->ctx,t,m)||!o->read(o->ctx,m,&a)||!a.link_parent||!finite_state(&a))return false;
            }
        }
        if(!a.link_parent&&!a.link_ignore){
            if(!y&&(a.correction.x==0.f||sign(a.correction.x)==sign(target_delta.x)))prior->x+=target_delta.x;
            else if(y&&(a.correction.y==0.f||sign(a.correction.y)==sign(target_delta.y)))prior->y+=target_delta.y;
        }
    }else if(y&&a.link_parent&&a.fell_thru){
        bool contains;
        if(!o->contains_link||!o->contains_link(o->ctx,t,m,&contains))return false;
        if(contains&&(!o->set_fallthrough_link||!o->set_fallthrough_link(o->ctx,m)))return false;
    }
    *correction=a.correction;
    return finite3(*prior)&&finite3(*correction);
}
