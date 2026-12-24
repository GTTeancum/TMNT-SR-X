#include "marvel_source_axis_playfield.h"
#include <limits.h>
#include <math.h>
#include <stdint.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool intable(float x){return isfinite(x)&&(double)x>=INT32_MIN&&(double)x<2147483648.0;}
static int clampi(int x,int hi){return x<0?0:x>hi?hi:x;}
static float item(Vec3 p,int a){return a==0?p.x:a==1?p.y:p.z;}
static void with_item(Vec3*p,int a,float f){if(a==0)p->x=f;else if(a==1)p->y=f;else p->z=f;}
static bool bounds(float old,float now,float lo,float hi,float width,bool source_y,float d,int scale,int max,int*first,int*last){
 /* Original positive delta: old left, candidate right. Negative delta:
  * candidate left, old right. No delta: candidate edges. Math.Ceiling
  * on single precision quotient then original integer subtract-one. */
 float l=((d>0.f?old:now)+lo)/(float)scale;
 float base=d<0.f?old:now;
 float r=(source_y?((base+lo)+width):(base+hi))/(float)scale;
 if(!intable(l)||!intable(r))return false;
 const double ceiling=ceil((double)r)-1.;
 if(ceiling<INT32_MIN||ceiling>INT32_MAX)return false;
 *first=clampi((int32_t)l,max);*last=clampi((int32_t)ceiling,max);
 return *first<=*last;
}
static float edge(int tile,int first,int last,int scale,float origin,float low,float high,float delta){
 /* Original sample at tile center, overwritten by exact current left
  * or right edge (right, NOT right-1); an interior tile chooses current
  * directional edge only if original delta nonzero. Precedence matters
  * when first==last. Y uses the same decision with original Y addition. */
 if(tile==first)return origin+low;
 if(tile==last)return origin+high;
 if(delta<0.f)return origin+low;
 if(delta>0.f)return origin+high;
 return (float)(tile*scale+scale/2);
}
static bool raw_mask(const CollisionMap*m,int x,int y,uint16_t*out){
 if(!m||!out||x<0||x>=m->width||y<0||y>=m->height||!m->tileMasks||!m->strips[MAP_TILE_MASKS])return false;
 *out=mapTileMask(m,y*m->width+x);return true;
}
static MarvelSourceAxisResult finish(MarvelSourceAxisReceipt*r,MarvelSourceAxisResult v,int axis,int x,int y){
 if(r){r->result=v;r->blocked_axis=axis;r->blocked_x=x;r->blocked_y=y;}return v;
}
MarvelSourceAxisResult marvel_source_axis_playfield_step(const MarvelTstgFloorView*f,BodyBox b,Vec3 start,Vec3 target,
 float speedz,bool was,bool ignore,bool pit_floor,uint32_t tiles,bool bx,bool by,Vec3*out,CollisionResult*res,MarvelSourceAxisReceipt*receipt){
 MarvelSourceAxisReceipt scratch={0},*r=receipt?receipt:&scratch;*r=(MarvelSourceAxisReceipt){0};
 const CollisionMap*m=f?f->map:NULL;
 if(!m||!out||!res||!finite3(start)||!finite3(target)||!isfinite(speedz)||b.w<=0||b.h<=0||
    m->width<=0||m->height<=0||m->tileSize<=1||m->width>INT_MAX/m->height||
    m->width>INT_MAX/m->tileSize||m->height>INT_MAX/m->tileSize||
    (int64_t)b.x+b.w>INT32_MAX||(int64_t)b.y+b.h>INT32_MAX)return finish(r,MARVEL_SOURCE_AXIS_INVALID,-1,-1,-1);
 const int scale=m->tileSize;
 Vec3 delta={target.x-start.x,target.y-start.y,target.z-start.z};
 const float length=sqrtf((delta.x*delta.x+delta.y*delta.y)+delta.z*delta.z);
 if(!finite3(delta)||!isfinite(length))return finish(r,MARVEL_SOURCE_AXIS_INVALID,-1,-1,-1);
 float step=1.f;
 if(length>scale){step=fminf(1.f,(float)(scale-1)/length);
  /* Original source emits a log then clamps to .01, or network
   * prediction reset+return for actual nonauthority. Not this scope. */
  if(step<.01f)return finish(r,MARVEL_SOURCE_AXIS_NETWORK_OR_LOG_STEP,-1,-1,-1);}
 Vec3 p=start;CollisionResult c=*res;
 if(length>0.f){
  float time=0.f;do {
   const float upto=fminf(1.f,step+time);++r->steps;
   for(int axis=0;axis<3;axis++){
    const float motion=item(delta,axis)*upto;
    if(motion==0.f)continue;
    ++r->axes;Vec3 old=p;with_item(&p,axis,item(start,axis)+motion);
    if(!finite3(p))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,-1,-1);
    /* Source CanCollideWithTileOnAxis exits false for IgnoreWalls on XY.
     * Original source still computes tile sample but none can have
     * side effects. We retain the source exact samples below. */
    int x0,x1,y0,y1;
    if(!bounds(old.x,p.x,(float)b.x,(float)((int64_t)b.x+b.w),(float)b.w,false,delta.x,scale,m->width-1,&x0,&x1)||
       !bounds(old.y,p.y,(float)b.y,(float)((int64_t)b.y+b.h),(float)b.h,true,delta.y,scale,m->height-1,&y0,&y1))
     return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,-1,-1);
    for(int yp=y0;yp<=y1;yp++){
     int y=delta.y>0.f?yp:y1-(yp-y0);
     for(int xp=x0;xp<=x1;xp++){
      int x=delta.x<0.f?x1-(xp-x0):xp;
      float sx=edge(x,x0,x1,scale,p.x,(float)b.x,(float)((int64_t)b.x+b.w),delta.x);
      /* Source Y addition is (candidate+Rectangle.Y)+Height, not
       * candidate+Rectangle.Bottom. Preserve float arithmetic order. */
      float sy=edge(y,y0,y1,scale,p.y,(float)b.y,(float)((int64_t)b.y+b.h),delta.y);
      if(y!=y0&&(y==y1||delta.y>0.f))sy=(p.y+(float)b.y)+(float)b.h;
      MarvelTstgFloorSample sample;uint16_t mask;++r->samples;
      if(!marvel_tstg_world_floor(f,sx,sy,&sample)||!raw_mask(m,x,y,&mask))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,x,y);
      const bool coming_down=floorf(start.z)>=(float)sample.height&&delta.z<0.f;
      if(axis!=2&&ignore)continue;
      float h=(float)sample.height;
      if(pit_floor){mask&=(uint16_t)~512u;h=fmaxf(h,0.f);}
      /* To claim the untouched XY candidate, the original height branch
       * must not reach intersection. Actual horizontal contact needs
       * CanCollideWithTileOnAxis's neighbor identity/height and original
       * Tile.GetIntersectionDepth, not a native stock AABB substitute. */
      if(h>p.z&&axis!=2)return finish(r,MARVEL_SOURCE_AXIS_HORIZONTAL_INTERSECTION,axis,x,y);
      if(h>p.z){
       /* Exact source Z branch: nonpit computes correction.Z =
        * candidate.Z-height. The original normal coming-down path
        * skips Tile.GetIntersectionDepth, assigns correction and
        * ORs raw tile mask before replacing the local candidate.Z. */
       if(!coming_down||(mask&512u))return finish(r,MARVEL_SOURCE_AXIS_UNSUPPORTED_Z_INTERSECTION,axis,x,y);
       c.correction.z=p.z-h;c.type|=mask;c.landed=true;p.z=h;++r->z_landings;
      }
      if(axis==2&&coming_down&&p.z==h&&speedz<0.f&&(mask&16u))
       return finish(r,MARVEL_SOURCE_AXIS_PASSIVE_SPEED,axis,x,y);
     }
    }
   }
   time+=step;
   if(r->steps>101)return finish(r,MARVEL_SOURCE_AXIS_INVALID,-1,-1,-1);
  }while(time<1.f);
 }
 /* The original nonzero sweep and exact stationary branch share one
  * source pit-center/boundary tail. Calling it with the exact final
  * candidate avoids duplicated logic; our private c/p are uncommitted. */
 Vec3 final;if(!marvel_source_stationary_playfield_step(f,b,p,p,was,tiles,bx,by,&final,&c))
   return finish(r,MARVEL_SOURCE_AXIS_PIT_EVENT,-1,-1,-1);
 *out=final;*res=c;return finish(r,MARVEL_SOURCE_AXIS_ACCEPTED,-1,-1,-1);
}
MarvelSourceAxisResult marvel_stage01_common_actor_axis_playfield(MarvelStage01NativeCommonActor*a,const MarvelTstgFloorView*f){
 if(!marvel_stage01_common_actor_is_live(a)||!a->body_present||!a->character->scene||!f||a->character->scene->map!=f->map)
  return MARVEL_SOURCE_AXIS_INVALID;
 Character*c=a->character;if(!(c->collisionMask&1u))return MARVEL_SOURCE_AXIS_ACCEPTED;
 CollisionResult result=c->col;Vec3 p;
 MarvelSourceAxisResult r=marvel_source_axis_playfield_step(f,c->box,a->body_intermediate,a->body_position,c->speed.z,
  a->body_was_inside_pit,c->ignoreWalls,a->can_treat_pit_like_floor,a->collide_with_tiles,
  c->collideWithBoundaryX,c->collideWithBoundaryY,&p,&result,NULL);
 if(r!=MARVEL_SOURCE_AXIS_ACCEPTED)return r;
 c->col=result;
 if(!marvel_stage01_common_actor_set_body_position(a,p))return MARVEL_SOURCE_AXIS_INVALID;
 a->body_intermediate=p;
 if(!marvel_stage01_common_actor_set_position(a,p))return MARVEL_SOURCE_AXIS_INVALID;
 return MARVEL_SOURCE_AXIS_ACCEPTED;
}
