#include "marvel_original_spawn_terrain_source.h"
#include <math.h>
#include <limits.h>
static bool intable(float f){return isfinite(f)&&(double)f>=INT32_MIN&&(double)f<=INT32_MAX;}
static bool finite3(MarvelOriginalSpawnPosition p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
bool marvel_original_spawn_terrain_source(const MarvelOriginalSpawnTerrainSource*o,
 MarvelOriginalSpawnPosition fallback,MarvelOriginalSpawnPosition*out){
 if(!o||!out||!finite3(fallback)||!o->read_tile_scale||!o->read_camera_center||!o->read_camera_bottom_source||
    !o->reacquire_playfield||!o->read_flag||!o->read_allow_pits||!o->read_height||!o->read_is3d||
    !o->read_drop||!o->visit_release_throw)return false;
 int32_t scale=0,screen_h=0;float ignored=0.f,center_y=0.f,x=0.f,y=0.f,cam_y=0.f;
 /* Original IL014f/0155/015a, then two distinct CurrentCamera/CenterPos
    getters. The discarded first X and second Y are not substituted. */
 if(!o->read_tile_scale(o->ctx,&scale)||scale<=0||
    !o->read_camera_center(o->ctx,&ignored,&center_y)||!isfinite(ignored)||!isfinite(center_y)||
    !o->read_camera_center(o->ctx,&x,&y)||!isfinite(x)||!isfinite(y)||
    !o->read_camera_bottom_source(o->ctx,&cam_y,&screen_h)||!isfinite(cam_y)||screen_h<=0)return false;
 y=cam_y+(float)screen_h;if(!isfinite(y)||!o->reacquire_playfield(o->ctx))return false;
 MarvelOriginalSpawnPosition result={0};bool found=false;
 do{
    uint32_t f0;bool allow;
    if(!intable(x)||!intable(y)||!o->read_flag(o->ctx,x,y,&f0)||!o->read_allow_pits(o->ctx,&allow))return false;
    uint32_t mask=allow?768u:256u;
    if(f0&mask){
       uint32_t plus,minus;float yp=y+16.f,ym=y-16.f;
       /* Both reads occur before the original AND branches. */
       if(!intable(yp)||!intable(ym)||!o->read_flag(o->ctx,x,yp,&plus)||!o->read_flag(o->ctx,x,ym,&minus))return false;
       if((plus&mask)&&(minus&mask)){
          int16_t raw;bool is3d;
          if(!o->read_height(o->ctx,x,y,&raw))return false;
          float h=fmaxf((float)raw,0.f);
          if(h<32767.f){
             found=true;result=(MarvelOriginalSpawnPosition){x,y,0.f};
             if(!o->read_is3d(o->ctx,&is3d))return false;
             if(is3d){bool drop;if(!o->read_drop(o->ctx,&drop))return false;
                if(drop)result.z+=h+(float)screen_h;}
          }
       }
    }
    float next=y-(float)scale;if(!isfinite(next)||next>=y)return false;y=next;
    if(y<0.f){
       next=x-(float)scale;if(!isfinite(next)||next>=x)return false;x=next;
       int32_t current_h=0;
       if(!o->read_camera_bottom_source(o->ctx,&cam_y,&current_h)||!isfinite(cam_y)||current_h!=screen_h)return false;
       y=cam_y+(float)screen_h;if(!isfinite(y))return false;
    }
    if(x<0.f){
       /* Actual release Fail.Throw #9922 -> #9923 literal return. Only
          known actual return permits using the earlier marker fallback. */
       if(!o->visit_release_throw(o->ctx))return false;
       result=fallback;break;
    }
 }while(!found||y>center_y);
 if(!finite3(result))return false;*out=result;return true;
}
