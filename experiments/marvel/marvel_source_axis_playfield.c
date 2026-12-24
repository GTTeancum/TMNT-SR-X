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
typedef struct {float x,y;} SourceXY;
typedef struct {float l,t,r,b;} SourceTileBounds;
/* Original GenerateHeightMap allocates a NEW HeightmapInfo object at
 * each in-range grid cell (including all numerical zero/256 cells).
 * No in-range raw cell is the singleton HeightmapInfo.Empty. */
static bool raw_height(const MarvelTstgFloorView*f,int x,int y,int16_t*out){
 const CollisionMap*m=f->map;
 if(x<0||x>=m->width||y<0||y>=m->height||!out)return false;
 size_t cells=(size_t)m->width*m->height,index=(size_t)y*m->width+x,i;
 if(!m->heights||!marvel_tstg_floor_plane_cell(m->strips[MAP_HEIGHTS],f->heights,(cells+31)/32,index,&i))return false;
 *out=m->heights[i];return true;
}
static bool can_collide(const MarvelTstgFloorView*f,int x,int y,float oldz,int axis,float move,bool ignore,bool*out){
 if(axis==2){*out=true;return true;}
 if(ignore){*out=false;return true;}
 const CollisionMap*m=f->map;int sign=move>0.f?1:-1;
 int px=x-(axis==0?sign:0),py=y-(axis==1?sign:0);
 if(px<0||px>=m->width||py<0||py>=m->height){*out=true;return true;}
 int16_t now,prev;
 if(!raw_height(f,x,y,&now)||!raw_height(f,px,py,&prev))return false;
 *out=now>prev&&(oldz<(float)now||oldz<(float)prev);return true;
}
static bool tile_bounds(const CollisionMap*m,int x,int y,SourceTileBounds*out){
 uint16_t mask;
 if(!raw_mask(m,x,y,&mask)||(mask&32u))return false;
 /* Exact actual Stage01 collisionkit only has source masks 0, Floor,
  * Wall, and two diagonal bits. Mask32 half tile would require actual
  * original Tile.Effect vertical bit; packed six planes omit it. */
 int s=m->tileSize;
 *out=(SourceTileBounds){(float)(x*s),(float)(y*s),(float)((x+1)*s),(float)((y+1)*s)};return true;
}
static bool flipped_mask(const CollisionMap*m,int x,int y,uint16_t*out){
 if(!m->tileMasksFlipped||!m->strips[MAP_TILE_MASKS_FLIPPED]||!out||x<0||x>=m->width||y<0||y>=m->height)return false;
 *out=mapTileMaskFlipped(m,y*m->width+x);return true;
}
static SourceXY tile_intersection_base(SourceXY pos,BodyBox b,SourceTileBounds tile,SourceXY dir,SourceXY*point){
 SourceXY result={0},p={0};
 if(dir.x!=0.f){
  if(dir.x>0.f){float right=(pos.x+(float)b.x)+(float)b.w;if(right>tile.l){result.x=tile.l-right;p.x=right;}}
  else{float left=pos.x+(float)b.x;if(left<tile.r){result.x=tile.r-left;p.x=left;}}
  if(result.x!=0.f){float top=pos.y+(float)b.y,bottom=top+(float)b.h;
    p.y=(bottom-tile.t)<(tile.b-top)?top:bottom;}
 }
 if(dir.y!=0.f){
  if(dir.y>0.f){float bottom=(pos.y+(float)b.y)+(float)b.h;if(bottom>tile.t){result.y=tile.t-bottom;p.x=pos.x;p.y=bottom;}}
  else{float top=pos.y+(float)b.y;if(top<tile.b){result.y=tile.b-top;p.x=pos.x;p.y=top;}}
  if(result.y!=0.f){float left=pos.x+(float)b.x,right=left+(float)b.w;
    p.x=(right-tile.l)<(tile.r-left)?left:right;}
 }
 *point=p;return result;
}
static bool tile_intersection(const CollisionMap*m,int tile_x,int tile_y,SourceTileBounds tile,
 SourceXY pos,BodyBox b,SourceXY dir,uint16_t sampled_flags,SourceXY*out){
 uint16_t mask;SourceXY point;
 if(!flipped_mask(m,tile_x,tile_y,&mask))return false;
 SourceXY r=tile_intersection_base(pos,b,tile,dir,&point);
 if(dir.x!=0.f)mask=(uint16_t)((mask&~12288u)|(sampled_flags&12288u));
 if((r.x!=0.f||r.y!=0.f)&&(mask&12288u)){
  float ax=tile.l,ay=(mask&4096u)?tile.t:tile.b;
  float dx=tile.r-ax,dy=((mask&4096u)?tile.b:tile.t)-ay;
  if(dx==0.f||dy==0.f)return false;
  if(dir.x!=0.f)r.x=(((point.y-ay)/dy)*dx+ax)-point.x;
  else r.y=(((point.x-ax)/dx)*dy+ay)-point.y;
 }
 if(!isfinite(r.x)||!isfinite(r.y))return false;*out=r;return true;
}
static bool convert_world_tile(const CollisionMap*m,float x,float y,int*tx,int*ty){
 const float inverted=(float)(m->height*m->tileSize)-y;
 if(!intable(x)||!intable(inverted))return false;
 *tx=clampi((int32_t)x/m->tileSize,m->width-1);
 *ty=marvel_floor_clamp_index((int64_t)m->height-(int32_t)inverted/m->tileSize,m->height-1);
 return true;
}
static bool neighbor_tile(const CollisionMap*m,float x,float y,float z,int*tx,int*ty){
 if(!intable(x)||!isfinite(y)||!isfinite(z))return false;
 float yr=(y-z)/(float)m->tileSize;
 if(!isfinite(yr))return false;
 *tx=clampi((int32_t)x/m->tileSize,m->width-1);
 *ty=(int)fminf(fmaxf(yr,0.f),(float)(m->height-1));return true;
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
 Vec3 p=start;CollisionResult c=*res;const Vec3 original_delta=delta;bool stop=false;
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
     int y=original_delta.y>0.f?yp:y1-(yp-y0);
     for(int xp=x0;xp<=x1;xp++){
      int x=original_delta.x<0.f?x1-(xp-x0):xp;
      float sx=edge(x,x0,x1,scale,p.x,(float)b.x,(float)((int64_t)b.x+b.w),original_delta.x);
      /* Source Y addition is (candidate+Rectangle.Y)+Height, not
       * candidate+Rectangle.Bottom. Preserve float arithmetic order. */
      float sy=edge(y,y0,y1,scale,p.y,(float)b.y,(float)((int64_t)b.y+b.h),original_delta.y);
      if(y!=y0&&(y==y1||original_delta.y>0.f))sy=(p.y+(float)b.y)+(float)b.h;
      MarvelTstgFloorSample sample;uint16_t mask;++r->samples;
      if(!marvel_tstg_world_floor(f,sx,sy,&sample)||!raw_mask(m,x,y,&mask))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,x,y);
      const bool coming_down=floorf(start.z)>=(float)sample.height&&delta.z<0.f;
      bool can;
      if(!can_collide(f,x,y,old.z,axis,motion,ignore,&can))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,x,y);
      if(!can)continue;
      float h=(float)sample.height;
      if(pit_floor){mask&=(uint16_t)~512u;h=fmaxf(h,0.f);}
      if(h>p.z){
       if(axis==2){
        /* Original z correction is installed only for nonpit downward
         * movement with start floor >= original sample. Otherwise
         * original GetIntersectionDepth produces a Vector2, ToVector3
         * sets Z=0, and the Z axis ignores all resulting XY correction.
         * For coming-down pit mask it also leaves Z correction zero. */
        if(coming_down&&!(mask&512u)){
         c.correction.z=p.z-h;c.type|=mask;c.landed=true;p.z=h;++r->z_landings;
        }
       }else{
        SourceTileBounds tb;SourceXY corr;
        const SourceXY direction=axis==0?(SourceXY){motion,0.f}:(SourceXY){0.f,motion};
        if(!tile_bounds(m,x,y,&tb)||!tile_intersection(m,x,y,tb,(SourceXY){p.x,p.y},b,direction,sample.flags,&corr))
         return finish(r,MARVEL_SOURCE_AXIS_HORIZONTAL_INTERSECTION,axis,x,y);
        float v=axis==0?corr.x:corr.y;
        if(fabsf(v)>fabsf(motion))v=-motion;
        /* Original collision response only if current accumulated
         * source delta for this axis remains nonzero. */
        if(v!=0.f&&item(delta,axis)!=0.f){
         with_item(&delta,axis,item(delta,axis)+v);
         with_item(&p,axis,item(p,axis)+v);
         ++r->xy_contacts;stop=true;
         if(fabsf(v)<scale){
          const float cx=sx+(axis==0?v:0.f),cy=sy+(axis==1?v:0.f);
          int nx,ny;
          if(!neighbor_tile(m,cx,cy,p.z,&nx,&ny))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,x,y);
          if(nx!=x||ny!=y){
           uint16_t next_mask;
           if(!raw_mask(m,nx,ny,&next_mask))return finish(r,MARVEL_SOURCE_AXIS_INVALID,axis,nx,ny);
           if(next_mask&12288u){
            int tx,ty;SourceTileBounds next_bounds;SourceXY retry;
            if(!convert_world_tile(m,cx,cy,&tx,&ty)||!tile_bounds(m,tx,ty,&next_bounds)||
               !tile_intersection(m,nx,ny,next_bounds,(SourceXY){cx,cy},b,(SourceXY){delta.x,delta.y},sample.flags,&retry))
             return finish(r,MARVEL_SOURCE_AXIS_HORIZONTAL_INTERSECTION,axis,nx,ny);
            if(sqrtf(retry.x*retry.x+retry.y*retry.y)!=0.f){
             with_item(&p,axis,item(start,axis));
             with_item(&delta,axis,item(delta,axis)+v);++r->slope_retries;
            }
           }
          }
         }
         if(fabsf(v)>fabsf(item(c.correction,axis))){
          c.type|=mask;with_item(&c.correction,axis,item(c.correction,axis)+v);
         }
        }
       }
      }
      if(axis==2&&coming_down&&p.z==h&&speedz<0.f&&(mask&16u))
       return finish(r,MARVEL_SOURCE_AXIS_PASSIVE_SPEED,axis,x,y);
     }
    }
   }
   time+=step;
   if(r->steps>101)return finish(r,MARVEL_SOURCE_AXIS_INVALID,-1,-1,-1);
  }while(!stop&&time<1.f);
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
