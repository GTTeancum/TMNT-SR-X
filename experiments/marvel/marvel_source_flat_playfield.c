#include "marvel_source_flat_playfield.h"
#include <math.h>
#include <limits.h>
static bool finite3(Vec3 v){return isfinite(v.x)&&isfinite(v.y)&&isfinite(v.z);}
static bool normal(const CollisionMap*m,int x,int y)
{
    if(x<0||x>=m->width||y<0||y>=m->height)return false;
    int i=y*m->width+x;
    return mapHeight(m,i)==0&&mapFlags(m,i)==256&&mapTileMask(m,i)==0&&mapPitHeight(m,i)==0;
}
bool marvel_source_flat_playfield_step(const CollisionMap*m,BodyBox box,Vec3 start,Vec3 target,bool was_pit,Vec3*out,CollisionResult*res)
{
    if(!m||!out||!res||!finite3(start)||!finite3(target)||was_pit||start.z<0||
       m->tileSize<=0||m->width<=0||m->height<=0||m->width>INT_MAX/m->height||
       !m->heights||!m->flags||!m->tileMasks||!m->pitHeights||!m->strips[MAP_HEIGHTS]||
       !m->strips[MAP_FLAGS]||!m->strips[MAP_TILE_MASKS]||!m->strips[MAP_PIT_HEIGHTS]||
       box.w<=0||box.h<=0)return false;
    Vec3 move={target.x-start.x,target.y-start.y,target.z-start.z};
    float length=sqrtf(move.x*move.x+move.y*move.y+move.z*move.z);
    if(!isfinite(length)||length>m->tileSize)return false;
    /* Conservative closure of all actually possible source swept cell,
     * heightmap point, neighboring comparison and pit-center queries.
     * A superset must all be exact original normal zero floor. */
    float left=fminf(start.x,target.x)+box.x,right=fmaxf(start.x,target.x)+box.x+box.w;
    float top=fminf(start.y,target.y)+box.y,bottom=fmaxf(start.y,target.y)+box.y+box.h;
    float z=fmaxf(start.z,target.z);float pad=(float)m->tileSize*2+z;
    left-=pad;right+=pad;top-=pad;bottom+=pad;
    if(!isfinite(left)||!isfinite(right)||!isfinite(top)||!isfinite(bottom)||
       left<0||top<0||right>=(float)m->width*m->tileSize||bottom>=(float)m->height*m->tileSize)return false;
    int x0=(int)(left/m->tileSize),x1=(int)(right/m->tileSize),y0=(int)(top/m->tileSize),y1=(int)(bottom/m->tileSize);
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)if(!normal(m,x,y))return false;
    /* Original source X/Y sweep at start.Z>=height never intersects
     * height0. For falling Z, original source comingDown and Z axis
     * collision sets actual correction.z=candidate-height, pos.z=0.
     * Tile.Mask=0, so accumulated collision type is unchanged.
     * The source final pit/boundary checks are clear by proved region. */
    if(target.z<0){
        if(!(move.z<0))return false;
        res->correction.z=target.z;res->landed=true;target.z=0;
    }
    *out=target;return true;
}
bool marvel_stage01_common_actor_flat_playfield(MarvelStage01NativeCommonActor*a,const CollisionMap*m)
{
    if(!marvel_stage01_common_actor_is_live(a)||!a->body_present||!a->character->scene||
       a->character->scene->map!=m)return false;
    Character*c=a->character;
    if(!(c->collisionMask&1))return true;
    Vec3 result;
    if(!marvel_source_flat_playfield_step(m,c->box,a->body_intermediate,a->body_position,a->body_was_inside_pit,&result,&c->col))return false;
    if(!marvel_stage01_common_actor_set_body_position(a,result))return false;
    a->body_intermediate=result;
    /* Original RigidBody.DoPlayfieldCollision3D ultimately calls actual
     * IObjectWithBodyComponent.Owner.Position when same body. */
    return marvel_stage01_common_actor_set_position(a,result);
}
