#include "marvel_original_gamecamera_movement.h"
#include <math.h>
#include <stddef.h>
static bool finite3(MarvelOriginalCameraVec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static int sign(float x){return (x>0.f)-(x<0.f);}
static float clamp(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
static bool rect(MarvelOriginalCameraRect r){
    return r.w>=0&&r.h>=0&&(int64_t)r.x+r.w<=INT32_MAX&&(int64_t)r.y+r.h<=INT32_MAX;
}
static bool empty(MarvelOriginalCameraRect r){return !r.x&&!r.y&&!r.w&&!r.h;}
static float locked(float p,float view,int32_t x,int32_t w)
{
    if((float)w<view)return (float)x+(float)w*.5f-view*.5f;
    if(p<(float)x)return (float)x;
    const float right=(float)(x+w);
    return p+view>right?right-view:p;
}
static bool good_motion(const MarvelOriginalGameCameraMotion*m)
{
    if(!m||!finite3(m->position)||!finite3(m->destination)||!finite3(m->previous)||!finite3(m->speed)||
       !isfinite(m->width)||!isfinite(m->height)||!isfinite(m->zoom)||m->width<=0.f||m->height<=0.f||m->zoom<=0.f||
       !isfinite(m->width/m->zoom)||!isfinite(m->height/m->zoom)||!rect(m->locked_zone)||
       !isfinite(m->min_speed)||!isfinite(m->max_speed)||!isfinite(m->accel)||!isfinite(m->follow_max)||
       !isfinite(m->follow_accel)||!isfinite(m->follow_delay)||!isfinite(m->follow_timer)||
       m->min_speed<0.f||m->max_speed<m->min_speed||m->accel<0.f||m->follow_max<0.f||
       m->follow_accel<0.f||m->follow_delay<0.f||m->follow_timer<0.f||m->horizontal_direction<-1||m->horizontal_direction>1)return false;
    for(size_t i=0;i<2;i++)if(!isfinite(m->follow_current[i])||!isfinite(m->follow_destination[i])||!isfinite(m->follow_speed[i]))return false;
    return true;
}
bool marvel_original_gamecamera_apply_movement(MarvelOriginalGameCameraMotion*m,float dt,MarvelOriginalCameraVec3*proposed)
{
    if(!good_motion(m)||!proposed||!isfinite(dt)||dt<0.f)return false;
    MarvelOriginalGameCameraMotion s=*m;
    const float width=s.width/s.zoom,height=s.height/s.zoom;
    const MarvelOriginalCameraVec3 prior={s.position.x-s.follow_current[0],s.position.y-s.follow_current[1],s.position.z};
    float pos[2]={prior.x,prior.y}, speed[2]={s.speed.x,s.speed.y},goal[2]={s.destination.x,s.destination.y};
    if(!finite3(prior))return false;
    for(size_t i=0;i<2;i++){
        /* #12958 0x3e..0x75: ForceReset with release Cheat7=0 snaps
           each axis, retains prior actual direction/speed. */
        if(s.force_reset){pos[i]=goal[i];continue;}
        const float delta=goal[i]-pos[i];if(!isfinite(delta))return false;
        /* Same source HorizontalDirection field is stored on BOTH
           source axes; after axis1 it may actually be the vertical sign. */
        s.horizontal_direction=sign(delta);
        if(s.horizontal_direction&&speed[i]!=0.f&&sign(speed[i])!=s.horizontal_direction)
            speed[i]=s.min_speed*(float)s.horizontal_direction;
        speed[i]=clamp(speed[i]+((float)s.horizontal_direction*dt)*s.accel,-s.max_speed,s.max_speed);
        pos[i]+=speed[i]*dt;
        float left=goal[i]-pos[i];if(!isfinite(left))return false;
        if(sign(left)!=s.horizontal_direction||fabsf(left)<=1.f)pos[i]=goal[i];
    }
    s.speed.x=speed[0];s.speed.y=speed[1];
    if(s.follow_current[0]!=s.follow_destination[0]||s.follow_current[1]!=s.follow_destination[1]){
        s.follow_timer+=dt;
        if(s.follow_timer>=s.follow_delay)for(size_t i=0;i<2;i++){
            float delta=s.follow_destination[i]-s.follow_current[i];if(!isfinite(delta))return false;
            float d=(float)sign(delta);
            if(d!=0.f&&s.follow_speed[i]!=0.f&&d!=(float)sign(s.follow_speed[i]))
                s.follow_speed[i]*=-1.f;
            /* #12958 0x2d6 explicitly uses +FollowMaxSpeed when
               FollowAccel==0, even for a negative desired direction. */
            if(s.follow_accel!=0.f)s.follow_speed[i]+=(d*dt)*s.follow_accel;
            else s.follow_speed[i]=s.follow_max;
            s.follow_speed[i]=clamp(s.follow_speed[i],-s.follow_max,s.follow_max);
            s.follow_current[i]+=s.follow_speed[i]*dt;
            delta=s.follow_destination[i]-s.follow_current[i];if(!isfinite(delta))return false;
            if((float)sign(delta)!=d)s.follow_current[i]=s.follow_destination[i];
        }
    }else{
        /* Literal source subtraction with no clamp to zero. Overshoot
           sign may flip when dt exceeds existing follow offset speed. */
        s.follow_timer=0.f;
        for(size_t i=0;i<2;i++)
            s.follow_speed[i]-=((float)sign(s.follow_speed[i])*dt)*s.follow_accel;
    }
    s.previous=prior;
    MarvelOriginalCameraVec3 v={pos[0]+s.follow_current[0],pos[1]+s.follow_current[1],prior.z};
    if(!empty(s.locked_zone)){
        v.x=locked(v.x,width,s.locked_zone.x,s.locked_zone.w);
        v.y=locked(v.y,height,s.locked_zone.y,s.locked_zone.h);
    }
    if(!finite3(v)||!good_motion(&s))return false;
    *m=s;*proposed=v;return true;
}
static float block_axis(float prior,float position,float view,int32_t x,int32_t w)
{
    return ((position<prior&&position<(float)x)||(position>prior&&position+view>(float)(x+w)))?prior:position;
}
bool marvel_original_gamecamera_position_value(const MarvelOriginalGameCameraMotion*m,
    const MarvelOriginalGameCameraBoundaries*b,MarvelOriginalCameraVec3 p,
    MarvelOriginalCameraVec3*out,bool*dirty)
{
    if(!good_motion(m)||!b||!out||!dirty||!finite3(p)||!isfinite(b->offset_x)||!isfinite(b->offset_y)||
       !isfinite(b->field_width)||!isfinite(b->field_height)||
       (b->has_playfield&&(b->field_width<=0.f||b->field_height<=0.f))||!rect(b->block_world_zone))return false;
    const float w=m->width/m->zoom-b->offset_x*2.f,h=m->height/m->zoom-b->offset_y*2.f;
    if(!isfinite(w)||!isfinite(h)||w<=0.f||h<=0.f)return false;
    const MarvelOriginalCameraVec3 prev=m->force_reset?p:m->position;
    if(b->camera_block&&!b->movement_taken_over){
        p.x=block_axis(prev.x,p.x,w,b->block_world_zone.x,b->block_world_zone.w);
        p.y=block_axis(prev.y,p.y,h,b->block_world_zone.y,b->block_world_zone.h);
    }
    /* Actual Scene.EditorLockCamera true and source Playfield available;
       virtual base boundary clamps both axes and stores Z=0. */
    if(b->editor_lock_camera&&b->has_playfield){
        float mx=fmaxf(0.f,b->field_width-w),my=fmaxf(0.f,b->field_height-h);
        p.x=clamp(p.x,0.f,mx);p.y=clamp(p.y,0.f,my);p.z=0.f;
    }
    if(!finite3(p))return false;
    *dirty=p.x!=m->position.x||p.y!=m->position.y||p.z!=m->position.z;
    *out=p;return true;
}
