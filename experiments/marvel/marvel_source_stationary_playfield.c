#include "marvel_source_stationary_playfield.h"
#include <math.h>
#include <limits.h>
#include <stdint.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool intable(float f){return isfinite(f)&&(double)f>=INT32_MIN&&(double)f<2147483648.0;}
static int clampi(int n,int hi){return n<0?0:n>hi?hi:n;}
static float clampf(float n,float hi){return n<0.f?0.f:n>hi?hi:n;}
static bool center(int offset,int half,float pos,int scale,int*out){
 int64_t a=(int64_t)offset+half;
 if(a<INT32_MIN||a>INT32_MAX)return false;
 float f=(float)a+pos;if(!intable(f))return false;*out=(int32_t)f/scale;return true;
}
bool marvel_source_stationary_playfield_step(const MarvelTstgFloorView*floor,BodyBox box,Vec3 start,Vec3 target,bool was_pit,
 uint32_t tiles,bool bx,bool by,Vec3*out,CollisionResult*res){
 const CollisionMap*m=floor?floor->map:NULL;
 if(!m||!out||!res||!finite3(start)||!finite3(target)||start.x!=target.x||start.y!=target.y||start.z!=target.z||
    !intable(target.z)||box.w<=0||box.h<=0||m->width<=0||m->height<=0||m->tileSize<=0||
    m->width>INT_MAX/m->height||m->width>INT_MAX/m->tileSize||m->height>INT_MAX/m->tileSize||
    !m->flags||!m->pitHeights||!m->tileMasks||!m->heights||!m->strips[MAP_FLAGS]||!m->strips[MAP_PIT_HEIGHTS]||
    !m->strips[MAP_TILE_MASKS]||!m->strips[MAP_HEIGHTS])return false;
 const int scale=m->tileSize,w=m->width*scale,h=m->height*scale;
 int tx,ty;
 /* Original source pit-center X uses Rectangle.Height/2 (yes, not
  * Width/2), source casts world coordinate to int before /tileScale. */
 if(!center(box.x,box.h/2,target.x,scale,&tx)||!center(box.y,box.h/2,target.y,scale,&ty))return false;
 int64_t ix=(int64_t)tx*scale+scale/2,iy=(int64_t)ty*scale+scale/2;
 if(ix<INT32_MIN||ix>INT32_MAX||iy<INT32_MIN||iy>INT32_MAX)return false;
 float cx=(float)ix,cy=(float)iy;
 /* Source GetHeightAtPos converts and clamps actual source height-map
  * coordinates; native exact original height/pit parity verified. */
 MarvelTstgFloorSample point;
 if(!marvel_tstg_world_floor(floor,cx,cy,&point))return false;
 int16_t pit=point.pit_height;
 float xcell=cx+(float)(scale/2),ycell=(cy-fmaxf(target.z,0.f)+(float)(scale/2))/(float)scale;
 if(!intable(xcell)||!isfinite(ycell))return false;
 int tx2=clampi((int32_t)xcell/scale,m->width-1),ty2=(int32_t)clampf(ycell,(float)(m->height-1));
 /* Original source tile mask512 or previous IsInsidePit plus signed
  * positive/negative pit height test. A real event must be executed by
  * actual source body owner: no fake OnInsidePit or silent suppression. */
 if(((mapTileMask(m,ty2*m->width+tx2)&512u)||was_pit)&&(int32_t)target.z<(int32_t)pit)return false;
 Vec3 p=target;CollisionResult c=*res;
 int64_t right=(int64_t)box.x+box.w,bottom=(int64_t)box.y+box.h;
 if(right<INT32_MIN||right>INT32_MAX||bottom<INT32_MIN||bottom>INT32_MAX)return false;
 /* Source final boundary uses exact mask Physicals=131 and original
  * rectangle edges, writes signed correction and ORs actual type. */
 if(bx&&(tiles&131u)){
  if(p.x+(float)box.x<0.f){float delta=-p.x-(float)box.x;c.type|=131u;c.correction.x=delta;p.x+=delta;}
  if(p.x+(float)right>(float)w){float delta=-(p.x+(float)right-(float)w);c.type|=131u;c.correction.x=delta;p.x+=delta;}
 }
 if(by&&(tiles&131u)){
  if(p.y+(float)box.y<0.f){float delta=-p.y-(float)box.y;c.type|=131u;c.correction.y=delta;p.y+=delta;}
  if(p.y+(float)bottom>(float)h){float delta=-(p.y+(float)bottom-(float)h);c.type|=131u;c.correction.y=delta;p.y+=delta;}
 }
 if(!finite3(p)||!finite3(c.correction))return false;
 *out=p;*res=c;return true;
}
bool marvel_source_exact_rectangle_floor(const MarvelTstgFloorView*floor,BodyBox b,float x,float y,int16_t*out){
 if(!floor||!floor->map||!out||b.w<=0||b.h<=0||!isfinite(x)||!isfinite(y))return false;
 MarvelTstgFloorSample p;int16_t best=0;
 if(b.w>floor->map->tileSize||b.h>floor->map->tileSize){
  if(!marvel_tstg_world_floor(floor,x+(float)((int64_t)b.x+b.w/2),y+(float)((int64_t)b.y+b.h/2),&p))return false;best=p.height;}
 const float dx[]={(float)b.x,(float)((int64_t)b.x+b.w-1),(float)b.x,(float)((int64_t)b.x+b.w-1)};
 const float dy[]={(float)b.y,(float)b.y,(float)((int64_t)b.y+b.h-1),(float)((int64_t)b.y+b.h-1)};
 for(int i=0;i<4;i++){if(!marvel_tstg_world_floor(floor,x+dx[i],y+dy[i],&p))return false;if(p.height>best)best=p.height;}
 *out=best;return true;
}
bool marvel_stage01_common_actor_stationary_playfield(MarvelStage01NativeCommonActor*a,const MarvelTstgFloorView*floor){
 if(!marvel_stage01_common_actor_is_live(a)||!a->body_present||!a->character->scene||!floor||a->character->scene->map!=floor->map)return false;
 Character*c=a->character;
 if(!(c->collisionMask&1u))return true;
 Vec3 result;
 /* The Character common source point callback is tied to actual room;
  * stationary raw mask needs the exact retained floor view. No native
  * stock floor row mapping. Actual frame wrapper below provides view. */
 if(!marvel_source_stationary_playfield_step(floor,c->box,a->body_intermediate,a->body_position,a->body_was_inside_pit,a->collide_with_tiles,
    c->collideWithBoundaryX,c->collideWithBoundaryY,&result,&c->col)||!marvel_stage01_common_actor_set_body_position(a,result))return false;
 a->body_intermediate=result;
 return marvel_stage01_common_actor_set_position(a,result);
}
